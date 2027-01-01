// Script builtins forwarding to the current thread's UI subsystem (alone
// UiScript14280C, server UiScript14280C): the object at +0x2D194 (server +0x2D1D4) in the thread
// array's owner. The callees (alone Host115628) are reached through
// game/ScriptBuiltinCallees.h. Names are placeholders.
#include "types.h"
#include "game/ScriptBuiltinCallees.h"

struct ScriptValue {
    int mRaw;

    int ToInt() const;
};

struct ScriptOwner {
#ifdef MODULE_SERVER
    u8 unk0[0x2D1D4];
#else
    u8 unk0[0x2D194];
#endif
    u8 mUi[1];
};
struct ScriptThreads {
    u8 unk0[0x9228];
    ScriptOwner* mOwner;
};
struct ScriptManager {
    ScriptThreads* mThreads;
};
extern ScriptManager* gScriptManager;

// The original reads gScriptManager either way in different functions.
static inline ScriptManager* Mgr() {
    return gScriptManager;
}

static inline void* UiDirect() {
    return Mgr()->mThreads->mOwner->mUi;
}

static inline void* UiPlain() {
    return gScriptManager->mThreads->mOwner->mUi;
}

int UiScript14280C(int a, int b, int c) {
    return SBC_115D70(UiDirect(), a, b, c);
}

int UiScript142858(int a, int b, int c) {
    return SBC_115E0C(UiDirect(), a, b, c);
}

int UiScript1428A4(int a, int b, int c) {
    return SBC_115EA8(UiDirect(), a, b, c);
}

int UiScript1428F0(int a) {
    return SBC_115F44(UiDirect(), a);
}

int UiScript142930(int a, int b, int c) {
    return SBC_115FA0(UiDirect(), a, b, c);
}

int UiScript14297C(int a) {
    return SBC_1160C0(UiDirect(), a);
}

int UiScript1429BC(int a, int b) {
    return SBC_116044(UiDirect(), a, b);
}

int UiScript142A00(int a) {
    return SBC_116120(UiPlain(), a != 0);
}

int UiScript142A4C(int a) {
    return SBC_11617C(UiDirect(), a);
}

int UiScript142A8C() {
    return SBC_1161DC(UiPlain());
}

int UiScript142ACC(int a, int b) {
    return SBC_116278(UiDirect(), a, b);
}

int UiScript142B10(int a) {
    return SBC_1162F0(UiDirect(), a);
}

int UiScript142B50(int a, int b, int c, int d) {
    if (d < 0) {
        while (true) {
        }
    }
    return SBC_116348(UiPlain(), a, b, c, d, 0);
}

int UiScript142BB8(int a, int b, int c) {
    return SBC_116348(UiDirect(), a, b, c, 0, 1);
}

int UiScript142C10(int a) {
    return SBC_1164C8(UiDirect(), a);
}

int UiScript142C50() {
    return SBC_116524(UiPlain());
}

int UiScript142C90(int a, int b, int c, int d) {
    if (d < 0) {
        while (true) {
        }
    }
    return SBC_11655C(UiPlain(), a, b, c, d, 0);
}

int UiScript142CF8(int a, int b, int c, int d, int e) {
    if (d < 0) {
        while (true) {
        }
    }
    if (e < 0) {
        while (true) {
        }
    }
    return SBC_11655C(UiPlain(), a, b, c, d, e);
}

int UiScript142D70(int a, int b) {
    if (b < 0) {
        while (true) {
        }
    }
    return SBC_116620(UiPlain(), a, b);
}

int UiScript142DC4(int a, int b, int c) {
    if (c < 0) {
        while (true) {
        }
    }
    return SBC_11669C(UiPlain(), a, b, c);
}

int UiScript142E20(int a) {
    return SBC_116730(UiDirect(), a);
}

int UiScript142E60() {
    return SBC_116730(UiPlain(), 0x32);
}

int UiScript142EA4(int n, ScriptValue* argv) {
    if (n > 5) {
        while (true) {
        }
    }
    s16 ids[5];
    for (int i = 0; i < n; i++) {
        ids[i] = argv[i].ToInt();
    }
    return SBC_11678C(n, ids);
}

int UiScript142F24() {
    return SBC_1167D4();
}

int UiScript142F44(int a) {
    return SBC_11621C(UiPlain(), a != 0);
}

int UiScript142F90(int a, int b) {
    return SBC_11640C(UiDirect(), a, b, 0xFF, 0);
}
