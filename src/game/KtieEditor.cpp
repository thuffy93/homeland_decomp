// The phone-keypad text entry (KtieEditor) of main.dol: the editor state
// (static), the input of text a reel at a time, its drawing, and the
// quick-chat words. See include/game/main/KtieEditor.h. The editor object
// lives in a 4-byte static slot (operator new). Placeholder names.
// The bit table before the unit's .rodata (lbl_800E2808) isn't part of it: the
// code's .rodata base is lbl_800E2888.
// MWCC merges a chain like
// c == 0x8149 || c == 0x8148 into a range check when c is a u16 read
// straight from memory; the original doesn't: its checks take a u32 and are
// passed a named u16 local (IsSentenceEnd in LearnKtieText and GetKtiePredictionContext).
// The pad table is a typed array (extern KPad lbl_8030A138[]): indexing a
// cast u8 array coloured the pad address's two registers the other way round.
// The 0xFD/0xFE checks stay two compares only through a bool-returning
// IsLeadByte (as in Font.cpp); an if that sets a u8 flag merges them into a
// range.
// FullWidthToHalfWidth returns int (the final return c zero-extends, the table's char
// only sign-extends). Loops that step a coordinate by 0x18 are written with
// i * 0x18: MWCC makes the induction variable itself (a hand-written dy/dx
// colours differently).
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
void RestartKtieIdleTimeout();
u16 ApplyKanaMark(u16 arg0, u16 arg1);
void DrawKtieWordCursor(void* ctx);
void PlayKtieErrorSound();
s32 ClearPadInput(u8 *);
s32 DrawCharCode(s16, s16, s32, u16);
s32 PutFontText(s16, s16, s32, const char*);
s32 SetFontBlendMode(s32);
s32 Setup2DColoredDepth();
struct KGXColor;
s32 DrawFilledRect(s16 x, s16 y, s32 z, s32 w, s32 h, const KGXColor* color); // a filled box
s32 SetupScreenFont();
// prototypes of the written functions (build/scratch/kproto.py)
void OpenKtieEditor(int maxLen, u8 port, s32 (*change)(u16*), s32 (*done)(s32), int kana, u8* text, int mode, int e);
int ResumeKtieEditor(u8* msg);
void CloseKtieEditorForPort(void);
void CloseKtieEditor(void);
void ClearSuspendedKtieEntry(u8* msg);
int SuspendKtieEditor(u8* msg);
void UpdateKtieEditor(void);
void SetKtieIdleTimeout(s16 a, u8 b, void (*cancel)());
void SetKtiePredictionEnabled(u8 on);
void DrawOpenKtieEditor(void);
const char* GetKtieText(void);
void NextKanaForm(u16* c);
void AdvanceKanaForm(u16* c, int n);
s32 KanaFormCount(u16 c);
u16 KanaMarkOf(u16 c);
u8 IsEmptyOrBlankKtieText(u8* s);
u8 IsKtieEntryBlank(void);
u8 IsAllFullWidthSpaces(u8* s);
void LearnKtieText(u16* s);
void CreateKtieModeEditor(void);
void SetKtieText(u8* text);
void AddKtiePhrase(u16* s);
u16* NextKtiePhrase(u16* p, u8* out);
void AddKtieCharScore(u16 c, u16 n);
void SeedKtiePhrases(void);
void UpdateKtieInput(void* ctx);
void FinishKtieEntry(void* ctx);
void UpdateKtieGridInput(void* ctx);
void MoveKtieGridCursor(void* ctx);
void UpdateKtieReelInput(void* ctx);
void PickKtieReelItem(void* ctx);
u8 AppendKtieChar(void* ctx, u16 c);
void EnterKtieChar(void* ctx, u16 c, u8 flag);
void EnterKtieString(void* ctx, u8* s, u8 flag);
void EnterKtieSpace(void* ctx);
void DeleteKtieLastChar(void* ctx);
void TrimKtieTrailingSpaces(void* ctx);
void FixKtiePredictionCursor(void* ctx);
void CycleKtieLastCharForm(void* ctx);
u16 GetKtieLastChar(void* ctx);
void SwitchKtieMode(void* ctx, int mode);
void ClampKtieReelSelection(void* ctx);
void SwitchToKtieNextMode(void* ctx);
void ClearKtieNextChars(void);
void ClearKtieFollowingChars(void);
void ClearKtieCharScores(void);
u16* GetKtiePredictionContext(void* ctx);
void ScoreKtieNextChars(void* ctx, u16* s);
int PickTopKtieChars(void* ctx, u16* out);
void UpdateKtiePredictions(void* ctx);
void PredictKtieNextChars(void* ctx);
void PredictKtieFollowingChars(void* ctx);
void OpenKtieReel(void* ctx);
void CloseKtieReel(void* ctx);
int GetKtieReelItemCount(KtieEditor* ed);
void DrawKtieEditor(void* ctx);
void DrawKtieFrame(void* ctx);
void DrawKtieModePanel(void* ctx);
void DrawKtieGridCursor(void* ctx);
s16 GetKtieCursorSlideX(void* ctx);
s16 GetKtieCursorSlideY(void* ctx);
void GetKtieGridCursorPos(void* ctx, s16* x, s16* y);
void GetKtieReelCursorPos(void* ctx, s16* x, s16* y);
void GetKtieCursorPos(void* ctx, s16* x, s16* y);
void DrawKtieReelCells(void* ctx);
void DrawKtieWordRows(void* ctx);
void DrawKtieColumnBacks(void* ctx);
void DrawKtieReelChars(void* ctx);
void DrawKtieReelWords(void* ctx);
void DrawKtieColumnChars(void* ctx);
void GetKtieReelPos(void* ctx, s16* x, s16* y);
void GetKtieWordListPos(void* ctx, s16* x, s16* y);
void NotifyKtieCharChange(void* ctx, u16 c);
void NotifyKtieTextChange(int a, u16* text);
void MoveKtieWindowWithStick(void);
void StartKtieCursorSlide(void* ctx);
void StartKtieCursorSlideFrom(void* ctx, s16 x, s16 y);
void KtieTextToHalfWidth(u8* dst, int size, u16* src);
int FullWidthToHalfWidth(u16 c);
void* __ct__16KtieEditorNumberFv(void* mem); // KtieEditorNumber (ktie_editor_digits.cpp)
void SetPadMode(int a, u8* pad);
void HoldPadFocus(u8* pad);
void ReleasePadFocus(u8* pad);
u8 IsPadUsable(u8* pad);
void PlaySystemSound(int sound);
int FullWidthCharsWidth(int n);
void Setup2DTexturedTinted(void);
void SetTexQuadColorAlphaBlend(int a, Color color);
void BeginQuads2D(int a);
void EndPrims2D(void);
void EmitTexQuadS16(const KTexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void SetScreenProjection(void);
extern u8 lbl_804D7610[4]; // the editor's storage
extern KHira* lbl_804D7614;
extern s16 lbl_804D7636;
extern u16 lbl_80304B4C[];
extern int lbl_804D7620;
extern s32 (*lbl_804D7618)(u16*);
extern s32 (*lbl_804D761C)(s32);
// One pad's state in main.dol's table (0x28 bytes each).
struct KPad {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u8 mSubStickX;
    /* 0x05 */ u8 mSubStickY;
    /* 0x06 */ u8 unk6[0xA];
    /* 0x10 */ u32 mPressed;
    /* 0x14 */ u32 mRepeat; // pressed, with key repeat
    /* 0x18 */ u8 unk18[0x10];
};
extern KPad lbl_8030A138[];
// The screen layers (fades.cpp's ScreenLayer[4]); only layer 0's type is read here.
struct KScreenLayer { int mType; u8 mRest[0x2C - 4]; };
extern KScreenLayer lbl_804605AC[4];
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
extern s32 lbl_804D764C;
extern u16 lbl_804D7650[4];
extern u16 lbl_804D7658[4];
extern s8 lbl_804D7660;
extern s8 lbl_804D7661;
// A colour held as one word (copied from a Color with a word copy).
struct KColorWord {
    u8 r, g, b, a;
    KColorWord(const Color& c) { *(u32*)this = *(const u32*)&c; }
};
extern KColorWord lbl_804D7664;
#define sTextColor (*(Color*)&lbl_804D7664)
extern s16 lbl_804D7CDC;
extern s16 lbl_804D7CE6;
extern s32 lbl_804DA768;
extern KVt __vt__10KtieEditor;
extern s32 lbl_80304B40;
extern u16 lbl_80304D50[0x2710];
extern u16 lbl_80309B70[300];
extern u8 lbl_80309DC8[0x208];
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
struct KUV {
    f32 u, v;
};
struct KUVTable {
    KUV e[4];
};
struct KGXColor {
    u8 r, g, b, a;
};
void GXSetChanMatColor(int chan, KGXColor color);
s32 ReadU16s__9mpsStreamFPUsUl(mpsStream *self, u16 *arg0, u32 arg1);
s32 ReadU32__9mpsStreamFPUl(mpsStream *self, u32 *arg0);
s32 WriteData__9mpsStreamFPvUl(mpsStream *self, void *arg0, u32 arg1);
s32 WriteU32__9mpsStreamFUl(mpsStream *self, u32 arg0);
s32 memcpy(void *, u8 *, s32);
s32 strcpy(u8 *, u8 *);
u32 strlen(u8 *);



// The words the text prediction starts out with. The US version's are longer
// than their text (they replaced Japanese ones).
const char* lbl_800F7D98[0xAF] = {
    "Give up?", "あげて", "あげよう", "Is it right?", "あはは", "Thank you.", "No\0\0",
    "All right.", "Is it okay?\0\0\0\0\0", "いきかえらせて", "いきたい", "いきてる",
    "Revive me!\0\0", "いきます", "いこう", "いってくる", "いませんか？", "うってくる", "うんがわるい", "Money",
    "おつかれさまで", "おなじく", "おねがい", "おもいます", "おもしろい", "おわった", "おわりました", "かいふく", "かいもの",
    "かしこさ", "かせいだ", "かせぐ", "かってくる", "かなしばり", "かみさまパウ", "かみわざ", "がほしいです", "がんばって",
    "がんばれ～", "きめましょう", "ください", "くちふうじ", "けいけんち", "Attack\0\0", "ここで", "こっちには",
    "こもの", "Hello\0\0\0", "こんらん", "ごめんなさい", "さいかい", "さいだん", "さげて", "さんせい", "しにそう",
    "しました", "しゅうりょう", "しんだ", "じっとしてて", "じゅもん", "じゅんばん", "じょうたい", "じょうほう", "すいません",
    "すばやさ", "すばらしい", "せかい", "せきあけます", "せんとう", "Equip", "そっちは", "たいじょう", "たおします",
    "たからばこ", "たすけて～", "たすけます", "たりない", "だれか", "だれも", "ちから", "ちゅうだん", "ちょっとだけ",
    "ってなに？", "つきました", "てきます", "てつなぎちょう", "てぶれ", "てました", "できる？", "でした", "でしょう",
    "ですか？", "ではでは", "とうめい", "どうする？", "どこいく？", "どこでも", "どこに", "どんそく", "なげます", "なぜ？",
    "なにが？", "なにを？", "にゅうじょう", "はなれて", "はやくはやく", "はんしゃ", "はんたい", "ばいかけや", "ばっちり",
    "ひだりうえ", "ひだりした", "ひどい", "トイレ", "びっくりした", "Block\0\0\0", "ましょう", "ませんか？",
    "またこんどね", "まちがえた", "まってます", "まもの", "みぎうえ", "みぎした", "みんな", "むずかしい", "もういちど",
    "もうだいじょうぶ", "もうどく", "もってない", "もってます", "もどる", "やったー", "やばいかも", "やめてください",
    "Respawn\0", "やりますか？", "ゆっくり", "よろしくおねがいします", "らくしょう", "りょうかい", "History",
    "わーい", "りません", "りました", "わかり", "わすれてた", "アクセサリー", "アプリカント", "イベント", "イルミナ", "ウル",
    "エルドローラ", "オーケー", "カネル", "キロ", "クエスターパーク", "クリアー", "クローツ", "トビット", "ナイス",
    "バイバイ", "バッヂ", "バルク", "パーク", "パウぎれ", "パルマーラ", "ペンダント", "マスコット", "かみさまパウ",
    "モンスター", "ラッキー", "レベルアップ", "ワッチ", "ワハハハハ",
};
// Each kana key's characters in turn: 0xFFFF, then the cycle.
u16 lbl_800F8054[0x158] = {
    0xFFFF, 0x82A0, 0x829F, 0x82A0, 0xFFFF, 0x82A2, 0x82A1, 0x82A2, 0xFFFF, 0x82A4, 0x82A3, 0x82A4,
    0xFFFF, 0x82A6, 0x82A5, 0x82A6, 0xFFFF, 0x82A8, 0x82A7, 0x82A8, 0xFFFF, 0x82A9, 0x82AA, 0x82A9,
    0xFFFF, 0x82AB, 0x82AC, 0x82AB, 0xFFFF, 0x82AD, 0x82AE, 0x82AD, 0xFFFF, 0x82AF, 0x82B0, 0x82AF,
    0xFFFF, 0x82B1, 0x82B2, 0x82B1, 0xFFFF, 0x82B3, 0x82B4, 0x82B3, 0xFFFF, 0x82B5, 0x82B6, 0x82B5,
    0xFFFF, 0x82B7, 0x82B8, 0x82B7, 0xFFFF, 0x82B9, 0x82BA, 0x82B9, 0xFFFF, 0x82BB, 0x82BC, 0x82BB,
    0xFFFF, 0x82BD, 0x82BE, 0x82BD, 0xFFFF, 0x82BF, 0x82C0, 0x82BF, 0xFFFF, 0x82C2, 0x82C3, 0x82C1,
    0x82C2, 0xFFFF, 0x82C4, 0x82C5, 0x82C4, 0xFFFF, 0x82C6, 0x82C7, 0x82C6, 0xFFFF, 0x82CD, 0x82CE,
    0x82CF, 0x82CD, 0xFFFF, 0x82D0, 0x82D1, 0x82D2, 0x82D0, 0xFFFF, 0x82D3, 0x82D4, 0x82D5, 0x82D3,
    0xFFFF, 0x82D6, 0x82D7, 0x82D8, 0x82D6, 0xFFFF, 0x82D9, 0x82DA, 0x82DB, 0x82D9, 0xFFFF, 0x82E2,
    0x82E1, 0x82E2, 0xFFFF, 0x82E4, 0x82E3, 0x82E4, 0xFFFF, 0x82E6, 0x82E5, 0x82E6, 0xFFFF, 0x8341,
    0x8340, 0x8341, 0xFFFF, 0x8343, 0x8342, 0x8343, 0xFFFF, 0x8345, 0x8394, 0x8344, 0x8345, 0xFFFF,
    0x8347, 0x8346, 0x8347, 0xFFFF, 0x8349, 0x8348, 0x8349, 0xFFFF, 0x834A, 0x834B, 0x834A, 0xFFFF,
    0x834C, 0x834D, 0x834C, 0xFFFF, 0x834E, 0x834F, 0x834E, 0xFFFF, 0x8350, 0x8351, 0x8350, 0xFFFF,
    0x8352, 0x8353, 0x8352, 0xFFFF, 0x8354, 0x8355, 0x8354, 0xFFFF, 0x8356, 0x8357, 0x8356, 0xFFFF,
    0x8358, 0x8359, 0x8358, 0xFFFF, 0x835A, 0x835B, 0x835A, 0xFFFF, 0x835C, 0x835D, 0x835C, 0xFFFF,
    0x835E, 0x835F, 0x835E, 0xFFFF, 0x8360, 0x8361, 0x8360, 0xFFFF, 0x8363, 0x8364, 0x8362, 0x8363,
    0xFFFF, 0x8365, 0x8366, 0x8365, 0xFFFF, 0x8367, 0x8368, 0x8367, 0xFFFF, 0x836E, 0x836F, 0x8370,
    0x836E, 0xFFFF, 0x8371, 0x8372, 0x8373, 0x8371, 0xFFFF, 0x8374, 0x8375, 0x8376, 0x8374, 0xFFFF,
    0x8377, 0x8378, 0x8379, 0x8377, 0xFFFF, 0x837A, 0x837B, 0x837C, 0x837A, 0xFFFF, 0x8384, 0x8383,
    0x8384, 0xFFFF, 0x8386, 0x8385, 0x8386, 0xFFFF, 0x8388, 0x8387, 0x8388, 0xFFFF, 0x8260, 0x8281,
    0x8260, 0xFFFF, 0x8261, 0x8282, 0x8261, 0xFFFF, 0x8262, 0x8283, 0x8262, 0xFFFF, 0x8263, 0x8284,
    0x8263, 0xFFFF, 0x8264, 0x8285, 0x8264, 0xFFFF, 0x8265, 0x8286, 0x8265, 0xFFFF, 0x8266, 0x8287,
    0x8266, 0xFFFF, 0x8267, 0x8288, 0x8267, 0xFFFF, 0x8268, 0x8289, 0x8268, 0xFFFF, 0x8269, 0x828A,
    0x8269, 0xFFFF, 0x826A, 0x828B, 0x826A, 0xFFFF, 0x826B, 0x828C, 0x826B, 0xFFFF, 0x826C, 0x828D,
    0x826C, 0xFFFF, 0x826D, 0x828E, 0x826D, 0xFFFF, 0x826E, 0x828F, 0x826E, 0xFFFF, 0x826F, 0x8290,
    0x826F, 0xFFFF, 0x8270, 0x8291, 0x8270, 0xFFFF, 0x8271, 0x8292, 0x8271, 0xFFFF, 0x8272, 0x8293,
    0x8272, 0xFFFF, 0x8273, 0x8294, 0x8273, 0xFFFF, 0x8274, 0x8295, 0x8274, 0xFFFF, 0x8275, 0x8296,
    0x8275, 0xFFFF, 0x8276, 0x8297, 0x8276, 0xFFFF, 0x8277, 0x8298, 0x8277, 0xFFFF, 0x8278, 0x8299,
    0x8278, 0xFFFF, 0x8279, 0x829A, 0x8279, 0x8140, 0x0000, 0x0000
};
extern u16* const lbl_804D9458 = lbl_800F8054;
// The key the cursor starts on.
extern const s8 lbl_804D945C = 2;
extern const s8 lbl_804D945D = 1;
// Takes references: the original loads the two constants instead of folding them.
static inline void SetCursor(const s8& col, const s8& row) {
    gKtieCol = col;
    gKtieRow = row;
}
}
int gKtieModeConfig[3] = {-1, -1, -1};
extern "C" {
// The scores by number of characters matched.
s16 lbl_800F8310[6] = {0, 1, 5, 15, 45, 100};
}

