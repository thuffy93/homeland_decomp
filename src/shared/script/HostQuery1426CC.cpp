// Two queries on the host's world object (alone HostQuery1426CC, server
// HostQuery1426CC). Names are placeholders.
#include "types.h"

struct HostWorld1426 {
    u8 unk0[0x1C];
    u8 mText;
};
HostWorld1426* HostWorld1426Get();
int HostWorld1426Test(HostWorld1426* world, void* arg);

u8 HostWorldTest(void* arg) {
    return HostWorld1426Test(HostWorld1426Get(), arg);
}

u8* HostWorldField1C() {
    return &HostWorld1426Get()->mText;
}
