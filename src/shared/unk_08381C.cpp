// The music and sound manager (client and alone): five music slots (the
// field, battle and danger tunes, a jingle and the event tune) of which
// the right one plays for the player's situation, the host's messages
// that set them, and the sound effect helpers. Placeholder names.
// NONMATCHING: alone scores 100% but can't be flipped yet: our alone object
// emits PlaySituationTune after PlaySoundAt (MWCC holds back this extern "C"
// function with its by-value ObjectRange copy; it comes out after the next C++
// function, and in place with direct init), so alone.rel's checksum fails. Declared with C++ linkage
// (PlaySituationTune__Fv in both symbols.txt, its callers in CPlayer.cpp,
// CCreature.cpp, CMyPlayer_2.cpp and ModeManager.inc) it stays in place and the
// flipped unit links 5/5 (measured 2026-12-21, left as a proposal).
// Client PlaySituationTune is 98.7%, a register permutation (the original
// gives danger r31, the statics' base r30 and p r29; we give r31/r30/r29 to
// base, p and danger, as the alone original does).
// Lead: wrapping the first loop's fn_3_22EC0(c, 0) result in an identity
// inline makes it exact in both modules (tricks.py wrap_call); left out, no
// evidence of a real inline there. No change or worse: danger declared at the
// top, as int or bool, or set by a ternary; c declared at the top; a for loop;
// c as a Creature*; fn_3_22EC0's which as u8 (its definition's type).
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_08381C.h"
#endif
#include "game/CCreature.h"
#include "game/Camera.h"
#include "game/common.h"

extern "C" {
void fn_80029764();                           // stops the music (main.dol)
void fn_8002998C(int id, int frames);         // fades a tune out
void fn_80029868(int id, u8 volume, int frames, u8 force); // plays a tune
void fn_800296E8(int id);                     // frees a tune
void fn_80028E48(int id, int slot);           // loads a tune
void fn_800297D8(int id, u8 volume, int frames); // sets a tune's volume
const char* fn_80028E1C(int id); // the tune's name
void fn_800295C0(u8 on);
u8 IsDiscDriveError();                             // the game is paused
void fn_80029A78(int id, u8 volume, u8 pan, int delay, int fade, u8 force); // plays a sound
void fn_8002A3F8(int id, const Vec3& pos, int volume, int delay, int a);
void fn_80029D50(int id);
void fn_80029DE0();
void fn_8002A0E8(int id, int volume);
void fn_8002A048(int id, int a, int b);
void fn_800292FC(int count, const int* ids);  // loads sounds
void fn_80029400();
extern u8 lbl_804D78C2;
}
extern "C" CCreature* fn_3_22EC0(CCreature* c, int which); // the next creature bound to it
extern CCreature* gLocalPlayer;
#ifdef MODULE_ALONE
extern "C" int lbl_804D6DA4; // online (main.dol)

// A walk over the creatures in the object table (ObjectIters00B71C.cpp).
struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};
#endif

// A music slot: the tune, its volume and its fade time.
struct MusicSlot {
    /* 0x0 */ int mId; // 0xFF: none
    /* 0x4 */ u8 mVolume;
    /* 0x8 */ int mFade;
};
// A slot's message.
struct MusicMsg {
    /* 0x0 */ u8 mId;
    /* 0x1 */ u8 mVolume;
    /* 0x4 */ int mFade;
};

static MusicSlot sField;
static MusicSlot sBattle;
static MusicSlot sDanger;
static int sJingle;
static MusicSlot sEvent;
static s8 sDangerOn;
static s8 sMuted;
static s8 sQuiet;
static s8 sPaused;
static u8 sSoundVolume;
static volatile int sPlaying;
static u8 sPlayingVolume;

extern "C" void PlaySituationTune();

extern "C" void fn_3_8381C() {
    sField.mId = 0xFF;
    sBattle.mId = 0xFF;
    sDanger.mId = 0xFF;
    sJingle = 0xFF;
    sEvent.mId = 0xFF;
    sPlaying = 0xFF;
    sPlayingVolume = 0;
    sDangerOn = 0;
    sMuted = 0;
    sQuiet = 0;
    sPaused = 0;
    fn_80029764();
}

extern "C" void fn_3_83878() {}

