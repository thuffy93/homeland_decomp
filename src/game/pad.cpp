// main.dol 0x80021900-0x80022FAC: the controllers. Each frame the pads are
// read into a two-entry history (with the sticks scaled and the triggers
// given a dead zone), then turned into button words: the stick directions
// as extra bits, edge-triggered presses and auto-repeat. A player's pad
// (PlayerPad) is usable only while no menu above its focus level holds it.
// Rumble stops after 60 frames. Everything is called by address (the RELs
// too), so the address names are kept. Pad.h is the other units' view.


extern "C" {
void* memset(void* dst, int c, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
double atan2(double y, double x);
}

struct PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerL;
    u8 triggerR;
    u8 analogA;
    u8 analogB;
    s8 err;
};

extern "C" {
int PADInit();
u32 PADRead(PADStatus* status);
int PADReset(u32 mask);
void PADControlMotor(s32 chan, u32 command);
}

// A controller's state (gPads[port]).
struct PadState {
    /* 0x00 */ PADStatus mStatus;
    /* 0x0C */ u32 mButtons;   // held, with the stick directions
    /* 0x10 */ u32 mPressed;   // went down this frame
    /* 0x14 */ u32 mRepeat;    // auto-repeating
    /* 0x18 */ u32 mPrev;      // last frame's mButtons
    /* 0x1C */ u8 mRepeatTimer[2];
    /* 0x1E */ u8 mRepeatDelay;
    /* 0x1F */ u8 mRepeatRate;
    /* 0x20 */ int mMode;
    /* 0x24 */ s8 mClearPending;
    /* 0x25 */ s8 mLocked;
};

// A frame of PADRead results.
struct PadHistory {
    /* 0x00 */ u32 mMask;
    /* 0x04 */ PADStatus mStatus[4];
};

// A player's controller.
struct PlayerPad {
    /* 0x0 */ u8 mPort;
    /* 0x4 */ int mLevel; // focus level (9: always usable)
};

struct Angle {
    f32 value;
    f32 Distance(const Angle& other) const;
};
f32 NormalizeAngle(f32 a);
f32 GetDirAngle(s8 dir);

static u8 sUnused[0x24];

extern "C" {
extern u32 gPadChannelBits[]; // PAD_CHAN0_BIT...
extern char gMsgPppoePasswordNotSaved[];
extern char gMsgSavePppoePasswordToSkipEntry[];
extern char gMsgNintendoNotLiableForMisuse[];
extern char gMsgWavebirdMayLeakCredentials[];
extern char gMsgNintendoNotLiableForWavebird[];

extern const char* const gPasswordMessages[] = {
    gMsgPppoePasswordNotSaved, gMsgSavePppoePasswordToSkipEntry, gMsgNintendoNotLiableForMisuse, gMsgWavebirdMayLeakCredentials, gMsgNintendoNotLiableForWavebird, 0,
};

PadHistory gPadHistory[2];
PadState gPads[4];
u32 gPadRumbleFrames[4]; // frames since the rumble started
PadState gEmptyPadState;  // all zero, for an unusable pad
u8 gPadFocusCounts[4][7]; // the menus holding each pad, per focus level

u8 gPadInitialized; // PADInit done
s8 gPadConnected[4]; // connected
u8 gPadHistoryReadIndex;
u8 gPadHistoryWriteIndex;
volatile u16 gPadHistoryCount; // frames of history filled (volatile: every read reloads)
int gPadIdleFrames; // frames without input

void InitPads();
void FetchPadStatus();
void UpdatePads();
void UpdatePadButtons();
void StartPadRumble(u32 chan);
void UpdatePadState(PadState* p);
void SetPadMode(int mode, PlayerPad* pad);
void ClearPadInput(PlayerPad* pad);
void LockPadDirections(PlayerPad* pad);
void UnlockPadDirections(PlayerPad* pad);
void PollControllers();
void ScalePadStatus(PADStatus* s);
u32 ResolveDiagonalDirections(u32 buttons, u32 prev);
u32 StickToDirBits(s8 x, s8 y);
int StickToDir16(s8 x, s8 y);
f32 StickAngle(s8 x, s8 y);
f32 StickMagnitude(s8 x, s8 y);
int TrackPadStickDir16(f32* angle, PlayerPad* pad);
s8 GetMainStickDir8(s8 cur, PlayerPad* pad);
s8 GetSubStickDir8(s8 cur, PlayerPad* pad);
s8 SnapStickDir8(s8 cur, PlayerPad* pad, int dir, f32 angle);
void HoldPadFocus(PlayerPad* pad);
void ReleasePadFocus(PlayerPad* pad);
u8 IsPadUsable(PlayerPad* pad);
int IsPadConnected(u8 chan);
void ClearPadDirections(PadState* p);
}

