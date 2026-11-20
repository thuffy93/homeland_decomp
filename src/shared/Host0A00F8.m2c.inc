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
