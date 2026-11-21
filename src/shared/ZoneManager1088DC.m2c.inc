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

void ZoneMgr108930() {
    SBC_10BF50((int*)(&(*(int**)&SBD_57EC4)));
    SBC_10C2EC((void*)(&(*(int**)&SBD_57EA0)));
}

void ZoneMgr108A9C(int arg0, int arg1, int arg2, int arg3, int arg_sp0) {
    SBC_108AFC((int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(SBC_10A43C()), (int)(0xFFFF));
}

void ZoneMgr109EBC(void* arg0, void* arg1, int arg2, int arg3, int arg_sp0) {
    if (arg1 == NULL) {
loop_1:
        goto loop_1;
    }
    SBC_108A9C((void*)(M2C_FIELD(arg0, int*, 0x110)), (int)(M2C_FIELD(arg1, int*, 0xC0)), (int)(4), (int)(0));
    SBC_109084((void*)(arg0), (void*)(arg2), (f32*)(arg3));
    SBC_108C1C();
}

void ZoneMgr10ABC8() {

}
