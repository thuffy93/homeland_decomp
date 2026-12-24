// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
#include "game/main/mpsStream.h"

#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif
#ifndef M2C_UNK
#define M2C_UNK int
#endif
#ifndef NULL
#define NULL 0
#endif

// A flag byte and a 0-100 value (as in the client's unk_00C2A0).
struct FlagAndValue {
    void SetChecked(u16 value);
    void Set(u16 value);

    /* 0x0 */ s8 mFlag;
    /* 0x2 */ u16 mValue;
};

u8 HostBD10(u8* arg0) {
    return (u8) ((s8) *arg0 != 0);
}

void FlagAndValue::SetChecked(u16 value) {
    if (value > 100) {
        while (true) {
        }
    }
    mValue = value;
}

u16 HostBD40(void* arg0) {
    return M2C_FIELD(arg0, u16*, 2);
}

void HostBD48(int arg0, u16 arg1) {
    SBC_BE88((int)(arg0 + 2), (u16)(arg1), (int)(0), (int)(0x64));
}

#ifndef MODULE_SERVER
void FlagAndValue::Set(u16 value) {
    mValue = value;
}
#endif

u16 HostBD80(void* arg0) {
    return M2C_FIELD(arg0, u16*, 2);
}

void HostBD88(void* arg0, u16 arg1) {
    u16* p = &M2C_FIELD(arg0, u16*, 2);
    *p += arg1;
    *p = *p < 10000 ? *p : 10000;
}

// Saves the slot pair (SPlayer's equipment slots).
#ifdef MODULE_SERVER
#define fn_2_BDB0 fn_4_A970
#endif
extern "C" void fn_2_BDB0(s8* arg0, mpsStream* s) {
    s->WriteS8(*arg0);
    if (*arg0) {
        s->WriteS16(M2C_FIELD(arg0, u16*, 2));
    } else {
        s->WriteS16(M2C_FIELD(arg0, u16*, 2));
    }
}

void HostBE20(s8* arg0, void* arg1) {
    SBC_800186D4((void*)(arg1), (s8*)(arg0));
    if ((s8) (u8) *arg0 != 0) {
        SBC_8001870C((void*)(arg1), (u16*)((u16 *) (arg0 + 2)));
        return;
    }
    SBC_8001870C((void*)(arg1), (u16*)((u16 *) (arg0 + 2)));
}

u16 HostBE88(u16* arg0, int arg1, u16 arg2, u16 arg3) {
    int var_r4;

    var_r4 = *arg0 + arg1;
    if (arg1 < 0) {
        if (var_r4 < (s32) arg2) {
            var_r4 = (s32) arg2;
        }
    } else if (var_r4 > (s32) arg3) {
        var_r4 = (s32) arg3;
    }
    *arg0 = (u16) var_r4;
    return *arg0;
}
