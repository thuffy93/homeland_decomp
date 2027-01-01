#ifndef GAME_ZONESOUND_H
#define GAME_ZONESOUND_H
// A zone's sound state on the host (0x40 bytes; src/shared/zone/ZoneSound115D38.cpp,
// alone ZoneSound115D38 / server ZoneSound115D38). Each setter sends a message to
// the zone's players. Names are placeholders.
#include "types.h"

class SZone;

// A music slot: the track, its mode and a fade time.
struct SoundTrack {
    int mTrack;
    u8 mMode;
    u32 mTime;
};

class ZoneSound {
public:
    ZoneSound(SZone* zone) { Init(zone); }
    void Init(SZone* zone);
    void PlayMusic(int track, u8 mode, u32 time);
    void PlayMusic2(int track, u8 mode, u32 time);
    void PlayMusic3(int track, u8 mode, u32 time);
    void SetAmbience(int id);
    void PlayJingle(int track, u8 mode, u32 time);
    void SetJingleMode(u8 mode, u32 time);
    void StopJingle(u32 time);
    void SetFlag3C(int value);
    void Pause(u32 time);
    void Resume();
    void SetFlag3E(int value);
    void Send2DB(u8 a, u32 b);
    void Send2DC(u32 a);
    void PlaySe(int id, u8 a, u8 b, s16 c, int d);
    void PlaySe2(int id, u8 a, u8 b, u8 c, s16 d);
    void PlaySeAll(int id, u8 a, u8 b, s16 c);
    void StopSe(int id);
    void StopAllSe();
    void Send2E1(int id, u8 a);
    void Send2E2(int id, u8 a, u8 b);
    void SetVolume(u8 volume);
    void SendAll();

    /* 0x00 */ SoundTrack mMusic[3];
    /* 0x24 */ int mAmbience;
    /* 0x28 */ SoundTrack mJingle;
    /* 0x34 */ u8 mVolume;
    /* 0x38 */ SZone* mZone;
    /* 0x3C */ u8 mDanger;
    /* 0x3D */ u8 mPaused;
    /* 0x3E */ u8 mQuiet;
};

#endif
