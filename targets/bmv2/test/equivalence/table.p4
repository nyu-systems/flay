#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    action forward(bit<9> port) { sm.egress_spec = port; }
    table routes {
        key = { m.port : exact; }
        actions = { forward; NoAction; }
    }
    apply { routes.apply(); }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