static const u32 sDirBits[8] = {4, 6, 2, 10, 8, 9, 1, 5};

// sqrtf with the Newton constants as literals.
static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

static inline PadState* StateOf(PlayerPad* pad) {
    return &gPads[pad->mPort];
}

static inline int MainDir(PlayerPad* pad) {
    return IsPadUsable(pad) ? StickToDir16(StateOf(pad)->mStatus.stickX, StateOf(pad)->mStatus.stickY)
                            : -1;
}

static inline f32 MainAngle(PlayerPad* pad) {
    return IsPadUsable(pad) ? StickAngle(StateOf(pad)->mStatus.stickX, StateOf(pad)->mStatus.stickY)
                            : 0.0f;
}

static inline int SubDir(PlayerPad* pad) {
    return IsPadUsable(pad)
               ? StickToDir16(StateOf(pad)->mStatus.substickX, StateOf(pad)->mStatus.substickY)
               : -1;
}

static inline f32 SubAngle(PlayerPad* pad) {
    return IsPadUsable(pad)
               ? StickAngle(StateOf(pad)->mStatus.substickX, StateOf(pad)->mStatus.substickY)
               : 0.0f;
}

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

// The trigger's dead zones: 0-30 reads 0, over 180 reads 150.
static inline u8 TriggerDeadZone(u8 v) {
    return v > 180 ? 150 : (v > 30 ? v - 30 : 0);
}

extern "C" void InitPads() {
    if (!gPadInitialized) {
        PADInit();
        gPadInitialized = 1;
    }
    gPadHistoryCount = 0;
    gPadHistoryWriteIndex = 0;
    gPadHistoryReadIndex = 0;
    memset(gPadHistory, 0, sizeof(gPadHistory));
    memset(gPads, 0, sizeof(gPads));
    memset(&gEmptyPadState, 0, sizeof(gEmptyPadState));
    for (int i = 0; i < 4; i++) {
        gPadConnected[i] = 0;
        gPadRumbleFrames[i] = 60;
        gPads[i].mRepeatDelay = 10;
        gPads[i].mRepeatRate = 3;
        gPads[i].mMode = 0;
        for (int j = 0; j < 7; j++) {
            gPadFocusCounts[i][j] = 0;
        }
    }
    gPadIdleFrames = 0;
}

extern "C" void FetchPadStatus() {
    if (!gPadInitialized) {
        while (true) {}
    }
    PollControllers();
    u32 delay = gPadHistoryCount;
    if (delay) {
        gPadHistoryCount = delay - 1;
    }
    if (delay == 0) {
        gPadHistoryReadIndex = (gPadHistoryReadIndex + 1) % 2;
    }
    for (int i = 0; i < 4; i++) {
        memcpy(&gPads[i], &gPadHistory[gPadHistoryReadIndex].mStatus[i], sizeof(PADStatus));
    }
    gPadHistoryReadIndex = (gPadHistoryReadIndex + 3) % 2;
}

