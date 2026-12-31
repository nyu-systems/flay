#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply {
        bit<9> port;
        if (sm.ingress_port < 8) { port = sm.ingress_port + 1; }
        // For port 8, the control never assigned a value to port.
        sm.egress_spec = port;
    }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
