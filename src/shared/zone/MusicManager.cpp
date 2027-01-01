// The music and sound manager (client and alone): five music slots (the
// field, battle and danger tunes, a jingle and the event tune) of which
// the right one plays for the player's situation, the host's messages
// that set them, and the sound effect helpers. Placeholder names.
// PlaySituationTune has C++ linkage (PlaySituationTune__Fv): as an extern "C"
// function with its by-value ObjectRange copy MWCC held it back and emitted it
// after PlaySoundAt, while the original has it right after PsOn_02DC. The
// alone unit (MusicManager) is Matching.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MusicManager.h"
#endif
#include "game/CCreature.h"
#include "game/Camera.h"
#include "game/common.h"

extern "C" {
void StopAllTunes();                           // stops the music (main.dol)
void FadeOutTune(int id, int frames);         // fades a tune out
void PlayTuneFadeIn(int id, u8 volume, int frames, u8 force); // plays a tune
void StopTune(int id);                     // frees a tune
void CacheTuneFiles(int id, int slot);           // loads a tune
void FadeTuneVolume(int id, u8 volume, int frames); // sets a tune's volume
const char* TuneName(int id); // the tune's name
void SetGameSoundMuted(u8 on);
u8 IsDiscDriveError();                             // the game is paused
void QueueSound(int id, u8 volume, u8 pan, int delay, int fade, u8 force); // plays a sound
void PlaySoundAtPosition(int id, const Vec3& pos, u8 volume, s16 delay, u8 a);
void StopSound(int id);
void StopAllSounds();
void FadeOutSound(int id, int volume);
void FadeSoundVolume(int id, int a, int b);
void SetListedSoundGroups(int count, const int* ids);  // loads sounds
void PopListedSoundGroups();
extern u8 gDiscWaitAllowed;
}
extern "C" CCreature* GetLinkedCreature(CCreature* c, int which); // the next creature bound to it
extern CCreature* gLocalPlayer;
#ifdef MODULE_ALONE
extern "C" int gNotFirstPlay; // 0: the first-play adventure, 1: every other scene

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

void PlaySituationTune();

extern "C" void InitMusic() {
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
    StopAllTunes();
}

extern "C" void fn_3_83878() {}

// Fades the music out over frames (in 1/50 steps).
extern "C" void FadeOutMusic(int frames) {
    if (sPlaying != 0xFF) {
        FadeOutTune(sPlaying, frames / 50);
        sPlaying = 0xFF;
        sPlayingVolume = 0;
    }
}

extern "C" void PlayTuneUnlessPaused(int id, u8 volume, int frames, u8 force) {
    if (!sPaused) {
        PlayTuneFadeIn(id, volume, frames, force);
    }
}

#ifdef MODULE_ALONE
extern "C" void SetMusicSlot(MusicSlot* s, int slot, int id, u8 volume, int fade);

// Sets the event tune and plays it at once.
extern "C" void PlayEventTune(int id, u8 volume, int fade) {
    sMuted = 0;
    SetMusicSlot(&sEvent, 3, id, volume, fade);
    if (sPaused || id == 0xFF) {
        StopAllTunes();
    } else if (id == sPlaying) {
        FadeTuneVolume(id, volume, fade / 50);
        sPlayingVolume = volume;
    } else {
        FadeOutMusic(2000);
        sPlaying = id;
        sPlayingVolume = volume;
        TuneName(id);
        PlayTuneUnlessPaused(id, volume, fade / 50, 1);
    }
}
#endif

extern "C" void StopAndFreeTune(int id) {
    if (sPlaying == id) {
        sPlaying = 0xFF;
        sPlayingVolume = 0;
    }
    if (id != 0xFF) {
        StopTune(id);
    }
}

extern "C" void LoadJingleTune(int id) {
    if (sJingle != id) {
        sJingle = id;
        if (id != 0xFF) {
            CacheTuneFiles(id, 3);
        }
    }
}

extern "C" void SetMusicSlot(MusicSlot* s, int slot, int id, u8 volume, int fade);

