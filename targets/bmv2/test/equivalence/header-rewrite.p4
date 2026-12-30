#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply {
        m.port = !h.tag.isValid() ? m.port : (bit<9>)h.tag.id;
        // The extra write when the tag is invalid cannot affect an output.
        h.tag.id = 1;
    }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
