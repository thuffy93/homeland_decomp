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
struct M2CV_0_14__int {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual int f();
};
struct M2CV_54_100__int {
    u8 pad[0x54];
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void d98();
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void dBC();
    virtual void dC0();
    virtual void dC4();
    virtual void dC8();
    virtual void dCC();
    virtual void dD0();
    virtual void dD4();
    virtual void dD8();
    virtual void dDC();
    virtual void dE0();
    virtual void dE4();
    virtual void dE8();
    virtual void dEC();
    virtual void dF0();
    virtual void dF4();
    virtual void dF8();
    virtual void dFC();
    virtual int f();
};



int Host13CC84() {
    int temp_r31;

    temp_r31 = SBC_13CC4C();
    return temp_r31 - SBC_13CC14();
}

void Host13DE18() {

}

void Host13E0FC(int arg0, int arg1, int arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    if (SBC_800D685C((int)(arg2)) >= 0x7AU) {
loop_1:
        goto loop_1;
    }
    SBC_147E20((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2));

#else
    if (SBC_800D685C((int)(arg2)) >= 0x7AU) {
loop_1:
        goto loop_1;
    }
    SBC_147E20((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2));

#endif
}

int Host13E4E0() {
    int var_r31;
    int var_r31_2;

    var_r31 = 0;
loop_1:
    if (SBC_80006C40((int)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x3C) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x3C) {
        return -1;
    }
    var_r31_2 = 0;
loop_6:
    if ((SBC_80006CA8((int)(var_r31_2)) != 0) && (SBC_80006C40((int)(var_r31_2)) == 0)) {
        return 1;
    }
    var_r31_2 += 1;
    if (var_r31_2 >= 0x3C) {
        return 0;
    }
    goto loop_6;
}

int Host13E570() {
    int var_r31;
    int var_r31_2;

    var_r31 = 0;
loop_1:
    if (SBC_80006D30((int)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0xF) {
            goto loop_1;
        }
    }
    if (var_r31 == 0xF) {
        return -1;
    }
    var_r31_2 = 0;
loop_6:
    if ((SBC_80006D98((int)(var_r31_2)) != 0) && (SBC_80006D30((int)(var_r31_2)) == 0)) {
        return 1;
    }
    var_r31_2 += 1;
    if (var_r31_2 >= 0xF) {
        return 0;
    }
    goto loop_6;
}

int Host13E658() {
#ifdef MODULE_SERVER
    u32 var_r31;

    var_r31 = 1U;
loop_1:
    if (SBC_80006E08((u32)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x16U) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x16U) {
        return -2;
    }
    return SBC_148614((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8));

#else
    u32 var_r31;

    var_r31 = 1U;
loop_1:
    if (SBC_80006E08((u32)(var_r31)) != 0) {
        var_r31 += 1;
        if (var_r31 < 0x16U) {
            goto loop_1;
        }
    }
    if (var_r31 == 0x16U) {
        return -2;
    }
    return SBC_148614((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688));

#endif
}

#ifdef MODULE_SERVER
extern "C" void ServerAskDD7EC__FP7Request(int); // server only (Req147768.cpp)
#endif

void Host13E848() {
#ifdef MODULE_SERVER
    ServerAskDD7EC__FP7Request(SBC_C388C(SBC_11AA24()) + 0x6A8);
#endif
}

void Host13EC84(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0) {
#ifdef MODULE_SERVER
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(0), (f32)(0.0f));

#else
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(0), (f32)(0.0f));

#endif
}

void Host13ED70(int arg0, int arg1, int arg2, int arg3, int arg4, int arg_sp0) {
#ifdef MODULE_SERVER
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x6A8), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(1), (f32)(0.0f));

#else
    SBC_1481DC((int)(SBC_C388C((int)(((void*)SBC_11AA24()))) + 0x688), (int)(arg0), (int)(arg1), (int)(arg2), (int)(arg3), (int)(arg4), (int)(1), (f32)(0.0f));

#endif
}

#ifdef MODULE_SERVER
// the server's message stream (virtual writes)
struct Stream13F8F0 {
    virtual void d8();
    virtual void dC();
    virtual void d10();
    virtual void WriteU32(u32 v);
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void WriteS16(s16 v);
};
#endif