// Fades the music out over frames (in 1/50 steps).
extern "C" void FadeOutMusic(int frames) {
    if (sPlaying != 0xFF) {
        fn_8002998C(sPlaying, frames / 50);
        sPlaying = 0xFF;
        sPlayingVolume = 0;
    }
}

extern "C" void fn_3_838D8(int id, u8 volume, int frames, u8 force) {
    if (!sPaused) {
        fn_80029868(id, volume, frames, force);
    }
}

#ifdef MODULE_ALONE
extern "C" void fn_3_83D74(MusicSlot* s, int slot, int id, u8 volume, int fade);

// Sets the event tune and plays it at once.
extern "C" void PlayEventTune(int id, u8 volume, int fade) {
    sMuted = 0;
    fn_3_83D74(&sEvent, 3, id, volume, fade);
    if (sPaused || id == 0xFF) {
        fn_80029764();
    } else if (id == sPlaying) {
        fn_800297D8(id, volume, fade / 50);
        sPlayingVolume = volume;
    } else {
        FadeOutMusic(2000);
        sPlaying = id;
        sPlayingVolume = volume;
        fn_80028E1C(id);
        fn_3_838D8(id, volume, fade / 50, 1);
    }
}
#endif

extern "C" void fn_3_83908(int id) {
    if (sPlaying == id) {
        sPlaying = 0xFF;
        sPlayingVolume = 0;
    }
    if (id != 0xFF) {
        fn_800296E8(id);
    }
}

extern "C" void fn_3_83958(int id) {
    if (sJingle != id) {
        sJingle = id;
        if (id != 0xFF) {
            fn_80028E48(id, 3);
        }
    }
}

extern "C" void fn_3_83D74(MusicSlot* s, int slot, int id, u8 volume, int fade);

