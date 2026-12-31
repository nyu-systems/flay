#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply {
        if (sm.ingress_port < 8) {
            sm.egress_spec = sm.ingress_port + 1;
        } else {
            sm.egress_spec = m.port;
        }
        m.port = sm.ingress_port;
    }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
