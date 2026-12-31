#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply {
        sm.egress_spec = sm.ingress_port <= 7 ? sm.ingress_port + 1 : m.port;
        // At ingress port 8 only the metadata output differs.
        m.port = sm.ingress_port == 8 ? 0 : sm.ingress_port;
    }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
