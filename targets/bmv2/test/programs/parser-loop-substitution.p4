#include <core.p4>
#include <v1model.p4>

header Item {
    bit<8> value;
}

struct Headers {
    Item[2] items;
}

struct Metadata {
    bit<8> count;
}

parser ParseItems(packet_in packet, out Headers h, inout Metadata m, inout standard_metadata_t sm) {
    state start {
        m.count = 0;
        transition read;
    }

    state read {
        packet.extract(h.items.next);
        m.count = m.count + 1;
        // The second iteration must see count == 2 and accept the packet.
        transition select(m.count) {
            1: read;
            default: accept;
        }
    }
}

control Verify(inout Headers h, inout Metadata m) { apply {} }
control SetPort(inout Headers h, inout Metadata m, inout standard_metadata_t sm) {
    apply { sm.egress_spec = 1; }
}
control Forward(inout Headers h, inout Metadata m, inout standard_metadata_t sm) { apply {} }
control Update(inout Headers h, inout Metadata m) { apply {} }
control EmitItems(packet_out packet, in Headers h) {
    apply { packet.emit(h.items); }
}

V1Switch(ParseItems(), Verify(), SetPort(), Forward(), Update(), EmitItems()) main;
