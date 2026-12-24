/* AVE-TCP: PPP over a modem. Runs a dial script (dial, send, wait, delay,
 * terminal), expands its macros and reads the modem's answers. */
#include "avetcp/avetcp.h"
#include "at_debug.h"
#include "ppp_api.h"
#include "ppp_task.h"

/* a field of the PPP control block, reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])

s32 AT_GetCurrentMiliSec();
s32 AT_SignalSemaphore();
s32 AT_WaitSemaphore();
s32 AT_DeleteSemaphore();
s16 AT_CreateSemaphore();
s32 AT_WaitTaskWithMiliSec();
s32 AT_strcat();
s32 AT_strnicmp();
s32 AT_strncmp();
s32 AT_strcmp();
s32 AT_strcpy();
s32 AT_strlen();
s32 AT_memmove();
s32 AT_memset();
void * ppp_get_modem_property();
s16 PP_direct_pk_stat();
s16 PP_direct_pk_recv(void *buf, u16 len); /* ppp_pkd.c: (u8 *, u16) */
s16 PP_direct_pk_send();

s16 PP_GoScript(u8 *arg0, u8 *arg1);
s16 go_delay(u8 *arg0);
s16 go_wait(u8 *arg0);
s16 go_send(void);
s16 go_dial(u8 *arg0);
void get_arg(s16 cmd, s16 k, u8 *word, s16 *nstr, s16 *nnum);
s16 get_word(u8 *arg0, u8 *arg1, u8 **arg2);
s16 WaitStringConnect(s16 arg0);
s16 WaitNstrRecv();
void sp_skip(void);
s32 AT_GC_DebugInit(void);
void pdump_init(void);

/* The dialler's buffers, assigned from ppp_cfg.c's (at_ppp_dial_*). */
typedef struct DialState {
    u8 **mValues;     /* 0x00: one per macro in scr_macro */
    s16 mNumValues;
    u8 *mStrings;     /* 0x08: the string arguments */
    s16 mNumStrings;
    s16 mStringSize;  /* 0x0E */
    u8 **mCmd;        /* 0x10: the command's arguments */
    s16 mNumArgs;
    s16 *mNumbers;    /* 0x18: the number arguments */
    s16 mNumNumbers;
    u8 *mLine;        /* 0x20: the script line */
    u8 *mWord;
    u8 *mOut;         /* 0x28: the expanded dial command */
    u8 *mSend;        /* 0x2C: the expanded send command */
    u8 *mWait;        /* 0x30: the expanded string to wait for */
    u8 *mRx;          /* 0x34: the last bytes received by go_wait */
    u8 *mResp;        /* 0x38: the modem's last bytes, newest at the end */
    s16 mLineSize;    /* 0x3C */
    s16 mWordSize;
    s16 mOutSize;
    s16 mSendSize;
    s16 mWaitSize;
    s16 mMax;         /* 0x46: size of mRx */
    s16 mRespSize;    /* 0x48 */
    void *mModem;     /* 0x4C: the default modem settings */
} DialState;

/* One script command's row in ArgTypeTbl: how many arguments it takes and
 * the kind of each (0 a string, 1 a number). */
typedef struct ScriptArgs {
    s32 mNum;
    s32 mKind[4];
} ScriptArgs;

void AT_PPP_DIAL_UnAssign(DialState *state);
void AT_PPP_DIAL_Assign(DialState *state);

DialState AT_PppDialParam;
s32 PP_ConnectRate;
s32 PP_ConnectCarrier;
s32 pp_wait_time_count;
s32 pp_wait_time_start;
const ScriptArgs ArgTypeTbl[5] = {
    {1, {0, 0, 0, 0}}, /* dial */
    {1, {0, 0, 0, 0}}, /* send */
    {2, {0, 1, 0, 0}}, /* wait */
    {1, {1, 0, 0, 0}}, /* delay */
    {0, {0, 0, 0, 0}}, /* terminal */
};
static const char* const scr_command[11] = {"DIAL", "dial", "SEND", "send", "WAIT", "wait", "DELAY", "delay", "TERMINAL", "terminal", 0};
const char* const scr_macro[6] = {"%t", "%u", "%p", "%i", "%%", 0};

