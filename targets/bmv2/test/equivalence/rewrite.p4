#include "common.p4"

control Forward(inout H headers, inout M meta, inout standard_metadata_t stdmeta) {
    apply {
        stdmeta.egress_spec = stdmeta.ingress_port <= 7 ? stdmeta.ingress_port + 1 : meta.port;
        meta.port = stdmeta.ingress_port;
    }
}

V1Switch(Parse(), Verify(), Forward(), EgressImpl(), Compute(), Emit()) main;
