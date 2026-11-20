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

void Host146C7C(int arg0) {
    SBC_A0B58((int)(2), (int)(arg0));
}

void Host146D3C(int arg0) {
    SBC_A0C80(arg0);
}

void Host146D5C() {
    SBC_A09F0();
}

void Host146D7C(void* arg0) {
    u32 temp_r3;

    temp_r3 = ((u32)SBC_11EA74((int)(arg0)));
    if ((temp_r3 == 0) || (temp_r3 & 3)) {
loop_2:
        goto loop_2;
    }
    SBC_BD92C((int)((void *) temp_r3));
    SBC_A09BC();
}

void Host146DE4(u16 arg0, s8* arg1, int arg2) {
    SBC_A07F0((int)(arg1), (bool)(arg2 != 0), (int)((s32) arg0));
}

void Host146EF8() {

}

void Host146F14() {

}
