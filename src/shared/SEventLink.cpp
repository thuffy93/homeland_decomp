// NONMATCHING: SendPage 95-96%. It is exact in both modules with SCreature.h's m7C and m7D
// as u8 instead of s8, the ids read with Base()->GetId(), the senders' parameters in
// the order id, len, text, player, b, c, and (s8)m7D for the acting list.
// A creature's event link (alone unk_0CA990, server unk_03BC38): a script
// event's text, sent to the clients a page at a time (message 0x1A9 to the
// player it talks to and 0x1A8 to the others; 0x1AB closes it, 0x1AC
// resets it). Without a player, each page stays up for a time worked out
// from its characters. Placeholder names.
#include "types.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/common.h"
#ifdef MODULE_SERVER
#include "game/GodState.h"
#endif

#ifdef MODULE_SERVER
#define lbl_2_data_97C0 lbl_4_data_17168
#define lbl_2_bss_52B8C lbl_4_bss_4FF24
#endif

extern "C" {
u32 strlen(const char* s);
char* strcpy(char* dst, const char* src);
u16 NextMessageChar(const char* s, const char** next); // the next character (Balloon.cpp)
const char* SkipPastPageMark(const char* s);            // past the next page mark (Balloon.cpp)
extern u16 lbl_2_data_97C0;                      // the creature whose text is shared (placeholder)
}
void HostAddressParty(SCreature* c);
void ScriptObjStart(ScriptObj* obj);
void ScriptObjStop(ScriptObj* obj);

static char lbl_2_bss_52B8C[0x9C]; // the shared text

SEventLink::SEventLink(SCreature* owner) {
    mOwner = owner;
    mPlayer = 0;
    mScript = 0;
    m7C = 0;
}

void SEventLink::Start(ScriptObj* obj, SAccountPlayer* player, int text, u8 b, int c) {
    if (player && player->m4EC) {
        mPlayer = player;
    } else {
        mPlayer = 0;
    }
    mScript = obj;
    mText.Set((const char*)text, mOwner->Base()->mId == lbl_2_data_97C0);
    m7C = b;
    m7D = c;
    if (!(u8)c) {
        mSpeed = 1;
    }
    *(int*)((u8*)mScript + 0x244) = 2;
    SendPage();
}

u8 SEventLink::Cancel() {
    if (!mScript) {
        return 0;
    }
    mOwner->mZone->Touch();
    u16 id = mOwner->Base()->mId;
    if (BeginHostMsg(0x1AB)) {
        HostWriteU16(id);
        EndHostMsg();
    }
    if (mText.IsDone()) {
        ScriptObjStart(mScript);
        mScript = 0;
        mPlayer = 0;
        return 0;
    }
    SendPage();
    return 1;
}

static inline void SendPageToPlayer(const char* text, int len, u16 player, u16 id, int c, int b) {
    if (BeginHostMsg(0x1A9)) {
        HostWriteU16(id);
        HostWriteSize(len);
        HostWriteData((void*)text, len);
        HostWriteU16(player);
        HostWriteS8(b);
        HostWriteS8(c);
        EndHostMsg();
    }
}

static inline void SendPageToAll(u16 id, const char* text, int len, int c) {
    if (BeginHostMsg(0x1A8)) {
        HostWriteU16(id);
        HostWriteSize(len);
        HostWriteData((void*)text, len);
        HostWriteS8(c);
        EndHostMsg();
    }
}

void SEventLink::SendPage() {
    const char* text;
    int len;
    mText.GetPage(&text, &len);
    mText.NextPage();
#ifdef MODULE_SERVER
    gActingList.CreatureCall3((int)text, (s16)len, m7D, mOwner->Base()->mId);
#endif
    if (mPlayer) {
        HostSendEscaped(mPlayer);
        SendPageToPlayer(text, len, mPlayer->Base()->mId, mOwner->Base()->mId, m7D, m7C);
        HostAddressParty(mPlayer);
        SendPageToAll(mOwner->Base()->mId, text, len, m7D);
    } else {
        mOwner->mZone->Touch();
        SendPageToAll(mOwner->Base()->mId, text, len, m7D);
        mTimer = PageTime(text, len);
    }
    m7D = 1;
}

// How long a page stays up: each character takes mSpeed frames, a page
// mark 0x43; text codes 0xFE add frames and 0xFD set the speed.
int SEventLink::PageTime(const char* text, int len) {
    const char* end = text + len;
    int time = 0;
    const char* next;
    while (text < end) {
        u16 c = NextMessageChar(text, &next);
        text = next;
        switch ((c >> 8) & 0xFF) {
        case 0x23:
        case 0xB0:
            break;
        case 0xFE:
            time += c & 0xFF;
            break;
        case 0xFD:
            mSpeed = c & 0xFF;
            break;
        default:
            if ((int)c >= 0x20) {
                if (c == 0x81A4 || c == 0x81A5) {
                    time += 0x43;
                } else {
                    time += mSpeed;
                }
            }
            break;
        }
    }
    return time;
}

void SEventLink::Close() {
    mOwner->mZone->Touch();
    u16 id = mOwner->Base()->mId;
    if (BeginHostMsg(0x1AB)) {
        HostWriteU16(id);
        EndHostMsg();
    }
#ifdef MODULE_SERVER
    gActingList.CreatureCall6(mOwner->Base()->mId);
#endif
    mText.Clear();
    if (mScript) {
        ScriptObjStop(mScript);
        mScript = 0;
    }
    mPlayer = 0;
}

void SEventLink::Reset() {
    mText.Clear();
    mOwner->mZone->Touch();
    u16 id = mOwner->Base()->mId;
    if (BeginHostMsg(0x1AC)) {
        HostWriteU16(id);
        EndHostMsg();
    }
#ifdef MODULE_SERVER
    gActingList.CreatureCall7(mOwner->Base()->mId);
#endif
}

void SEventLink::Finish() {
    if (mPlayer) {
        mPlayer = 0;
        Cancel();
    }
}

void SEventLink::Update() {
    if (mScript) {
        if (!mPlayer) {
            if (mTimer > 0) {
                mTimer -= mOwner->mZone->mFrames;
            }
            if (mTimer <= 0) {
                Cancel();
            }
        } else if (!mPlayer->m4EC) {
            Finish();
        }
    }
}

EventText::EventText() {
    Clear();
}

// The empty text is in .rodata.
#pragma push
#pragma readonly_strings on
void EventText::Clear() {
    mEnd = mCur = "";
}
#pragma pop

void EventText::Set(const char* text, bool shared) {
    if (shared) {
        strcpy(lbl_2_bss_52B8C, text);
        mCur = mEnd = lbl_2_bss_52B8C;
    } else {
        if (strlen(text) >= 0x64) {
            while (true) {
            }
        }
        strcpy(mBuf, text);
        mCur = mEnd = mBuf;
    }
    NextPage();
}

bool EventText::IsDone() {
    return !*mCur;
}

void EventText::GetPage(const char** text, int* len) {
    *len = mEnd - mCur;
    *text = mCur;
}

void EventText::NextPage() {
    mCur = mEnd;
    mEnd = SkipPastPageMark(mCur);
}
