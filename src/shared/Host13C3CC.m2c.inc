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

u8 Host13C3CC() {
    return (u8) (M2C_FIELD(((void*)SBC_BD92C((int)(((void*)SBC_11AA24())))), s32 *, 0x500) != 0);
}

void Host13C530(u8 arg0) {
#ifdef MODULE_SERVER
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_BD92C((int)(((void*)SBC_11AA24()))));
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x20C))) != 0) {
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u16), 0x10)((*(void***)&SBD_4ACB8), temp_r31);
        M2C_FIELD(*(*(void***)&SBD_4ACB8), M2C_UNK (**)(void **, u8), 0xC)((*(void***)&SBD_4ACB8), arg0);
        SBC_A3668();
    }

#else
    u16 temp_r31;
    void* temp_r3;

    temp_r3 = ((void*)SBC_BD92C((int)(((void*)SBC_11AA24()))));
    SBC_A341C((int)(M2C_FIELD(temp_r3, void**, 0x110)));
    temp_r31 = M2C_FIELD(temp_r3, u16*, 0);
    if (((u8)SBC_A35EC((int)(0x20C))) != 0) {
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) temp_r31));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg0));
        SBC_A3668();
    }

#endif
}

u16 Host13C880(int arg0) {
    void* temp_r3;

    temp_r3 = SBC_AAD48((void*)(((void*)SBC_BD92C((int)(((void*)SBC_11AA24()))))), (int)(arg0));
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, u16*, 2);
    }
    return 0U;
}