#define sStorage lbl_804D7610
#define sEditor (*(KtieEditor**)&lbl_804D7614)

KtieEditor::KtieEditor() {
    sEditor = (KtieEditor*)sStorage;
    lbl_804D7618 = 0;
    lbl_804D761C = 0;
    SetKtieIdleTimeout(0, 0, 0);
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
    SetKtieIdleTimeout(0, 0U, NULL);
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
void OpenKtieEditor(int maxLen, u8 port, s32 (*change)(u16*), s32 (*done)(s32), int kana, u8* text, int mode, int e) {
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
        if (-1 == lbl_804D58A0 || !gKtieOptions[lbl_804D58A0]) {
            lbl_804D58A0 = 1;
        }
        break;
    case 1:
        gKtieOptions[1] = 1;
        gKtieOptions[2] = 1;
        gKtieOptions[3] = 0;
        if (-1 == lbl_804D58A0 || !gKtieOptions[lbl_804D58A0]) {
            lbl_804D58A0 = 1;
        }
        lbl_804D58B3 = 0;
        break;
    case 2:
        gKtieOptions[3] = 1;
        gKtieOptions[1] = 0;
        gKtieOptions[2] = 0;
        if (-1 == lbl_804D58A0 || !gKtieOptions[lbl_804D58A0]) {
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
    SetKtieIdleTimeout(0, 0, 0);
    if (maxLen <= 0 || maxLen > 0x100) {
        while (true) {
        }
    }
    lbl_804D7630 = maxLen;
    lbl_804D58B4[0] = port;
    *(int*)(lbl_804D58B4 + 4) = e;
    HoldPadFocus(lbl_804D58B4);
    SetKtieText(text);
    ClearKtieNextChars();
    ClearKtieFollowingChars();
    ClearKtieCharScores();
    lbl_804D7628 = 1;
    CreateKtieModeEditor();
    lbl_804D7618 = change;
    lbl_804D761C = done;
    if (lbl_804D58B3) {
        UpdateKtiePredictions(lbl_804D7614);
    }
}
int ResumeKtieEditor(u8* msg) {
    if (*(int*)(msg + 0x204) != -1) {
        OpenKtieEditor(*(int*)(msg + 0x214), msg[0x210], *(s32 (**)(u16*))(msg + 0x208), *(s32 (**)(s32))(msg + 0x20C),
                    *(int*)(msg + 0x218), 0, *(int*)(msg + 0x204), 3);
        EnterKtieString(lbl_804D7614, msg, 1);
        ClearSuspendedKtieEntry(msg);
        return 1;
    }
    return 0;
}
void CloseKtieEditorForPort(void) {
    CloseKtieEditor();
}
void CloseKtieEditor(void) {
    if (lbl_804D7628 != 0) {
        lbl_804D7628 = 0;
        ReleasePadFocus(lbl_804D58B4);
    }
}
void ClearSuspendedKtieEntry(u8* msg) {
    *(u16*)msg = 0;
    *(int*)(msg + 0x204) = -1;
    *(int*)(msg + 0x208) = 0;
    *(int*)(msg + 0x20C) = 0;
    msg[0x210] = 0;
    *(int*)(msg + 0x214) = 0;
    *(int*)(msg + 0x218) = 0;
}
int SuspendKtieEditor(u8* msg) {
    if (lbl_804D7628 == 1) {
        const char* text = GetKtieText();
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
        ReleasePadFocus(lbl_804D58B4);
        return 1;
    }
    return 0;
}
void ResetKtieHistory(void) {
    s32 var_ctr;
    s32 var_r3;

    for (var_r3 = 0; var_r3 < 0x2710; var_r3++) {
        lbl_80304D50[var_r3] = 0xFFFF;
    }
    lbl_804D764C = 0;
    gKtieKana = 0;
    lbl_804D58AC = 0x44;
    lbl_804D58A8 = 0x44;
    lbl_804D58AE = 0xA4;
    lbl_804D58AA = 0xA4;
}
void UpdateKtieEditor(void) {
    if (lbl_804D7614) {
        if (lbl_804D7628 == 1) {
            if (lbl_804D7644 > 0) {
                lbl_804D7644--;
            }
            if (lbl_804D763E > 0) {
                lbl_804D763E--;
            }
            GetKtieCursorPos(lbl_804D7614, &lbl_804D763A, &lbl_804D763C);
            UpdateKtieInput(lbl_804D7614);
            if (lbl_804D58B1) {
                MoveKtieWindowWithStick();
            }
        } else if (lbl_804D7628 == 2 || lbl_804D7628 == 3) {
            lbl_804D7628 = 0;
        }
    }
}
void SetKtieIdleTimeout(s16 a, u8 b, void (*cancel)()) {
    lbl_804D7646 = a;
    lbl_804D7648 = a;
    lbl_804D764A = b;
    lbl_804D7620 = (int)cancel;
}
void RestartKtieIdleTimeout(void) {
    if ((s8) lbl_804D764A == 0) {
        lbl_804D7648 = lbl_804D7646;
    }
}
void SetKtiePredictionEnabled(u8 on) {
    KHira* ed = lbl_804D7614;
    if (ed == 0) {
        while (true) {
        }
    }
    if (lbl_804D58B3 != on) {
        lbl_804D58B3 = on;
        if (lbl_804D58B3) {
            UpdateKtiePredictions(ed);
        } else {
            ClearKtieNextChars();
            ClearKtieFollowingChars();
            FixKtiePredictionCursor(lbl_804D7614);
        }
    }
}
void DrawOpenKtieEditor(void) {
    if (lbl_804D7614 && lbl_804D7628 == 1) {
        DrawKtieEditor(lbl_804D7614);
    }
}
const char* GetKtieText(void) {
    const char* text = (const char*)lbl_80304B4C;
    if (lbl_804D7628 == 0) {
        text = 0;
    }
    return text;
}
void NextKanaForm(u16* c) {
    u16 v = *c;
    for (u16* p = lbl_804D9458; *p != 0x8140; p++) {
        if (v == *p) {
            *c = p[1];
            return;
        }
    }
}
void AdvanceKanaForm(u16* c, int n) {
    for (int i = 0; i < n; i++) {
        NextKanaForm(c);
    }
}
// Katakana to hiragana (SJIS); other characters are returned as they are.
int KatakanaToHiragana(int c) {
    if ((u16)c >= 0x8340 && (u16)c <= 0x837E) {
        return c - 0xA1;
    }
    if ((u16)c >= 0x8380 && (u16)c <= 0x8393) {
        return c - 0xA2;
    }
    if ((u16)c == 0x8394) {
        return 0x82A4;
    }
    return c;
}
// A character with a mark applied (0x814A dakuten, 0x814B handakuten,
// 0x81A0 the plain form): the matching member of its group in the form
// table; the character itself if it has no such form.
u16 ApplyKanaMark(u16 c, u16 mark) {
    u16* p;
    u16* group = 0;
    for (p = lbl_804D9458; *p != 0x8140; p++) {
        if (*p == 0xFFFF) {
            group = p;
        } else if (c == *p) {
            switch (mark) {
            case 0x814A:
                return group[2];
            case 0x814B:
                return group[3];
            case 0x81A0:
                return group[1];
            }
            return c;
        }
    }
    return c;
}
// The number of forms of a character: its group in the form table (groups
// start with 0xFFFF, the table ends with 0x8140) less one; 1 if it has none.
s32 KanaFormCount(u16 c) {
    u16* p;
    u16* group = 0;
    for (p = lbl_804D9458; *p != 0x8140; p++) {
        if (*p == 0xFFFF) {
            group = p;
        }
        if (c == *p) {
            u16* q;
            int n = 0;
            for (q = group + 1; *q != 0xFFFF && *q != 0x8140; q++) {
                n++;
            }
            return n - 1;
        }
    }
    return 1;
}
// The mark a character carries (its position in its group of the form
// table): 0x81A0 plain, 0x814A dakuten, 0x814B handakuten.
u16 KanaMarkOf(u16 c) {
    u16* p;
    int k = 0;
    for (p = lbl_804D9458; *p != 0x8140; k++, p++) {
        if (*p == 0xFFFF) {
            k = 0;
        } else if (c == *p) {
            switch (k) {
            case 1:
                return 0x81A0;
            case 2:
                return 0x814A;
            case 3:
                return 0x814B;
            }
        }
    }
    return 0x81A0;
}
u8 IsEmptyOrBlankKtieText(u8* s) {
    if ((s8)*s == 0) {
        return 1;
    }
    return IsAllFullWidthSpaces(s) != 0;
}
u8 IsKtieEntryBlank(void) {
    return IsEmptyOrBlankKtieText((u8*)lbl_80304B4C);
}
u8 IsAllFullWidthSpaces(u8 *arg0) {
    u16 temp_r4;
    u8 *var_r3;

    var_r3 = arg0;
    if ((s8) *var_r3 == 0) {
        return 1U;
    }
loop_2:
    temp_r4 = *(u16*)var_r3;
    var_r3 += 2;
    if ((u8) temp_r4 != 0) {
        if (temp_r4 != 0x8140) {
            return 0U;
        }
        goto loop_2;
    }
    return 1U;
}
static inline u8 IsSentenceEnd(u32 c) {
    u8 end = 0;
    if (c == 0x8149 || c == 0x8148 || c == 0x8142) {
        end = 1;
    }
    return end;
}
void LearnKtieText(u16* s) {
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
    u16* p = s;
    u16 c;
    while (true) {
        c = *p++;
        if (!(c & 0xFF) || IsSentenceEnd(c)) {
            if (IsSentenceEnd(c)) {
                *out++ = c;
                do {
                    c = *p++;
                } while (IsSentenceEnd(c));
                p--;
            }
            if (out != sentence) {
                *out = 0;
                if (strlen((u8*)sentence) > 2) {
                    u16 second = sentence[1];
                    if (!IsSentenceEnd(second)) {
                        AddKtiePhrase(sentence);
                    }
                }
            }
            if (!(c & 0xFF)) {
                break;
            }
            out = sentence;
        } else {
            *out++ = c;
        }
    }
}
void ReadKtieHistory(mpsStream *arg0) {
    ReadU32__9mpsStreamFPUl(arg0, (u32*)&lbl_804D764C);
    ReadU16s__9mpsStreamFPUsUl(arg0, lbl_80304D50, 0x2710U);
}
void WriteKtieHistory(mpsStream *arg0) {
    WriteU32__9mpsStreamFUl(arg0, lbl_804D764C);
    WriteData__9mpsStreamFPvUl(arg0, lbl_80304D50, 0x4E20U);
}
void CreateKtieModeEditor(void) {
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
            __ct__16KtieEditorNumberFv(p);
        }
        break;
    }
    default:
        while (true) {
        }
    }
}
void SetKtieText(u8* text) {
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
// Whether c is a two-byte (shift-JIS) character code.
static inline bool IsLeadByte(u16 c) {
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE || c >= 0x100;
}
// Whether a word of n characters, its marker and its terminator don't fit in
// what is left of the word buffer. An inline because the original computes n
// before it loads the position, as for an argument.
static inline bool WordDoesNotFit(u32 n) {
    return lbl_804D764C + n + 2 >= 0x2710;
}
void AddKtiePhrase(u16* s) {
    if (WordDoesNotFit(strlen((u8*)s) / 2)) {
        lbl_804D764C = 0;
    }
    u16* p = &lbl_80304D50[lbl_804D764C];
    *p++ = 0xFFF0;
    lbl_804D764C++;
    u16* q = s;
    u16 c;
    while ((c = *q) & 0xFF00) {
        if (!IsLeadByte(c)) {
            while (true) {
            }
        }
        *p++ = *q++;
        if (++lbl_804D764C >= 0x2710) {
            while (true) {
            }
        }
    }
    *p = 0;
    lbl_804D764C++;
}
u16* NextKtiePhrase(u16* p, u8* out) {
    u16* end = lbl_80304D50 + 0x2710;
    u16 c;
    while ((c = *p) != 0xFFF0) {
        if (c == 0xFFFF) {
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
// One entry of the next-character scores: a character and its score.
struct KScore {
    u16 c;
    u16 score;
};

// Adds n to c's score (taking the first free entry if it has none; the
// score saturates at 0xFFFF).
void AddKtieCharScore(u16 c, u16 n) {
    KScore* scores = (KScore*)lbl_80309B70;
    for (int i = 0; i < 0x96; i++) {
        u16 v = scores[i].c;
        if (v == 0 || c == v) {
            u16* score = &((KScore*)lbl_80309B70)[i].score;
            u32 sum = n + *score;
            if (sum > 0xFFFF) {
                sum = 0xFFFF;
            }
            *score = sum;
            scores[i].c = c;
            return;
        }
    }
}
void SeedKtiePhrases(void) {
    for (int i = 0; i < 0xAF; i++) {
        AddKtiePhrase((u16*)lbl_800F7D98[i]);
    }
}
// Whether a screen layer type is in 4..5 (and so on: each level adds one
// type; the original nests them like this).
static inline u8 KLayerType4to5(int state) {
    u8 r = 1;
    if (!((u32)(state - 4) <= 1)) {
        r = 0;
    }
    return r;
}
static inline u8 KLayerType4to6(int state) {
    u8 r = 1;
    if (!KLayerType4to5(state) && state != 6) {
        r = 0;
    }
    return r;
}
static inline u8 KLayerType4to7(int state) {
    u8 r = 1;
    if (!KLayerType4to6(state) && state != 7) {
        r = 0;
    }
    return r;
}
static inline u8 KLayerType4to8(int state) {
    u8 r = 1;
    if (!KLayerType4to7(state) && state != 8) {
        r = 0;
    }
    return r;
}
void UpdateKtieInput(void* ctx) {
    if (IsPadUsable(lbl_804D58B4)) {
        if (!KLayerType4to8(lbl_804605AC[0].mType)) {
            SetPadMode(2, lbl_804D58B4);
            if (lbl_804D7638) {
                UpdateKtieReelInput(ctx);
            } else {
                UpdateKtieGridInput(ctx);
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
void FinishKtieEntry(void* ctx) {
    CloseKtieReel(ctx);
    if (IsKtieEntryBlank()) {
        lbl_804D7628 = 3;
        lbl_80304B4C[0] = 0;
    } else {
        lbl_804D7628 = 2;
        TrimKtieTrailingSpaces(ctx);
        if (lbl_804D58B2) {
            LearnKtieText(lbl_80304B4C);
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

// Whether the editor's pad has the button at bit (from the top) repeating.
static inline u8 KPadRepeat(int shift) {
    return IsPadUsable(lbl_804D58B4) ? (lbl_8030A138[lbl_804D58B4[0]].mRepeat >> shift) & 1 : 0;
}

// Whether the editor's pad's button at the given bit was just pressed.
static inline u8 KPadPressed(int shift) {
    return IsPadUsable(lbl_804D58B4) ? (lbl_8030A138[lbl_804D58B4[0]].mPressed >> shift) & 1 : 0;
}

// Whether the cursor is on the given cell.
static inline u8 KAt(s8 col, s8 row) {
    u8 at = 0;
    if (gKtieCol == col && gKtieRow == row) {
        at = 1;
    }
    return at;
}

// The input while entering text: A picks (the word list's word, the
// selected reel's character, or opens the reel), the corner cells switch
// mode or close, and the other buttons delete, change the character's
// form, switch mode or close; otherwise the D-pad moves the cursor.
void UpdateKtieGridInput(void* ctx) {
    if (KPadPressed(8)) {
        RestartKtieIdleTimeout();
        if (((KtieEditor*)ctx)->IsReady()) {
            PlayKtieErrorSound();
            return;
        }
        if (KAt(3, 3)) {
            PlaySystemSound(0x10);
            FinishKtieEntry(ctx);
            return;
        }
        if (KAt(0, 3)) {
            PlaySystemSound(0x10);
            SwitchKtieMode(ctx, gKtieModeConfig[1]);
            return;
        }
        if (KAt(1, 3)) {
            PlaySystemSound(0x10);
            SwitchKtieMode(ctx, gKtieModeConfig[2]);
            return;
        }
        if (gKtieCol == 4) {
            if (lbl_804D7644 == 0) {
                if (lbl_804D7636 < lbl_804D7630) {
                    if (lbl_804D7661 == 0) {
                        EnterKtieChar(ctx, lbl_804D7650[gKtieRow], 1);
                        SetCursor(lbl_804D945C, lbl_804D945D);
                        StartKtieCursorSlide(ctx);
                    } else {
                        EnterKtieChar(ctx, lbl_804D7650[gKtieRow], 1);
                    }
                    lbl_804D7644 = 3;
                    return;
                }
                PlayKtieErrorSound();
            }
        } else {
            lbl_804D7634 = 0;
            lbl_804D7635 = 0;
            switch (GetKtieReelItemCount((KtieEditor*)ctx)) {
            case 0:
                break;
            case 1:
                if (lbl_804D7644 == 0) {
                    if (lbl_804D7636 < lbl_804D7630) {
                        PickKtieReelItem(ctx);
                        lbl_804D7644 = 3;
                        return;
                    }
                    PlayKtieErrorSound();
                }
                break;
            default:
                if (lbl_804D7636 < lbl_804D7630) {
                    OpenKtieReel(ctx);
                    return;
                }
                PlayKtieErrorSound();
                break;
            }
        }
    } else if (KPadPressed(5)) {
        RestartKtieIdleTimeout();
        if (lbl_804D7644 == 0) {
            if (lbl_804D7636 < lbl_804D7630) {
                EnterKtieSpace(ctx);
                lbl_804D7644 = 3;
                return;
            }
            PlayKtieErrorSound();
        }
    } else if (KPadPressed(9)) {
        RestartKtieIdleTimeout();
        if (lbl_804D7644 == 0) {
            if (lbl_804D7636 == 0 && lbl_804D58B0) {
                PlaySystemSound(3);
                FinishKtieEntry(ctx);
                return;
            }
            DeleteKtieLastChar(ctx);
            lbl_804D7644 = 3;
        }
    } else if (KPadRepeat(9)) {
        RestartKtieIdleTimeout();
        DeleteKtieLastChar(ctx);
        lbl_804D7644 = 3;
    } else if (KPadPressed(10)) {
        RestartKtieIdleTimeout();
        if (lbl_804D7644 == 0) {
            if (lbl_804D7636 == 0 || KanaFormCount(lbl_80304B4C[lbl_804D7636 - 1]) < 2) {
                PlayKtieErrorSound();
            } else {
                CycleKtieLastCharForm(ctx);
                PlaySystemSound(0x10);
            }
            lbl_804D7644 = 3;
        }
    } else if (KPadPressed(6)) {
        RestartKtieIdleTimeout();
        SwitchKtieMode(ctx, gKtieModeConfig[0]);
        PlaySystemSound(0x10);
    } else if (KPadPressed(12)) {
        PlaySystemSound(0x10);
        RestartKtieIdleTimeout();
        FinishKtieEntry(ctx);
    } else {
        MoveKtieGridCursor(ctx);
    }
}
bool KtieEditor::IsReady() {
    return 0;
}
#if 0 // hand-written above
s32 IsReady__10KtieEditorFv(KEd *this) {
    return 0;
}
#endif
// Moves the cursor on the reel grid with the D-pad (column 4, the word list,
// only while it has words); the word list is refreshed on entering it or
// moving in it.
void MoveKtieGridCursor(void* ctx) {
    int col;
    int col0;
    int row;
    int row0;
    int lim;
    col0 = gKtieCol;
    row0 = gKtieRow;
    col = col0;
    row = row0;
    if (lbl_804D7660 > 0) {
        lim = 4;
    } else {
        lim = 3;
    }
    if (KPadRepeat(25)) {
        RestartKtieIdleTimeout();
        col++;
        if (col > lim) {
            col = lim;
        }
        if (col == 4 && col0 != 4) {
            row = 0;
        }
    } else if (KPadRepeat(24)) {
        RestartKtieIdleTimeout();
        if (--col < 0) {
            col = 0;
        }
    }
    lim = 3;
    if (col == 4) {
        lim = lbl_804D7660 - 1;
    }
    if (KPadRepeat(26)) {
        RestartKtieIdleTimeout();
        row++;
        if (row > lim) {
            row = lim;
        }
    } else if (KPadRepeat(27)) {
        RestartKtieIdleTimeout();
        if (--row < 0) {
            row = 0;
        }
    }
    gKtieCol = col;
    gKtieRow = row;
    if (gKtieCol != col0 || gKtieRow != row0) {
        lbl_804D7644 = 3;
        PlaySystemSound(4);
    }
    if (((col == 4 && (col0 != 4 || row != row0)) || (col != 4 && col0 == 4)) && lbl_804D58B3) {
        PredictKtieFollowingChars(ctx);
    }
}
// The input while a reel is open: A picks the character, the other buttons
// close the reel, delete or change the character's form, and the D-pad picks
// the character (up/down, wrapping) and its alternative (left/right).
void UpdateKtieReelInput(void* ctx) {
    s8 index0 = lbl_804D7634;
    s8 alt0 = lbl_804D7635;
    if (KPadPressed(8) && lbl_804D7644 == 0) {
        RestartKtieIdleTimeout();
        PickKtieReelItem(ctx);
        lbl_804D7644 = 3;
    }
    if (KPadPressed(12)) {
        RestartKtieIdleTimeout();
        PlaySystemSound(0x10);
        FinishKtieEntry(ctx);
    } else if (KPadPressed(9)) {
        RestartKtieIdleTimeout();
        lbl_804D7644 = 3;
        CloseKtieReel(ctx);
        ClearPadInput(lbl_804D58B4);
        PlaySystemSound(3);
    } else if (KPadPressed(5)) {
        RestartKtieIdleTimeout();
        if (lbl_804D7644 == 0) {
            EnterKtieSpace(ctx);
            lbl_804D7644 = 3;
        }
    } else if (KPadPressed(10)) {
        RestartKtieIdleTimeout();
        if (lbl_804D7644 == 0) {
            PickKtieReelItem(ctx);
            CycleKtieLastCharForm(ctx);
            lbl_804D7644 = 3;
        }
    } else if (KPadPressed(6)) {
        RestartKtieIdleTimeout();
        SwitchToKtieNextMode(ctx);
        PlaySystemSound(0x10);
    } else if (KPadRepeat(26)) {
        RestartKtieIdleTimeout();
        int n = GetKtieReelItemCount((KtieEditor*)ctx);
        if (++lbl_804D7634 >= n) {
            lbl_804D7634 = 0;
        }
    } else if (KPadRepeat(27)) {
        RestartKtieIdleTimeout();
        if (--lbl_804D7634 < 0) {
            lbl_804D7634 = GetKtieReelItemCount((KtieEditor*)ctx) - 1;
        }
    } else if (KPadRepeat(24)) {
        lbl_804D7635--;
    } else if (KPadRepeat(25)) {
        lbl_804D7635++;
    }
    if (lbl_804D7635 != alt0) {
        RestartKtieIdleTimeout();
        if (((KtieEditor*)ctx)->GetReelWidth() == 1) {
            if (lbl_804D7635 < 0) {
                lbl_804D7635 = KanaFormCount(((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, lbl_804D7634)) - 1;
            } else if (lbl_804D7635 >= KanaFormCount(((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, lbl_804D7634))) {
                lbl_804D7635 = 0;
            }
        } else {
            lbl_804D7635 = alt0;
        }
        if (lbl_804D7635 != alt0) {
            lbl_804D7644 = 3;
            PlaySystemSound(4);
        }
    }
    if (lbl_804D7634 != index0) {
        if (lbl_804D7635 >= KanaFormCount(((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, lbl_804D7634))) {
            lbl_804D7635 = KanaFormCount(((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, lbl_804D7634)) - 1;
        }
        lbl_804D7644 = 3;
        PlaySystemSound(4);
    }
}
void PickKtieReelItem(void* ctx) {
    KtieEditor* ed = (KtieEditor*)ctx;
    if (ed->GetReelWidth() == 1) {
        u16 c = ed->GetChar(gKtieCol, gKtieRow, lbl_804D7634);
        AdvanceKanaForm(&c, lbl_804D7635);
        EnterKtieChar(ctx, c, 1);
    } else {
        EnterKtieString(ctx, (u8*)ed->GetString(gKtieCol, gKtieRow, lbl_804D7634), 1);
    }
    CloseKtieReel(ctx);
    SetCursor(lbl_804D945C, lbl_804D945D);
    StartKtieCursorSlide(ctx);
}
const char* KtieEditor::GetString(s8 col, s8 row, s8 index) {
    return 0;
}
#if 0 // hand-written above
s32 GetString__10KtieEditorFScScSc(KEd *this, s8 arg0, s8 arg1, s8 arg2) {
    return 0;
}
#endif
u8 AppendKtieChar(void* ctx, u16 c) {
    if ((u32)c == 0x814A || (u32)c == 0x814B || (u32)c == 0x81A0) {
        if (lbl_804D7636 <= 0) {
            while (true) {
            }
        }
        u16* buf = lbl_80304B4C - 1;
        buf[lbl_804D7636] = ApplyKanaMark(buf[lbl_804D7636], c);
    } else {
        if (lbl_804D7636 >= lbl_804D7630) {
            return 0;
        }
        lbl_80304B4C[lbl_804D7636] = c;
        lbl_804D7636++;
    }
    return 1;
}
void EnterKtieChar(void* ctx, u16 c, u8 flag) {
    if (lbl_804D7636 == 0 && c == 0x8140) {
        if (flag) {
            PlayKtieErrorSound();
        }
    } else if (AppendKtieChar(ctx, c)) {
        if (flag) {
            PlaySystemSound(0x10);
        }
        NotifyKtieCharChange(ctx, c);
        if (lbl_804D58B3) {
            UpdateKtiePredictions(ctx);
        }
    }
}
void EnterKtieString(void* ctx, u8* s, u8 flag) {
    u16 buf[0x100];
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
        if (!AppendKtieChar(ctx, c)) {
            break;
        }
        buf[i] = c;
    }
    buf[i] = 0;
    if (flag) {
        PlaySystemSound(0x10);
    }
    NotifyKtieTextChange((int)ctx, buf);
    if (lbl_804D58B3) {
        UpdateKtiePredictions(ctx);
    }
}
void EnterKtieSpace(void* ctx) {
    EnterKtieChar(ctx, 0x8140, 1);
}
void DeleteKtieLastChar(void* ctx) {
    if (lbl_804D7636 > 0) {
        lbl_80304B4C[--lbl_804D7636] = 0;
        NotifyKtieCharChange(ctx, 0xFFFF);
        if (lbl_804D58B3) {
            UpdateKtiePredictions(ctx);
        }
        PlaySystemSound(3);
    }
}
void TrimKtieTrailingSpaces(void* ctx) {
    u16 spaces[0x100];
    int n = 0;
    while (lbl_804D7636 > 0) {
        if (GetKtieLastChar(ctx) != 0x8140) {
            break;
        }
        lbl_804D7636--;
        lbl_80304B4C[lbl_804D7636] = 0;
        spaces[n++] = 0xFFFF;
    }
    spaces[n] = 0;
    if (n > 0) {
        NotifyKtieTextChange((int)ctx, spaces);
    }
}
void FixKtiePredictionCursor(void* ctx) {
    if (gKtieCol == 4) {
        if (lbl_804D7660 == 0) {
            SetCursor(lbl_804D945C, lbl_804D945D);
            StartKtieCursorSlide(ctx);
        } else {
            gKtieRow = 0;
        }
    }
}
void CycleKtieLastCharForm(void* ctx) {
    if (KanaFormCount(GetKtieLastChar(ctx)) > 1) {
        NextKanaForm(&lbl_80304B4C[lbl_804D7636 - 1]);
        u16 m = KanaMarkOf(lbl_80304B4C[lbl_804D7636 - 1]);
        NotifyKtieCharChange(ctx, m);
        if (lbl_804D58B3) {
            UpdateKtiePredictions(ctx);
        }
    }
}
u16 GetKtieLastChar(void* ctx) {
    if (lbl_804D7636 > 0) {
        return lbl_80304B4C[lbl_804D7636 - 1];
    }
    return 0;
}
void SwitchKtieMode(void* ctx, int mode) {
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
    u8 keep = (bool)lbl_804D764A; // a bool conversion (addic/subfe), not != 0
    void (*cancel)() = (void (*)())lbl_804D7620;
    CreateKtieModeEditor();
    lbl_804D7618 = change;
    lbl_804D761C = done;
    SetKtieIdleTimeout(a, keep, cancel);
    if (keep) {
        lbl_804D7648 = b;
    }
    ClampKtieReelSelection(ctx);
}
void ClampKtieReelSelection(void* ctx) {
    KtieEditor* ed = (KtieEditor*)ctx;
    if (lbl_804D7638) {
        if (GetKtieReelItemCount(ed) <= 1) {
            CloseKtieReel(ctx);
        } else {
            if (lbl_804D7634 >= GetKtieReelItemCount(ed)) {
                lbl_804D7634 = GetKtieReelItemCount(ed) - 1;
            }
            int n = KanaFormCount(ed->GetChar(gKtieCol, gKtieRow, lbl_804D7634));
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
void SwitchToKtieNextMode(void* ctx) {
    SwitchKtieMode(ctx, gKtieModeConfig[0]);
}
void ClearKtieNextChars(void) {
    for (int i = 0; i < 4; i++) {
        lbl_804D7650[i] = 0;
    }
    lbl_804D7660 = 0;
}
void ClearKtieFollowingChars(void) {
    for (int i = 0; i < 4; i++) {
        lbl_804D7658[i] = 0;
    }
    lbl_804D7661 = 0;
}
void ClearKtieCharScores(void) {
    for (int i = 0; i < 0x96; i++) {
        lbl_80309B70[i * 2] = 0;
        lbl_80309B70[i * 2 + 1] = 0;
    }
}
u16* GetKtiePredictionContext(void* ctx) {
    if (lbl_804D7636 == 0) {
        return 0;
    }
    int i = lbl_804D7636;
    u8 any = 0;
    for (int k = 0; k < 5; k++) {
        u16 c = lbl_80304B4C[--i];
        if (IsSentenceEnd(c)) {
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
// Scores the next characters: for each word of the dictionary that ends
// like the text typed so far, the character after the match gets the weight
// of the match's length (and a bonus when the whole text matches the word's
// start). With no text, each word's first character gets a fixed score.
#pragma push
#pragma opt_common_subs off
void ScoreKtieNextChars(void* ctx, u16* text) {
    int len;
    u16* last;
    u16* p;
    u16 next;
    int i;
    int matched;
    int j;
    u16* w;
    int io;
    int jo;
    int wlen;
    ClearKtieCharScores();
    len = 0;
    last = 0;
    if (text != 0) {
        u32 n = strlen((u8*)text);
        len = n >> 1;
        last = (u16*)((u8*)text + (n & ~1) - 2);
    }
    p = lbl_80304D50;
    while (true) {
        p = NextKtiePhrase(p, lbl_80309DC8);
        if (p == 0) {
            break;
        }
        wlen = (u32)strlen(lbl_80309DC8) >> 1;
        if (last == 0) {
            AddKtieCharScore(*(u16*)lbl_80309DC8, 50);
            continue;
        }
        for (i = 0, io = 0; i < wlen - 1; i++, io += 2) {
            w = (u16*)(lbl_80309DC8 + io);
            if (*last == *w) {
                next = w[1];
                matched = 0;
                for (j = 0, jo = 0; j < 5; j++, jo += 2) {
                    if (i - j < 0 || *(u16*)((u8*)last - jo) != ((u16*)lbl_80309DC8)[i - j]) {
                        break;
                    }
                    matched++;
                    if (i == j && len == i + 1) {
                        AddKtieCharScore(next, 50);
                    }
                }
                if (matched > 5) {
                    while (true) {
                    }
                }
                AddKtieCharScore(next, lbl_800F8310[matched]);
            }
        }
    }
}
#pragma pop
int PickTopKtieChars(void* ctx, u16* out) {
    u16 counts[4];
    u16 chars[4];
    for (int i = 0; i < 4; i++) {
        chars[i] = 0;
        counts[i] = 0;
    }
    for (int i = 0; i < 0x96; i++) {
        u16 n = ((KScore*)lbl_80309B70)[i].score;
        for (int j = 0; j < 4; j++) {
            if (n > counts[j]) {
                for (int k = 3; k > j; k--) {
                    counts[k] = counts[k - 1];
                    chars[k] = chars[k - 1];
                }
                counts[j] = n;
                chars[j] = ((KScore*)lbl_80309B70)[i].c;
                break;
            }
        }
    }
    int found = 0;
    for (int j = 0; j < 4; j++) {
        *out++ = chars[j];
        if (chars[j] != 0) {
            found++;
        }
    }
    return found;
}
void UpdateKtiePredictions(void* ctx) {
    PredictKtieNextChars(ctx);
    FixKtiePredictionCursor(ctx);
    PredictKtieFollowingChars(ctx);
}
void PredictKtieNextChars(void* ctx) {
    ClearKtieNextChars();
    u16* s = GetKtiePredictionContext(ctx);
    ScoreKtieNextChars(ctx, s);
    lbl_804D7660 = PickTopKtieChars(ctx, lbl_804D7650);
}
void PredictKtieFollowingChars(void* ctx) {
    u16 buf[0x100];
    ClearKtieFollowingChars();
    if (lbl_804D7660) {
        u16* word = GetKtiePredictionContext(ctx);
        u32 n = 0;
        if (word) {
            n = strlen((u8*)word) / 2;
            strcpy((u8*)buf, (u8*)word);
        }
        buf[n + 1] = 0;
        u16 c = lbl_804D7650[gKtieCol == 4 ? gKtieRow : 0];
        if (c) {
            buf[n] = c;
            ScoreKtieNextChars(ctx, buf);
            lbl_804D7661 = PickTopKtieChars(ctx, lbl_804D7658);
        }
    }
}
void OpenKtieReel(void* ctx) {
    lbl_804D7638 = 1;
}
void CloseKtieReel(void* ctx) {
    lbl_804D7638 = 0;
}
int GetKtieReelItemCount(KtieEditor* ed) {
    if (ed->IsReady()) {
        return 0;
    }
    return ed->GetReelLength();
}
u16 KtieEditor::ComposeChar(s8 col, s8 row, s8 index) {
    u16 c = GetChar(col, row, index);
    if ((u32)c == 0x814A || (u32)c == 0x814B || (u32)c == 0x81A0) {
        if (lbl_804D7636 > 0) {
            return ApplyKanaMark(lbl_80304B4C[lbl_804D7636 - 1], c);
        }
        while (true) {
        }
    }
    return c;
}
#if 0 // hand-written above
void ComposeChar__10KtieEditorFScScSc(KEd *this, s8 arg0, s8 arg1, s8 arg2) {
    u16 temp_r3;

    temp_r3 = this->vtable0->unkC();
    if ((temp_r3 == -0x7EB6U) || (temp_r3 == -0x7EB5U) || (temp_r3 == -0x7E60U)) {
        if ((s16) lbl_804D7636 > 0) {
            ApplyKanaMark((lbl_80304B4C + (lbl_804D7636 * 2))->unk-2);
            return;
        }
loop_5:
        goto loop_5;
    }
}
#endif
void DrawKtieEditor(void* ctx) {
    SetScreenProjection();
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    lbl_804D7CDC = 0x180;
    lbl_804D7CE6 = 2;
    DrawKtieFrame(ctx);
    if (!lbl_804D7638) {
        DrawKtieColumnBacks(ctx);
    }
    if (!lbl_804D7638) {
        DrawKtieGridCursor(ctx);
    }
    DrawKtieModePanel(ctx);
    if (!lbl_804D7638) {
        DrawKtieColumnChars(ctx);
    }
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    if (lbl_804D7638) {
        if (((KtieEditor*)ctx)->GetReelWidth() == 1) {
            DrawKtieReelCells(ctx);
            DrawKtieReelChars(ctx);
        } else {
            DrawKtieWordRows(ctx);
            DrawKtieReelWords(ctx);
        }
    }
}
// Draws the editor's frame: the face, sides and corner boxes in the current
// mode's colours, then the top and bottom strips.
void DrawKtieFrame(void* ctx) {
    u32 face[4];
    u32 side[4];
    u32 corner[4];
    Color c0(0xFF, 0xFF, 0xFF, 0xFF);
    face[0] = *(u32*)&c0;
    Color c1(0xFF, 0xD7, 0xFF, 0xFF);
    face[1] = *(u32*)&c1;
    Color c2(0xF0, 0xFF, 0xBE, 0xFF);
    face[2] = *(u32*)&c2;
    Color c3(0xFF, 0xFF, 0xFF, 0xFF);
    face[3] = *(u32*)&c3;
    Color c4(0xFF, 0xE9, 0xF1, 0xFF);
    side[0] = *(u32*)&c4;
    Color c5(0xFF, 0xF1, 0xFF, 0xFF);
    side[1] = *(u32*)&c5;
    Color c6(0xFA, 0xFF, 0xE8, 0xFF);
    side[2] = *(u32*)&c6;
    Color c7(0xFF, 0xE9, 0xF1, 0xFF);
    side[3] = *(u32*)&c7;
    Color c8(0xFF, 0xE9, 0x9E, 0xFF);
    corner[0] = *(u32*)&c8;
    Color c9(0xFF, 0xE9, 0x9E, 0xFF);
    corner[1] = *(u32*)&c9;
    Color c10(0xFF, 0xE9, 0x9E, 0xFF);
    corner[2] = *(u32*)&c10;
    Color c11(0xFF, 0xE9, 0x9E, 0xFF);
    corner[3] = *(u32*)&c11;
    Setup2DColoredDepth();
    DrawFilledRect(lbl_804D58A8 + 0xA, lbl_804D58AA + 0xA, 0, 0x62, 0x62, (const KGXColor*)&face[lbl_804D58A0]);
    DrawFilledRect(lbl_804D58A8 + 0xA, lbl_804D58AA + 0x22, 0, 0x62, 0x18, (const KGXColor*)&side[lbl_804D58A0]);
    DrawFilledRect(lbl_804D58A8 + 0x3A, lbl_804D58AA + 0xA, 0, 0x18, 0x62, (const KGXColor*)&side[lbl_804D58A0]);
    DrawFilledRect(lbl_804D58A8 + 0x3A, lbl_804D58AA + 0x22, 0, 0x18, 0x18, (const KGXColor*)&corner[lbl_804D58A0]);
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, sTextColor);
    BeginQuads2D(2);
    KTexRect uv = {0.0f, 0.0f, 0.46875f, 0.25f};
    EmitTexQuadS16(&uv, lbl_804D58A8, lbl_804D58AA, lbl_804D58A8 + 0x78, lbl_804D58AA + 0x40, 0);
    uv.u0 = 0.46875f;
    uv.u1 = 0.9375f;
    uv.v1 = 0.21875f;
    EmitTexQuadS16(&uv, lbl_804D58A8, lbl_804D58AA + 0x3E, lbl_804D58A8 + 0x78, lbl_804D58AA + 0x76, 0);
    EndPrims2D();
    SetTexQuadColorAlphaBlend(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
}
// Draws the mode panel: its face for the current layout, the lower right
// part, and the marks of the two configured modes.
void DrawKtieModePanel(void* ctx) {
    KUVTable t = {{{0.0f, 0.25f}, {0.375f, 0.25f}, {0.0f, 0.625f}, {0.375f, 0.625f}}}; // the texture origins
    KTexRect face;
    KTexRect lower;
    f32* tv; // the table's v column: the original keeps &t.e[0].v in r31
    int x = lbl_804D58A8 + 0xB;
    int y = lbl_804D58AA + 0xB;
    KTexRect mark;
    BeginQuads2D(2);
    face.u0 = t.e[lbl_804D58A0].u;
    tv = &t.e[0].v;
    face.v0 = tv[lbl_804D58A0 * 2];
    face.u1 = 0.375f + face.u0;
    face.v1 = 0.28125f + face.v0;
    EmitTexQuadS16(&face, x, y, x + 0x60, y + 0x48, 0);
    lower.u0 = 0.1875f + face.u0;
    lower.v0 = 0.28125f + face.v0;
    lower.u1 = 0.1875f + lower.u0;
    lower.v1 = 0.09375f + lower.v0;
    EmitTexQuadS16(&lower, x + 0x30, y + 0x48, x + 0x60, y + 0x60, 0);
    EndPrims2D();
    if (gKtieModeConfig[1] != -1) {
        mark.u0 = t.e[gKtieModeConfig[1]].u;
        mark.v0 = 0.28125f + tv[gKtieModeConfig[1] * 2];
        mark.u1 = 0.09375f + mark.u0;
        mark.v1 = 0.09375f + mark.v0;
        BeginQuads2D(1);
        EmitTexQuadS16(&mark, x, y + 0x48, x + 0x18, y + 0x60, 0);
        EndPrims2D();
    }
    if (gKtieModeConfig[2] != -1) {
        mark.u0 = t.e[gKtieModeConfig[2]].u;
        mark.v0 = 0.28125f + tv[gKtieModeConfig[2] * 2];
        mark.u1 = 0.09375f + mark.u0;
        mark.v1 = 0.09375f + mark.v0;
        BeginQuads2D(1);
        EmitTexQuadS16(&mark, x + 0x18, y + 0x48, x + 0x30, y + 0x60, 0);
        EndPrims2D();
    }
}
void DrawKtieGridCursor(void* ctx) {
    KTexRect uv = {0.75f, 0.8125f, 0.875f, 0.9375f};
    s16 x;
    s16 y;
    GetKtieGridCursorPos(ctx, &x, &y);
    x += GetKtieCursorSlideX(ctx) + lbl_804D58A8;
    y += GetKtieCursorSlideY(ctx) + lbl_804D58AA;
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    BeginQuads2D(1);
    EmitTexQuadS16(&uv, x, y, x + 0x20, y + 0x20, 0);
    EndPrims2D();
}
s16 GetKtieCursorSlideX(void* ctx) {
    return lbl_804D7640 * lbl_804D763E;
}
s16 GetKtieCursorSlideY(void* ctx) {
    return lbl_804D7642 * lbl_804D763E;
}
void GetKtieGridCursorPos(void* ctx, s16* x, s16* y) {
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
void GetKtieReelCursorPos(void* ctx, s16* x, s16* y) {
    GetKtieReelPos(ctx, x, y);
    *y -= lbl_804D58AA - lbl_804D7634 * 0x18;
    *x -= lbl_804D58A8 - lbl_804D7635 * 0x18;
}
void GetKtieCursorPos(void* ctx, s16* x, s16* y) {
    if (lbl_804D7638) {
        GetKtieReelCursorPos(ctx, x, y);
    } else {
        GetKtieGridCursorPos(ctx, x, y);
    }
}
// Draws the cursor mark over the selected reel.
void DrawKtieReelCursor(void* ctx) {
    KTexRect uv = {0.75f, 0.8125f, 0.875f, 0.9375f};
    s16 x;
    s16 y;
    GetKtieReelPos(ctx, &x, &y);
    y += lbl_804D7634 * 0x18;
    x += lbl_804D7635 * 0x18;
    x += GetKtieCursorSlideX(ctx);
    y += GetKtieCursorSlideY(ctx);
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    BeginQuads2D(1);
    EmitTexQuadS16(&uv, x, y, x + 0x20, y + 0x20, 0);
    EndPrims2D();
}
// Draws the selected reel's cells (the first one highlighted), then the
// cells of the selected character's alternatives, then the cursor.
void DrawKtieReelCells(void* ctx) {
    int n = GetKtieReelItemCount((KtieEditor*)ctx);
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, sTextColor);
    KTexRect uv = {0.875f, 0.25f, 1.0f, 0.375f};
    s16 x;
    s16 y;
    GetKtieReelPos(ctx, &x, &y);
    BeginQuads2D(n);
    for (int i = 0; i < n; i++) {
        int top = y + i * 0x18;
        if (i == 0) {
            uv.v0 = 0.25f;
            uv.v1 = 0.375f;
        } else {
            uv.v0 = 0.375f;
            uv.v1 = 0.5f;
        }
        EmitTexQuadS16(&uv, x, top, x + 0x20, top + 0x20, 0);
    }
    EndPrims2D();
    n = KanaFormCount(((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, lbl_804D7634));
    if (n > 1) {
        uv.v0 = 0.25f;
        uv.v1 = 0.375f;
        BeginQuads2D(n - 1);
        int top = y + lbl_804D7634 * 0x18;
        for (int i = 1; i < n; i++) {
            s16 left = x + i * 0x18;
            EmitTexQuadS16(&uv, left, top, left + 0x20, top + 0x20, 0);
        }
        EndPrims2D();
    }
    DrawKtieReelCursor(ctx);
}
// Draws the word list's rows: each a left cap, a middle stretched to the
// reel width and a right cap (the first row highlighted), then the words.
void DrawKtieWordRows(void* ctx) {
    int n = GetKtieReelItemCount((KtieEditor*)ctx);
    int width = FullWidthCharsWidth(((KtieEditor*)ctx)->GetReelWidth());
    KTexRect left = {0.875f, 0.25f, 0.93359375f, 0.375f};
    KTexRect mid = {0.93359375f, 0.25f, 0.94140625f, 0.375f};
    KTexRect right = {0.94140625f, 0.25f, 1.0f, 0.375f};
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, sTextColor);
    BeginQuads2D(n * 3);
    s16 x;
    s16 y;
    GetKtieWordListPos(ctx, &x, &y);
    for (int i = 0; i < n; i++) {
        EmitTexQuadS16(&left, x, y, x + 0xF, y + 0x20, 0);
        EmitTexQuadS16(&mid, x + 0xF, y, width - 7 + x, y + 0x20, 0);
        EmitTexQuadS16(&right, width + x - 7, y, width + x + 8, y + 0x20, 0);
        if (i == 0) {
            left.v0 = mid.v0 = right.v0 = 0.375f;
            left.v1 = mid.v1 = right.v1 = 0.5f;
        }
        y += 0x18;
    }
    EndPrims2D();
    DrawKtieWordCursor(ctx);
}
// Draws the frame over the selected word (left cap, middle, right cap).
void DrawKtieWordCursor(void* ctx) {
    KTexRect left = {0.75f, 0.8125f, 0.80859375f, 0.9375f};
    KTexRect mid = {0.80859375f, 0.8125f, 0.81640625f, 0.9375f};
    KTexRect right = {0.81640625f, 0.8125f, 0.875f, 0.9375f};
    int width = FullWidthCharsWidth(((KtieEditor*)ctx)->GetReelWidth());
    s16 x;
    s16 y;
    GetKtieWordListPos(ctx, &x, &y);
    y += lbl_804D7634 * 0x18;
    x += lbl_804D7635 * 0x18;
    x += GetKtieCursorSlideX(ctx);
    y += GetKtieCursorSlideY(ctx);
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, Color(0xFF, 0xFF, 0xFF, 0xFF));
    BeginQuads2D(3);
    EmitTexQuadS16(&left, x, y, x + 0xF, y + 0x20, 0);
    EmitTexQuadS16(&mid, x + 0xF, y, width - 7 + x, y + 0x20, 0);
    EmitTexQuadS16(&right, width + x - 7, y, width + x + 8, y + 0x20, 0);
    EndPrims2D();
}
// Draws the backgrounds of the history column (beside the selected row while
// it has the cursor) and of the frequency column, one cell per word.
void DrawKtieColumnBacks(void* ctx) {
    Setup2DTexturedTinted();
    SetTexQuadColorAlphaBlend(4, sTextColor);
    s16 x = lbl_804D58A8;
    s16 y = lbl_804D58AA;
    if (gKtieCol == 4) {
        y += gKtieRow * 0x18;
    }
    int i = 0;
    int k = 0;
    KTexRect uv = {0.75f, 0.53125f, 0.90625f, 0.6875f};
    do {
        if (lbl_804D7658[k] == 0) {
            break;
        }
        BeginQuads2D(1);
        if (i == 0) {
            EmitTexQuadS16(&uv, x + 0x87, y + 3, x + 0xAF, y + 0x2B, 0);
            y += 0x1B;
            uv.u1 = 0.875f;
            uv.v0 = 0.6875f;
            uv.v1 = 0.8125f;
        } else {
            EmitTexQuadS16(&uv, x + 0x8F, y + 3, x + 0xAF, y + 0x23, 0);
            y += 0x18;
        }
        EndPrims2D();
        i++;
        k++;
    } while (i < 4);
    i = 0;
    k = 0;
    uv.u0 = 0.75f;
    y = lbl_804D58AA;
    uv.v0 = 0.25f;
    uv.u1 = 0.875f;
    uv.v1 = 0.40625f;
    do {
        if (lbl_804D7650[k] == 0) {
            break;
        }
        BeginQuads2D(1);
        if (i == 0) {
            EmitTexQuadS16(&uv, x + 0x70, y + 3, x + 0x90, y + 0x2B, 0);
            y += 0x1B;
            uv.v0 = 0.40625f;
            uv.v1 = 0.53125f;
        } else {
            EmitTexQuadS16(&uv, x + 0x70, y + 3, x + 0x90, y + 0x23, 0);
            y += 0x18;
        }
        EndPrims2D();
        i++;
        k++;
    } while (i < 4);
}
// Draws the selected reel's characters, then the selected character's
// alternatives to its right.
void DrawKtieReelChars(void* ctx) {
    int n = GetKtieReelItemCount((KtieEditor*)ctx);
    SetupScreenFont();
    SetFontBlendMode(1);
    KGXColor black = (const KGXColor&)Color(0, 0, 0, 0xFF);
    GXSetChanMatColor(4, black);
    s16 x;
    s16 y;
    u16 c;
    GetKtieReelPos(ctx, &x, &y);
    x += 4;
    y += 4;
    for (int i = 0; i < n; i++) {
        DrawCharCode(x, y + i * 0x18, 0, ((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, i));
    }
    n = KanaFormCount(c = ((KtieEditor*)ctx)->GetChar(gKtieCol, gKtieRow, lbl_804D7634));
    if (n > 1) {
        for (int i = 1; i < n; i++) {
            NextKanaForm(&c);
            DrawCharCode(x + i * 0x18, y + lbl_804D7634 * 0x18, 0, c);
        }
    }
}
// Draws the selected reel's words.
void DrawKtieReelWords(void* ctx) {
    int n = GetKtieReelItemCount((KtieEditor*)ctx);
    ((KtieEditor*)ctx)->GetReelWidth();
    SetupScreenFont();
    SetFontBlendMode(1);
    KGXColor black = (const KGXColor&)Color(0, 0, 0, 0xFF);
    GXSetChanMatColor(4, black);
    s16 x;
    s16 y;
    GetKtieWordListPos(ctx, &x, &y);
    x += 4;
    y += 4;
    for (int i = 0; i < n; i++) {
        const char* s = ((KtieEditor*)ctx)->GetString(gKtieCol, gKtieRow, i);
        PutFontText(x, y, 0, s);
        y += 0x18;
    }
}
// Draws the history and frequency columns' characters.
void DrawKtieColumnChars(void* ctx) {
    SetupScreenFont();
    SetFontBlendMode(1);
    KGXColor black = (const KGXColor&)Color(0, 0, 0, 0xFF);
    GXSetChanMatColor(4, black);
    s16 y;
    s16 x;
    int i;
    int j;
    s16 y2;
    s16 x2;
    x = lbl_804D58A8 + 0x92;
    y = lbl_804D58AA + 0xB;
    if (gKtieCol == 4) {
        y += gKtieRow * 0x18;
    }
    i = 0;
    do {
        u16 c = lbl_804D7658[i];
        if (c == 0) {
            break;
        }
        DrawCharCode(x, y, 0, c);
        i++;
        y += 0x18;
    } while (i < 4);
    j = 0;
    x2 = lbl_804D58A8 + 0x74;
    y2 = lbl_804D58AA + 0xB;
    do {
        u16 c = lbl_804D7650[j];
        if (c == 0) {
            break;
        }
        DrawCharCode(x2, y2, 0, c);
        j++;
        y2 += 0x18;
    } while (j < 4);
}
void GetKtieReelPos(void* ctx, s16* x, s16* y) {
    s16 px = gKtieCol * 0x18 + 7 + lbl_804D58A8;
    s16 py = gKtieRow * 0x18 + 7 + lbl_804D58AA;
    s16 h = (GetKtieReelItemCount((KtieEditor*)ctx) - 1) * 0x18 + 0x20;
    if (py + h > 0x1B8) {
        py = 0x1B8 - h;
    }
    *x = px;
    *y = py;
}
void GetKtieWordListPos(void* ctx, s16* x, s16* y) {
    s16 px = gKtieCol * 0x18 + 7 + lbl_804D58A8;
    s16 py = gKtieRow * 0x18 + 7 + lbl_804D58AA;
    int len = GetKtieReelItemCount((KtieEditor*)ctx);
    int width = FullWidthCharsWidth(((KtieEditor*)ctx)->GetReelWidth());
    s16 w = width + 8;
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
void NotifyKtieCharChange(void* ctx, u16 c) {
    u16 buf[2] = {c, 0};
    if (lbl_804D7618) {
        lbl_804D7618(buf);
    }
}
void NotifyKtieTextChange(int a, u16* text) {
    if (lbl_804D7618) {
        lbl_804D7618(text);
    }
}
void MoveKtieWindowWithStick(void) {
    s8 sx = IsPadUsable(lbl_804D58B4) ? lbl_8030A138[lbl_804D58B4[0]].mSubStickX : 0;
    s16 x = lbl_804D58A8 + (s16)(sx / 16);
    s8 sy = IsPadUsable(lbl_804D58B4) ? lbl_8030A138[lbl_804D58B4[0]].mSubStickY : 0;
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
void StartKtieCursorSlide(void* ctx) {
    StartKtieCursorSlideFrom(ctx, lbl_804D763A, lbl_804D763C);
}
#pragma push
#pragma opt_propagation off
void StartKtieCursorSlideFrom(void* ctx, s16 x, s16 y) {
    s16 cx;
    s16 cy;
    lbl_804D763E = 3;
    GetKtieCursorPos(ctx, &cx, &cy);
    lbl_804D7640 = x - cx;
    s16 dy = y - cy;
    lbl_804D7642 = dy;
    if (dy > 0x61 || dy < -0x61) {
        f32 scale = 97.0f / (dy >= 0 ? dy : -dy);
        lbl_804D7640 = lbl_804D7640 * scale;
        lbl_804D7642 = lbl_804D7642 * scale;
    }
    lbl_804D7640 = lbl_804D7640 / 3;
    lbl_804D7642 = lbl_804D7642 / 3;
}
#pragma pop
void KtieTextToHalfWidth(u8* dst, int size, u16* src) {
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
    u32 c;
    while ((c = *src++) != 0) {
        u32 h = FullWidthToHalfWidth(c);
        if (IsLeadByte(h)) {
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
int FullWidthToHalfWidth(u16 c) {
    if (c >= 0x824F && c <= 0x8259) {
        c -= 0x821F;
        return c;
    }
    if (c >= 0x8260 && c <= 0x827A) {
        c -= 0x821F;
        return c;
    }
    if (c >= 0x8281 && c <= 0x829B) {
        c -= 0x8220;
        return c;
    }
    HalfWidth table[35] = {
        {0x8149, '!'}, {0x8168, '"'}, {0x8194, '#'}, {0x8190, '$'}, {0x8193, '%'}, {0x8195, '&'},
        {0x8166, '\''}, {0x8169, '('}, {0x816A, ')'}, {0x8196, '*'}, {0x817B, '+'}, {0x8143, ','},
        {0x817C, '-'}, {0x8144, '.'}, {0x815E, '/'}, {0x8146, ':'}, {0x8147, ';'}, {0x8183, '<'},
        {0x8181, '='}, {0x8184, '>'}, {0x8148, '?'}, {0x8197, '@'}, {0x816D, '['}, {0x818F, '\\'},
        {0x816E, ']'}, {0x814F, '^'}, {0x8151, '_'}, {0x8165, '`'}, {0x8140, ' '}, {0x8162, '|'},
        {0x8160, '~'}, {0x816F, '{'}, {0x8170, '}'}, {0x816D, '['}, {0x816E, ']'},
    };
    for (int i = 0; i < 0x23; i++) {
        if (c == table[i].mFull) {
            return table[i].mHalf;
        }
    }
    return c;
}
void PlayKtieErrorSound(void) {
    PlaySystemSound(0x12);
}
}

// ---- The rest of the unit's data; the names are placeholders.
extern "C" {
// .sdata
s32 lbl_804D58A0 = -1;
}
int gKtieDefaultMode = 1;
extern "C" {
s16 lbl_804D58A8 = 0x44;
s16 lbl_804D58AA = 0xA4;
s16 lbl_804D58AC = 0x44;
s16 lbl_804D58AE = 0xA4;
s8 lbl_804D58B0 = 1;
s8 lbl_804D58B1 = 1;
s8 lbl_804D58B2 = 1;
s8 lbl_804D58B3 = 1;
u8 lbl_804D58B4[8] = {0, 0, 0, 0, 0, 0, 0, 3};
// .sbss
u8 lbl_804D7610[4];
KHira* lbl_804D7614;
s32 (*lbl_804D7618)(u16*);
s32 (*lbl_804D761C)(s32);
int lbl_804D7620;
}
int gKtieKana;
extern "C" {
s32 lbl_804D7628;
}
s8 gKtieOptions[4];
extern "C" {
s16 lbl_804D7630;
}
s8 gKtieCol;
s8 gKtieRow;
extern "C" {
s8 lbl_804D7634;
s8 lbl_804D7635;
s16 lbl_804D7636;
s8 lbl_804D7638;
s8 lbl_804D7639;
s16 lbl_804D763A;
s16 lbl_804D763C;
s16 lbl_804D763E;
s16 lbl_804D7640;
s16 lbl_804D7642;
s16 lbl_804D7644;
s16 lbl_804D7646;
s16 lbl_804D7648;
s8 lbl_804D764A;
s32 lbl_804D764C;
u16 lbl_804D7650[4];
u16 lbl_804D7658[4];
s8 lbl_804D7660;
s8 lbl_804D7661;
KColorWord lbl_804D7664 = Color(0xFF, 0xC3, 0xAF, 0xFF);
// .bss
u16 lbl_80304B4C[0x102];
u16 lbl_80304D50[0x2710];
u16 lbl_80309B70[300];
u8 lbl_80309DC8[0x208];
}
