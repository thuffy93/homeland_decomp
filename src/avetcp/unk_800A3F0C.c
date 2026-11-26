/* AVE-TCP: PPPoE sessions (one, 0xE18 bytes). Finding a session by a
 * discovery tag or a session ID, the session header for outgoing PPP
 * frames (ethertype 0x8864), closing, and the module start/stop. Names are
 * placeholders. */
#include "avetcp/avetcp.h"

typedef struct PppoeSession {
    /* 0x000 */ s16 mState;   /* -1 free, 4 open, 5 closing, 6 closed by the peer */
    /* 0x002 */ u16 mId;      /* the PPPoE session ID */
    /* 0x004 */ s16 m4;
    /* 0x006 */ s16 m6;
    /* 0x008 */ s32 m8;
    /* 0x00C */ s32 mTimeout;
    /* 0x010 */ s32 mStart;
    /* 0x014 */ u8 mMac[6];
    /* 0x01A */ u8 m1A[6];
    /* 0x020 */ u8 unk20[4];
    /* 0x024 */ u8* mPeerMac;
    /* 0x028 */ u8 unk28[0x36 - 0x28];
    /* 0x036 */ u8 mCookie[8];
    /* 0x03E */ u8 unk3E[0x23E - 0x3E];
    /* 0x23E */ u8 mFrame[0x828 - 0x23E];
    /* 0x828 */ u16 mFrameLen;
    /* 0x82A */ u8 unk82A[0xE18 - 0x82A];
} PppoeSession;

#define PPPOE_MAX 1

extern PppoeSession lbl_804A82F0[]; /* the sessions */
extern u8 lbl_804A9118[];

s32 fn_80074920(const void* a, const void* b, u32 size); /* compares bytes */
s32 fn_800A2784(void* frame, u16 len);                   /* sends a frame */
void fn_800A28B0(int a);
s16 fn_800A30B4(PppoeSession* s);
void fn_800720D0(void* task);
void fn_800720D4(void* task);

#define sSessions lbl_804A82F0

/* The session whose cookie tag (0x0103) is in the given discovery tags. */
PppoeSession* fn_800A3F0C(u8* tags, u16 len) {
    u16 type;
    u16 size;
    PppoeSession* found;
    PppoeSession* s;
    u8* cookie;
    s16 i;

    found = 0;
    while (len != 0) {
        fn_80074960(&type, tags, 2);
        if (type == 0) {
            break;
        }
        fn_80074960(&size, tags + 2, 2);
        switch (type) {
        case 0x103:
            if (size != 8) {
                found = 0;
                goto out;
            }
            s = sSessions;
            cookie = tags + 4;
            i = 0;
            found = 0;
            for (; i < PPPOE_MAX; s++, i++) {
                found = s;
                if (fn_80074920(cookie, found->mCookie, 8) == 0) {
                    break;
                }
            }
            if (i >= PPPOE_MAX) {
                found = 0;
                goto out;
            }
            break;
        }
        tags += size + 4;
        len -= size + 4;
    }
out:
    return found;
}

/* The session with the PPPoE header's session ID. */
PppoeSession* fn_800A400C(u8* frame, u16 len) {
    u16 id;
    PppoeSession* s;
    PppoeSession* found;
    s16 i;

    if (len < 0x14) {
        return 0;
    }
    fn_80074960(&id, frame + 0x10, 2);
    if (id == 0) {
        return 0;
    }
    s = sSessions;
    i = 0;
    found = 0;
    for (; i < PPPOE_MAX; s++, i++) {
        found = s;
        if (id == found->mId) {
            break;
        }
    }
    if (i >= PPPOE_MAX) {
        found = 0;
    }
    return found;
}

s16 fn_800A40AC(s16 n) {
    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
    return sSessions[n].m4;
}

s16 fn_800A40E0(s16 n) {
    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
    return sSessions[n].mState;
}

/* Puts the Ethernet and PPPoE session headers in front of a PPP frame of
 * len bytes and sends it. */
s32 fn_800A4318(s16 n, u8* frame, s16 len) {
    PppoeSession* s;
    u8* hdr;
    u16 type;
    u8 code;
    u8 verType;
    u16 id;
    s16 size;

    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
    s = &sSessions[n];
    if (s->mState != 4) {
        return -1;
    }
    hdr = frame + 0xE;
    verType = 0x11;
    fn_80074960(hdr, &verType, 1);
    code = 0;
    fn_80074960(hdr + 1, &code, 1);
    id = s->mId;
    fn_80074960(hdr + 2, &id, 2);
    size = len;
    fn_80074960(hdr + 4, &size, 2);
    type = 0x8864;
    fn_80074960(frame, s->mPeerMac, 6);
    fn_80074960(frame + 6, s->mMac, 6);
    fn_80074960(frame + 0xC, &type, 2);
    s->mFrameLen = len + 0x14;
    if (s->mFrameLen < 0x3C) {
        s->mFrameLen = 0x3C;
    }
    return fn_800A2784(frame, s->mFrameLen);
}

/* Closes a session (sending the terminate frame when it was open). */
s32 fn_800A4464(s16 n) {
    PppoeSession* s;
    s16 state;

    if (n < 0 || n >= PPPOE_MAX) {
        return -1;
    }
#define CLOSE_DOWN()            \
    if (state != -1) {          \
        fn_800A28B0(0);         \
    }                           \
    s->mState = -1;

    s = &sSessions[n];
    switch (state = s->mState) {
    case 0:
        CLOSE_DOWN();
        break;
    case 1:
        CLOSE_DOWN();
        break;
    case 2:
        CLOSE_DOWN();
        break;
    case 3:
        s->mState = 5;
        break;
    case 4:
        s->mState = 5;
        if (fn_800A30B4(s) >= 0) {
            fn_800A2784(s->mFrame, s->mFrameLen);
        }
        break;
    case 5:
        if (state != -1) {
            fn_800A28B0(0);
        }
        if (s->mId != 0) {
            s->mState = 6;
        } else {
            s->mState = -1;
        }
        break;
    }
    return 0;
}

s32 fn_800A4730(void) {
    return 0;
}

s32 fn_800A4738(void) {
    sSessions[0].mState = -1;
    return 0;
}

void fn_800A474C(void) {
    fn_800720D0(lbl_804A9118);
}

s32 fn_800A4774(void) {
    fn_800720D4(lbl_804A9118);
    return 0;
}