void AT_PPP_DIAL_Term(void) {
    AT_PPP_DIAL_UnAssign(&AT_PppDialParam);
}

s32 AT_PPP_DIAL_Init(void) {
    AT_PPP_DIAL_Assign(&AT_PppDialParam);
    return 0;
}

/* Throws away whatever the modem has sent. */
static inline void ScriptDrain(void) {
    u16 n;
    u8 c[2];

    while (PP_direct_pk_stat(&n) == 0 && n != 0 && PP_direct_pk_recv(c, 1) == 0) {
    }
}

/* The script command named word: its number, or -1. The names come in
 * pairs (two spellings each). */
static inline s16 ScriptFindCmd(u8 *word) {
    s16 i;

    for (i = 0; scr_command[i] != NULL; i++) {
        if (AT_strcmp(word, scr_command[i]) == 0) {
            break;
        }
    }
    if (scr_command[i] == NULL) {
        return -1;
    }
    return i / 2;
}

/* Copies the next line of the script to dst and moves on to the line after
 * it. 0 at the end of the script. */
static inline s16 ScriptGetLine(u8 **line, u8 *dst) {
    u8 *src = *line;
    u8 c;

    if (*src == 0) {
        return 0;
    }
    while ((c = *src++) != 0) {
        if (c == '\n') {
            src++;
            break;
        }
        *dst++ = c;
    }
    *dst = 0;
    *line = src - 1;
    return 1;
}

/* Hands the modem to a terminal: waits until PPP is told the connection is up
 * (status 2). 0, or 4 when PPP is closing or leaves the dialling state. */
static inline s16 ScriptTerminal(void) {
    s16 r;

    PPP_ConnectionStatus = 9;
    r = 0;
    for (;;) {
        if ((s16)PPP_ConnectionStatus == 2) {
            break;
        }
        if ((s16)PPP_CloseRequest != 0 || (s16)PPP_ConnectionStatus != 9) {
            r = 4;
            break;
        }
        AT_SignalSemaphore(AT_PppTaskParam.mLock);
        AT_WaitTaskWithMiliSec(0x64);
        AT_WaitSemaphore(AT_PppTaskParam.mLock);
    }
    return r;
}

/* Runs a modem script, one command per line: a command word, then its
 * arguments. Returns 0 at the end of the script, else the failing code. */
s16 PP_GoScript(u8 *arg0, u8 *arg1) {
    s16 nstr;
    s16 nnum;
    s16 unused0; /* sizes the original frame */
    u8 *p;
    s16 ret;
    s16 cmd;
    s16 i;
    u8 *line;

    AT_PppDialParam.mValues[0] = FIELD(arg1, u8 **, 0x14);
    AT_PppDialParam.mValues[1] = FIELD(arg1, u8 **, 0xC);
    AT_PppDialParam.mValues[2] = FIELD(arg1, u8 **, 0x10);
    AT_PppDialParam.mValues[4] = (u8 *)"%";
    ScriptDrain();
    line = arg0;
    for (;;) {
        AT_PppDialParam.mCmd[0] = AT_PppDialParam.mCmd[1] = AT_PppDialParam.mCmd[2] = AT_PppDialParam.mCmd[3] = NULL;
        if (ScriptGetLine(&line, AT_PppDialParam.mLine) == 0) {
            break;
        }
        p = AT_PppDialParam.mLine;
        if (get_word(p, AT_PppDialParam.mWord, &p) == 0) {
            continue;
        }
        if ((cmd = ScriptFindCmd(AT_PppDialParam.mWord)) == -1) {
            ScriptDrain();
            return 4;
        }
        nstr = 0;
        i = 0;
        nnum = 0;
        for (; i < ArgTypeTbl[cmd].mNum; i++) {
            if (get_word(p, AT_PppDialParam.mWord, &p) == 0) {
                break;
            }
            get_arg(cmd, i, AT_PppDialParam.mWord, &nstr, &nnum);
        }
        switch (cmd) {
        case 0:
            ret = go_dial(arg1 + 0x88);
            break;
        case 1:
            ret = go_send();
            break;
        case 2:
            ret = go_wait(arg1 + 0x88);
            break;
        case 3:
            ret = go_delay(arg1 + 0x88);
            break;
        case 4:
            ret = ScriptTerminal();
            break;
        default:
            ret = 4;
            break;
        }
        if (ret != 0) {
            ScriptDrain();
            return ret;
        }
    }
    ScriptDrain();
    return 0;
}

