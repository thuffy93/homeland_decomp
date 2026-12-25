// main.dol 0x8002A8CC-0x8002B1C8: the background music player. A tune is a
// pair of DSP streams (sound/BGM/<name>_L.dsp and _R.dsp, played by
// bgm_stream.cpp) with a fading volume; a tune asked for while another plays
// waits in mNext until the first has stopped. Names are guesses.

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);

// The interrupt lock (interrupt_lock.cpp).
void LockInterrupts();
void UnlockInterrupts();
}

// One channel's DSP stream (bgm_stream.cpp; 0x140 bytes).
struct BgmStream {
    /* 0x000 */ u8 _000[0x133];
    /* 0x133 */ u8 mState;
    /* 0x134 */ u8 _134[0x140 - 0x134];

    int State() const { return mState; }
    bool Is(int state) const { return state == mState; }
};

// A value moving linearly to a target (ramp.cpp).
struct IntTween {
    /* 0x00 */ s32 mValue;
    /* 0x04 */ s32 mDelta;
    /* 0x08 */ s32 mTarget;
    /* 0x0C */ s32 mSteps;
    /* 0x10 */ u32 mLeft;

    void Set(s32 v) {
        mValue = mTarget = v;
        mLeft = 0;
    }
};

struct Bgm;

extern "C" {
// bgm_stream.cpp (the streams).
void BgmStreamInit(BgmStream* s);
void BgmStreamFree(BgmStream* s);
u8 BgmStreamStart(BgmStream* s, Bgm* owner, const char* path, u8 volume, int pan);
void BgmStreamStop(BgmStream* s);
void BgmStreamSetVolume(BgmStream* s, u8 volume);
u8 BgmStreamSameFormat(BgmStream* s, BgmStream* other);
u8 BgmStreamPlay(BgmStream* s);
void RegisterBgmStream(BgmStream* s);

void IntTweenStart(IntTween* t, s32 target, u32 steps);
s32 IntTweenStep(IntTween* t);
}

// Music muted (set elsewhere).
extern u8 gMasterMuted;

struct Bgm {
    /* 0x000 */ u32 mId;
    /* 0x004 */ u8 _004[0x20 - 0x4];
    /* 0x020 */ BgmStream mLeft;
    /* 0x160 */ BgmStream mRight;
    /* 0x2A0 */ char mName[0x40];
    /* 0x2E0 */ char mNext[0x40]; // queued tune
    /* 0x320 */ u8 mNextVolume;
    /* 0x324 */ int mNextFade;
    /* 0x328 */ IntTween mVolume;
    /* 0x33C */ u8 mStopAfterFade;
    /* 0x33D */ u8 mMuted;
    /* 0x340 */ int mState; // 0 idle, 1 playing, 5 stopping, 6 stopped
    /* 0x344 */ int m344;
};

extern "C" {
void StartBgm(Bgm* bgm, const char* name, u8 volume, int fade);
void QueueBgm(Bgm* bgm, const char* name, u8 volume, int fade);
void StopBgmStreams(Bgm* bgm);
}

char* gBgmDirectory = "sound/BGM/";
char* gBgmLeftSuffix = "_L.dsp";
char* gBgmRightSuffix = "_R.dsp";

// Builds the paths of a tune's two streams.
extern "C" void BuildBgmStreamPaths(const char* name, char* left, char* right) {
    strcpy(left, gBgmDirectory);
    strcat(left, name);
    strcat(left, gBgmLeftSuffix);
    strcpy(right, gBgmDirectory);
    strcat(right, name);
    strcat(right, gBgmRightSuffix);
}

extern "C" void InitBgm(Bgm* bgm, u32 id) {
    bgm->mId = id;
    BgmStreamInit(&bgm->mLeft);
    BgmStreamInit(&bgm->mRight);
    RegisterBgmStream(&bgm->mLeft);
    RegisterBgmStream(&bgm->mRight);
    bgm->mName[0] = 0;
    bgm->mNext[0] = 0;
    bgm->mNextVolume = 0;
    bgm->mNextFade = 0;
    bgm->mVolume.Set(0);
    bgm->mMuted = 0;
    bgm->mStopAfterFade = 0;
    bgm->mState = 0;
    bgm->m344 = 0;
}

extern "C" void FreeBgmStreams(Bgm* bgm) {
    BgmStreamFree(&bgm->mLeft);
    BgmStreamFree(&bgm->mRight);
}

// Plays a tune.
extern "C" void PlayBgm(Bgm* bgm, const char* name, u8 volume) {
    StartBgm(bgm, name, volume, 0);
}

// Stops the music (and drops the queued tune).
extern "C" void StopBgm(Bgm* bgm) {
    bgm->mNext[0] = 0;
    StopBgmStreams(bgm);
}

// Sets the volume.
extern "C" void SetBgmVolume(Bgm* bgm, u8 volume) {
    if (bgm->mNext[0]) {
        bgm->mNextVolume = volume;
        bgm->mNextFade = 0;
    } else if (bgm->mState == 5 || bgm->mState == 6) {
        StartBgm(bgm, bgm->mName, volume, 0);
    } else {
        bgm->mStopAfterFade = 0;
        bgm->mVolume.Set(volume);
        BgmStreamSetVolume(&bgm->mLeft, volume);
        BgmStreamSetVolume(&bgm->mRight, volume);
    }
}

extern "C" void PlayBgmFadeIn(Bgm* bgm, const char* name, u8 volume, int fade);

// Fades the volume to volume over fade frames.
extern "C" void FadeBgmVolume(Bgm* bgm, u8 volume, int fade) {
    if (bgm->mNext[0]) {
        bgm->mNextVolume = volume;
        bgm->mNextFade = fade;
    } else if (bgm->mState == 5 || bgm->mState == 6) {
        PlayBgmFadeIn(bgm, bgm->mName, volume, fade);
    } else {
        if (volume) {
            bgm->mStopAfterFade = 0;
        }
        IntTweenStart(&bgm->mVolume, volume, fade);
    }
}

