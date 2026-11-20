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

void Host11260(void* arg0, int arg1, int arg_sp0) {
    int var_r30;

    var_r30 = 0;
    do {
        if (arg1 & (1 << var_r30)) {
            SBC_113A0((void*)(arg0), (int)(SBC_11368((void*)(arg0), (int)(var_r30))), (int)(var_r30));
        }
        var_r30 += 1;
    } while (var_r30 < 0x1B);
}
