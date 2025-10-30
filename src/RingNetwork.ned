package labproject;

import ned.DatarateChannel;

channel Link extends DatarateChannel
{
    datarate = 100Mbps;
    delay = 1ms;
}

simple Router
{
    parameters:
        int id;
    gates:
        inout west;
        inout east;
        inout local[2];
        inout ctrl;
}

simple PC
{
    parameters:
        int pcId;
        //volatile double sendDelay @unit(s);
    gates:
        inout eth;
}

simple SDNController
{
    parameters:
        double controllerInstallDelay @unit(s);
    gates:
        inout toRouters[4];
}

network RingNetwork
{
    parameters:
        int caesarShift;
        double controllerInstallDelay @unit(s);
        double R1_R2_weight;
        double R2_R3_weight;
        double R3_R4_weight;
        double R4_R1_weight;

        @display("bgb=800,600"); // Larger background

    submodules:
        R1: Router {
            parameters:
                id = 0;
            @display("p=400,150;i=device/router");
        }
        R2: Router {
            parameters:
                id = 1;
            @display("p=600,300;i=device/router");
        }
        R3: Router {
            parameters:
                id = 2;
            @display("p=400,450;i=device/router");
        }
        R4: Router {
            parameters:
                id = 3;
            @display("p=200,300;i=device/router");
        }

        // PCs for R1 (top)
        PC1: PC {
            parameters:
                pcId = 0;
                //sendDelay = default(1s);
            @display("p=350,100;i=device/pc");
        }
        PC2: PC {
            parameters:
                pcId = 1;
                //sendDelay = default(2s);
            @display("p=450,100;i=device/pc");
        }

        // PCs for R2 (right)
        PC3: PC {
            parameters:
                pcId = 2;
                //sendDelay = default(3s);
            @display("p=650,250;i=device/pc");
        }
        PC4: PC {
            parameters:
                pcId = 3;
                //sendDelay = default(4s);
            @display("p=650,350;i=device/pc");
        }

        // PCs for R3 (bottom)
        PC5: PC {
            parameters:
                pcId = 4;
                //sendDelay = default(5s);
            @display("p=450,500;i=device/pc");
        }
        PC6: PC {
            parameters:
                pcId = 5;
                //sendDelay = default(6s);
            @display("p=350,500;i=device/pc");
        }

        // PCs for R4 (left)
        PC7: PC {
            parameters:
                pcId = 6;
                //sendDelay = default(7s);
            @display("p=150,350;i=device/pc");
        }
        PC8: PC {
            parameters:
                pcId = 7;
                //sendDelay = default(8s);
            @display("p=150,250;i=device/pc");
        }

        controller: SDNController {
            @display("p=400,300;i=block/control");
        };

    connections:
        // Ring links
        R1.east <--> Link <--> R2.west;
        R2.east <--> Link <--> R3.west;
        R3.east <--> Link <--> R4.west;
        R4.east <--> Link <--> R1.west;

        // PCs
        PC1.eth <--> Link <--> R1.local[0];
        PC2.eth <--> Link <--> R1.local[1];
        PC3.eth <--> Link <--> R2.local[0];
        PC4.eth <--> Link <--> R2.local[1];
        PC5.eth <--> Link <--> R3.local[0];
        PC6.eth <--> Link <--> R3.local[1];
        PC7.eth <--> Link <--> R4.local[0];
        PC8.eth <--> Link <--> R4.local[1];

        // Controller (unidirectional: controller → router)
        controller.toRouters[0] <--> Link <--> R1.ctrl;
        controller.toRouters[1] <--> Link <--> R2.ctrl;
        controller.toRouters[2] <--> Link <--> R3.ctrl;
        controller.toRouters[3] <--> Link <--> R4.ctrl;
}