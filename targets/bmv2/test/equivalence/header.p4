#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply {
        if (h.tag.isValid()) {
            m.port = (bit<9>)h.tag.id;
            h.tag.id = 1;
        }
    }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