/* Waits for the seconds in the command's argument, or in the settings
 * (0x8C) when it has none. 0, or 4 when PPP is closing. */
s16 go_delay(u8 *arg0) {
    s32 start;
    s32 now;
    u32 wait;
    s16 ret;

    ret = 0;
    AT_GetCurrentMiliSec(&start);
    if (AT_PppDialParam.mCmd[0] == NULL) {
        wait = FIELD(arg0, s16 *, 4) * 1000;
    } else {
        wait = *(s16 *)AT_PppDialParam.mCmd[0] * 1000;
    }
    for (;;) {
        if ((s16)PPP_CloseRequest != 0) {
            ret = 4;
            break;
        }
        AT_GetCurrentMiliSec(&now);
        if ((u32)(now - start) > wait) {
            break;
        }
        AT_SignalSemaphore(AT_PppTaskParam.mLock);
        AT_WaitTaskWithMiliSec(100);
        AT_WaitSemaphore(AT_PppTaskParam.mLock);
    }
    return ret;
}

/* Waits up to tmo seconds for the string s (len bytes, in any case) from the
 * modem. 0, or -1 on a timeout. */
static inline s16 WaitString(u8 *s, s32 len, s32 tmo) {
    AT_GetCurrentMiliSec(&pp_wait_time_start);
    pp_wait_time_count = tmo * 1000;
    if (len > AT_PppDialParam.mMax) {
        len = AT_PppDialParam.mMax;
    }
    if (WaitNstrRecv((s32)AT_PppDialParam.mRx, len) != 0) {
        return -1;
    }
    while (AT_strnicmp(AT_PppDialParam.mRx, s, (s16)len) != 0) {
        AT_memmove(AT_PppDialParam.mRx, AT_PppDialParam.mRx + 1, (s16)len - 1);
        if (WaitNstrRecv((s32)(AT_PppDialParam.mRx + (s16)len - 1), 1) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Waits for a string (its macros expanded) from the modem, for the seconds
 * in the second argument, or in the settings when it has none. */
s16 go_wait(u8 *arg0) {
    s32 o;
    s32 n;
    s32 i;
    s16 tmo;
    u8 c;

    o = 0;
    n = 0;
    *AT_PppDialParam.mWait = 0;
    while ((*AT_PppDialParam.mCmd)[n] != 0) {
        i = 0;
        for (; scr_macro[i] != NULL; i++) {
            if (AT_strncmp(scr_macro[i], *AT_PppDialParam.mCmd + n, AT_strlen(scr_macro[i])) == 0) {
                break;
            }
        }
        if (scr_macro[i] == NULL) {
            c = (*AT_PppDialParam.mCmd)[n];
            n++;
            AT_PppDialParam.mWait[o] = c;
            o++;
        } else {
            AT_strcat(AT_PppDialParam.mWait + o, AT_PppDialParam.mValues[i]);
            o += AT_strlen(AT_PppDialParam.mValues[i]);
            n += AT_strlen(scr_macro[i]);
        }
    }
    AT_PppDialParam.mWait[o] = 0;
    if (AT_PppDialParam.mCmd[1] == NULL) {
        tmo = *(s16 *)(arg0 + 4);
    } else {
        tmo = *(s16 *)AT_PppDialParam.mCmd[1];
    }
    if (WaitString(AT_PppDialParam.mWait, (s16)AT_strlen(AT_PppDialParam.mWait), tmo) != 0) {
        return 4;
    }
    return 0;
}

/* Send the dial command with its macros expanded, after draining
   whatever the modem still has to say. */
s16 go_send(void) {
    s32 o;
    s32 m;
    s32 i;
    u8 c;

    o = 0;
    m = 0;
    *AT_PppDialParam.mSend = 0;
    while ((*AT_PppDialParam.mCmd)[m] != 0) {
        i = 0;
        for (; scr_macro[i] != NULL; i++) {
            if (AT_strncmp(scr_macro[i], *AT_PppDialParam.mCmd + m, AT_strlen(scr_macro[i])) == 0) {
                break;
            }
        }
        if (scr_macro[i] == NULL) {
            c = (*AT_PppDialParam.mCmd)[m];
            m++;
            AT_PppDialParam.mSend[o] = c;
            o++;
        } else {
            AT_strcat(AT_PppDialParam.mSend + o, AT_PppDialParam.mValues[i]);
            o += AT_strlen(AT_PppDialParam.mValues[i]);
            m += AT_strlen(scr_macro[i]);
        }
    }
    AT_PppDialParam.mSend[o] = 0;
    ScriptDrain();
    if (PP_direct_pk_send(AT_PppDialParam.mSend, (u16)AT_strlen(AT_PppDialParam.mSend)) != 0) {
        return 4;
    }
    return 0;
}

typedef struct CfgArg {
    s16 m0;
    s16 m2;
    s16 m4;
    u8 pad6[6];
    char *mC;
} CfgArg;

/* Builds the dial command (the modem's prefix, the caller's number, then the
 * template with each scr_macro key replaced by its value), sends it and waits
 * for CONNECT. */
s16 go_dial(u8 *arg0) {
    CfgArg *a;
    u8 *ent;
    s32 k;
    s32 len;
    s32 pos;
    u8 c;

    a = (CfgArg *)arg0;
    ent = ppp_get_modem_property(arg0);
    if (ent == NULL) {
        return -3;
    }
    *AT_PppDialParam.mOut = 0;
    if (a->m0 == 0) {
        if (*(char **)(ent + 0xC) != NULL) {
            AT_strcpy(AT_PppDialParam.mOut, *(char **)(ent + 0xC));
        }
    } else if (*(char **)(ent + 0x10) != NULL) {
        AT_strcpy(AT_PppDialParam.mOut, *(char **)(ent + 0x10));
    }
    if (a->m2 != 0) {
        AT_strcat(AT_PppDialParam.mOut, a->mC);
    }
    len = AT_strlen(AT_PppDialParam.mOut);
    pos = 0;
    while ((*AT_PppDialParam.mCmd)[pos] != 0) {
        for (k = 0; scr_macro[k] != NULL; k++) {
            if (AT_strncmp(scr_macro[k], *AT_PppDialParam.mCmd + pos, AT_strlen(scr_macro[k])) == 0) {
                break;
            }
        }
        if (scr_macro[k] == NULL) {
            AT_PppDialParam.mOut[len] = (*AT_PppDialParam.mCmd)[pos];
            pos++;
            len++;
        } else {
            AT_strcat(AT_PppDialParam.mOut + len, AT_PppDialParam.mValues[k]);
            len += AT_strlen(AT_PppDialParam.mValues[k]);
            pos += AT_strlen(scr_macro[k]);
        }
    }
    if (len > 0) {
        c = ent[0x38];
        if (c != (u8)AT_PppDialParam.mOut[len - 1]) {
            AT_PppDialParam.mOut[len++] = c;
        }
    }
    AT_PppDialParam.mOut[len] = 0;
    ScriptDrain();
    if (PP_direct_pk_send(AT_PppDialParam.mOut, (u16)AT_strlen(AT_PppDialParam.mOut)) != 0) {
        return 4;
    }
    return WaitStringConnect(a->m4);
}

/* Stores a script command's argument k: a string (kind 0) into the next
 * string slot, a decimal number (kind 1) into the next number slot; the
 * argument list points at it. */
void get_arg(s16 cmd, s16 k, u8 *word, s16 *nstr, s16 *nnum) {
    s32 n;
    u8 *dst;
    s16 i;
    s16 v;

    if (ArgTypeTbl[cmd].mKind[k] == 0) {
        n = *nstr;
        dst = AT_PppDialParam.mStrings + n * AT_PppDialParam.mStringSize;
        AT_strcpy(dst, word);
        AT_PppDialParam.mCmd[k] = dst;
        *nstr = n + 1;
    }
    if (ArgTypeTbl[cmd].mKind[k] == 1) {
        n = *nnum;
        for (i = 0, v = 0; word[i] != 0; i++) {
            v *= 10;
            v += word[i] - '0';
        }
        AT_PppDialParam.mNumbers[n] = v;
        AT_PppDialParam.mCmd[k] = (u8 *)&AT_PppDialParam.mNumbers[n];
        *nnum = n + 1;
    }
}

static inline s16 CfgSkipSpaces(u8 *p) {
    s16 n = 0;
    while (*p++ == ' ') {
        n++;
    }
    return n;
}

/* Copies the next word of a script line to arg1 and sets *arg2 to the text
 * after it: a quoted string with \r, \n, \\, \" and \x escapes, or
 * anything up to a space, comma or quote. 0 at the end of the line.
 * The original gets \x wrong and so does this: it works out the value but
 * stores the second digit itself, and adds 10 to c - '0' for a to f. */
s16 get_word(u8 *arg0, u8 *arg1, u8 **arg2) {
    u8 c;
    s32 esc;
    s32 hex;
    s32 v;

    arg0 += CfgSkipSpaces(arg0);
    c = *arg0;
    if (c == 0) {
        return 0;
    }
    if (c == '"') {
        esc = 0;
        hex = 0;
        v = 0;
        arg0++;
        while ((c = *arg0++) != 0 && c != '\n') {
            if (hex != 0) {
                if (c >= '0' && c <= '9') {
                    v = v * 16 + (c - '0');
                    if (--hex == 0) {
                        *arg1++ = c;
                    }
                } else if (c >= 'a' && c <= 'f') {
                    v = v * 16 + (c - '0' + 10);
                    if (--hex == 0) {
                        *arg1++ = c;
                    }
                } else {
                    hex = 0;
                }
            } else if (esc != 0) {
                if (c == 'r') {
                    *arg1++ = '\r';
                } else if (c == 'n') {
                    *arg1++ = '\n';
                } else if (c == '\\') {
                    *arg1++ = '\\';
                } else if (c == '"') {
                    *arg1++ = '"';
                } else if (c == 'x') {
                    hex = 2;
                    v = 0;
                }
                esc = 0;
            } else if (c == '\\') {
                esc = 1;
            } else if (c == '"') {
                arg0++;
                break;
            } else {
                *arg1++ = c;
            }
        }
    } else {
        while ((c = *arg0++) != 0 && c != '\n') {
            if (c == ' ' || c == ',' || c == '"') {
                break;
            }
            *arg1++ = c;
        }
    }
    *arg1 = 0;
    arg0--;
    arg0 += CfgSkipSpaces(arg0);
    if (*arg0 == ',') {
        arg0++;
    }
    *arg2 = arg0;
    return 1;
}

/* The modem's settings (0x60 bytes, pppcb + 0x1C): whether it reports the
 * connect rate, the dial strings and the replies it gives. */
typedef struct ModemProp {
    u8 pad0[8];
    s16 mReportRate;  /* 0x08: read the rate after CONNECT */
    u8 padA[0x12];
    u8 *mConnect;     /* 0x1C */
    u8 *mFail[3];     /* 0x20: answers that mean failure (2) */
    u8 *mBusy[2];     /* 0x2C: answers that mean busy (3) */
    u8 pad34[4];
    u8 mRateEnd;      /* 0x38: the byte after the rate */
} ModemProp;

/* 0 if the receive buffer ends with s (ignoring case). */
#define RESP_ENDS_WITH(s)                                                    \
    (n = AT_strlen(s), AT_strnicmp(&AT_PppDialParam.mResp[AT_PppDialParam.mRespSize] - n, (s), n))

/* Waits up to tmo seconds (0x7FFF: for ever) for the modem's answer to a
 * dial: 0 on CONNECT (reading the rate after it when asked), 2 on a
 * failure reply, 3 when busy, 4 on a timeout, 1 without settings. */
s16 WaitStringConnect(s16 tmo) {
    ModemProp *m;
    s32 n;
    s32 i;
    u8 *p;
    s32 c;

    m = ppp_get_modem_property();
    if (m == NULL) {
        return 1;
    }
    AT_GetCurrentMiliSec(&pp_wait_time_start);
    if (tmo == 0x7FFF) {
        pp_wait_time_count = -1;
    } else {
        pp_wait_time_count = tmo * 1000;
    }
    AT_memset(AT_PppDialParam.mResp, 0, AT_PppDialParam.mRespSize);
    for (;;) {
        AT_memmove(AT_PppDialParam.mResp, AT_PppDialParam.mResp + 1, AT_PppDialParam.mRespSize - 1);
        if (WaitNstrRecv((s32)(AT_PppDialParam.mResp + AT_PppDialParam.mRespSize - 1), 1) != 0) {
            return 4;
        }
        if (RESP_ENDS_WITH(m->mConnect) == 0) {
            break;
        }
        if (RESP_ENDS_WITH(m->mFail[0]) == 0) {
            return 2;
        }
        if (RESP_ENDS_WITH(m->mFail[1]) == 0) {
            return 2;
        }
        if (RESP_ENDS_WITH(m->mFail[2]) == 0) {
            return 2;
        }
        if (RESP_ENDS_WITH(m->mBusy[0]) == 0) {
            return 3;
        }
        if (RESP_ENDS_WITH(m->mBusy[1]) == 0) {
            return 3;
        }
    }
    if (m->mReportRate != 0) {
        PP_ConnectRate = 0;
        for (i = 0; i < AT_PppDialParam.mRespSize - 1; i++) {
            if (WaitNstrRecv((s32)&AT_PppDialParam.mResp[i], 1) != 0) {
                return 4;
            }
            if (m->mRateEnd == AT_PppDialParam.mResp[i]) {
                break;
            }
        }
        AT_PppDialParam.mResp[i] = 0;
        p = AT_PppDialParam.mResp;
        p += CfgSkipSpaces(p);
        for (;;) {
            c = *p++;
            if (c < '0' || c > '9') {
                break;
            }
            PP_ConnectRate = PP_ConnectRate * 10 + (c - '0');
        }
    }
    PP_ConnectCarrier = PP_ConnectRate;
    return 0;
}

/* Reads len bytes from the modem into buf (K&R: callers pass the buffer as
 * an int), polling every 100 ms with the PPP task lock released. -1 if PPP is
 * closing or the wait set by the caller runs out. */
s16 WaitNstrRecv(buf, len)
s32 buf;
s16 len;
{
    u16 avail;
    s32 now;
    s32 unused0; /* sizes the original frame */
    s32 n;
    s32 left;
    u8 *p;

    left = len;
    p = (u8 *)buf;
    while (left > 0) {
        PP_direct_pk_stat(&avail);
        if (avail != 0) {
            n = left < avail ? left : avail;
            if (PP_direct_pk_recv(p, n) == 0) {
                p += n;
                left -= n;
                continue;
            }
        }
        AT_GetCurrentMiliSec(&now);
        if ((s16)PPP_CloseRequest != 0 || (u32)pp_wait_time_count == 0) {
            pp_wait_time_count = 0;
            return -1;
        }
        if ((u32)pp_wait_time_count != 0xFFFFFFFF && (u32)(now - pp_wait_time_start) > (u32)pp_wait_time_count) {
            pp_wait_time_count = 0;
            return -1;
        }
        AT_SignalSemaphore(AT_PppTaskParam.mLock);
        AT_WaitTaskWithMiliSec(0x64);
        AT_WaitSemaphore(AT_PppTaskParam.mLock);
    }
    return 0;
}

void sp_skip(void) {
    AT_DeleteSemaphore(DebugBufferSemaId);
}
