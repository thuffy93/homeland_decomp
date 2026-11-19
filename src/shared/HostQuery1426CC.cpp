// Two queries on the host's world object (alone unk_1426CC, server
// unk_0D73FC). Names are placeholders.
#include "types.h"

struct HostWorld1426 {
    u8 unk0[0x1C];
    u8 m1C;
};
HostWorld1426* HostWorld1426Get();
int HostWorld1426Test(HostWorld1426* world, void* arg);

u8 HostWorldTest(void* arg) {
    return HostWorld1426Test(HostWorld1426Get(), arg);
}

u8* HostWorldField1C() {
    return &HostWorld1426Get()->m1C;
}