extern "C" void UpdatePads() {
    if (!gPadInitialized) {
        while (true) {}
    }
    for (int i = 0; i < 4; i++) {
        if (gPadRumbleFrames[i] <= 60) {
            gPadRumbleFrames[i]++;
            if (gPadRumbleFrames[i] == 60 && gPadConnected[i]) {
                PADControlMotor(i, 2);
            }
        }
    }
    FetchPadStatus();
    UpdatePadButtons();
}

extern "C" void UpdatePadButtons() {
    gPadIdleFrames++;
    for (int i = 0; i < 4; i++) {
        UpdatePadState(&gPads[i]);
    }
}

extern "C" void StartPadRumble(u32 chan) {
    if (chan >= 4) {
        while (true) {}
    }
    if (gPadConnected[chan]) {
        gPadRumbleFrames[chan] = 0;
        PADControlMotor(chan, 1);
    }
}

extern "C" void UpdatePadState(PadState* p) {
    u32 prev = p->mPrev;
    p->mButtons = p->mStatus.button;
    u32 dirL = StickToDirBits(p->mStatus.stickX, p->mStatus.stickY);
    u32 dirR = StickToDirBits(p->mStatus.substickX, p->mStatus.substickY);
    if (p->mMode == 0 || p->mMode == 2) {
        p->mButtons = ResolveDiagonalDirections(p->mButtons, p->mPrev);
        dirL = ResolveDiagonalDirections(dirL, p->mPrev >> 16);
        dirR = ResolveDiagonalDirections(dirR, p->mPrev >> 20);
        prev = ResolveDiagonalDirections(p->mPrev, p->mButtons);
    }
    p->mButtons |= dirL << 16;
    p->mButtons |= dirR << 20;
    if (p->mStatus.triggerL >= 70.0f) {
        p->mButtons |= 0x40;
    }
    if (p->mStatus.triggerR >= 70.0f) {
        p->mButtons |= 0x20;
    }
    p->mButtons |= ((p->mButtons | (p->mButtons >> 16)) & 0xF) << 24;
    if (p->mButtons != p->mPrev) {
        gPadIdleFrames = 0;
    }
    p->mPressed = p->mButtons & ~p->mPrev;
    p->mRepeat = 0;
    for (u32 k = 0; k < 2; k++) {
        u8* timer = k == 0 ? &p->mRepeatTimer[0] : &p->mRepeatTimer[1];
        u32 held = p->mButtons & (k == 0 ? 0x0FFF000F : 0x1F70);
        if (held) {
            if (held & ~p->mPrev) {
                p->mRepeat |= held;
                *timer = p->mRepeatDelay;
            } else if (--*timer == 0) {
                p->mRepeat |= held;
                *timer = p->mRepeatRate;
            }
        }
    }
    p->mPrev = p->mButtons;
    if (p->mClearPending) {
        p->mPressed = 0;
        p->mRepeat = 0;
        p->mRepeatTimer[0] = p->mRepeatTimer[1] = p->mRepeatDelay;
        p->mClearPending = 0;
    }
    if (p->mLocked) {
        u32 cur = p->mButtons & 0x0FFF000F;
        if (cur == 0 || cur != (prev & 0x0FFF000F)) {
            p->mLocked = 0;
        } else {
            ClearPadDirections(p);
        }
    }
}

extern "C" void SetPadMode(int mode, PlayerPad* pad) {
    if (IsPadUsable(pad)) {
        PadState* s = StateOf(pad);
        if (s->mMode != mode) {
            s->mMode = mode;
            ClearPadInput(pad);
        }
    }
}

extern "C" void ClearPadInput(PlayerPad* pad) {
    if (IsPadUsable(pad)) {
        PadState* s = StateOf(pad);
        s->mClearPending = 1;
        s->mPressed = 0;
        s->mRepeat = 0;
    }
}

extern "C" void LockPadDirections(PlayerPad* pad) {
    if (IsPadUsable(pad)) {
        PadState* s = StateOf(pad);
        s->mLocked = 1;
        ClearPadDirections(s);
    }
}

extern "C" void UnlockPadDirections(PlayerPad* pad) {
    if (IsPadUsable(pad)) {
        StateOf(pad)->mLocked = 0;
    }
}

