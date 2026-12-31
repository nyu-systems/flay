#include <core.p4>
#include <v1model.p4>

header Tag { bit<8> id; }
struct H { Tag tag; }
struct M { bit<9> port; }

parser Parse(packet_in p, out H h, inout M m, inout standard_metadata_t sm) {
    state start {
        transition select(sm.ingress_port) { 0: accept; default: tagged; }
    }
    state tagged { p.extract(h.tag); transition accept; }
}
control Verify(inout H h, inout M m) { apply {} }
control EgressImpl(inout H h, inout M m, inout standard_metadata_t sm) { apply {} }
control Compute(inout H h, inout M m) { apply {} }
control Emit(packet_out p, in H h) { apply { p.emit(h.tag); } }
