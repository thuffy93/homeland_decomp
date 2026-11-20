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

void Host115B1C(void* arg0) {
    SBC_80018ACC((int)(arg0), (int)((*(u32*)&SBD_59184)));
}

void Host115B48(void* arg0) {
    SBC_80018738((void*)(arg0), (u32*)(&(*(u32*)&SBD_59184)));
}
