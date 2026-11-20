// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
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


void HostA0188() {
    SBC_A00F8();
}

void HostA047C(int arg0) {
    SBC_115658(arg0);
}

void HostA049C(int arg0) {
    SBC_115898(arg0);
}

void HostA01E8() {
#ifdef MODULE_SERVER
    int temp_r0;
    int temp_r3;

    if ((s32) (*(int*)&SBD_4992C) == -1) {
        (*(int*)&SBD_49924) = SBC_F20();
        (*(int*)&SBD_4992C) = 0;
        return;
    }
    temp_r3 = SBC_F20();
    temp_r0 = temp_r3 - (*(int*)&SBD_49924);
    (*(int*)&SBD_49924) = temp_r3;
    (*(int*)&SBD_4992C) = temp_r0;
    SBC_A44B8();
    SBC_1016F0();
    SBC_109FB0();

#else
    int temp_r0;
    int temp_r3;

    if ((s32) *((int*)&SBD_4992C) == -1) {
        (*(int*)&SBD_49924) = SBC_F20();
        *((int*)&SBD_4992C) = 0;
        return;
    }
    temp_r3 = SBC_F20();
    temp_r0 = temp_r3 - (*(int*)&SBD_49924);
    (*(int*)&SBD_49924) = temp_r3;
    *((int*)&SBD_4992C) = temp_r0;
    SBC_A44B8();
    SBC_1016F0();
    SBC_109FB0();

#endif
}

void HostA0258(int arg0) {
    (*(u8*)&SBD_49A38) |= arg0;
}

void HostA026C(int arg0) {
    (*(u8*)&SBD_49A38) &= ~arg0;
}

void HostA0390(int arg0) {
    (*(u8*)&SBD_49A39) |= arg0;
}

void HostA03A4(int arg0) {
    (*(u8*)&SBD_49A39) &= ~arg0;
}

void HostA05B0() {
    if ((s8) (*(u8*)&SBD_49A3A) == 0) {
        (*(u8*)&SBD_49A3A) = 1;
        SBC_101DFC();
    }
}

void HostA05E8() {
    if ((s8) (*(u8*)&SBD_49A3A) != 0) {
        (*(u8*)&SBD_49A3A) = 0;
    }
}
