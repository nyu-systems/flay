#include <core.p4>
#include <v1model.p4>

struct H {}
struct M { bit<9> port; }

parser Parse(packet_in p, out H h, inout M m, inout standard_metadata_t sm) {
    state start { transition accept; }
}
control Verify(inout H h, inout M m) { apply {} }
control EgressImpl(inout H h, inout M m, inout standard_metadata_t sm) { apply {} }
control Compute(inout H h, inout M m) { apply {} }
control Emit(packet_out p, in H h) { apply {} }
