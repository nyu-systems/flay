#include "common.p4"

control Route(inout H h, inout M m, inout standard_metadata_t sm) {
    apply { h.tag.setInvalid(); }
}

V1Switch(Parse(), Verify(), Route(), EgressImpl(), Compute(), Emit()) main;
