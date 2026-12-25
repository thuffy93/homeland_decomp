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

// The running script's owner (gScriptManager->mThreads->+0x9228), read
// through the manager's address as in the original.
static inline u32 ScriptMgr() {
    return SBD_A8FBC;
}
static inline u32 RunningOwner(u32 mgr) {
    return *(u32*)(*(u32*)mgr + 0x9228);
}

static inline int LookupWorldKey(void* name) {
    u32 obj = (u32)SBC_11EA74((int)name);
    if (obj == 0 || (obj & 3)) {
        while (true) {
        }
    }
    return SBC_BD92C((int)obj);
}

void Host146C7C(int arg0) {
    SBC_A0B58((int)(2), (int)(arg0));
}

void SBC_146CA4(void* name, int arg) {
    SBC_A0BD8(LookupWorldKey(name), arg);
}

void SBC_146CF0(int arg) {
    u32 mgr = ScriptMgr();
    u32 owner;
    if (mgr != 0 && (owner = RunningOwner(mgr)) != 0) {
        SBC_A0C2C(owner, arg);
    }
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

#ifdef MODULE_SERVER
extern "C" void HostClearZoneText(int owner);
void SBC_146DB8() {
    u32 mgr = ScriptMgr();
    u32 owner;
    if (mgr != 0 && (owner = RunningOwner(mgr)) != 0) {
        HostClearZoneText(owner);
    }
}
#else
extern "C" void* gSystemMessageFrame;
void SBC_146DB8() {
    SBC_8000C980((int)gSystemMessageFrame);
}
#endif

void Host146DE4(u16 arg0, s8* arg1, int arg2) {
    SBC_A07F0((int)(arg1), (bool)(arg2 != 0), (int)((s32) arg0));
}

void SBC_146E18(int arg0, void* name, const char* text) {
    SBC_A0888((void*)LookupWorldKey(name), text, 0, 0);
}

void SBC_146E70(int arg0, const char* text, int a, int b) {
    SBC_A0920((int)text, a != 0, 0, (u8)(b != 0));
}

void SBC_146EAC(int arg0, const char* text) {
    u32 mgr = ScriptMgr();
    u32 owner;
    if (mgr != 0 && (owner = RunningOwner(mgr)) != 0) {
        SBC_A0924(owner, (int)text, 0);
    }
}

void Host146EF8() {

}

int SBC_146EFC() {
    return *(u8*)&SBD_49B14 ? 1 : 0;
}

void Host146F14() {

}