static inline bool IsFull(u16 n) {
    return n >= 2;
}

extern "C" void PollControllers() {
    int i;
    PADStatus status[4];
    u32 mask = PADRead(status);
    for (i = 0; i < 4; i++) {
        if (mask & gPadChannelBits[i]) {
            gPadConnected[i] = 1;
        } else {
            gPadConnected[i] = 0;
            gPadRumbleFrames[i] = 60;
        }
    }
    if (gPadHistoryCount >= 2) {
        gPadHistoryWriteIndex = (gPadHistoryWriteIndex + 1) % 2;
    }
    u16 n = gPadHistoryCount;
    if (!IsFull(n)) {
        gPadHistoryCount = n + 1;
    }
    PadHistory* h = &gPadHistory[gPadHistoryWriteIndex];
    h->mMask = mask;
    memcpy(h->mStatus, status, sizeof(status));
    for (i = 0; i < 4; i++) {
        ScalePadStatus(&h->mStatus[i]);
    }
    gPadHistoryWriteIndex = (gPadHistoryWriteIndex + 3) % 2;
    u32 reset = 0;
    for (i = 0; i < 4; i++) {
        if (status[i].err == -1) {
            reset |= gPadChannelBits[i];
            gPadRumbleFrames[i] = 60;
        }
    }
    if (reset) {
        PADReset(reset);
    }
}

extern "C" void ScalePadStatus(PADStatus* s) {
    f32 scale;
    f32 mag = SqrtF(s->stickX * s->stickX + s->stickY * s->stickY);
    if (mag < 15.0f) {
        scale = 0.0f;
    } else if (mag > 71.0f) {
        scale = 100.0f / mag;
    } else {
        scale = 1.4084507f;
    }
    s->stickX = s->stickX * scale;
    s->stickY = s->stickY * scale;
    mag = SqrtF(s->substickX * s->substickX + s->substickY * s->substickY);
    if (mag < 15.0f) {
        scale = 0.0f;
    } else if (mag > 59.0f) {
        scale = 100.0f / mag;
    } else {
        scale = 1.6949153f;
    }
    s->substickX = s->substickX * scale;
    s->substickY = s->substickY * scale;
    s->triggerL = TriggerDeadZone(s->triggerL);
    s->triggerL *= 0.6666667f;
    s->triggerR = TriggerDeadZone(s->triggerR);
    s->triggerR *= 0.6666667f;
    s->analogA = TriggerDeadZone(s->analogA);
    s->analogA *= 0.6666667f;
    s->analogB = TriggerDeadZone(s->analogB);
    s->analogB *= 0.6666667f;
}

// Of a diagonal (two adjacent directions held), keeps the newer direction.
extern "C" u32 ResolveDiagonalDirections(u32 b, u32 prev) {
    if ((b & 0xA) == 0xA) {
        if (prev & 8) {
            b &= ~2;
        } else {
            b &= ~8;
        }
    } else if ((b & 6) == 6) {
        if (prev & 4) {
            b &= ~2;
        } else {
            b &= ~4;
        }
    } else if ((b & 9) == 9) {
        if (prev & 8) {
            b &= ~1;
        } else {
            b &= ~8;
        }
    } else if ((b & 5) == 5) {
        if (prev & 4) {
            b &= ~1;
        } else {
            b &= ~4;
        }
    }
    return b;
}

extern "C" u32 StickToDirBits(s8 x, s8 y) {
    if (StickMagnitude(x, y) < 70.0f) {
        return 0;
    }
    f32 a = WrapAngle(0.3926991f + StickAngle(x, y));
    return sDirBits[(u32)(a / 0.7853982f)];
}

extern "C" int StickToDir16(s8 x, s8 y) {
    if (StickMagnitude(x, y) < 70.0f) {
        return -1;
    }
    f32 a = WrapAngle(0.19634955f + StickAngle(x, y));
    return a / 0.3926991f;
}

