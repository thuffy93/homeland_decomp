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


void Host131CDC(int arg0) {
    if (arg0 != 0) {
        SBC_A0258((int)(1));
        return;
    }
    SBC_A026C((int)(1));
}

void Host131D40() {

}

void Host131D44() {
    SBC_147270();
}

int Host131D64() {
    return 0;
}
