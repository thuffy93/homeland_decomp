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

void Host119AD0(void* arg0) {
    SBC_80018B8C((void*)(arg0), (void*)(&(*(int**)&SBD_59580)), (u32)(0xCU));
}

void Host119B00() {
    SBC_119814((void*)(&(*(void*)&SBD_59580)), (int)(1));
}
