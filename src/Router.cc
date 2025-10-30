#include <omnetpp.h>
#include <map>
#include <string>
#include "messages_m.h"

using namespace omnetpp;

class Router : public cSimpleModule {
private:
    int routerId;
    std::map<int, std::pair<int, int>> routingTable;


    int getLocalGateIndex(int pcId) {
        return pcId % 2;
    }


    int getNeighborRouter(int gateIndex) {

        if (gateIndex == 0) { // west
            return (routerId == 0) ? 3 : routerId - 1;
        } else if (gateIndex == 1) { // east
            return (routerId + 1) % 4;
        }
        return -1; // invalid
    }

protected:
    virtual void initialize() override {
        routerId = par("id");
    }

    virtual void handleMessage(cMessage *msg) override {
        if (RoutingTableMsg *rtMsg = dynamic_cast<RoutingTableMsg*>(msg)) {

            routingTable.clear();
            int n = rtMsg->getRoutesArraySize();
            for (int i = 0; i < n; i++) {
                RouteEntry entry = rtMsg->getRoutes(i);
                int destRouter = entry.getDestRouter();
                int nextHopGate = entry.getNextHopGate();
                int cost = entry.getCost();
                routingTable[destRouter] = {nextHopGate, cost};
            }


            EV << "[SDN] Installed routing table for R" << (routerId + 1) << ": ";
            for (const auto& route : routingTable) {
                int dest = route.first;
                int gate = route.second.first;
                int cost = route.second.second;

                if (gate == -1) {
                    EV << "{R" << (dest + 1) << "→LOCAL, cost=" << cost << "} ";
                } else {
                    std::string direction = (gate == 0) ? "west" : "east";
                    EV << "{R" << (dest + 1) << "→" << direction << ", cost=" << cost << "} ";
                }
            }
            EV << "\n";
            delete rtMsg;
        }
        else if (DataPacket *pkt = dynamic_cast<DataPacket*>(msg)) {
            int destRouter = pkt->getDstRouter();

            if (destRouter == routerId) {

                int localGateIndex = getLocalGateIndex(pkt->getDstPc());
                send(pkt, "local$o", localGateIndex);
                EV << "[Router R" << (routerId + 1) << "] Delivering packet to PC" << pkt->getDstPc() << "\n";
            } else {

                auto it = routingTable.find(destRouter);
                if (it != routingTable.end()) {
                    int nextHopGate = it->second.first;
                    if (nextHopGate == 0) {
                        send(pkt, "west$o");
                        EV << "[Router R" << (routerId + 1) << "] Forwarding packet to R"
                           << (destRouter + 1) << " via west\n";


                        int nextRouter = getNeighborRouter(0);
                        LinkUsageMsg *report = new LinkUsageMsg();
                        report->setFromRouter(routerId);
                        report->setToRouter(nextRouter);
                        send(report, "ctrl$o");
                    } else if (nextHopGate == 1) {
                        send(pkt, "east$o");
                        EV << "[Router R" << (routerId + 1) << "] Forwarding packet to R"
                           << (destRouter + 1) << " via east\n";


                        int nextRouter = getNeighborRouter(1);
                        LinkUsageMsg *report = new LinkUsageMsg();
                        report->setFromRouter(routerId);
                        report->setToRouter(nextRouter);
                        send(report, "ctrl$o");
                    } else {
                        EV_ERROR << "Invalid nextHopGate=" << nextHopGate
                                 << " for destination R" << (destRouter + 1) << "\n";
                        delete pkt;
                    }
                } else {
                    EV_ERROR << "[Router R" << (routerId + 1) << "] No route to R"
                             << (destRouter + 1) << " — dropping packet\n";
                    delete pkt;
                }
            }
        } else {

            EV_WARN << "Router received unknown message type — deleting\n";
            delete msg;
        }
    }
};

Define_Module(Router);

