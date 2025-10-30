#include <omnetpp.h>
#include "messages_m.h"

#include <set>

using namespace omnetpp;

#include <string>

class CaesarCipher {
public:
    static std::string encrypt(const std::string& text, int shift) {
        std::string result;
        for (char c : text) {
            if (std::isalpha(c)) {
                char base = std::islower(c) ? 'a' : 'A';
                result += (char)(((c - base + shift) % 26 + 26) % 26 + base);
            } else {
                result += c;
            }
        }
        return result;
    }

    static std::string decrypt(const std::string& text, int shift) {
        return encrypt(text, -shift);
    }
};



class PC : public cSimpleModule {
private:
    int pcId;
    int caesarShift;
    cMessage *helloTimer;

    int getRouterId(int pc) {
        return pc / 2;
    }

protected:
    virtual void initialize() override {
        pcId = par("pcId");
        caesarShift = getSimulation()->getSystemModule()->par("caesarShift");


        if (pcId == 0) {
            helloTimer = new cMessage("HelloTimer");
            scheduleAt(simTime() + 2.0, helloTimer); // first send at 2s
        } else {
            helloTimer = nullptr;
        }
    }

    virtual void handleMessage(cMessage *msg) override {
        if (msg == helloTimer) {

            for (int dst = 1; dst <= 7; dst++) {
                DataPacket *pkt = new DataPacket("Hello");
                pkt->setSrcPc(pcId);
                pkt->setDstPc(dst);
                pkt->setSrcRouter(getRouterId(pcId));
                pkt->setDstRouter(getRouterId(dst));
                std::string plain = "Hello";
                std::string cipher = CaesarCipher::encrypt(plain, caesarShift);
                pkt->setPayload(cipher.c_str());
                send(pkt, "eth$o");
                EV << "[PC" << (pcId+1) << "] Sending encrypted \"" << cipher
                   << "\" (Hello) to PC" << (dst+1) << "\n";
            }
            // Reschedule every 2 seconds
            scheduleAt(simTime() + 2.0, helloTimer);
        }
        else if (DataPacket *pkt = dynamic_cast<DataPacket*>(msg)) {
            std::string decrypted = CaesarCipher::decrypt(pkt->getPayload(), caesarShift);
            EV << "[PC" << (pcId+1) << "] Received \"" << pkt->getPayload()
               << "\", decrypted: " << decrypted << "\n";

            if (decrypted == "Hello") {

                DataPacket *reply = new DataPacket("Hi");
                reply->setSrcPc(pcId);
                reply->setDstPc(pkt->getSrcPc());
                reply->setSrcRouter(getRouterId(pcId));
                reply->setDstRouter(getRouterId(pkt->getSrcPc()));
                std::string hiCipher = CaesarCipher::encrypt("Hi", caesarShift);
                reply->setPayload(hiCipher.c_str());
                send(reply, "eth$o");
                EV << "[PC" << (pcId+1) << "] Sending reply \"" << hiCipher << "\" (Hi) to PC" << (pkt->getSrcPc()+1) << "\n";
            }
            else if (decrypted == "Hi") {
                EV << "[PC" << (pcId+1) << "] Received reply \"Hi\" from PC" << (pkt->getSrcPc()+1) << "\n";
            }
            delete pkt;
        }
    }

    virtual void finish() override {
        if (helloTimer) {
            cancelAndDelete(helloTimer);
        }
    }
};

Define_Module(PC);

