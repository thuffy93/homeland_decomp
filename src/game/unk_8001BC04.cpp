// The phone-keypad text entry (KtieEditor) of main.dol: the editor state
// (static), the input of text a reel at a time, its drawing, and the
// quick-chat words. See include/game/main/KtieEditor.h. The editor object
// lives in a 4-byte static slot (operator new). Placeholder names; most
// functions are m2c drafts.
// NONMATCHING: draft.
#include "types.h"
#include "game/common.h"
#include "game/main/KtieEditor.h"

struct KTexRect {
    f32 u0, v0, u1, v1;
};
typedef struct KEd KEd;
typedef struct KHira KHira;
typedef struct KVt KVt;
struct KEd {
    /* 0x0 */ KVt *vtable0;   /* inferred */
};
struct KHira {
    /* 0x00 */ void *unk0;                          /* inferred */
    /* 0x04 */ s32 unk4;                            /* inferred */
    /* 0x08 */ f32 unk8;                            /* inferred */
    /* 0x0C */ f32 unkC;                            /* inferred */
    /* 0x10 */ char pad10[0x50];                    /* maybe part of unkC[0x15]s32 */
    /* 0x60 */ f32 unk60;                           /* inferred */
    /* 0x64 */ f32 unk64;                           /* inferred */
    /* 0x68 */ s32 unk68;                           /* inferred */
    /* 0x6C */ f32 unk6C;                           /* inferred */
    /* 0x70 */ f32 unk70;                           /* inferred */
    /* 0x74 */ f32 unk74;                           /* inferred */
    /* 0x78 */ s32 unk78;                           /* inferred */
    /* 0x7C */ f32 unk7C;                           /* inferred */
    /* 0x80 */ f32 unk80;                           /* inferred */
    /* 0x84 */ f32 unk84;                           /* inferred */
    /* 0x88 */ s32 unk88;                           /* inferred */
    /* 0x8C */ f32 unk8C;                           /* inferred */
    /* 0x90 */ f32 unk90;                           /* inferred */
    /* 0x94 */ s32 unk94;                           /* inferred */
    /* 0x98 */ s32 unk98;                           /* inferred */
    /* 0x9C */ s32 unk9C;                           /* inferred */
    /* 0xA0 */ f32 unkA0;                           /* inferred */
    /* 0xA4 */ s32 unkA4;                           /* inferred */
    /* 0xA8 */ s32 unkA8;                           /* inferred */
    /* 0xAC */ s32 unkAC;                           /* inferred */
    /* 0xB0 */ f32 unkB0;                           /* inferred */
    /* 0xB4 */ s32 unkB4;                           /* inferred */
    /* 0xB8 */ s32 unkB8;                           /* inferred */
    /* 0xBC */ s32 unkBC;                           /* inferred */
};
struct KVt {
    /* 0x00 */ s32 *lbl_804D58BC;
    /* 0x04 */ s32 unk4;                            /* inferred */
    /* 0x08 */ s32 (*IsReady)(KEd *);
    /* 0x0C */ u16 (*unkC)();                       /* inferred */
    /* 0x10 */ void (*ComposeChar)(KEd *, s8, s8, s8);
    /* 0x14 */ s32 (*GetString)(KEd *, s8, s8, s8);
    /* 0x18 */ s32 unk18;                           /* inferred */
    /* 0x1C */ s32 unk1C;                           /* inferred */
};
class mpsStream;
extern "C" {
// prototypes of the m2c drafts
void fn_8001BCF0();
void fn_8001C1D4();
u16 fn_8001C37C(u16 arg0, u16 arg1);
void fn_8001D22C(KHira *arg0, s32 arg_sp0);
void fn_8001F044(void **arg0);
void fn_8001F4D4(void **arg0, s32 arg_sp0);
void fn_800202E0();
s32 fn_80021F5C(u8 *);
s32 fn_8002D59C(s16, s16, s32, u16);
s32 fn_8002D9D8(s16, s16, s32, s32);
s32 fn_8002E0D4(s32);
s32 fn_8002F36C();
s32 fn_8002F5A4(s16, s16, s32, s32, s32, s32 *);
s32 fn_8002FFD4();
// prototypes of the written functions (build/scratch/kproto.py)
void fn_8001BCF4(int maxLen, u8 port, s32 (*change)(u16*), s32 (*done)(s32), int kana, u8* text, int mode, int e);
int fn_8001BF20(u8* msg);
void fn_8001BF98(void);
void fn_8001BFB8(void);
void fn_8001BFF0(u8* msg);
int fn_8001C018(u8* msg);
void fn_8001C124(void);
void fn_8001C1C0(s16 a, u8 b, void (*cancel)());
void fn_8001C1EC(u8 on);
void fn_8001C254(void);
const char* fn_8001C28C(void);
void fn_8001C2A8(u16* c);
void fn_8001C2DC(u16* c, int n);
s32 fn_8001C40C(u16 c);
u16 fn_8001C478(u16 c);
u8 fn_8001C508(u8* s);
u8 fn_8001C54C(void);
u8 fn_8001C574(u8* s);
void fn_8001C5B0(u16* s);
void fn_8001C794(void);
void fn_8001C840(u8* text);
void fn_8001C8E0(u16* s);
u16* fn_8001C9F4(u16* p, u8* out);
void fn_8001CA6C(u16 c, u16 n);
void fn_8001CAD8(void);
void fn_8001CB2C(void* ctx);
void fn_8001CC48(void* ctx);
void fn_8001CCF4(void* ctx);
void fn_8001D470(void* ctx);
void fn_8001D998(void* ctx);
u8 fn_8001DA78(void* ctx, u16 c);
void fn_8001DB24(void* ctx, u16 c, u8 flag);
void fn_8001DBC8(void* ctx, u8* s, u8 flag);
void fn_8001DCA4(void* ctx);
void fn_8001DCD0(void* ctx);
void fn_8001DD4C(void* ctx);
void fn_8001DE04(void* ctx);
void fn_8001DE58(void* ctx);
u16 fn_8001DEEC(void);
void fn_8001DF18(void* ctx, int mode);
void fn_8001DFDC(void* ctx);
void fn_8001E0C0(void* ctx);
void fn_8001E0EC(void* ctx);
void fn_8001E118(void);
void fn_8001E144(void);
u16* fn_8001E178(void* ctx);
void fn_8001E218(void* ctx, u16* s);
u8 fn_8001E3A0(void* ctx, u16* out);
void fn_8001E4C0(void* ctx);
void fn_8001E4FC(void* ctx);
void fn_8001E550(void* ctx);
void fn_8001E61C(void);
void fn_8001E628(void);
int fn_8001E634(KtieEditor* ed);
void fn_8001E708(void* ctx);
void fn_8001E83C(void* ctx);
void fn_8001EB9C(void* ctx);
void fn_8001EDC8(void* ctx);
s16 fn_8001EEBC(void);
s16 fn_8001EED0(void);
void fn_8001EEE4(void* ctx, s16* x, s16* y);
void fn_8001EF98(void* ctx, s16* x, s16* y);
void fn_8001F010(void* ctx, s16* x, s16* y);
void fn_8001F158(void* ctx);
void fn_8001F310(void* ctx);
void fn_8001F6AC(void* ctx);
void fn_8001F8D0(void* ctx);
void fn_8001FA4C(void* ctx);
void fn_8001FB54(void* ctx);
void fn_8001FC88(void* ctx, s16* x, s16* y);
void fn_8001FD24(void* ctx, s16* x, s16* y);
void fn_8001FDFC(void* ctx, u16 c);
void fn_8001FE3C(int a, u16* text);
void fn_8001FE70(void);
void fn_8001FF90(void* ctx);
void fn_8001FFB8(void* ctx, s16 x, s16 y);
void fn_800200D4(u8* dst, int size, u16* src);
u16 fn_800201F8(u16 c);
void* fn_80020B38(void* mem);
void fn_80021EEC(int a, u8* pad);
void fn_80022D50(u8* pad);
void fn_80022D90(u8* pad);
u8 fn_80022DE0(u8* pad);
void fn_80029D18(int sound);
int fn_8002D8B0(int n);
void fn_8002F108(void);
void fn_8002FBA4(int a, Color color);
void fn_8002FC08(int a);
void fn_8002FC38(void);
void fn_8002FC3C(const KTexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void fn_8002FF78(void);
extern u8 lbl_804D7610[4]; // the editor's storage
extern KHira* lbl_804D7614;
extern s16 lbl_804D7636;
extern u16 lbl_80304B4C[];
extern int lbl_804D7620;
extern s32 (*lbl_804D7618)(u16*);
extern s32 (*lbl_804D761C)(s32);
extern u8 lbl_8030A138[];
extern int lbl_804605AC;
extern s32 lbl_804D75F0;
extern Color lbl_804D75F8;
extern Color lbl_804D75FC;
extern Color lbl_804D7600;
extern Color lbl_804D7604;
extern Color lbl_804D7608;
extern Color lbl_804D760C;
extern s32 lbl_804D7628;
extern s16 lbl_804D7630;
extern s8 lbl_804D7634;
extern s8 lbl_804D7635;
extern s8 lbl_804D7638;
extern s8 lbl_804D7639;
extern s16 lbl_804D763A;
extern s16 lbl_804D763C;
extern s16 lbl_804D763E;
extern s16 lbl_804D7640;
extern s16 lbl_804D7642;
extern s16 lbl_804D7644;
extern s16 lbl_804D7646;
extern s16 lbl_804D7648;
extern s8 lbl_804D764A;
extern u32 lbl_804D764C;
extern u16 lbl_804D7650[4];
extern u16 lbl_804D7658[4];
extern s8 lbl_804D7660;
extern s8 lbl_804D7661;
extern Color lbl_804D7664;
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
extern s32 lbl_804DA768;
extern s32 lbl_800F7688;
extern s32 gap_07_800F7691_data;
extern s32 lbl_800F7694;
extern s32 lbl_800F76A0;
extern s32 gap_07_800F76AD_data;
extern s32 lbl_800F76B0;
extern s32 gap_07_800F76BB_data;
extern s32 lbl_800F76BC;
extern s32 gap_07_800F76C7_data;
extern s32 lbl_800F76C8;
extern s32 gap_07_800F76D4_data;
extern s32 lbl_800F76DC;
extern s32 lbl_800F76EC;
extern s32 lbl_800F76F8;
extern s32 lbl_800F7704;
extern s32 gap_07_800F770F_data;
extern s32 lbl_800F7714;
extern s32 lbl_800F7720;
extern s32 lbl_800F772C;
extern s32 lbl_800F773C;
extern s32 lbl_800F7748;
extern s32 lbl_800F7758;
extern s32 lbl_800F7768;
extern s32 lbl_800F7774;
extern s32 lbl_800F7780;
extern s32 lbl_800F778C;
extern s32 lbl_800F7798;
extern s32 lbl_800F77A4;
extern s32 lbl_800F77B4;
extern s32 lbl_800F77C0;
extern s32 lbl_800F77CC;
extern s32 lbl_800F77D8;
extern s32 lbl_800F77E4;
extern s32 lbl_800F77F0;
extern s32 lbl_800F77FC;
extern s32 lbl_800F780C;
extern s32 lbl_800F7818;
extern s32 lbl_800F7828;
extern s32 lbl_800F7834;
extern s32 lbl_800F7840;
extern s32 lbl_800F7850;
extern s32 lbl_800F785C;
extern s32 lbl_800F7868;
extern s32 lbl_800F7874;
extern s32 gap_07_800F787B_data;
extern s32 lbl_800F7880;
extern s32 lbl_800F788C;
extern s32 gap_07_800F7892_data;
extern s32 lbl_800F7898;
extern s32 lbl_800F78A4;
extern s32 lbl_800F78B4;
extern s32 lbl_800F78C0;
extern s32 lbl_800F78CC;
extern s32 lbl_800F78D8;
extern s32 lbl_800F78E4;
extern s32 lbl_800F78F0;
extern s32 lbl_800F7900;
extern s32 lbl_800F7910;
extern s32 lbl_800F791C;
extern s32 lbl_800F7928;
extern s32 lbl_800F7934;
extern s32 lbl_800F7940;
extern s32 lbl_800F794C;
extern s32 lbl_800F7958;
extern s32 lbl_800F7964;
extern s32 lbl_800F7974;
extern s32 lbl_800F7980;
extern s32 lbl_800F798C;
extern s32 lbl_800F7998;
extern s32 lbl_800F79A4;
extern s32 lbl_800F79B0;
extern s32 lbl_800F79BC;
extern s32 lbl_800F79C8;
extern s32 lbl_800F79D4;
extern s32 lbl_800F79E0;
extern s32 lbl_800F79F0;
extern s32 lbl_800F79FC;
extern s32 lbl_800F7A08;
extern s32 lbl_800F7A14;
extern s32 lbl_800F7A24;
extern s32 lbl_800F7A30;
extern s32 lbl_800F7A3C;
extern s32 lbl_800F7A48;
extern s32 lbl_800F7A54;
extern s32 lbl_800F7A60;
extern s32 lbl_800F7A6C;
extern s32 lbl_800F7A78;
extern s32 lbl_800F7A84;
extern s32 lbl_800F7A90;
extern s32 lbl_800F7A9C;
extern s32 lbl_800F7AA8;
extern s32 lbl_800F7AB4;
extern s32 lbl_800F7AC0;
extern s32 lbl_800F7AD0;
extern s32 lbl_800F7ADC;
extern s32 lbl_800F7AEC;
extern s32 lbl_800F7AF8;
extern s32 lbl_800F7B04;
extern s32 lbl_800F7B10;
extern s32 lbl_800F7B1C;
extern s32 lbl_800F7B28;
extern s32 lbl_800F7B34;
extern s32 lbl_800F7B44;
extern s32 gap_07_800F7B4A_data;
extern s32 lbl_800F7B50;
extern s32 lbl_800F7B5C;
extern s32 lbl_800F7B68;
extern s32 lbl_800F7B78;
extern s32 lbl_800F7B84;
extern s32 lbl_800F7B90;
extern s32 lbl_800F7B9C;
extern s32 lbl_800F7BA8;
extern s32 lbl_800F7BB4;
extern s32 lbl_800F7BC0;
extern s32 lbl_800F7BD4;
extern s32 lbl_800F7BE0;
extern s32 lbl_800F7BEC;
extern s32 lbl_800F7BF8;
extern s32 lbl_800F7C04;
extern s32 lbl_800F7C10;
extern s32 lbl_800F7C20;
extern s32 gap_07_800F7C28_data;
extern s32 lbl_800F7C2C;
extern s32 lbl_800F7C3C;
extern s32 lbl_800F7C48;
extern s32 lbl_800F7C60;
extern s32 lbl_800F7C6C;
extern s32 lbl_800F7C78;
extern s32 lbl_800F7C84;
extern s32 lbl_800F7C90;
extern s32 lbl_800F7C9C;
extern s32 lbl_800F7CAC;
extern s32 lbl_800F7CBC;
extern s32 lbl_800F7CC8;
extern s32 lbl_800F7CD4;
extern s32 lbl_800F7CE4;
extern s32 lbl_800F7CF0;
extern s32 lbl_800F7D04;
extern s32 lbl_800F7D10;
extern s32 lbl_800F7D1C;
extern s32 lbl_800F7D28;
extern s32 lbl_800F7D34;
extern s32 lbl_800F7D40;
extern s32 lbl_800F7D4C;
extern s32 lbl_800F7D58;
extern s32 lbl_800F7D64;
extern s32 lbl_800F7D70;
extern s32 lbl_800F7D7C;
extern s32 lbl_800F7D8C;
extern u16* lbl_800F7D98[0xAF];
extern u16 lbl_800F8054[0x158];
extern s16 lbl_800F8310[6];
extern s32 lbl_800F831C;
extern s32 gap_07_800F8327_data;
extern KVt __vt__10KtieEditor;
extern s32 lbl_80304B40;
extern u16 lbl_80304D50[0x2710];
extern u16 lbl_80309B70[300];
extern u8 lbl_80309DC8[0x208];
extern s32 lbl_804D5788;
extern s32 lbl_804D5790;
extern s32 lbl_804D5798;
extern s32 gap_09_804D579B_sdata;
extern s32 lbl_804D57A0;
extern s32 lbl_804D57A8;
extern s32 gap_09_804D57AE_sdata;
extern s32 lbl_804D57B0;
extern s32 lbl_804D57B8;
extern s32 lbl_804D57C0;
extern s32 lbl_804D57C8;
extern s32 lbl_804D57D0;
extern s32 lbl_804D57D8;
extern s32 lbl_804D57E0;
extern s32 gap_09_804D57E6_sdata;
extern s32 lbl_804D57E8;
extern s32 lbl_804D57F0;
extern s32 lbl_804D57F8;
extern s32 lbl_804D5800;
extern s32 lbl_804D5808;
extern s32 lbl_804D5810;
extern s32 lbl_804D5818;
extern s32 lbl_804D5820;
extern s32 lbl_804D5828;
extern s32 lbl_804D5830;
extern s32 lbl_804D5838;
extern s32 lbl_804D5840;
extern s32 lbl_804D5848;
extern s32 lbl_804D5850;
extern s32 lbl_804D5858;
extern s32 lbl_804D5860;
extern s32 lbl_804D5868;
extern s32 lbl_804D5870;
extern s32 lbl_804D5878;
extern s32 lbl_804D5880;
extern s32 lbl_804D5888;
extern s32 lbl_804D5890;
extern s32 lbl_804D5898;
extern s32 lbl_804D58A0;
extern s16 lbl_804D58A8;
extern s16 lbl_804D58AA;
extern s16 lbl_804D58AC;
extern s16 lbl_804D58AE;
extern s8 lbl_804D58B0;
extern s8 lbl_804D58B1;
extern s8 lbl_804D58B2;
extern s8 lbl_804D58B3;
extern u8 lbl_804D58B4[8];
extern s32 lbl_804D58BC;
extern s32 lbl_800E2808;
extern KHira lbl_800E2888;
extern s32 lbl_800E2898;
extern const KTexRect lbl_800E28B8;
extern s32 lbl_800E28C8;
extern s32 lbl_800E28D8;
extern s32 lbl_800E2948;
extern s32 lbl_800E2958;
extern u16 *lbl_804D9458;
extern u8 lbl_804D945C;
extern u8 lbl_804D945D;
extern s32 lbl_804D94A0;
s32 GXSetChanMatColor(s32, s32 *);
s32 ReadU16s__9mpsStreamFPUsUl(mpsStream *self, u16 *arg0, u32 arg1);
s32 ReadU32__9mpsStreamFPUl(mpsStream *self, u32 *arg0);
s32 WriteData__9mpsStreamFPvUl(mpsStream *self, void *arg0, u32 arg1);
s32 WriteU32__9mpsStreamFUl(mpsStream *self, u32 arg0);
s32 memcpy(void *, u8 *, s32);
s32 strcpy(u8 *, u8 *);
s32 strlen(u8 *);



}

#define sStorage lbl_804D7610
#define sEditor (*(KtieEditor**)&lbl_804D7614)

KtieEditor::KtieEditor() {
    sEditor = (KtieEditor*)sStorage;
    lbl_804D7618 = 0;
    lbl_804D761C = 0;
    fn_8001C1C0(0, 0, 0);
}

KtieEditor::~KtieEditor() {
    sEditor = 0;
}

void* KtieEditor::operator new(unsigned long size) {
    if (size > 4) {
        while (true) {
        }
    }
    if (sEditor) {
        delete sEditor;
    }
    return sStorage;
}

void KtieEditor::operator delete(void* p) {}

#define KTIE_METHODS_HERE


extern "C" {
#if 0 // hand-written below
KEd *__ct__10KtieEditorFv(KEd *this) {
    this->vtable0 = &__vt__10KtieEditor;
    lbl_804D7614 = &lbl_804D7610;
    lbl_804D7618 = NULL;
    lbl_804D761C = NULL;
    fn_8001C1C0(0, 0U, NULL);
    return this;
}
#endif
#if 0 // hand-written below
KHira *__nw__10KtieEditorFUl(KEd *this, u32 arg0) {
    if (this > 4U) {
loop_1:
        goto loop_1;
    }
    if ((KHira *) lbl_804D7614 != NULL) {
        __dt__10KtieEditorFv((KVt **)1);
    }
    return &lbl_804D7610;
}
#endif
void fn_8001BCF4(int maxLen, u8 port, s32 (*change)(u16*), s32 (*done)(s32), int kana, u8* text, int mode, int e) {
    gKtieCol = 2;
    gKtieRow = 1;
    lbl_804D7634 = 0;
    lbl_804D7635 = 0;
    lbl_804D7638 = 0;
    lbl_804D58B0 = 1;
    lbl_804D58B1 = 1;
    lbl_804D58B2 = 1;
    lbl_804D58B3 = 1;
    lbl_804D7639 = 0;
    lbl_804D763A = 0;
    lbl_804D763C = 0;
    lbl_804D763E = 0;
    lbl_804D7640 = 0;
    lbl_804D7642 = 0;
    lbl_804D58A8 = lbl_804D58AC;
    lbl_804D58AA = lbl_804D58AE;
    if (kana >= 5 || kana < 0) {
        while (true) {
        }
    }
    gKtieKana = kana;
    if (mode != -1) {
        lbl_804D58A0 = mode;
    }
    gKtieOptions[0] = 1;
    switch (kana) {
    case 0:
    case 3:
    case 4:
        gKtieOptions[1] = 1;
        gKtieOptions[2] = 1;
        gKtieOptions[3] = 1;
        if (lbl_804D58A0 == -1 || !gKtieOptions[lbl_804D58A0]) {
            lbl_804D58A0 = 1;
        }
        break;
    case 1:
        gKtieOptions[1] = 1;
        gKtieOptions[2] = 1;
        gKtieOptions[3] = 0;
        if (lbl_804D58A0 == -1 || !gKtieOptions[lbl_804D58A0]) {
            lbl_804D58A0 = 1;
        }
        lbl_804D58B3 = 0;
        break;
    case 2:
        gKtieOptions[3] = 1;
        gKtieOptions[1] = 0;
        gKtieOptions[2] = 0;
        if (lbl_804D58A0 == -1 || !gKtieOptions[lbl_804D58A0]) {
            lbl_804D58A0 = 3;
        }
        lbl_804D58B2 = 0;
        lbl_804D58B3 = 0;
        break;
    default:
        while (true) {
        }
    }
    lbl_804D7644 = 0;
    fn_8001C1C0(0, 0, 0);
    if (maxLen <= 0 || maxLen > 0x100) {
        while (true) {
        }
    }
    lbl_804D7630 = maxLen;
    lbl_804D58B4[0] = port;
    *(int*)(lbl_804D58B4 + 4) = e;
    fn_80022D50(lbl_804D58B4);
    fn_8001C840(text);
    fn_8001E0EC(0);
    fn_8001E118();
    fn_8001E144();
    lbl_804D7628 = 1;
    fn_8001C794();
    lbl_804D7618 = change;
    lbl_804D761C = done;
    if (lbl_804D58B3) {
        fn_8001E4C0(lbl_804D7614);
    }
}
int fn_8001BF20(u8* msg) {
    if (*(int*)(msg + 0x204) != -1) {
        fn_8001BCF4(*(int*)(msg + 0x214), msg[0x210], *(s32 (**)(u16*))(msg + 0x208), *(s32 (**)(s32))(msg + 0x20C),
                    *(int*)(msg + 0x218), 0, *(int*)(msg + 0x204), 3);
        fn_8001DBC8(lbl_804D7614, msg, 1);
        fn_8001BFF0(msg);
        return 1;
    }
    return 0;
}
void fn_8001BF98(void) {
    fn_8001BFB8();
}
void fn_8001BFB8(void) {
    if (lbl_804D7628 != 0) {
        lbl_804D7628 = 0;
        fn_80022D90(lbl_804D58B4);
    }
}
void fn_8001BFF0(u8* msg) {
    *(u16*)msg = 0;
    *(int*)(msg + 0x204) = -1;
    *(int*)(msg + 0x208) = 0;
    *(int*)(msg + 0x20C) = 0;
    msg[0x210] = 0;
    *(int*)(msg + 0x214) = 0;
    *(int*)(msg + 0x218) = 0;
}
int fn_8001C018(u8* msg) {
    if (lbl_804D7628 == 1) {
        const char* text = fn_8001C28C();
        int len = strlen((u8*)text);
        memcpy(msg, (u8*)text, len);
        ((u16*)msg)[len / 2] = 0;
        *(int*)(msg + 0x204) = lbl_804D58A0;
        msg[0x210] = lbl_804D58B4[0];
        *(s32 (**)(u16*))(msg + 0x208) = lbl_804D7618;
        *(s32 (**)(s32))(msg + 0x20C) = lbl_804D761C;
        *(int*)(msg + 0x214) = lbl_804D7630;
        *(int*)(msg + 0x218) = gKtieKana;
        lbl_804D7628 = 0;
        fn_80022D90(lbl_804D58B4);
        return 1;
    }
    return 0;
}
void fn_8001C0D4(void) {
    s32 var_ctr;
    s32 var_r3;

    var_r3 = 0;
    var_ctr = 0x2710;
    do {
        *(lbl_80304D50 + var_r3) = 0xFFFF;
        var_r3 += 2;
        var_ctr -= 1;
    } while (var_ctr != 0);
    lbl_804D764C = 0;
    gKtieKana = 0;
    lbl_804D58AC = 0x44;
    lbl_804D58A8 = 0x44;
    lbl_804D58AE = 0xA4;
    lbl_804D58AA = 0xA4;
}
void fn_8001C124(void) {
    if (lbl_804D7614) {
        if (lbl_804D7628 == 1) {
            if (lbl_804D7644 > 0) {
                lbl_804D7644--;
            }
            if (lbl_804D763E > 0) {
                lbl_804D763E--;
            }
            fn_8001F010(lbl_804D7614, &lbl_804D763A, &lbl_804D763C);
            fn_8001CB2C(lbl_804D7614);
            if (lbl_804D58B1) {
                fn_8001FE70();
            }
        } else if (lbl_804D7628 == 2 || lbl_804D7628 == 3) {
            lbl_804D7628 = 0;
        }
    }
}
void fn_8001C1C0(s16 a, u8 b, void (*cancel)()) {
    lbl_804D7646 = a;
    lbl_804D7648 = a;
    lbl_804D764A = b;
    lbl_804D7620 = (int)cancel;
}
void fn_8001C1D4(void) {
    if ((s8) lbl_804D764A == 0) {
        lbl_804D7648 = lbl_804D7646;
    }
}
void fn_8001C1EC(u8 on) {
    KHira* ed = lbl_804D7614;
    if (ed == 0) {
        while (true) {
        }
    }
    if (lbl_804D58B3 != (s8)on) {
        lbl_804D58B3 = on;
        if ((s8)on) {
            fn_8001E4C0(ed);
        } else {
            fn_8001E0EC(ed);
            fn_8001E118();
            fn_8001DE04(lbl_804D7614);
        }
    }
}
void fn_8001C254(void) {
    if (lbl_804D7614 && lbl_804D7628 == 1) {
        fn_8001E708(lbl_804D7614);
    }
}
const char* fn_8001C28C(void) {
    if (lbl_804D7628 != 0) {
        return (const char*)lbl_80304B4C;
    }
    return 0;
}
void fn_8001C2A8(u16* c) {
    u16 v = *c;
    for (u16* p = lbl_804D9458; *p != 0x8140; p++) {
        if (v == *p) {
            *c = p[1];
            return;
        }
    }
}
void fn_8001C2DC(u16* c, int n) {
    for (int i = 0; i < n; i++) {
        fn_8001C2A8(c);
    }
}
u16 fn_8001C32C(u16 arg0) {
    if ((arg0 >= -0x7CC0U) && (arg0 <= -0x7C82U)) {
        return arg0 - 0xA1;
    }
    if ((arg0 >= -0x7C80U) && (arg0 <= -0x7C6DU)) {
        return arg0 - 0xA2;
    }
    if (arg0 == -0x7C6CU) {
        return 0x82A4U;
    }
    return arg0;
}
u16 fn_8001C37C(u16 arg0, u16 arg1) {
    u16 *var_r6;
    u16 *var_r7;
    u16 temp_r5;

    var_r6 = lbl_804D9458;
    var_r7 = NULL;
loop_15:
    temp_r5 = *var_r6;
    if (temp_r5 == -0x7EC0U) {
        return arg0;
    }
    if (temp_r5 == -1U) {
        var_r7 = var_r6;
        goto block_14;
    }
    if (arg0 == temp_r5) {
        if ((s32) arg1 != 0x814B) {
            if ((s32) arg1 < 0x814B) {
                if ((s32) arg1 < 0x814A) {
                    return arg0;
                }
                return var_r7[2];
            }
            if ((s32) arg1 != 0x81A0) {
                return arg0;
            }
            return var_r7[1];
        }
        return var_r7[3];
    }
block_14:
    var_r6 += 2;
    goto loop_15;
}
s32 fn_8001C40C(u16 arg0) {
    s32 var_r4;
    u16 *var_r3;
    u16 *var_r4_2;
    u16 *var_r5;
    u16 temp_r0;
    u16 temp_r3;

    var_r4_2 = lbl_804D9458;
    var_r5 = NULL;
loop_10:
    temp_r3 = *var_r4_2;
    if (temp_r3 == -0x7EC0U) {
        return 1;
    }
    if (temp_r3 == -1U) {
        var_r5 = var_r4_2;
    }
    if (arg0 == temp_r3) {
        var_r3 = var_r5 + 2;
        var_r4 = 0;
loop_6:
        temp_r0 = *var_r3;
        if ((temp_r0 != -1U) && (temp_r0 != -0x7EC0U)) {
            var_r4 += 1;
            var_r3 += 2;
            goto loop_6;
        }
        return var_r4 - 1;
    }
    var_r4_2 += 2;
    goto loop_10;
}
u16 fn_8001C478(u16 arg0) {
    s32 var_r5;
    u16 *var_r4;
    u16 temp_r3;

    var_r4 = lbl_804D9458;
    var_r5 = 0;
loop_14:
    temp_r3 = *var_r4;
    if (temp_r3 == -0x7EC0U) {
        return 0x81A0U;
    }
    if (temp_r3 == -1U) {
        var_r5 = 0;
        goto block_13;
    }
    if (arg0 == temp_r3) {
        switch (var_r5) {                           /* irregular */
        case 1:
            return 0x81A0U;
        case 2:
            return 0x814AU;
        case 3:
            return 0x814BU;
        }
    } else {
block_13:
        var_r5 += 1;
        var_r4 += 2;
        goto loop_14;
    }
}
u8 fn_8001C508(u8* s) {
    if (*s == 0) {
        return 1;
    }
    return fn_8001C574(s) != 0;
}
u8 fn_8001C54C(void) {
    return fn_8001C508((u8*)lbl_80304B4C);
}
u8 fn_8001C574(u8 *arg0) {
    u16 temp_r4;
    u8 *var_r3;

    var_r3 = arg0;
    if ((s8) *var_r3 == 0) {
        return 1U;
    }
loop_2:
    temp_r4 = *var_r3;
    var_r3 += 2;
    if ((u8) temp_r4 != 0) {
        if (temp_r4 != -0x7EC0U) {
            return 0U;
        }
        goto loop_2;
    }
    return 1U;
}
static inline u8 IsSentenceEnd(u16 c) {
    u8 end = 0;
    if (c == 0x8149 || c == 0x8148 || c == 0x8142) {
        end = 1;
    }
    return end;
}
void fn_8001C5B0(u16* s) {
    u16 sentence[0x108];
    if (s == 0) {
        while (true) {
        }
    }
    if (strlen((u8*)s) > 0x200) {
        while (true) {
        }
    }
    u16* out = sentence;
    u16 c;
    while (true) {
        c = *s++;
        if ((c & 0xFF) && !IsSentenceEnd(c)) {
            *out++ = c;
            continue;
        }
        if (IsSentenceEnd(c)) {
            *out++ = c;
            while (IsSentenceEnd(c = *s++)) {
            }
            s--;
        }
        if (out != sentence) {
            *out = 0;
            if (strlen((u8*)sentence) > 2 && !IsSentenceEnd(sentence[1])) {
                fn_8001C8E0(sentence);
            }
        }
        if (!(c & 0xFF)) {
            break;
        }
        out = sentence;
    }
}
void fn_8001C70C(mpsStream *arg0) {
    ReadU32__9mpsStreamFPUl(arg0, &lbl_804D764C);
    ReadU16s__9mpsStreamFPUsUl(arg0, lbl_80304D50, 0x2710U);
}
void fn_8001C750(mpsStream *arg0) {
    WriteU32__9mpsStreamFUl(arg0, lbl_804D764C);
    WriteData__9mpsStreamFPvUl(arg0, lbl_80304D50, 0x4E20U);
}
void fn_8001C794(void) {
    switch (lbl_804D58A0) {
    case 1:
        new KtieEditorHiragana();
        break;
    case 2:
        new KtieEditorKatakana();
        break;
    case 3:
        new KtieEditorAlphabetL();
        break;
    case 0: {
        void* p = KtieEditor::operator new(4);
        if (p) {
            fn_80020B38(p);
        }
        break;
    }
    default:
        while (true) {
        }
    }
}
void fn_8001C840(u8* text) {
    for (int i = 0; i < 0x101; i++) {
        lbl_80304B4C[i] = 0;
    }
    lbl_804D7636 = 0;
    if (text) {
        u32 len = strlen(text);
        if (len & 1) {
            while (true) {
            }
        }
        u32 n = len / 2;
        if (n > lbl_804D7630) {
            while (true) {
            }
        }
        strcpy((u8*)lbl_80304B4C, text);
        lbl_804D7636 = n;
    }
}
void fn_8001C8E0(u16* s) {
    u32 n = strlen((u8*)s) / 2;
    if (lbl_804D764C + (n + 2) >= 0x2710) {
        lbl_804D764C = 0;
    }
    u16* p = &lbl_80304D50[lbl_804D764C++];
    *p++ = 0xFFF0;
    u16 c;
    while ((c = *s) & 0xFF00) {
        u8 ok = 0;
        if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE || c >= 0x100) {
            ok = 1;
        }
        if (!ok) {
            while (true) {
            }
        }
        *p++ = *s++;
        if (++lbl_804D764C >= 0x2710) {
            while (true) {
            }
        }
    }
    *p = 0;
    lbl_804D764C++;
}
u16* fn_8001C9F4(u16* p, u8* out) {
    u16* end = lbl_80304D50 + 0x2710;
    while (*p != 0xFFF0) {
        if (*p == 0xFFFF) {
            return 0;
        }
        p++;
        if (p >= end) {
            return 0;
        }
    }
    strcpy(out, (u8*)(p + 1));
    return p + 1;
}
void fn_8001CA6C(u16 c, u16 n) {
    for (int i = 0; i < 0x96; i++) {
        u16 v = lbl_80309B70[i * 2];
        if (v == 0 || c == v) {
            u16* count = &lbl_80309B70[i * 2 + 1];
            u32 sum = n + *count;
            if (sum > 0xFFFF) {
                sum = 0xFFFF;
            }
            *count = sum;
            lbl_80309B70[i * 2] = c;
            return;
        }
    }
}
void fn_8001CAD8(void) {
    for (int i = 0; i < 0xAF; i++) {
        fn_8001C8E0(lbl_800F7D98[i]);
    }
}
void fn_8001CB2C(void* ctx) {
    if (fn_80022DE0(lbl_804D58B4)) {
        int state = lbl_804605AC;
        u8 a = 1, b = 1, c = 1, d = 1;
        if (!((u32)(state - 4) <= 1)) {
            d = 0;
        }
        if (!d && state != 6) {
            c = 0;
        }
        if (!c && state != 7) {
            b = 0;
        }
        if (!b && state != 8) {
            a = 0;
        }
        if (!a) {
            fn_80021EEC(2, lbl_804D58B4);
            if (lbl_804D7638) {
                fn_8001D470(ctx);
            } else {
                fn_8001CCF4(ctx);
            }
            if (lbl_804D7646 > 0) {
                if (--lbl_804D7648 <= 0) {
                    void (*cancel)() = (void (*)())lbl_804D7620;
                    lbl_804D7646 = 0;
                    if (cancel) {
                        cancel();
                    }
                }
            }
        }
    }
}
void fn_8001CC48(void* ctx) {
    fn_8001E628();
    if (fn_8001C54C()) {
        lbl_804D7628 = 3;
        lbl_80304B4C[0] = 0;
    } else {
        lbl_804D7628 = 2;
        fn_8001DD4C(ctx);
        if (lbl_804D58B2) {
            fn_8001C5B0(lbl_80304B4C);
        }
    }
    if (lbl_804D761C) {
        lbl_804D761C(lbl_804D7628);
    }
    if (lbl_804D7639 == 0) {
        lbl_804D58AC = lbl_804D58A8;
        lbl_804D58AE = lbl_804D58AA;
    }
}
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001CCF4(KHira *arg0) {
    s32 temp_r3;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r0_6;
    u8 var_r0_7;
    u8 var_r3;
    u8 var_r3_2;
    u8 var_r3_3;

    if (fn_80022DE0(lbl_804D58B4) != 0) {
        var_r0 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 8U) & 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        fn_8001C1D4();
        if (arg0->unk0->unk8(arg0) != 0) {
            fn_800202E0();
            return;
        }
        var_r3 = 0;
        if (((s32) gKtieCol == 3) && ((s32) gKtieRow == 3)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            fn_80029D18(0x10);
            fn_8001CC48(arg0);
            return;
        }
        var_r3_2 = 0;
        if (((s8) gKtieCol == 0) && ((s32) gKtieRow == 3)) {
            var_r3_2 = 1;
        }
        if (var_r3_2 != 0) {
            fn_80029D18(0x10);
            fn_8001DF18(arg0, (s32) gKtieModeConfig[1]);
            return;
        }
        var_r3_3 = 0;
        if (((s8) gKtieCol == 1) && ((s32) gKtieRow == 3)) {
            var_r3_3 = 1;
        }
        if (var_r3_3 != 0) {
            fn_80029D18(0x10);
            fn_8001DF18(arg0, (s32) gKtieModeConfig[2]);
            return;
        }
        if ((s8) gKtieCol == 4) {
            if ((s16) lbl_804D7644 == 0) {
                if ((s16) lbl_804D7636 < (s16) lbl_804D7630) {
                    if ((s8) lbl_804D7661 == 0) {
                        fn_8001DB24(arg0, *(&lbl_804D7650 + ((s8) gKtieRow * 2)), 1U);
                        gKtieCol = lbl_804D945C;
                        gKtieRow = lbl_804D945D;
                        fn_8001FF90(arg0, lbl_804D945C);
                    } else {
                        fn_8001DB24(arg0, *(&lbl_804D7650 + ((s8) gKtieRow * 2)), 1U);
                    }
                    lbl_804D7644 = 3;
                    return;
                }
                fn_800202E0();
            }
        } else {
            lbl_804D7634 = 0;
            lbl_804D7635 = 0;
            temp_r3 = fn_8001E634(arg0);
            if (temp_r3 != 1) {
                if (temp_r3 < 1) {
                    if (temp_r3 < 0) {
                        goto block_37;
                    }
                } else {
block_37:
                    if ((s16) lbl_804D7636 < (s16) lbl_804D7630) {
                        fn_8001E61C(arg0);
                        return;
                    }
                    fn_800202E0();
                }
            } else if ((s16) lbl_804D7644 == 0) {
                if ((s16) lbl_804D7636 < (s16) lbl_804D7630) {
                    fn_8001D998(arg0);
                    lbl_804D7644 = 3;
                    return;
                }
                fn_800202E0();
            }
        }
    } else {
        if (fn_80022DE0(lbl_804D58B4) != 0) {
            var_r0_2 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 5U) & 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 != 0) {
            fn_8001C1D4();
            if ((s16) lbl_804D7644 == 0) {
                if ((s16) lbl_804D7636 < (s16) lbl_804D7630) {
                    lbl_804D7644 = 3;
                    return;
                }
                fn_800202E0();
            }
        } else {
            if (fn_80022DE0(lbl_804D58B4) != 0) {
                var_r0_3 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 9U) & 1;
            } else {
                var_r0_3 = 0;
            }
            if (var_r0_3 != 0) {
                fn_8001C1D4();
                if ((s16) lbl_804D7644 == 0) {
                    if (((s16) lbl_804D7636 == 0) && ((s8) lbl_804D58B0 != 0)) {
                        fn_80029D18(3);
                        fn_8001CC48(arg0);
                        return;
                    }
                    fn_8001DCD0(arg0);
                    lbl_804D7644 = 3;
                }
            } else {
                if (fn_80022DE0(lbl_804D58B4) != 0) {
                    var_r0_4 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 9U) & 1;
                } else {
                    var_r0_4 = 0;
                }
                if (var_r0_4 != 0) {
                    fn_8001C1D4();
                    fn_8001DCD0(arg0);
                    lbl_804D7644 = 3;
                    return;
                }
                if (fn_80022DE0(lbl_804D58B4) != 0) {
                    var_r0_5 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 0xAU) & 1;
                } else {
                    var_r0_5 = 0;
                }
                if (var_r0_5 != 0) {
                    fn_8001C1D4();
                    if ((s16) lbl_804D7644 == 0) {
                        if (((s16) lbl_804D7636 == 0) || (fn_8001C40C((lbl_80304B4C + (lbl_804D7636 * 2))->unk-2) < 2)) {
                            fn_800202E0();
                        } else {
                            fn_8001DE58(arg0);
                            fn_80029D18(0x10);
                        }
                        lbl_804D7644 = 3;
                    }
                } else {
                    if (fn_80022DE0(lbl_804D58B4) != 0) {
                        var_r0_6 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 6U) & 1;
                    } else {
                        var_r0_6 = 0;
                    }
                    if (var_r0_6 != 0) {
                        fn_8001C1D4();
                        fn_8001DF18(arg0, (s32) gKtieModeConfig->unk0);
                        fn_80029D18(0x10);
                        return;
                    }
                    if (fn_80022DE0(lbl_804D58B4) != 0) {
                        var_r0_7 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 0xCU) & 1;
                    } else {
                        var_r0_7 = 0;
                    }
                    if (var_r0_7 != 0) {
                        fn_80029D18(0x10);
                        fn_8001C1D4();
                        fn_8001CC48(arg0);
                        return;
                    }
                    fn_8001D22C(arg0);
                }
            }
        }
    }
}
#endif
bool KtieEditor::IsReady() {
    return 0;
}
#if 0 // hand-written above
s32 IsReady__10KtieEditorFv(KEd *this) {
    return 0;
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001D22C(KHira *arg0, s32 arg_sp0) {
    s16 temp_r4;
    s8 temp_r0;
    s8 temp_r28;
    s8 temp_r30;
    s8 var_r26;
    s8 var_r29;
    s8 var_r31;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;

    temp_r30 = (s8) gKtieCol;
    temp_r28 = (s8) gKtieRow;
    temp_r4 = (s8) lbl_804D7660 > 0;
    var_r31 = temp_r30;
    temp_r0 = temp_r4 + 3;
    var_r29 = temp_r28;
    if (fn_80022DE0(lbl_804D58B4, temp_r4) != 0) {
        var_r0 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x19U) & 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        fn_8001C1D4();
        var_r31 += 1;
        if (var_r31 > temp_r0) {
            var_r31 = temp_r0;
        }
        if ((var_r31 == 4) && (temp_r30 != 4)) {
            var_r29 = 0;
        }
    } else {
        if (fn_80022DE0(lbl_804D58B4) != 0) {
            var_r0_2 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x18U) & 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 != 0) {
            fn_8001C1D4();
            var_r31 -= 1;
            if (var_r31 < 0) {
                var_r31 = 0;
            }
        }
    }
    var_r26 = 3;
    if (var_r31 == 4) {
        var_r26 = (s8) lbl_804D7660 - 1;
    }
    if (fn_80022DE0(lbl_804D58B4) != 0) {
        var_r0_3 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x1AU) & 1;
    } else {
        var_r0_3 = 0;
    }
    if (var_r0_3 != 0) {
        fn_8001C1D4();
        var_r29 += 1;
        if (var_r29 > var_r26) {
            var_r29 = var_r26;
        }
    } else {
        if (fn_80022DE0(lbl_804D58B4) != 0) {
            var_r0_4 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x1BU) & 1;
        } else {
            var_r0_4 = 0;
        }
        if (var_r0_4 != 0) {
            fn_8001C1D4();
            var_r29 -= 1;
            if (var_r29 < 0) {
                var_r29 = 0;
            }
        }
    }
    gKtieCol = (u8) var_r31;
    gKtieRow = (u8) var_r29;
    if (((s8) (u8) var_r31 != temp_r30) || ((s8) (u8) var_r29 != temp_r28)) {
        lbl_804D7644 = 3;
        fn_80029D18(4);
    }
    if ((((var_r31 == 4) && ((temp_r30 != 4) || (var_r29 != temp_r28))) || ((var_r31 != 4) && (temp_r30 == 4))) && ((s8) lbl_804D58B3 != 0)) {
        fn_8001E550(arg0);
    }
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001D470(KHira *arg0, s32 arg_sp0) {
    s32 temp_r3;
    s8 temp_r3_2;
    s8 temp_r4;
    u8 temp_r30;
    u8 temp_r31;
    u8 var_r0;
    u8 var_r0_10;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r0_6;
    u8 var_r0_7;
    u8 var_r0_8;
    u8 var_r0_9;

    temp_r31 = lbl_804D7634;
    temp_r30 = lbl_804D7635;
    if (fn_80022DE0(lbl_804D58B4) != 0) {
        var_r0 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 8U) & 1;
    } else {
        var_r0 = 0;
    }
    if ((var_r0 != 0) && ((s16) lbl_804D7644 == 0)) {
        fn_8001C1D4();
        fn_8001D998(arg0);
        lbl_804D7644 = 3;
    }
    if (fn_80022DE0(lbl_804D58B4) != 0) {
        var_r0_2 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 0xCU) & 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 != 0) {
        fn_8001C1D4();
        fn_80029D18(0x10);
        fn_8001CC48(arg0);
    } else {
        if (fn_80022DE0(lbl_804D58B4) != 0) {
            var_r0_3 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 9U) & 1;
        } else {
            var_r0_3 = 0;
        }
        if (var_r0_3 != 0) {
            fn_8001C1D4();
            lbl_804D7644 = 3;
            fn_8001E628(arg0);
            fn_80021F5C(lbl_804D58B4);
            fn_80029D18(3);
        } else {
            if (fn_80022DE0(lbl_804D58B4) != 0) {
                var_r0_4 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 5U) & 1;
            } else {
                var_r0_4 = 0;
            }
            if (var_r0_4 != 0) {
                fn_8001C1D4();
                if ((s16) lbl_804D7644 == 0) {
                    fn_8001DCA4(arg0);
                    lbl_804D7644 = 3;
                }
            } else {
                if (fn_80022DE0(lbl_804D58B4) != 0) {
                    var_r0_5 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 0xAU) & 1;
                } else {
                    var_r0_5 = 0;
                }
                if (var_r0_5 != 0) {
                    fn_8001C1D4();
                    if ((s16) lbl_804D7644 == 0) {
                        fn_8001D998(arg0);
                        fn_8001DE58(arg0);
                        lbl_804D7644 = 3;
                    }
                } else {
                    if (fn_80022DE0(lbl_804D58B4) != 0) {
                        var_r0_6 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk10 >> 6U) & 1;
                    } else {
                        var_r0_6 = 0;
                    }
                    if (var_r0_6 != 0) {
                        fn_8001C1D4();
                        fn_80029D18(0x10);
                    } else {
                        if (fn_80022DE0(lbl_804D58B4) != 0) {
                            var_r0_7 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x1AU) & 1;
                        } else {
                            var_r0_7 = 0;
                        }
                        if (var_r0_7 != 0) {
                            fn_8001C1D4();
                            temp_r3 = fn_8001E634(arg0);
                            temp_r4 = lbl_804D7634 + 1;
                            lbl_804D7634 = (u8) temp_r4;
                            if (temp_r4 >= temp_r3) {
                                lbl_804D7634 = 0;
                            }
                        } else {
                            if (fn_80022DE0(lbl_804D58B4) != 0) {
                                var_r0_8 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x1BU) & 1;
                            } else {
                                var_r0_8 = 0;
                            }
                            if (var_r0_8 != 0) {
                                fn_8001C1D4();
                                temp_r3_2 = lbl_804D7634 - 1;
                                lbl_804D7634 = (u8) temp_r3_2;
                                if (temp_r3_2 < 0) {
                                    lbl_804D7634 = fn_8001E634(arg0) - 1;
                                }
                            } else {
                                if (fn_80022DE0(lbl_804D58B4) != 0) {
                                    var_r0_9 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x18U) & 1;
                                } else {
                                    var_r0_9 = 0;
                                }
                                if (var_r0_9 != 0) {
                                    lbl_804D7635 -= 1;
                                } else {
                                    if (fn_80022DE0(lbl_804D58B4) != 0) {
                                        var_r0_10 = ((u32) (&lbl_8030A138 + (*lbl_804D58B4 * 0x28))->unk14 >> 0x19U) & 1;
                                    } else {
                                        var_r0_10 = 0;
                                    }
                                    if (var_r0_10 != 0) {
                                        lbl_804D7635 += 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ((s8) lbl_804D7635 != (s8) temp_r30) {
        fn_8001C1D4();
        if (arg0->unk0->unk1C(arg0) == 1) {
            if ((s8) lbl_804D7635 < 0) {
                arg0->unk0->unkC(arg0, gKtieCol, gKtieRow, lbl_804D7634);
                lbl_804D7635 = fn_8001C40C() - 1;
            } else {
                arg0->unk0->unkC(arg0, gKtieCol, gKtieRow, lbl_804D7634);
                if ((s8) lbl_804D7635 >= fn_8001C40C()) {
                    lbl_804D7635 = 0;
                }
            }
        } else {
            lbl_804D7635 = temp_r30;
        }
        if ((s8) lbl_804D7635 != (s8) temp_r30) {
            lbl_804D7644 = 3;
            fn_80029D18(4);
        }
    }
    if ((s8) lbl_804D7634 != (s8) temp_r31) {
        arg0->unk0->unkC(arg0, gKtieCol, gKtieRow);
        if ((s8) lbl_804D7635 >= fn_8001C40C()) {
            arg0->unk0->unkC(arg0, gKtieCol, gKtieRow, lbl_804D7634);
            lbl_804D7635 = fn_8001C40C() - 1;
        }
        lbl_804D7644 = 3;
        fn_80029D18(4);
    }
}
#endif
void fn_8001D998(void* ctx) {
    KtieEditor* ed = (KtieEditor*)ctx;
    if (ed->GetReelWidth() == 1) {
        u16 c = ed->GetChar(gKtieCol, gKtieRow, lbl_804D7634);
        fn_8001C2DC(&c, lbl_804D7635);
        fn_8001DB24(ctx, c, 1);
    } else {
        fn_8001DBC8(ctx, (u8*)ed->GetString(gKtieCol, gKtieRow, lbl_804D7634), 1);
    }
    fn_8001E628();
    gKtieCol = lbl_804D945C;
    gKtieRow = lbl_804D945D;
    fn_8001FF90(ctx);
}
const char* KtieEditor::GetString(s8 col, s8 row, s8 index) {
    return 0;
}
#if 0 // hand-written above
s32 GetString__10KtieEditorFScScSc(KEd *this, s8 arg0, s8 arg1, s8 arg2) {
    return 0;
}
#endif
u8 fn_8001DA78(void* ctx, u16 c) {
    switch (c) {
    case 0x814A:
    case 0x814B:
    case 0x81A0: {
        if (lbl_804D7636 <= 0) {
            while (true) {
            }
        }
        u16* buf = lbl_80304B4C - 1;
        buf[lbl_804D7636] = fn_8001C37C(buf[lbl_804D7636], c);
        break;
    }
    default:
        if (lbl_804D7636 >= lbl_804D7630) {
            return 0;
        }
        lbl_80304B4C[lbl_804D7636++] = c;
        break;
    }
    return 1;
}
void fn_8001DB24(void* ctx, u16 c, u8 flag) {
    if (lbl_804D7636 == 0 && c == 0x8140) {
        if (flag) {
            fn_800202E0();
        }
    } else if (fn_8001DA78(ctx, c)) {
        if (flag) {
            fn_80029D18(0x10);
        }
        fn_8001FDFC(ctx, c);
        if (lbl_804D58B3) {
            fn_8001E4C0(ctx);
        }
    }
}
void fn_8001DBC8(void* ctx, u8* s, u8 flag) {
    u16 buf[0x110];
    if (s == 0) {
        while (true) {
        }
    }
    if (strlen(s) > 0x200) {
        while (true) {
        }
    }
    int n = strlen(s) / 2;
    int i;
    for (i = 0; i < n; i++) {
        u16 c = ((u16*)s)[i];
        if (!fn_8001DA78(ctx, c)) {
            break;
        }
        buf[i] = c;
    }
    buf[i] = 0;
    if (flag) {
        fn_80029D18(0x10);
    }
    fn_8001FE3C((int)ctx, buf);
    if (lbl_804D58B3) {
        fn_8001E4C0(ctx);
    }
}
void fn_8001DCA4(void* ctx) {
    fn_8001DB24(ctx, 0x8140, 1);
}
void fn_8001DCD0(void* ctx) {
    if (lbl_804D7636 > 0) {
        lbl_804D7636--;
        lbl_80304B4C[lbl_804D7636] = 0;
        fn_8001FDFC(ctx, 0xFFFF);
        if (lbl_804D58B3) {
            fn_8001E4C0(ctx);
        }
        fn_80029D18(3);
    }
}
void fn_8001DD4C(void* ctx) {
    u16 spaces[0x110];
    int n = 0;
    while (lbl_804D7636 > 0) {
        if (fn_8001DEEC() != 0x8140) {
            break;
        }
        n++;
        spaces[n - 1] = 0xFFFF;
        lbl_804D7636--;
        lbl_80304B4C[lbl_804D7636] = 0;
    }
    spaces[n] = 0;
    if (n > 0) {
        fn_8001FE3C((int)ctx, spaces);
    }
}
void fn_8001DE04(void* ctx) {
    if (gKtieCol == 4) {
        if (lbl_804D7660 == 0) {
            gKtieCol = lbl_804D945C;
            gKtieRow = lbl_804D945D;
            fn_8001FF90(ctx);
        } else {
            gKtieRow = 0;
        }
    }
}
void fn_8001DE58(void* ctx) {
    if (fn_8001C40C(fn_8001DEEC()) > 1) {
        fn_8001C2A8(&lbl_80304B4C[lbl_804D7636 - 1]);
        fn_8001FDFC(ctx, fn_8001C478(lbl_80304B4C[lbl_804D7636 - 1]));
        if (lbl_804D58B3) {
            fn_8001E4C0(ctx);
        }
    }
}
u16 fn_8001DEEC(void) {
    if (lbl_804D7636 > 0) {
        return lbl_80304B4C[lbl_804D7636 - 1];
    }
    return 0;
}
void fn_8001DF18(void* ctx, int mode) {
    if (mode == -1 || mode == 4 || mode == lbl_804D58A0) {
        return;
    }
    lbl_804D58A0 = mode;
    if (mode == 1 || mode == 2) {
        gKtieDefaultMode = mode;
    }
    s32 (*change)(u16*) = lbl_804D7618;
    s32 (*done)(s32) = lbl_804D761C;
    s16 a = lbl_804D7646;
    s16 b = lbl_804D7648;
    u8 keep = lbl_804D764A != 0;
    void (*cancel)() = (void (*)())lbl_804D7620;
    fn_8001C794();
    lbl_804D7618 = change;
    lbl_804D761C = done;
    fn_8001C1C0(a, keep, cancel);
    if (keep) {
        lbl_804D7648 = b;
    }
    fn_8001DFDC(ctx);
}
void fn_8001DFDC(void* ctx) {
    KtieEditor* ed = (KtieEditor*)ctx;
    if (lbl_804D7638) {
        if (fn_8001E634(ed) <= 1) {
            fn_8001E628();
        } else {
            if (lbl_804D7634 >= fn_8001E634(ed)) {
                lbl_804D7634 = fn_8001E634(ed) - 1;
            }
            int n = fn_8001C40C(ed->GetChar(gKtieCol, gKtieRow, lbl_804D7634));
            if (ed->GetReelWidth() == 1) {
                if (lbl_804D7635 >= n) {
                    lbl_804D7635 = n - 1;
                }
            } else {
                lbl_804D7635 = 0;
            }
        }
    }
}
void fn_8001E0C0(void* ctx) {
    fn_8001DF18(ctx, gKtieModeConfig[0]);
}
void fn_8001E0EC(void* ctx) {
    for (int i = 0; i < 4; i++) {
        lbl_804D7650[i] = 0;
    }
    lbl_804D7660 = 0;
}
void fn_8001E118(void) {
    for (int i = 0; i < 4; i++) {
        lbl_804D7658[i] = 0;
    }
    lbl_804D7661 = 0;
}
void fn_8001E144(void) {
    for (int i = 0; i < 0x96; i++) {
        lbl_80309B70[i * 2] = 0;
        lbl_80309B70[i * 2 + 1] = 0;
    }
}
u16* fn_8001E178(void* ctx) {
    if (lbl_804D7636 == 0) {
        return 0;
    }
    int i = lbl_804D7636;
    u8 any = 0;
    for (int k = 0; k < 5; k++) {
        i--;
        u16 c = lbl_80304B4C[i];
        u8 mark = 0;
        if (c == 0x8149 || c == 0x8148 || c == 0x8142) {
            mark = 1;
        }
        if (mark) {
            if (!any) {
                return 0;
            }
            i++;
            break;
        }
        any = 1;
        if (i == 0) {
            break;
        }
    }
    return &lbl_80304B4C[i];
}
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001E218(u8 *arg1, u8 *arg_sp0) {
    s32 var_r21;
    s32 var_r22;
    s32 var_r23;
    s32 var_r24;
    s32 var_r25;
    u16 *var_r27;
    u16 *var_r28;
    u16 temp_r26;
    u32 temp_r3;
    u32 temp_r4;
    u32 var_r29;
    u8 *temp_r4_2;

    fn_8001E144();
    var_r29 = 0;
    var_r28 = NULL;
    if (arg1 != NULL) {
        temp_r3 = strlen(arg1);
        var_r29 = temp_r3 >> 1U;
        var_r28 = &arg1[temp_r3 & 0xFFFFFFFE].unk-2;
    }
    var_r27 = lbl_80304D50;
loop_3:
    var_r27 = fn_8001C9F4(var_r27, lbl_80309DC8);
    if (var_r27 != NULL) {
        temp_r4 = strlen(lbl_80309DC8) >> 1U;
        if (var_r28 == NULL) {
            fn_8001CA6C(*lbl_80309DC8, 0x32U);
            goto loop_3;
        }
        var_r25 = 0;
        var_r22 = 0;
loop_19:
        if (var_r25 >= (s32) (temp_r4 - 1)) {
            goto loop_3;
        }
        temp_r4_2 = &lbl_80309DC8[var_r22];
        if ((u16) *var_r28 == (u16) temp_r4_2->unk0) {
            temp_r26 = temp_r4_2->unk2;
            var_r24 = 0;
            var_r23 = 0;
            var_r21 = 0;
loop_9:
            if (((var_r25 - var_r23) >= 0) && ((u16) *(var_r28 - var_r21) == (u16) *(lbl_80309DC8 + ((var_r25 - var_r23) * 2)))) {
                var_r24 += 1;
                if ((var_r25 == var_r23) && ((s32) var_r29 == (s32) (var_r25 + 1))) {
                    fn_8001CA6C(temp_r26, 0x32U);
                }
                var_r23 += 1;
                var_r21 += 2;
                if (var_r23 < 5) {
                    goto loop_9;
                }
            }
            if (var_r24 > 5) {
loop_16:
                goto loop_16;
            }
            fn_8001CA6C(temp_r26, (u16) lbl_800F8310[var_r24]);
            goto block_18;
        }
block_18:
        var_r25 += 1;
        var_r22 += 2;
        goto loop_19;
    }
}
#endif
u8 fn_8001E3A0(void* ctx, u16* out) {
    u16 chars[4];
    u16 counts[4];
    for (int i = 0; i < 4; i++) {
        chars[i] = 0;
        counts[i] = 0;
    }
    for (int i = 0; i < 0x96; i++) {
        u16* e = &lbl_80309B70[i * 2];
        u16 n = e[1];
        for (int j = 0; j < 4; j++) {
            if (n > counts[j]) {
                for (int k = 3; k > j; k--) {
                    counts[k] = counts[k - 1];
                    chars[k] = chars[k - 1];
                }
                counts[j] = n;
                chars[j] = e[0];
                break;
            }
        }
    }
    u8 found = 0;
    for (int j = 0; j < 4; j++) {
        *out++ = chars[j];
        if (chars[j] != 0) {
            found++;
        }
    }
    return found;
}
void fn_8001E4C0(void* ctx) {
    fn_8001E4FC(ctx);
    fn_8001DE04(ctx);
    fn_8001E550(ctx);
}
void fn_8001E4FC(void* ctx) {
    fn_8001E0EC(ctx);
    fn_8001E218(ctx, fn_8001E178(ctx));
    lbl_804D7660 = fn_8001E3A0(ctx, lbl_804D7650);
}
void fn_8001E550(void* ctx) {
    u16 buf[0x108];
    fn_8001E118();
    if (lbl_804D7660) {
        u16* word = fn_8001E178(ctx);
        u32 n = 0;
        if (word) {
            n = strlen((u8*)word) / 2;
            strcpy((u8*)buf, (u8*)word);
        }
        buf[n + 1] = 0;
        u16 c = lbl_804D7650[gKtieRow & -(gKtieCol == 4)];
        if (c) {
            buf[n] = c;
            fn_8001E218(ctx, buf);
            lbl_804D7661 = fn_8001E3A0(ctx, lbl_804D7658);
        }
    }
}
void fn_8001E61C(void) {
    lbl_804D7638 = 1;
}
void fn_8001E628(void) {
    lbl_804D7638 = 0;
}
int fn_8001E634(KtieEditor* ed) {
    if (ed->IsReady()) {
        return 0;
    }
    return ed->GetReelLength();
}
u16 KtieEditor::ComposeChar(s8 col, s8 row, s8 index) {
    u16 c = GetChar(col, row, index);
    switch (c) {
    case 0x814A:
    case 0x814B:
    case 0x81A0:
        if (lbl_804D7636 <= 0) {
            while (true) {
            }
        }
        c = fn_8001C37C(lbl_80304B4C[lbl_804D7636 - 1], c);
        break;
    }
    return c;
}
#if 0 // hand-written above
void ComposeChar__10KtieEditorFScScSc(KEd *this, s8 arg0, s8 arg1, s8 arg2) {
    u16 temp_r3;

    temp_r3 = this->vtable0->unkC();
    if ((temp_r3 == -0x7EB6U) || (temp_r3 == -0x7EB5U) || (temp_r3 == -0x7E60U)) {
        if ((s16) lbl_804D7636 > 0) {
            fn_8001C37C((lbl_80304B4C + (lbl_804D7636 * 2))->unk-2);
            return;
        }
loop_5:
        goto loop_5;
    }
}
#endif
void fn_8001E708(void* ctx) {
    fn_8002FF78();
    fn_8002F108();
    fn_8002FBA4(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    lbl_804D7CDC = 0x180;
    lbl_804D7CE6 = 2;
    fn_8001E83C(ctx);
    if (!lbl_804D7638) {
        fn_8001F6AC(ctx);
    }
    if (!lbl_804D7638) {
        fn_8001EDC8(ctx);
    }
    fn_8001EB9C(ctx);
    if (!lbl_804D7638) {
        fn_8001FB54(ctx);
    }
    fn_8002F108();
    fn_8002FBA4(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    if (lbl_804D7638) {
        if (((KtieEditor*)ctx)->GetReelWidth() == 1) {
            fn_8001F158(ctx);
            fn_8001F8D0(ctx);
        } else {
            fn_8001F310(ctx);
            fn_8001FA4C(ctx);
        }
    }
}
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001E83C(void) {
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    f32 sp50;
    f32 sp4C;
    s32 sp48;
    f32 sp44;
    Color sp40;
    Color sp3C;
    Color sp38;
    Color sp34;
    Color sp30;
    Color sp2C;
    Color sp28;
    Color sp24;
    Color sp20;
    Color sp1C;
    Color sp18;
    Color sp14;
    s32 sp10;
    s32 spC;
    Color sp8;

    __ct__5ColorFUcUcUcUc(&sp40, 0xFFU, 0xFFU, 0xFFU, 0xFFU);
    sp74 = (s32) sp40;
    __ct__5ColorFUcUcUcUc(&sp3C, 0xFFU, 0xD7U, 0xFFU, 0xFFU);
    sp78 = (s32) sp3C;
    __ct__5ColorFUcUcUcUc(&sp38, 0xF0U, 0xFFU, 0xBEU, 0xFFU);
    sp7C = (s32) sp38;
    __ct__5ColorFUcUcUcUc(&sp34, 0xFFU, 0xFFU, 0xFFU, 0xFFU);
    sp80 = (s32) sp34;
    __ct__5ColorFUcUcUcUc(&sp30, 0xFFU, 0xE9U, 0xF1U, 0xFFU);
    sp64 = (s32) sp30;
    __ct__5ColorFUcUcUcUc(&sp2C, 0xFFU, 0xF1U, 0xFFU, 0xFFU);
    sp68 = (s32) sp2C;
    __ct__5ColorFUcUcUcUc(&sp28, 0xFAU, 0xFFU, 0xE8U, 0xFFU);
    sp6C = (s32) sp28;
    __ct__5ColorFUcUcUcUc(&sp24, 0xFFU, 0xE9U, 0xF1U, 0xFFU);
    sp70 = (s32) sp24;
    __ct__5ColorFUcUcUcUc(&sp20, 0xFFU, 0xE9U, 0x9EU, 0xFFU);
    sp54 = (s32) sp20;
    __ct__5ColorFUcUcUcUc(&sp1C, 0xFFU, 0xE9U, 0x9EU, 0xFFU);
    sp58 = (s32) sp1C;
    __ct__5ColorFUcUcUcUc(&sp18, 0xFFU, 0xE9U, 0x9EU, 0xFFU);
    sp5C = (s32) sp18;
    __ct__5ColorFUcUcUcUc(&sp14, 0xFFU, 0xE9U, 0x9EU, 0xFFU);
    sp60 = (s32) sp14;
    fn_8002F36C();
    fn_8002F5A4((s16) (lbl_804D58A8 + 0xA), (s16) (lbl_804D58AA + 0xA), 0, 0x62, 0x62, &(&sp74)[lbl_804D58A0]);
    fn_8002F5A4((s16) (lbl_804D58A8 + 0xA), (s16) (lbl_804D58AA + 0x22), 0, 0x62, 0x18, &(&sp64)[lbl_804D58A0]);
    fn_8002F5A4((s16) (lbl_804D58A8 + 0x3A), (s16) (lbl_804D58AA + 0xA), 0, 0x18, 0x62, &(&sp64)[lbl_804D58A0]);
    fn_8002F5A4((s16) (lbl_804D58A8 + 0x3A), (s16) (lbl_804D58AA + 0x22), 0, 0x18, 0x18, &(&sp54)[lbl_804D58A0]);
    fn_8002F108();
    sp10 = lbl_804D7664;
    fn_8002FBA4(4, &sp10);
    fn_8002FC08(2);
    sp44 = (bitwise f32) lbl_800E2888.unk0;
    sp48 = lbl_800E2888.unk4;
    sp4C = lbl_800E2888.unk8;
    sp50 = lbl_800E2888.unkC;
    fn_8002FC3C(&sp44, lbl_804D58A8, lbl_804D58AA, (s16) (lbl_804D58A8 + 0x78), (s16) (lbl_804D58AA + 0x40), 0, lbl_800E2888.unkC, lbl_800E2888.unk8);
    sp44 = 0.46875f;
    sp4C = 0.9375f;
    sp50 = 0.21875f;
    fn_8002FC3C(&sp44, lbl_804D58A8, (s16) (lbl_804D58AA + 0x3E), (s16) (lbl_804D58A8 + 0x78), (s16) (lbl_804D58AA + 0x76), 0, 0.9375f, 0.46875f);
    fn_8002FC38();
    spC = *__ct__5ColorFUcUcUcUc(&sp8, 0xFFU, 0xFFU, 0xFFU, 0xFFU);
    fn_8002FBA4(4, &spC);
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001EB9C(void **arg_sp0) {
    s32 sp3C;
    s32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    s16 temp_r29;
    s16 temp_r30;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    M2C_STRUCT_COPY((s32) &sp34 + 4, (s32) (&lbl_800E2898 - 4) + 4, 0x20);
    temp_r30 = lbl_804D58A8 + 0xB;
    temp_r29 = lbl_804D58AA + 0xB;
    fn_8002FC08(2, lbl_804D58AA, lbl_804D58A8);
    temp_r4 = lbl_804D58A0 * 8;
    temp_f3 = *(&sp38 + temp_r4);
    temp_f2 = *(&sp3C + temp_r4);
    temp_f1 = 0.375f + temp_f3;
    sp28 = temp_f3;
    sp2C = temp_f2;
    sp30 = temp_f1;
    sp34 = 0.28125f + temp_f2;
    fn_8002FC3C(&sp28, temp_r30, temp_r29, (s16) (temp_r30 + 0x60), (s16) (temp_r29 + 0x48), 0, temp_f1, temp_f2, temp_f3);
    temp_f3_2 = 0.1875f + sp28;
    temp_f2_2 = 0.28125f + sp2C;
    temp_f1_2 = 0.1875f + temp_f3_2;
    sp18 = temp_f3_2;
    sp1C = temp_f2_2;
    sp20 = temp_f1_2;
    sp24 = 0.09375f + temp_f2_2;
    fn_8002FC3C(&sp18, (s16) (temp_r30 + 0x30), (s16) (temp_r29 + 0x48), (s16) (temp_r30 + 0x60), (s16) (temp_r29 + 0x60), 0, temp_f1_2, temp_f2_2, temp_f3_2, 0.1875f);
    fn_8002FC38();
    if ((s32) gKtieModeConfig[1] != -1) {
        temp_r0 = (s32) gKtieModeConfig[1] * 8;
        temp_f3_3 = *(&sp38 + temp_r0);
        temp_f2_3 = 0.28125f + *(&sp3C + temp_r0);
        sp8 = temp_f3_3;
        temp_f1_3 = 0.09375f + temp_f3_3;
        spC = temp_f2_3;
        sp10 = temp_f1_3;
        sp14 = 0.09375f + temp_f2_3;
        fn_8002FC08(1, (s16) &sp38, (bitwise s16) temp_f1_3, temp_f2_3, temp_f3_3);
        fn_8002FC3C(&sp8, temp_r30, (s16) (temp_r29 + 0x48), (s16) (temp_r30 + 0x18), (s16) (temp_r29 + 0x60), 0);
        fn_8002FC38();
    }
    if ((s32) gKtieModeConfig[2] != -1) {
        temp_r0_2 = (s32) gKtieModeConfig[2] * 8;
        temp_f3_4 = *(&sp38 + temp_r0_2);
        temp_f2_4 = 0.28125f + *(&sp3C + temp_r0_2);
        sp8 = temp_f3_4;
        temp_f1_4 = 0.09375f + temp_f3_4;
        spC = temp_f2_4;
        sp10 = temp_f1_4;
        sp14 = 0.09375f + temp_f2_4;
        fn_8002FC08(1, (s16) &sp38, (bitwise s16) temp_f1_4, temp_f2_4, temp_f3_4);
        fn_8002FC3C(&sp8, (s16) (temp_r30 + 0x18), (s16) (temp_r29 + 0x48), (s16) (temp_r30 + 0x30), (s16) (temp_r29 + 0x60), 0);
        fn_8002FC38();
    }
}
#endif
void fn_8001EDC8(void* ctx) {
    KTexRect uv = lbl_800E28B8;
    s16 y;
    s16 x;
    fn_8001EEE4(ctx, &x, &y);
    x += fn_8001EEBC() + lbl_804D58A8;
    y += fn_8001EED0() + lbl_804D58AA;
    fn_8002F108();
    fn_8002FBA4(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    fn_8002FC08(1);
    fn_8002FC3C(&uv, x, y, x + 0x20, y + 0x20, 0);
    fn_8002FC38();
}
s16 fn_8001EEBC(void) {
    return lbl_804D7640 * lbl_804D763E;
}
s16 fn_8001EED0(void) {
    return lbl_804D7642 * lbl_804D763E;
}
void fn_8001EEE4(void* ctx, s16* x, s16* y) {
    u8 corner = 0;
    if (gKtieCol == 3 && gKtieRow == 3) {
        corner = 1;
    }
    if (corner) {
        *x = 0x51;
        *y = 0x50;
        return;
    }
    corner = 0;
    if (gKtieCol == 0 && gKtieRow == 3) {
        corner = 1;
    }
    if (corner) {
        *x = 5;
        *y = 0x50;
        return;
    }
    if (gKtieCol == 4) {
        *x = gKtieCol * 0x18 + 0xF;
    } else {
        *x = gKtieCol * 0x18 + 7;
    }
    *y = gKtieRow * 0x18 + 7;
}
void fn_8001EF98(void* ctx, s16* x, s16* y) {
    fn_8001FC88(ctx, x, y);
    *y -= lbl_804D58AA - lbl_804D7634 * 0x18;
    *x -= lbl_804D58A8 - lbl_804D7635 * 0x18;
}
void fn_8001F010(void* ctx, s16* x, s16* y) {
    if (lbl_804D7638) {
        fn_8001EF98(ctx, x, y);
    } else {
        fn_8001EEE4(ctx, x, y);
    }
}
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001F044(void **arg0) {
    s32 sp20;
    s16 *sp1C;
    s32 sp18;
    f32 sp14;
    s32 sp10;
    Color spC;
    s16 spA;
    s16 sp8;
    s16 temp_r0;
    s16 temp_r4;
    s16 temp_r5;
    s16 temp_r6;

    sp14 = lbl_800E28C8.unk0;
    sp18 = lbl_800E28C8.unk4;
    sp1C = lbl_800E28C8.unk8;
    sp20 = lbl_800E28C8.unkC;
    fn_8001FC88(&spA, &sp8, lbl_800E28C8.unk8, lbl_800E28C8.unk4, lbl_800E28C8.unk0, &lbl_800E28C8);
    temp_r6 = sp8;
    temp_r4 = spA;
    temp_r5 = temp_r6 + ((s8) lbl_804D7634 * 0x18);
    sp8 = temp_r5;
    temp_r0 = temp_r4 + ((s8) lbl_804D7635 * 0x18);
    spA = temp_r0;
    spA = temp_r0 + fn_8001EEBC(arg0, temp_r4, temp_r5, temp_r6);
    sp8 += fn_8001EED0(arg0);
    fn_8002F108();
    sp10 = *__ct__5ColorFUcUcUcUc(&spC, 0xFFU, 0xFFU, 0xFFU, 0xFFU);
    fn_8002FBA4(4, &sp10);
    fn_8002FC08(1);
    fn_8002FC3C(&sp14, spA, sp8, (s16) (spA + 0x20), (s16) (sp8 + 0x20), 0);
    fn_8002FC38();
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001F158(s16 *arg0, s32 arg_sp0) {
    f32 sp1C;
    s32 sp18;
    f32 sp14;
    s32 *sp10;
    s32 spC;
    s16 spA;
    s16 sp8;
    s16 temp_r0;
    s16 temp_r27;
    s16 temp_r29;
    s16 temp_r5;
    s32 temp_r28;
    s32 temp_r3;
    s32 var_r26;
    s32 var_r29;
    s32 var_r30;
    s32 var_r30_2;

    temp_r28 = fn_8001E634();
    fn_8002F108();
    spC = lbl_804D7664;
    fn_8002FBA4(4, &spC);
    sp10 = lbl_800E28D8.unk0;
    sp14 = lbl_800E28D8.unk4;
    sp18 = lbl_800E28D8.unk8;
    sp1C = lbl_800E28D8.unkC;
    fn_8001FC88(arg0, &spA, &sp8, lbl_800E28D8.unk8, lbl_800E28D8.unk4, lbl_800E28D8.unk0, &lbl_800E28D8);
    fn_8002FC08(temp_r28);
    var_r29 = 0;
    var_r30 = 0;
loop_5:
    if (var_r29 < temp_r28) {
        temp_r5 = sp8 + var_r30;
        if (var_r29 == 0) {
            sp14 = 0.25f;
            sp1C = 0.375f;
        } else {
            sp14 = 0.375f;
            sp1C = 0.5f;
        }
        fn_8002FC3C((f32 *) &sp10, spA, temp_r5, (s16) (spA + 0x20), (s16) (temp_r5 + 0x20), 0);
        var_r29 += 1;
        var_r30 += 0x18;
        goto loop_5;
    }
    fn_8002FC38();
    (*arg0)->unkC(arg0, gKtieCol, gKtieRow, lbl_804D7634);
    temp_r3 = fn_8001C40C();
    if (temp_r3 > 1) {
        sp14 = 0.25f;
        sp1C = 0.375f;
        fn_8002FC08(temp_r3 - 1, 0x3E800000);
        var_r26 = 1;
        var_r30_2 = 0x18;
        temp_r27 = sp8 + ((s8) lbl_804D7634 * 0x18);
        temp_r29 = temp_r27 + 0x20;
loop_9:
        if (var_r26 < temp_r3) {
            temp_r0 = spA + var_r30_2;
            fn_8002FC3C((f32 *) &sp10, temp_r0, temp_r27, (s16) (temp_r0 + 0x20), temp_r29, 0);
            var_r26 += 1;
            var_r30_2 += 0x18;
            goto loop_9;
        }
        fn_8002FC38();
    }
    fn_8001F044((void **) arg0);
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001F310(void **arg0, s32 arg_sp0) {
    f32 sp3C;
    s32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    s32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    s32 sp18;
    f32 sp14;
    f32 sp10;
    s32 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r6;
    s32 var_r29;

    temp_r30 = fn_8001E634(&lbl_800E2888);
    (*arg0)->unk1C(arg0);
    temp_r31 = fn_8002D8B0();
    sp30 = lbl_800E2888.unk60;
    sp34 = lbl_800E2888.unk64;
    sp38 = lbl_800E2888.unk68;
    sp3C = lbl_800E2888.unk6C;
    sp20 = lbl_800E2888.unk70;
    sp24 = lbl_800E2888.unk74;
    sp28 = lbl_800E2888.unk78;
    sp2C = lbl_800E2888.unk7C;
    sp10 = lbl_800E2888.unk80;
    sp14 = lbl_800E2888.unk84;
    sp18 = lbl_800E2888.unk88;
    sp1C = lbl_800E2888.unk8C;
    fn_8002F108((s16) lbl_800E2888.unk88, lbl_800E2888.unk84, lbl_800E2888.unk80, lbl_800E2888.unk7C, lbl_800E2888.unk78, lbl_800E2888.unk74, lbl_800E2888.unk70, lbl_800E2888.unk6C);
    spC = lbl_804D7664;
    fn_8002FBA4(4, &spC);
    fn_8002FC08(temp_r30 * 3);
    fn_8001FD24(arg0, &spA, &sp8);
    var_r29 = 0;
loop_4:
    if (var_r29 < temp_r30) {
        fn_8002FC3C(&sp30, spA, sp8, (s16) (spA + 0xF), (s16) (sp8 + 0x20), 0);
        fn_8002FC3C(&sp20, (s16) (spA + 0xF), sp8, (s16) ((temp_r31 + spA) - 7), (s16) (sp8 + 0x20), 0);
        temp_r6 = temp_r31 + spA;
        fn_8002FC3C(&sp10, (s16) (temp_r6 - 7), sp8, (s16) (temp_r6 + 8), (s16) (sp8 + 0x20), 0);
        if (var_r29 == 0) {
            sp14 = 0.375f;
            sp24 = 0.375f;
            sp34 = 0.375f;
            sp1C = 0.5f;
            sp2C = 0.5f;
            sp3C = 0.5f;
        }
        var_r29 += 1;
        sp8 += 0x18;
        goto loop_4;
    }
    fn_8002FC38();
    fn_8001F4D4(arg0);
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001F4D4(void **arg0, s32 arg_sp0) {
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    f32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    f32 sp14;
    s32 sp10;
    Color spC;
    s16 spA;
    s16 sp8;
    s16 temp_r0;
    s16 temp_r4;
    s16 temp_r5;
    s16 temp_r6;
    s32 temp_r31;
    s32 temp_r6_2;

    sp34 = lbl_800E2888.unk90;
    sp38 = lbl_800E2888.unk94;
    sp3C = lbl_800E2888.unk98;
    sp40 = lbl_800E2888.unk9C;
    sp24 = lbl_800E2888.unkA0;
    sp28 = lbl_800E2888.unkA4;
    sp2C = lbl_800E2888.unkA8;
    sp30 = lbl_800E2888.unkAC;
    sp14 = lbl_800E2888.unkB0;
    sp18 = lbl_800E2888.unkB4;
    sp1C = lbl_800E2888.unkB8;
    sp20 = lbl_800E2888.unkBC;
    (*arg0)->unk1C(lbl_800E2888.unkB8, lbl_800E2888.unkB4, lbl_800E2888.unkB0, lbl_800E2888.unkAC, lbl_800E2888.unkA8, lbl_800E2888.unkA4, lbl_800E2888.unkA0);
    temp_r31 = fn_8002D8B0();
    fn_8001FD24(arg0, &spA, &sp8);
    temp_r6 = sp8;
    temp_r4 = spA;
    temp_r5 = temp_r6 + ((s8) lbl_804D7634 * 0x18);
    sp8 = temp_r5;
    temp_r0 = temp_r4 + ((s8) lbl_804D7635 * 0x18);
    spA = temp_r0;
    spA = temp_r0 + fn_8001EEBC(arg0, temp_r4, temp_r5, temp_r6);
    sp8 += fn_8001EED0(arg0);
    fn_8002F108();
    sp10 = *__ct__5ColorFUcUcUcUc(&spC, 0xFFU, 0xFFU, 0xFFU, 0xFFU);
    fn_8002FBA4(4, &sp10);
    fn_8002FC08(3);
    fn_8002FC3C(&sp34, spA, sp8, (s16) (spA + 0xF), (s16) (sp8 + 0x20), 0);
    fn_8002FC3C(&sp24, (s16) (spA + 0xF), sp8, (s16) ((temp_r31 + spA) - 7), (s16) (sp8 + 0x20), 0);
    temp_r6_2 = temp_r31 + spA;
    fn_8002FC3C(&sp14, (s16) (temp_r6_2 - 7), sp8, (s16) (temp_r6_2 + 8), (s16) (sp8 + 0x20), 0);
    fn_8002FC38();
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001F6AC(void **arg_sp0) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    s32 sp8;
    s16 temp_r25;
    s16 temp_r27;
    s16 temp_r28;
    s16 temp_r29;
    s16 temp_r30;
    s16 temp_r31;
    s16 var_r27;
    s16 var_r28;
    s32 var_r25;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r29;

    fn_8002F108();
    sp8 = lbl_804D7664;
    fn_8002FBA4(4, &sp8);
    temp_r28 = lbl_804D58A8;
    var_r27 = lbl_804D58AA;
    if ((s32) gKtieCol == 4) {
        var_r27 += (s8) gKtieRow * 0x18;
    }
    temp_r31 = temp_r28 + 0xAF;
    temp_r30 = temp_r28 + 0x87;
    temp_r29 = temp_r28 + 0x8F;
    var_r26 = 0;
    var_r25 = 0;
    spC = lbl_800E2948.unk0;
    sp10 = lbl_800E2948.unk4;
    sp14 = lbl_800E2948.unk8;
    sp18 = lbl_800E2948.unkC;
loop_3:
    if ((u16) *(&lbl_804D7658 + var_r25) != 0) {
        fn_8002FC08(1);
        if (var_r26 == 0) {
            fn_8002FC3C(&spC, temp_r30, (s16) (var_r27 + 3), temp_r31, (s16) (var_r27 + 0x2B), 0);
            var_r27 += 0x1B;
            sp14 = 0.875f;
            sp10 = 0.6875f;
            sp18 = 0.8125f;
        } else {
            fn_8002FC3C(&spC, temp_r29, (s16) (var_r27 + 3), temp_r31, (s16) (var_r27 + 0x23), 0);
            var_r27 += 0x18;
        }
        fn_8002FC38();
        var_r26 += 1;
        var_r25 += 2;
        if (var_r26 < 4) {
            goto loop_3;
        }
    }
    temp_r25 = temp_r28 + 0x90;
    temp_r27 = temp_r28 + 0x70;
    var_r29 = 0;
    var_r26_2 = 0;
    spC = 0.75f;
    var_r28 = lbl_804D58AA;
    sp10 = 0.25f;
    sp14 = 0.875f;
    sp18 = 0.40625f;
loop_9:
    if ((u16) *(&lbl_804D7650 + var_r26_2) != 0) {
        fn_8002FC08(1);
        if (var_r29 == 0) {
            fn_8002FC3C(&spC, temp_r27, (s16) (var_r28 + 3), temp_r25, (s16) (var_r28 + 0x2B), 0);
            var_r28 += 0x1B;
            sp10 = 0.40625f;
            sp18 = 0.53125f;
        } else {
            fn_8002FC3C(&spC, temp_r27, (s16) (var_r28 + 3), temp_r25, (s16) (var_r28 + 0x23), 0);
            var_r28 += 0x18;
        }
        fn_8002FC38();
        var_r29 += 1;
        var_r26_2 += 2;
        if (var_r29 < 4) {
            goto loop_9;
        }
    }
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001F8D0(s16 *arg0, s32 arg_sp0) {
    s32 sp18;
    Color sp14;
    s32 sp10;
    s16 spC;
    s16 spA;
    u16 sp8;
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r3;
    s32 var_r29_2;
    s32 var_r31;
    s32 var_r31_2;
    s8 var_r29;

    temp_r30 = fn_8001E634();
    fn_8002FFD4();
    fn_8002E0D4(1);
    temp_r0 = *__ct__5ColorFUcUcUcUc(&sp14, 0U, 0U, 0U, 0xFFU);
    sp18 = temp_r0;
    sp10 = temp_r0;
    GXSetChanMatColor(4, &sp10);
    fn_8001FC88(arg0, &spC, &spA);
    var_r29 = 0;
    var_r31 = 0;
    spC += 4;
    spA += 4;
loop_2:
    if (var_r29 < temp_r30) {
        fn_8002D59C(spC, (s16) (spA + var_r31), 0, (*arg0)->unkC(arg0, gKtieCol, gKtieRow, var_r29));
        var_r29 += 1;
        var_r31 += 0x18;
        goto loop_2;
    }
    sp8 = (*arg0)->unkC(arg0, gKtieCol, gKtieRow, (s8) lbl_804D7634);
    temp_r3 = fn_8001C40C();
    if (temp_r3 > 1) {
        var_r29_2 = 1;
        var_r31_2 = 0x18;
loop_6:
        if (var_r29_2 < temp_r3) {
            fn_8001C2A8(&sp8);
            fn_8002D59C((s16) (spC + var_r31_2), (s16) (spA + ((s8) lbl_804D7634 * 0x18)), 0, sp8);
            var_r29_2 += 1;
            var_r31_2 += 0x18;
            goto loop_6;
        }
    }
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001FA4C(void **arg0, s32 arg_sp0) {
    s32 sp14;
    Color sp10;
    s32 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r0;
    s32 temp_r31;
    s8 var_r30;

    temp_r31 = fn_8001E634();
    (*arg0)->unk1C(arg0);
    fn_8002FFD4();
    fn_8002E0D4(1);
    temp_r0 = *__ct__5ColorFUcUcUcUc(&sp10, 0U, 0U, 0U, 0xFFU);
    sp14 = temp_r0;
    spC = temp_r0;
    GXSetChanMatColor(4, &spC);
    fn_8001FD24(arg0, &spA, &sp8);
    var_r30 = 0;
    spA += 4;
    sp8 += 4;
loop_2:
    if (var_r30 < temp_r31) {
        fn_8002D9D8(spA, sp8, 0, (*arg0)->unk14(arg0, gKtieCol, gKtieRow, var_r30));
        var_r30 += 1;
        sp8 += 0x18;
        goto loop_2;
    }
}
#endif
#if 0 // NONMATCHING: m2c draft does not compile
void fn_8001FB54(void **arg_sp0) {
    s32 sp10;
    Color spC;
    s32 sp8;
    s16 temp_r28;
    s16 temp_r29;
    s16 var_r28;
    s16 var_r29;
    s32 temp_r0;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r31;
    s32 var_r31_2;

    fn_8002FFD4();
    fn_8002E0D4(1);
    temp_r0 = *__ct__5ColorFUcUcUcUc(&spC, 0U, 0U, 0U, 0xFFU);
    sp10 = temp_r0;
    sp8 = temp_r0;
    GXSetChanMatColor(4, &sp8);
    temp_r28 = lbl_804D58A8 + 0x92;
    var_r29 = lbl_804D58AA + 0xB;
    if ((s8) gKtieCol == 4) {
        var_r29 += (s8) gKtieRow * 0x18;
    }
    var_r27 = 0;
    var_r31 = 0;
loop_3:
    if ((u16) *(&lbl_804D7658 + var_r31) != 0) {
        fn_8002D59C(temp_r28, var_r29, 0);
        var_r27 += 1;
        var_r31 += 2;
        var_r29 += 0x18;
        if (var_r27 < 4) {
            goto loop_3;
        }
    }
    var_r27_2 = 0;
    var_r31_2 = 0;
    temp_r29 = lbl_804D58A8 + 0x74;
    var_r28 = lbl_804D58AA + 0xB;
loop_6:
    if ((u16) *(&lbl_804D7650 + var_r31_2) != 0) {
        fn_8002D59C(temp_r29, var_r28, 0);
        var_r27_2 += 1;
        var_r31_2 += 2;
        var_r28 += 0x18;
        if (var_r27_2 < 4) {
            goto loop_6;
        }
    }
}
#endif
void fn_8001FC88(void* ctx, s16* x, s16* y) {
    s16 px = gKtieCol * 0x18 + lbl_804D58A8 + 7;
    s16 py = gKtieRow * 0x18 + lbl_804D58AA + 7;
    s16 h = (fn_8001E634((KtieEditor*)ctx) - 1) * 0x18 + 0x20;
    if (py + h > 0x1B8) {
        py = 0x1B8 - h;
    }
    *x = px;
    *y = py;
}
void fn_8001FD24(void* ctx, s16* x, s16* y) {
    s16 px = gKtieCol * 0x18 + lbl_804D58A8 + 7;
    s16 py = gKtieRow * 0x18 + lbl_804D58AA + 7;
    int len = fn_8001E634((KtieEditor*)ctx);
    s16 w = fn_8002D8B0(((KtieEditor*)ctx)->GetReelWidth()) + 8;
    s16 h = (len - 1) * 0x18 + 0x20;
    if (px + w > 0x280) {
        px = 0x280 - w;
    }
    if (py + h > 0x1B8) {
        py = 0x1B8 - h;
    }
    *x = px;
    *y = py;
}
void fn_8001FDFC(void* ctx, u16 c) {
    u16 buf[2] = {c, 0};
    if (lbl_804D7618) {
        lbl_804D7618(buf);
    }
}
void fn_8001FE3C(int a, u16* text) {
    if (lbl_804D7618) {
        lbl_804D7618(text);
    }
}
void fn_8001FE70(void) {
    s8 sx = fn_80022DE0(lbl_804D58B4) ? lbl_8030A138[lbl_804D58B4[0] * 0x28 + 4] : 0;
    s16 x = lbl_804D58A8 + (s16)(sx / 16);
    s8 sy = fn_80022DE0(lbl_804D58B4) ? lbl_8030A138[lbl_804D58B4[0] * 0x28 + 5] : 0;
    s16 y = lbl_804D58AA - (s16)(sy / 16);
    if (x < 0x20) {
        x = 0x20;
    } else if (x > 0x1C0) {
        x = 0x1C0;
    }
    if (y < 0x20) {
        y = 0x20;
    } else if (y > 0x140) {
        y = 0x140;
    }
    if (lbl_804D58A8 != x || lbl_804D58AA != y) {
        lbl_804D7639 = 0;
    }
    lbl_804D58A8 = x;
    lbl_804D58AA = y;
}
void fn_8001FF90(void* ctx) {
    fn_8001FFB8(ctx, lbl_804D763A, lbl_804D763C);
}
void fn_8001FFB8(void* ctx, s16 x, s16 y) {
    s16 cy;
    s16 cx;
    lbl_804D763E = 3;
    fn_8001F010(ctx, &cx, &cy);
    s16 dy = y - cy;
    lbl_804D7640 = x - cx;
    lbl_804D7642 = dy;
    if (dy > 0x61 || dy < -0x61) {
        f32 scale = 97.0f / (dy < 0 ? -dy : dy);
        lbl_804D7640 = lbl_804D7640 * scale;
        lbl_804D7642 = lbl_804D7642 * scale;
    }
    lbl_804D7640 = lbl_804D7640 / 3;
    lbl_804D7642 = lbl_804D7642 / 3;
}
void fn_800200D4(u8* dst, int size, u16* src) {
    if (dst == 0) {
        while (true) {
        }
    }
    if (src == 0) {
        while (true) {
        }
    }
    if (size <= 0) {
        while (true) {
        }
    }
    u8* p = dst;
    int n = 0;
    u16 c;
    while ((c = *src++) != 0) {
        u16 h = fn_800201F8(c);
        u8 wide = 0;
        if ((h >= 0x81 && h <= 0x9F) || (h >= 0xE0 && h <= 0xEF) || h == 0xFD || h == 0xFE || h >= 0x100) {
            wide = 1;
        }
        if (wide) {
            if (n >= size - 1) {
                while (true) {
                }
            }
            n += 2;
            p[0] = h >> 8;
            p[1] = h;
            p += 2;
        } else {
            if (n >= size) {
                while (true) {
                }
            }
            *p = h;
            n++;
            p++;
        }
    }
    if (n >= size) {
        while (true) {
        }
    }
    dst[n] = 0;
}
struct HalfWidth {
    u16 mFull;
    s8 mHalf;
};
u16 fn_800201F8(u16 c) {
    if (c >= 0x824F && c <= 0x8259) {
        return c - 0x821F;
    }
    if (c >= 0x8260 && c <= 0x827A) {
        return c - 0x821F;
    }
    if (c >= 0x8281 && c <= 0x829B) {
        return c - 0x8220;
    }
    HalfWidth table[36] = {
        {0x8149, '!'}, {0x8168, '"'}, {0x8194, '#'}, {0x8190, '$'}, {0x8193, '%'}, {0x8195, '&'},
        {0x8166, '\''}, {0x8169, '('}, {0x816A, ')'}, {0x8196, '*'}, {0x817B, '+'}, {0x8143, ','},
        {0x817C, '-'}, {0x8144, '.'}, {0x815E, '/'}, {0x8146, ':'}, {0x8147, ';'}, {0x8183, '<'},
        {0x8181, '='}, {0x8184, '>'}, {0x8148, '?'}, {0x8197, '@'}, {0x816D, '['}, {0x818F, '\\'},
        {0x816E, ']'}, {0x814F, '^'}, {0x8151, '_'}, {0x8165, '`'}, {0x8140, ' '}, {0x8162, '|'},
        {0x8160, '~'}, {0x816F, '{'}, {0x8170, '}'}, {0x816D, '['}, {0x816E, ']'}, {0, 0},
    };
    for (int i = 0; i < 0x23; i++) {
        if (c == table[i].mFull) {
            return table[i].mHalf;
        }
    }
    return c;
}
void fn_800202E0(void) {
    fn_80029D18(0x12);
}
Color lbl_804D7664 = Color(0xFF, 0xC3, 0xAF, 0xFF);
}