extern "C" f32 StickAngle(s8 x, s8 y) {
    f32 a = 1.5707964f + (f32)atan2(y, x);
    if (a < 0.0f) {
        a += 6.2831855f;
    }
    return a;
}

extern "C" f32 StickMagnitude(s8 x, s8 y) {
    return SqrtF(y * y + x * x);
}

extern "C" int TrackPadStickDir16(f32* angle, PlayerPad* pad) {
    if (!IsPadUsable(pad)) {
        return -1;
    }
    int dir = MainDir(pad);
    if ((s8)dir == -1) {
        return dir;
    }
    f32 a = MainAngle(pad);
    f32 d = a - *angle;
    if ((d > 0.034906585f && d < 6.248279f) || (d < -0.034906585f && d > -6.248279f)) {
        *angle = a;
    }
    if (!(*angle >= 0.0f)) {
        while (true) {}
    }
    f32 b = 0.19634955f + *angle;
    if (b >= 6.2831855f) {
        b -= 6.2831855f;
    }
    return 16.0f * (b / 6.2831855f);
}

extern "C" s8 GetMainStickDir8(s8 cur, PlayerPad* pad) {
    int dir = MainDir(pad);
    return SnapStickDir8(cur, pad, dir, MainAngle(pad));
}

extern "C" s8 GetSubStickDir8(s8 cur, PlayerPad* pad) {
    int dir = SubDir(pad);
    return SnapStickDir8(cur, pad, dir, SubAngle(pad));
}

extern "C" s8 SnapStickDir8(s8 cur, PlayerPad* pad, int dir, f32 angle) {
    if (cur != -1 && cur % 2 != 0) {
        while (true) {}
    }
    if ((s8)dir == -1) {
        return -1;
    }
    if (cur != -1) {
        Angle b;
        Angle a;
        a.value = NormalizeAngle(angle);
        int c = cur;
        b.value = GetDirAngle(c);
        f32 dist = b.Distance(a);
        if (dist < 0.7853982f * ((c / 2) % 2 == 0 ? 0.6f : 0.8f)) {
            return cur;
        }
    }
    f32 x = WrapAngle(0.3926991f + angle);
    return (s8)(s8)(x / 0.7853982f) * 2;
}

extern "C" void HoldPadFocus(PlayerPad* pad) {
    if (pad->mPort >= 4) {
        while (true) {}
    }
    if (pad->mLevel > 0) {
        gPadFocusCounts[pad->mPort][pad->mLevel - 1]++;
    }
}

extern "C" void ReleasePadFocus(PlayerPad* pad) {
    if (pad->mPort >= 4) {
        while (true) {}
    }
    if (pad->mLevel > 0) {
        if (gPadFocusCounts[pad->mPort][pad->mLevel - 1] == 0) {
            while (true) {}
        }
        gPadFocusCounts[pad->mPort][pad->mLevel - 1]--;
    }
}

extern "C" u8 IsPadUsable(PlayerPad* pad) {
    if (pad->mPort >= 4) {
        return 0;
    }
    if (pad->mLevel == 9) {
        return 1;
    }
    for (int i = pad->mLevel; i < 7; i++) {
        if (gPadFocusCounts[pad->mPort][i]) {
            return 0;
        }
    }
    return 1;
}

extern "C" int IsPadConnected(u8 chan) {
    if (chan < 4) {
        return gPads[chan].mStatus.err == 0 ? 1 : 0;
    }
    return 0;
}

extern "C" void ClearPadDirections(PadState* p) {
    p->mStatus.button &= 0xFFF0;
    p->mStatus.stickX = 0;
    p->mStatus.stickY = 0;
    p->mStatus.substickX = 0;
    p->mStatus.substickY = 0;
    p->mButtons &= 0xF000FFF0;
    p->mPressed &= 0xF000FFF0;
    p->mRepeat &= 0xF000FFF0;
    p->mRepeatTimer[0] = p->mRepeatDelay;
}
