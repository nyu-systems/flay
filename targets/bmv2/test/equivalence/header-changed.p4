#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply {
        if (h.tag.isValid()) { m.port = (bit<9>)h.tag.id; }
        // Only a valid tag with ID 8 distinguishes the two controls.
        h.tag.id = h.tag.isValid() && h.tag.id == 8 ? 8w2 : 8w1;
    }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
