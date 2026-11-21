// God-system script helpers (server unk_0C5CEC; alone unk_131B6C keeps
// the same functions as empty stubs): acting flags in the acting list,
// 0x146 god flag bits (set/cleared through the acting list's transport,
// which starts or stops the god's event), and two option bits. Callees
// keep their address names. Names are placeholders.
// NONMATCHING (server): ClearGodFlag/SetGodFlag (92-93%): the shift's 1 and
// the commit's argument are one register in the original; SetGodOption
// (77%): the original rebuilds the flag byte's address for the store
// instead of reusing it.
#include "types.h"
#include "game/common.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
// The god event an id starts (vtable at +4; slot 0x8 is its deleting
// destructor).
class GodEvent {
public:
    u8 unk0[4];
    virtual ~GodEvent();
};

// The acting list's transport (slot 0x28 commits a change).
class GodTransport {
public:
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual int Commit(int a); // slot 0x28
};
struct ActingList {
    GodTransport* mTransport;
};
extern ActingList gActingList;

extern "C" {
int fn_4_965B8(ActingList* list, s16 id);
void fn_4_96584(ActingList* list, s16 id);
int fn_4_9664C(ActingList* list, int a);
GodEvent* fn_4_98098(int id);
void fn_4_9839C(void);
u32 fn_4_97E6C(int id);
void fn_4_9831C(void);
void fn_80006A80(void);
void fn_80029A78(int screen, int a, int b, int c, int d, int e);
}
extern u8 lbl_4_bss_53370[]; // the god flag bits
extern s32 lbl_804D6DB0;
extern u8 lbl_8017CCD0[];
extern u8 lbl_804D6DFA;

#define GOD_FLAG_MAX 0x146
#endif

u8 IsActing(int id) {
#ifdef MODULE_SERVER
    return fn_4_965B8(&gActingList, id);
#else
    return 0;
#endif
}

void SetActing(int id) {
#ifdef MODULE_SERVER
    fn_4_96584(&gActingList, id);
#endif
}

void ClearGodFlag(int id) {
#ifdef MODULE_SERVER
    s16 i = id;
    if ((u32)i >= GOD_FLAG_MAX) {
        HANG();
    }
    lbl_4_bss_53370[(u32)i >> 3] &= ~(1 << (i & 7));
    if (gActingList.mTransport->Commit(1) == 1) {
        GodEvent* event = fn_4_98098(id);
        if (event != 0) {
            fn_4_9839C();
            delete event;
        }
    }
#endif
}

void SetGodFlag(int id) {
#ifdef MODULE_SERVER
    s16 i = id;
    if ((u32)i >= GOD_FLAG_MAX) {
        HANG();
    }
    lbl_4_bss_53370[(u32)i >> 3] |= 1 << (i & 7);
    if (gActingList.mTransport->Commit(1) == 1 && fn_4_97E6C(id) != 0) {
        fn_4_9831C();
    }
#endif
}

int ActingQuery(int a) {
#ifdef MODULE_SERVER
    return fn_4_9664C(&gActingList, a);
#else
    return 0;
#endif
}

int GodValue() {
#ifdef MODULE_SERVER
    fn_80006A80();
    return lbl_804D6DB0;
#else
    return 0;
#endif
}

const char* GodText() {
#ifdef MODULE_SERVER
    return (const char*)lbl_8017CCD0;
#else
    return 0;
#endif
}

void GodScreen(int screen) {
#ifdef MODULE_SERVER
    fn_80029A78(screen, 0x64, 0x40, 0, 0, 0);
#endif
}

void GodScreenWith(int screen, int a) {
#ifdef MODULE_SERVER
    fn_80029A78(screen, 0x64, 0x40, a, 0, 1);
#endif
}

void SetGodOption(u8 which, int on) {
#ifdef MODULE_SERVER
    if (which >= 2) {
        HANG();
    }
    u8 old = lbl_804D6DFA;
    int bit = 1 << which;
    u8 v = old & ~bit;
    if (on != 0) {
        v = old | bit;
    }
    lbl_804D6DFA = v;
#endif
}