// Plays a tune, fading it in over fade frames.
extern "C" void PlayBgmFadeIn(Bgm* bgm, const char* name, u8 volume, int fade) {
    StartBgm(bgm, name, volume, fade);
}

// Fades out over fade frames, then stops.
extern "C" void FadeOutBgm(Bgm* bgm, int fade) {
    bgm->mNext[0] = 0;
    bgm->mStopAfterFade = 1;
    IntTweenStart(&bgm->mVolume, 0, fade);
}

extern "C" void UpdateBgm(Bgm* bgm) {
    if (bgm->mState == 0) {
        return;
    }
    if (bgm->mVolume.mLeft != 0) {
        int volume = IntTweenStep(&bgm->mVolume);
        if (gMasterMuted) {
            BgmStreamSetVolume(&bgm->mLeft, 0);
            BgmStreamSetVolume(&bgm->mRight, 0);
        } else {
            BgmStreamSetVolume(&bgm->mLeft, volume);
            BgmStreamSetVolume(&bgm->mRight, volume);
        }
        if (bgm->mVolume.mLeft == 0) {
            if (volume == 0 && bgm->mStopAfterFade) {
                StopBgmStreams(bgm);
            }
            bgm->mStopAfterFade = 0;
        }
    } else if (bgm->mMuted != gMasterMuted) {
        bgm->mMuted = gMasterMuted;
        if (bgm->mMuted) {
            BgmStreamSetVolume(&bgm->mLeft, 0);
            BgmStreamSetVolume(&bgm->mRight, 0);
        } else {
            BgmStreamSetVolume(&bgm->mLeft, bgm->mVolume.mValue);
            BgmStreamSetVolume(&bgm->mRight, bgm->mVolume.mValue);
        }
    }
}

extern "C" void StartBgm(Bgm* bgm, const char* name, u8 volume, int fade) {
    char right[0x40];
    char left[0x40];
    if (bgm->mState != 0) {
        LockInterrupts();
        QueueBgm(bgm, name, volume, fade);
        StopBgmStreams(bgm);
        UnlockInterrupts();
        return;
    }
    if (!name || !name[0]) {
        bgm->mName[0] = 0;
        bgm->mNext[0] = 0;
        bgm->mState = 0;
        return;
    }
    LockInterrupts();
    strncpy(bgm->mName, name, 0x40);
    if (fade <= 0) {
        bgm->mVolume.Set(volume);
    } else {
        bgm->mVolume.Set(0);
        IntTweenStart(&bgm->mVolume, volume, fade);
        volume = 0;
    }
    bgm->mStopAfterFade = 0;
    char* r = right;
    BuildBgmStreamPaths(name, left, r);
    bgm->mNext[0] = 0;
    bgm->mState = 1;
    if (BgmStreamStart(&bgm->mLeft, bgm, left, volume, 0)) {
        if (!BgmStreamStart(&bgm->mRight, bgm, r, volume, 0x7F)) {
            BgmStreamStop(&bgm->mLeft);
        }
    } else {
        bgm->mState = 0;
    }
    UnlockInterrupts();
}

// Queues a tune.
extern "C" void QueueBgm(Bgm* bgm, const char* name, u8 volume, int fade) {
    strncpy(bgm->mNext, name, 0x40);
    bgm->mNextVolume = volume;
    bgm->mNextFade = fade;
}

// Stops the streams; once both have stopped, plays the queued tune.
extern "C" void StopBgmStreams(Bgm* bgm) {
    if (bgm->mState != 0 && bgm->mState != 6) {
        bgm->mState = 5;
        LockInterrupts();
        BgmStreamStop(&bgm->mLeft);
        BgmStreamStop(&bgm->mRight);
        bgm->mStopAfterFade = 0;
        UnlockInterrupts();
        if (bgm->mState == 5 && bgm->mLeft.State() == 0 && bgm->mRight.State() == 0) {
            bgm->mState = 0;
            StartBgm(bgm, bgm->mNext, bgm->mNextVolume, bgm->mNextFade);
        }
    }
}

// Called by a stream when its state changes.
extern "C" u8 OnBgmStreamState(Bgm* bgm, BgmStream* stream, int state) {
    BgmStream* other;
    if (stream == &bgm->mLeft) {
        other = &bgm->mRight;
    } else if (stream == &bgm->mRight) {
        other = &bgm->mLeft;
    } else {
        return 0;
    }
    bool same = other->Is(state);
    if (state == 0) {
        if (same) {
            if (bgm->mState == 5) {
                return 1;
            }
            bgm->mState = 0;
            StartBgm(bgm, bgm->mNext, bgm->mNextVolume, bgm->mNextFade);
        } else {
            bgm->mState = 6;
        }
        return 1;
    }
    if (bgm->mState == 6) {
        switch (state) {
        case 1:
        case 2:
        case 3:
        case 4:
            BgmStreamStop(stream);
            return 0;
        }
        return 1;
    }
    switch (state) {
    case 2:
        if (same) {
            if (!BgmStreamSameFormat(stream, other)) {
                while (true) {
                }
            }
        }
        break;
    case 3:
        if (same) {
            LockInterrupts();
            u8 a = BgmStreamPlay(stream);
            u8 ok = 0;
            if (BgmStreamPlay(other) && a) {
                ok = 1;
            }
            UnlockInterrupts();
            return ok;
        }
        break;
    case 0:
        if (!same) {
            BgmStreamStop(other);
        }
        break;
    }
    bgm->mState = state;
    return 1;
}