extern "C" void PsOn_02D0(const MusicMsg* msg) {
    SetMusicSlot(&sField, 0, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

extern "C" void PsOn_02D1(const MusicMsg* msg) {
    SetMusicSlot(&sBattle, 1, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

extern "C" void PsOn_02D2(const MusicMsg* msg) {
    SetMusicSlot(&sDanger, 2, msg->mId, msg->mVolume, msg->mFade);
    PlaySituationTune();
}

extern "C" void PsOn_02D3(const u8* msg) {
    LoadJingleTune(msg[0]);
}

extern "C" void PsOn_02D4(const MusicMsg* msg) {
    sMuted = 0;
    SetMusicSlot(&sEvent, 3, msg->mId, msg->mVolume, msg->mFade);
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
    SetMusicSlot(&sField, 0, msg->mField.mId, msg->mField.mVolume, msg->mField.mFade);
    SetMusicSlot(&sBattle, 1, msg->mBattle.mId, msg->mBattle.mVolume, msg->mBattle.mFade);
    SetMusicSlot(&sDanger, 2, msg->mDanger.mId, msg->mDanger.mVolume, msg->mDanger.mFade);
    SetMusicSlot(&sEvent, 3, msg->mEventId, msg->mEventVolume, msg->mEventFade);
    LoadJingleTune(msg->mJingle);
    SetGameSoundMuted(sQuiet != 0);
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
        FadeTuneVolume(sPlaying, volume, fade);
        sPlayingVolume = msg->mVolume;
    }
}

extern "C" void PsOn_02D6(const int* msg) {
    if (sEvent.mId != 0xFF) {
        if (sPlaying == sEvent.mId) {
            FadeOutTune(sPlaying, msg[0] / 50);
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
        SetGameSoundMuted(1);
    } else {
        SetGameSoundMuted(0);
        PlaySituationTune();
    }
}

extern "C" void SetMusicSlot(MusicSlot* s, int slot, int id, u8 volume, int fade) {
    if (s->mId != id) {
        if (sPlaying == s->mId) {
            FadeOutMusic(2000);
        }
        s->mId = id;
        if (slot >= 0 && id != 0xFF) {
            CacheTuneFiles(id, slot);
        }
    } else if (s->mVolume != volume) {
        if (sPlaying == id && id != 0xFF) {
            FadeTuneVolume(id, volume, fade);
        }
        sPlayingVolume = volume;
    }
    s->mVolume = volume;
    s->mFade = fade;
}

extern "C" void FadeMusicVolume(u8 volume, int fade);
extern "C" void RestoreMusicVolume(int fade);

extern "C" void PsOn_02DB(const VolumeMsg* msg) {
    FadeMusicVolume(msg->mVolume, msg->mFade);
}

extern "C" void PsOn_02DC(const int* msg) {
    RestoreMusicVolume(msg[0]);
}

// Plays the tune for the player's situation.
void PlaySituationTune() {
    CCreature* p = gLocalPlayer;
    if (sPaused) {
        StopAllTunes();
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
            FadeTuneVolume(sEvent.mId, s->mVolume, s->mFade / 50);
            sPlayingVolume = s->mVolume;
        } else {
            FadeOutMusic(2000);
            MusicSlot* s = &sEvent;
            sPlaying = sEvent.mId;
            sPlayingVolume = s->mVolume;
            TuneName(sEvent.mId);
            PlayTuneUnlessPaused(sEvent.mId, s->mVolume, s->mFade / 50, 1);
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
    if (!danger && !gNotFirstPlay) {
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
            while ((c = GetLinkedCreature(c, 0)) != 0) {
                if (c->mActive49) {
                    bound = 1;
                    break;
                }
            }
            if (!bound) {
                while ((p = GetLinkedCreature(p, 1)) != 0) {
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
            FadeTuneVolume(s->mId, s->mVolume, s->mFade / 50);
            sPlayingVolume = s->mVolume;
        } else {
            FadeOutMusic(2000);
            sPlaying = s->mId;
            sPlayingVolume = s->mVolume;
            TuneName(s->mId);
            PlayTuneUnlessPaused(s->mId, s->mVolume, s->mFade / 50, 0);
        }
    } else {
        StopAllTunes();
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
            StopAndFreeTune(sPlaying);
        }
    } else if (sPaused) {
        sPaused = 0;
        resume = 1;
    }
    if (resume) {
        PlaySituationTune();
    }
}

extern "C" void PlayGameSound(int id, u8 volume, u8 pan, u8 fade, s16 delay, u8 force) {
    QueueSound(id, volume, pan, delay, fade, force);
}

void PlaySoundAt(int sound, const Vec3& pos, u8 volume, s16 delay) {
    PlaySoundAtPosition(sound, pos, volume, delay, 1);
}

extern "C" void StopGameSound(int id) {
    StopSound(id);
}

extern "C" void PlayBalloonTextSound() {
    QueueSound(0x13, sSoundVolume, 0x40, 0, 0, 0);
}

extern "C" void PlayBalloonTextSoundAt(const Vec3& pos, u8 a) {
    PlaySoundAtPosition(0x13, pos, sSoundVolume, 0, a);
}

struct SoundMsg {
    /* 0x0 */ u16 mId;
    /* 0x2 */ u8 mVolume;
    /* 0x3 */ u8 mPan;
    /* 0x4 */ s16 mDelay;
    /* 0x6 */ s8 mForce;
};

extern "C" void PsOn_02DD(const SoundMsg* msg) {
    PlayGameSound(msg->mId, msg->mVolume, msg->mPan, 0, msg->mDelay, msg->mForce != 0);
}

extern "C" void PsOn_02DE(const u16* msg) {
    StopGameSound(msg[0]);
}

extern "C" void PsOn_02DF() {
    StopAllSounds();
}

struct SoundMsg2 {
    /* 0x0 */ u16 mId;
    /* 0x2 */ u8 mVolume;
    /* 0x3 */ u8 mPan;
    /* 0x4 */ u8 mFade;
    /* 0x6 */ s16 mDelay;
};

extern "C" void PsOn_02E0(const SoundMsg2* msg) {
    PlayGameSound(msg->mId, msg->mVolume, msg->mPan, msg->mFade, msg->mDelay, 0);
}

extern "C" void PsOn_02E1(const SoundMsg* msg) {
    FadeOutSound(msg->mId, msg->mVolume);
}

extern "C" void PsOn_02E2(const SoundMsg* msg) {
    u8 a = msg->mVolume;
    FadeSoundVolume(msg->mId, a, msg->mPan);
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
    gDiscWaitAllowed = 1;
    SetListedSoundGroups(msg->mCount, ids);
    gDiscWaitAllowed = 0;
}

extern "C" void PsOn_02E5() {
    PopListedSoundGroups();
}

extern "C" void FadeMusicVolume(u8 volume, int fade) {
    if (sPlaying != 0xFF) {
        FadeTuneVolume(sPlaying, volume, fade / 50);
    }
}

extern "C" void RestoreMusicVolume(int fade) {
    if (sPlaying != 0xFF) {
        FadeTuneVolume(sPlaying, sPlayingVolume, fade / 50);
    }
}
