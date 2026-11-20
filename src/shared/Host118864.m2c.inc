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


void* Host1188C8(void* arg0, s16 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8*, 4) = 0;
        M2C_FIELD(arg0, int*, 0) = 0;
        if (arg1 > 0) {
            SBC_80017E18((void*)(arg0));
        }
    }
    return arg0;
}

void Host118910(void* arg0) {
    M2C_FIELD(arg0, s8*, 4) = 0;
}

void Host11898C() {
    SBC_A5788();
}

void Host119264() {
    (*(s8*)&SBD_5945C) = 0;
}

void Host118C18() {
    SBC_119814((void*)(&(*(void*)&SBD_59420)), (int)(4));
}