void Host13F8F0(int arg0, u32 arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_A31D0((int)(((void*)SBC_C388C((int)(((void*)SBC_11AA24()))))));
    if (((u8)SBC_A35EC((int)(0x2BD))) != 0) {
#ifdef MODULE_SERVER
        ((Stream13F8F0*)(*(void**)&SBD_4ACB8))->WriteU32(arg1);
        ((Stream13F8F0*)(*(void**)&SBD_4ACB8))->WriteS16((s16)arg0);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
#endif
        SBC_A3668();
    }
}

void Host13D67C(int arg0, u16 arg1, u32 arg2, int arg_sp0) {
#ifdef MODULE_SERVER
    int var_r3;
    void** temp_r3_3;
    void* temp_r3;
    void* temp_r3_2;

    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 >= 0xFU) {
loop_3:
        goto loop_3;
    }
    temp_r3 = ((void*)SBC_C388C((int)(((void*)SBC_11AA24()))));
    temp_r3_2 = M2C_FIELD(temp_r3, void**, 0x110);
    if ((temp_r3_2 != NULL) && ((s32) M2C_FIELD(temp_r3_2, int*, 0x524) != 0)) {
loop_6:
        goto loop_6;
    }
    if ((u8) M2C_FIELD(temp_r3, u8*, 0x48) == 0) {
        temp_r3_3 = M2C_FIELD(temp_r3, void***, 0x244);
        if (temp_r3_3 != NULL) {
            var_r3 = ((M2CV_0_14__int*)(temp_r3_3))->f();
        } else {
            var_r3 = 0;
        }
        if (var_r3 == 2) {
            SBC_B1CC8((void*)(temp_r3));
            SBC_B1E6C((void*)(temp_r3));
        }
        SBC_BF5F8((void*)(temp_r3), (int)(arg0), (int)(0), (u32)(arg2), (u16)(arg1), (f32)(0.5f));
    }

#else
    int var_r3;
    void** temp_r3_3;
    void* temp_r3;
    void* temp_r3_2;

    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg2 >= 0xFU) {
loop_3:
        goto loop_3;
    }
    temp_r3 = ((void*)SBC_C388C((int)(((void*)SBC_11AA24()))));
    temp_r3_2 = M2C_FIELD(temp_r3, void**, 0x110);
    if ((temp_r3_2 != NULL) && ((s32) M2C_FIELD(temp_r3_2, int*, 0x4E4) != 0)) {
loop_6:
        goto loop_6;
    }
    if ((u8) M2C_FIELD(temp_r3, u8*, 0x48) == 0) {
        temp_r3_3 = M2C_FIELD(temp_r3, void***, 0x244);
        if (temp_r3_3 != NULL) {
            var_r3 = ((M2CV_0_14__int*)(temp_r3_3))->f();
        } else {
            var_r3 = 0;
        }
        if (var_r3 == 2) {
            SBC_B1CC8((void*)(temp_r3));
            SBC_B1E6C((void*)(temp_r3));
        }
        SBC_BF5F8((void*)(temp_r3), (int)(arg0), (int)(0), (u32)(arg2), (u16)(arg1), (f32)(0.5f));
    }

#endif
}

int Host13DAC4() {
    return M2C_FIELD(((void*)SBC_BD92C((int)(((void*)SBC_11AA24())))), s32 *, 0x518) > 0;
}

#ifdef MODULE_SERVER
extern "C" int ServerAskDCE9C__FP7Request(int); // server only (Req147768.cpp)
#endif

int Host13E84C() {
#ifdef MODULE_SERVER
    return ServerAskDCE9C__FP7Request(SBC_C388C(SBC_11AA24()) + 0x6A8);
#else
    return 0;
#endif
}

bool Host13CB64(int arg0) {
    return (u8) ((SBC_2268((int)(((M2CV_54_100__int*)(((void*)SBC_C388C((int)(((void*)SBC_11AA24()))))))->f() + 0x4C), (int)(arg0), (int)(0)) >> 0x1FU) ^ 1) != 0;
}