extern "C" void PsOn_02D0(const MusicMsg* msg) {
    fn_3_83D74(&sField, 0, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

extern "C" void PsOn_02D1(const MusicMsg* msg) {
    fn_3_83D74(&sBattle, 1, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

extern "C" void PsOn_02D2(const MusicMsg* msg) {
    fn_3_83D74(&sDanger, 2, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

extern "C" void PsOn_02D3(const u8* msg) {
    fn_3_83958(msg[0]);
}

extern "C" void PsOn_02D4(const MusicMsg* msg) {
    sMuted = 0;
    fn_3_83D74(&sEvent, 3, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

// All the music at once (on entering a zone).
struct MusicAllMsg {
    /* 0x00 */ MusicMsg mField;
    /* 0x08 */ MusicMsg mBattle;
    /* 0x10 */ MusicMsg mDanger;
    /* 0x18 */ u8 mJingle;
    /* 0x19 */ u8 mEventId;
    /* 0x1A */ u8 mEventVolume;
    /* 0x1C */ int mEventFade;
    /* 0x20 */ u8 mSoundVolume;
    /* 0x21 */ s8 mDangerOn;
    /* 0x22 */ s8 mMuted;
    /* 0x23 */ s8 mQuiet;
};

extern "C" void PsOn_02CF(const MusicAllMsg* msg) {
    sDangerOn = msg->mDangerOn;
    sMuted = msg->mMuted;
    sQuiet = msg->mQuiet;
    sSoundVolume = msg->mSoundVolume;
    fn_3_83D74(&sField, 0, msg->mField.mId, msg->mField.mVolume, msg->mField.mFade);
    fn_3_83D74(&sBattle, 1, msg->mBattle.mId, msg->mBattle.mVolume, msg->mBattle.mFade);
    fn_3_83D74(&sDanger, 2, msg->mDanger.mId, msg->mDanger.mVolume, msg->mDanger.mFade);
    fn_3_83D74(&sEvent, 3, msg->mEventId, msg->mEventVolume, msg->mEventFade);
    fn_3_83958(msg->mJingle);
    fn_800295C0(sQuiet != 0);
    PlaySituationTune();
}

// The event tune's volume.
struct VolumeMsg {
    u8 mVolume;
    int mFade;
};

extern "C" void PsOn_02D5(const VolumeMsg* msg) {
    if (sPlaying == sEvent.mId) {
        u8 volume = msg->mVolume;
        int fade = msg->mFade / 50;
        fn_800297D8(sPlaying, volume, fade);
        sPlayingVolume = msg->mVolume;
    }
}

extern "C" void PsOn_02D6(const int* msg) {
    if (sEvent.mId != 0xFF) {
        if (sPlaying == sEvent.mId) {
            fn_8002998C(sPlaying, msg[0] / 50);
            sPlaying = 0xFF;
            sPlayingVolume = 0;
        }
        sEvent.mId = 0xFF;
    }
    PlaySituationTune();
}

extern "C" void PsOn_02D7(const s8* msg) {
    sDangerOn = msg[0];
    PlaySituationTune();
}

extern "C" void PsOn_02D8(const int* msg) {
    sMuted = 1;
    FadeOutMusic(msg[0]);
}

extern "C" void PsOn_02D9() {
    sMuted = 0;
    PlaySituationTune();
}

extern "C" void PsOn_02DA(const s8* msg) {
    if ((sQuiet = msg[0]) != 0) {
        if (sEvent.mId == 0xFF || sEvent.mId != sPlaying) {
            FadeOutMusic(2000);
        }
        fn_800295C0(1);
    } else {
        fn_800295C0(0);
        PlaySituationTune();
    }
}

extern "C" void fn_3_83D74(MusicSlot* s, int slot, int id, u8 volume, int fade) {
    if (s->mId != id) {
        if (sPlaying == s->mId) {
            FadeOutMusic(2000);
        }
        s->mId = id;
        if (slot >= 0 && id != 0xFF) {
            fn_80028E48(id, slot);
        }
    } else if (s->mVolume != volume) {
        if (sPlaying == id && id != 0xFF) {
            fn_800297D8(id, volume, fade);
        }
        sPlayingVolume = volume;
    }
    s->mVolume = volume;
    s->mFade = fade;
}

extern "C" void fn_3_844CC(u8 volume, int fade);
extern "C" void fn_3_84514(int fade);

extern "C" void PsOn_02DB(const VolumeMsg* msg) {
    fn_3_844CC(msg->mVolume, msg->mFade);
}

extern "C" void PsOn_02DC(const int* msg) {
    fn_3_84514(msg[0]);
}

// Plays the tune for the player's situation.
extern "C" void PlaySituationTune() {
    CCreature* p = gLocalPlayer;
    if (sPaused) {
        fn_80029764();
        sPlaying = 0xFF;
        sPlayingVolume = 0;
        return;
    }
    if (sMuted) {
        FadeOutMusic(2000);
        return;
    }
    if (p && p->mActive49 && sPlaying != 0x3F) {
        FadeOutMusic(2000);
        return;
    }
    if (sEvent.mId != 0xFF) {
        if (sEvent.mId == sPlaying) {
            MusicSlot* s = &sEvent;
            fn_800297D8(sEvent.mId, s->mVolume, s->mFade / 50);
            sPlayingVolume = s->mVolume;
        } else {
            FadeOutMusic(2000);
            MusicSlot* s = &sEvent;
            sPlaying = sEvent.mId;
            sPlayingVolume = s->mVolume;
            fn_80028E1C(sEvent.mId);
            fn_3_838D8(sEvent.mId, s->mVolume, s->mFade / 50, 1);
        }
        return;
    }
    if (sQuiet) {
        FadeOutMusic(2000);
        return;
    }
    u8 danger;
    if (p) {
        danger = p->CanGuard();
    } else {
        danger = 0;
    }
#ifdef MODULE_ALONE
    // Offline, any creature in danger counts.
    if (!danger && !lbl_804D6DA4) {
        ObjectRange r = ObjectRange(&gCamera, 0, 0x12);
        while (r.mCur < r.mEnd) {
            if ((*r.mCur)->CanGuard()) {
                danger = 1;
                break;
            }
            r.Next();
        }
    }
#endif
    MusicSlot* s;
    if (p && CreatureLinked(p)) {
        if (sDangerOn && danger) {
            s = &sDanger;
        } else {
            u8 bound = 0;
            CCreature* c = p;
            while ((c = fn_3_22EC0(c, 0)) != 0) {
                if (c->mActive49) {
                    bound = 1;
                    break;
                }
            }
            if (!bound) {
                while ((p = fn_3_22EC0(p, 1)) != 0) {
                    if (p->mActive49) {
                        bound = 1;
                        break;
                    }
                }
            }
            if (bound) {
                if (danger) {
                    s = &sDanger;
                } else {
                    s = &sField;
                }
            } else {
                s = &sBattle;
            }
        }
    } else if (danger) {
        s = &sDanger;
    } else {
        s = &sField;
    }
    if (s->mId != 0xFF) {
        if (s->mId == sPlaying) {
            fn_800297D8(s->mId, s->mVolume, s->mFade / 50);
            sPlayingVolume = s->mVolume;
        } else {
            FadeOutMusic(2000);
            sPlaying = s->mId;
            sPlayingVolume = s->mVolume;
            fn_80028E1C(s->mId);
            fn_3_838D8(s->mId, s->mVolume, s->mFade / 50, 0);
        }
    } else {
        fn_80029764();
        sPlaying = 0xFF;
        sPlayingVolume = 0;
    }
}

// Stops the music while paused.
extern "C" void UpdateMusicPause() {
    u8 resume = 0;
    if (IsDiscDriveError()) {
        if (!sPaused) {
            sPaused = 1;
            fn_3_83908(sPlaying);
        }
    } else if (sPaused) {
        sPaused = 0;
        resume = 1;
    }
    if (resume) {
        PlaySituationTune();
    }
}

extern "C" void fn_3_84218(int id, u8 volume, u8 pan, u8 fade, s16 delay, u8 force) {
    fn_80029A78(id, volume, pan, delay, fade, force);
}

void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay) {
    fn_8002A3F8(sound, pos, volume, delay, 1);
}

extern "C" void fn_3_84268(int id) {
    fn_80029D50(id);
}

extern "C" void fn_3_84288() {
    fn_80029A78(0x13, sSoundVolume, 0x40, 0, 0, 0);
}

extern "C" void fn_3_842C8(const Vec3& pos, int a) {
    fn_8002A3F8(0x13, pos, sSoundVolume, 0, a);
}

struct SoundMsg {
    /* 0x0 */ u16 mId;
    /* 0x2 */ u8 mA;
    /* 0x3 */ u8 mB;
    /* 0x4 */ s16 mD;
    /* 0x6 */ s8 mE;
};

extern "C" void PsOn_02DD(const SoundMsg* msg) {
    fn_3_84218(msg->mId, msg->mA, msg->mB, 0, msg->mD, msg->mE != 0);
}

extern "C" void PsOn_02DE(const u16* msg) {
    fn_3_84268(msg[0]);
}

extern "C" void PsOn_02DF() {
    fn_80029DE0();
}

struct SoundMsg2 {
    /* 0x0 */ u16 mId;
    /* 0x2 */ u8 mA;
    /* 0x3 */ u8 mB;
    /* 0x4 */ u8 mC;
    /* 0x6 */ s16 mD;
};

extern "C" void PsOn_02E0(const SoundMsg2* msg) {
    fn_3_84218(msg->mId, msg->mA, msg->mB, msg->mC, msg->mD, 0);
}

extern "C" void PsOn_02E1(const SoundMsg* msg) {
    fn_8002A0E8(msg->mId, msg->mA);
}

extern "C" void PsOn_02E2(const SoundMsg* msg) {
    u8 a = msg->mA;
    fn_8002A048(msg->mId, a, msg->mB);
}

extern "C" void PsOn_02E3(const u8* msg) {
    sSoundVolume = msg[0];
}

// Loads the sounds listed.
struct SoundListMsg {
    int mCount;
    u16 mIds[6];
};

extern "C" void PsOn_02E4(const SoundListMsg* msg) {
    int ids[6];
    for (int i = 0; i < msg->mCount; i++) {
        ids[i] = msg->mIds[i];
    }
    lbl_804D78C2 = 1;
    fn_800292FC(msg->mCount, ids);
    lbl_804D78C2 = 0;
}

extern "C" void PsOn_02E5() {
    fn_80029400();
}

extern "C" void fn_3_844CC(u8 volume, int fade) {
    if (sPlaying != 0xFF) {
        fn_800297D8(sPlaying, volume, fade / 50);
    }
}

extern "C" void fn_3_84514(int fade) {
    if (sPlaying != 0xFF) {
        fn_800297D8(sPlaying, sPlayingVolume, fade / 50);
    }
}
