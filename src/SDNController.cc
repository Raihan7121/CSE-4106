#include <omnetpp.h>
#include "messages_m.h"
#include <vector>
#include <climits>
#include <algorithm>

using namespace omnetpp;

const double INF = 1e9;

class SDNController : public cSimpleModule {
private:
    static const int N = 4;
    double initialWeights[N][N];
    int penalty[N][N] = {};
    cMessage *recomputeTimer;

    void buildWeightMatrix() {
        cModule *net = getSimulation()->getSystemModule();
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                initialWeights[i][j] = (i == j) ? 0 : INF;
            }
        }
        initialWeights[0][1] = initialWeights[1][0] = net->par("R1_R2_weight").doubleValue();
        initialWeights[1][2] = initialWeights[2][1] = net->par("R2_R3_weight").doubleValue();
        initialWeights[2][3] = initialWeights[3][2] = net->par("R3_R4_weight").doubleValue();
        initialWeights[3][0] = initialWeights[0][3] = net->par("R4_R1_weight").doubleValue();
    }

    void floydWarshall(const double costMatrix[N][N],
                       std::vector<std::vector<double>>& dist,
                       std::vector<std::vector<int>>& next) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                dist[i][j] = costMatrix[i][j];
                if (i != j && costMatrix[i][j] < INF) {
                    next[i][j] = j;
                } else {
                    next[i][j] = -1;
                }
            }
        }

        for (int k = 0; k < N; k++) {
            for (int i = 0; i < N; i++) {
                if (dist[i][k] == INF) continue;
                for (int j = 0; j < N; j++) {
                    if (dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }

    int getGateIndex(int from, int nextHop) {
        switch (from) {
            case 0: return (nextHop == 1) ? 1 : 0;
            case 1: return (nextHop == 2) ? 1 : 0;
            case 2: return (nextHop == 3) ? 1 : 0;
            case 3: return (nextHop == 0) ? 1 : 0;
            default: return -1;
        }
    }

    void installRoutingTables() {
        // Build combined cost matrix: base + penalty
        double combined[N][N];
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i == j) {
                    combined[i][j] = 0;
                } else if (initialWeights[i][j] >= INF) {
                    combined[i][j] = INF;
                } else {
                    combined[i][j] = initialWeights[i][j] + penalty[i][j];
                }
            }
        }

        // Compute paths
        std::vector<std::vector<double>> dist(N, std::vector<double>(N));
        std::vector<std::vector<int>> next(N, std::vector<int>(N));
        floydWarshall(combined, dist, next);

        // Install tables
        for (int r = 0; r < N; r++) {
            RoutingTableMsg *msg = new RoutingTableMsg();
            msg->setRouterId(r);
            std::vector<RouteEntry> entries;
            for (int d = 0; d < N; d++) {
                if (d == r) {
                    RouteEntry e;
                    e.setDestRouter(d);
                    e.setNextHopGate(-1);
                    e.setCost(0);
                    entries.push_back(e);
                } else if (next[r][d] != -1) {
                    RouteEntry e;
                    e.setDestRouter(d);
                    e.setNextHopGate(getGateIndex(r, next[r][d]));
                    e.setCost(static_cast<int>(dist[r][d]));
                    entries.push_back(e);
                }
            }
            msg->setRoutesArraySize(entries.size());
            for (size_t i = 0; i < entries.size(); ++i) {
                msg->setRoutes(i, entries[i]);
            }
            send(msg, "toRouters$o", r);
        }

        // Log penalty matrix
        EV << "[SDN] Routing updated. Penalty matrix:\n";
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i == j) EV << "  - ";
                else EV << penalty[i][j] << " ";
            }
            EV << "\n";
        }
    }

protected:
    virtual void initialize() override {
        buildWeightMatrix();

        // Initialize penalty matrix
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                penalty[i][j] = 0;
            }
        }

        // First routing install
        installRoutingTables();

        // Start periodic re-computation every 2 seconds
        recomputeTimer = new cMessage("RecomputeTimer");
        scheduleAt(simTime() + 2.0, recomputeTimer);
    }

    virtual void handleMessage(cMessage *msg) override {
        if (LinkUsageMsg *report = dynamic_cast<LinkUsageMsg*>(msg)) {
            int u = report->getFromRouter();
            int v = report->getToRouter();
            if (u >= 0 && u < N && v >= 0 && v < N && u != v) {
                // Apply penalty (symmetric)
                penalty[u][v] += 10;
                penalty[v][u] += 10;
                EV << "[SDN] Penalty increased for link R" << (u+1) << "-R" << (v+1)
                   << " (now " << penalty[u][v] << ")\n";
            }
            delete report;
        }
        else if (msg == recomputeTimer) {
            // Optional: decay penalties to avoid stale info
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    penalty[i][j] = std::max(0, penalty[i][j] - 1);
                }
            }

            installRoutingTables();
            scheduleAt(simTime() + 2.0, recomputeTimer); // reschedule
        }
        else {
            delete msg;
        }
    }

    virtual void finish() override {
        cancelAndDelete(recomputeTimer);
    }
};

Define_Module(SDNController);

