// A zone's sound state on the host (alone unk_115D38, server unk_0A9C5C):
// the three music slots, the ambience, the jingle and the flags, each set
// with a message to everyone in the zone (ids 0x2CF-0x2E3), plus one-shot
// sounds and the saved sound list (SSound in the save, sent as 0x2E4).
// Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/HostMsg.h"
#include "game/main/mpsStream.h"
#include "game/SCreature.h"

#define HANG() while (true) {}

extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern "C" void fn_800187B8(void* s, void* dst, int n); // reads n bytes
void HostAddressAll();

#ifdef MODULE_SERVER
// The constructor of a 0x1C-byte element (server unk_0A6020 builds an
// array of them); it is placed first in this unit. Placeholder.
struct ServerCell1C {
    ServerCell1C();
};
ServerCell1C::ServerCell1C() {}
#endif

// A music slot: the track, its mode and a fade time.
struct SoundTrack {
    int mTrack;
    u8 mMode;
    u32 mTime;
};

class ZoneSound {
public:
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
    /* 0x3C */ u8 m3C;
    /* 0x3D */ u8 mPaused;
    /* 0x3E */ u8 m3E;
};

// The saved sound list.
static u16 sSoundList[5];
int sSoundCount; // also cleared by the game start (GameInit10E210.cpp)

void ZoneSound::Init(SZone* zone) {
    mZone = zone;
    mMusic[0].mTrack = 0xFF;
    mMusic[1].mTrack = 0xFF;
    mMusic[2].mTrack = 0xFF;
    mAmbience = 0xFF;
    mJingle.mTrack = 0xFF;
    m3C = 0;
    mPaused = 0;
    m3E = 0;
    mVolume = 0x32;
}

static inline void SendTrack(int id, int track, u8 mode, u32 time) {
    if (BeginHostMsg(id)) {
        HostWriteU8(track);
        HostWriteU8(mode);
        HostWriteSize(time);
        EndHostMsg();
    }
}

void ZoneSound::PlayMusic(int track, u8 mode, u32 time) {
    mMusic[0].mTrack = track;
    mMusic[0].mMode = mode;
    mMusic[0].mTime = time;
    mZone->Touch();
    SendTrack(0x2D0, track, mode, time);
}

void ZoneSound::PlayMusic2(int track, u8 mode, u32 time) {
    mMusic[1].mTrack = track;
    mMusic[1].mMode = mode;
    mMusic[1].mTime = time;
    mZone->Touch();
    SendTrack(0x2D1, track, mode, time);
}

void ZoneSound::PlayMusic3(int track, u8 mode, u32 time) {
    mMusic[2].mTrack = track;
    mMusic[2].mMode = mode;
    mMusic[2].mTime = time;
    mZone->Touch();
    SendTrack(0x2D2, track, mode, time);
}

void ZoneSound::SetAmbience(int id) {
    mAmbience = id;
    mZone->Touch();
    if (BeginHostMsg(0x2D3)) {
        HostWriteU8(id);
        EndHostMsg();
    }
}

void ZoneSound::PlayJingle(int track, u8 mode, u32 time) {
    mJingle.mTrack = track;
    mJingle.mMode = mode;
    mJingle.mTime = time;
    mPaused = 0;
    mZone->Touch();
    SendTrack(0x2D4, track, mode, time);
}

void ZoneSound::SetJingleMode(u8 mode, u32 time) {
    mJingle.mMode = mode;
    mZone->Touch();
    if (BeginHostMsg(0x2D5)) {
        HostWriteU8(mode);
        HostWriteSize(time);
        EndHostMsg();
    }
}

void ZoneSound::StopJingle(u32 time) {
    mJingle.mTrack = 0xFF;
    mZone->Touch();
    if (BeginHostMsg(0x2D6)) {
        HostWriteSize(time);
        EndHostMsg();
    }
}

void ZoneSound::SetFlag3C(int value) {
    m3C = value;
    mZone->Touch();
    if (BeginHostMsg(0x2D7)) {
        HostWriteS8(value);
        EndHostMsg();
    }
}

void ZoneSound::Pause(u32 time) {
    mPaused = 1;
    mZone->Touch();
    if (BeginHostMsg(0x2D8)) {
        HostWriteSize(time);
        EndHostMsg();
    }
}

void ZoneSound::Resume() {
    mPaused = 0;
    mZone->Touch();
    if (BeginHostMsg(0x2D9)) {
        EndHostMsg();
    }
}

void ZoneSound::SetFlag3E(int value) {
    m3E = value;
    mZone->Touch();
    if (BeginHostMsg(0x2DA)) {
        HostWriteS8(value);
        EndHostMsg();
    }
}

void ZoneSound::Send2DB(u8 a, u32 b) {
    mZone->Touch();
    if (BeginHostMsg(0x2DB)) {
        HostWriteU8(a);
        HostWriteSize(b);
        EndHostMsg();
    }
}

void ZoneSound::Send2DC(u32 a) {
    mZone->Touch();
    if (BeginHostMsg(0x2DC)) {
        HostWriteSize(a);
        EndHostMsg();
    }
}

void ZoneSound::PlaySe(int id, u8 a, u8 b, s16 c, int d) {
    mZone->Touch();
    if (BeginHostMsg(0x2DD)) {
        HostWriteU16(id);
        HostWriteU8(a);
        HostWriteU8(b);
        HostWriteS16(c);
        HostWriteS8(d);
        EndHostMsg();
    }
}

// The same sound to everyone (the zone is not used).
void ZoneSound::PlaySeAll(int id, u8 a, u8 b, s16 c) {
    HostAddressAll();
    if (BeginHostMsg(0x2DD)) {
        HostWriteU16(id);
        HostWriteU8(a);
        HostWriteU8(b);
        HostWriteS16(c);
        HostWriteS8(0);
        EndHostMsg();
    }
}

void ZoneSound::StopSe(int id) {
    mZone->Touch();
    if (BeginHostMsg(0x2DE)) {
        HostWriteU16(id);
        EndHostMsg();
    }
}

void ZoneSound::StopAllSe() {
    mZone->Touch();
    if (BeginHostMsg(0x2DF)) {
        EndHostMsg();
    }
}

void ZoneSound::PlaySe2(int id, u8 a, u8 b, u8 c, s16 d) {
    mZone->Touch();
    if (BeginHostMsg(0x2E0)) {
        HostWriteU16(id);
        HostWriteU8(a);
        HostWriteU8(b);
        HostWriteU8(c);
        HostWriteS16(d);
        EndHostMsg();
    }
}

void ZoneSound::Send2E1(int id, u8 a) {
    mZone->Touch();
    if (BeginHostMsg(0x2E1)) {
        HostWriteU16(id);
        HostWriteU8(a);
        EndHostMsg();
    }
}

void ZoneSound::Send2E2(int id, u8 a, u8 b) {
    mZone->Touch();
    if (BeginHostMsg(0x2E2)) {
        HostWriteU16(id);
        HostWriteU8(a);
        HostWriteU8(b);
        EndHostMsg();
    }
}

void ZoneSound::SetVolume(u8 volume) {
    mVolume = volume;
    mZone->Touch();
    if (BeginHostMsg(0x2E3)) {
        HostWriteU8(volume);
        EndHostMsg();
    }
}

void SetSoundList(int count, s16* ids) {
    if (count >= 5) {
        HANG();
    }
    sSoundCount = count;
    memcpy(sSoundList, ids, count * 2);
}

void ClearSoundList() {
    sSoundCount = 0;
}

void LoadSoundList(void* s) {
    fn_800187B8(s, &sSoundCount, 4);
    fn_800187B8(s, sSoundList, sizeof(sSoundList));
}

void SaveSoundList(mpsStream* s) {
    s->WriteData(&sSoundCount, 4);
    s->WriteData(sSoundList, sizeof(sSoundList));
}

static inline void SendSoundList(u32 count) {
    if (BeginHostMsg(0x2E4)) {
        HostWriteSize(count);
        HostWriteData(sSoundList, count * 2);
        EndHostMsg();
    }
}

static inline void SendSoundState(u8 t0, u8 m0, u32 s0, u8 t1, u8 m1, u32 s1, u8 t2, u8 m2,
                                  u32 s2, u8 amb, u8 jt, u8 jm, u32 js, u8 vol, s8 f3c,
                                  s8 paused, s8 f3e) {
    if (BeginHostMsg(0x2CF)) {
        HostWriteU8(t0);
        HostWriteU8(m0);
        HostWriteSize(s0);
        HostWriteU8(t1);
        HostWriteU8(m1);
        HostWriteSize(s1);
        HostWriteU8(t2);
        HostWriteU8(m2);
        HostWriteSize(s2);
        HostWriteU8(amb);
        HostWriteU8(jt);
        HostWriteU8(jm);
        HostWriteSize(js);
        HostWriteU8(vol);
        HostWriteS8(f3c);
        HostWriteS8(paused);
        HostWriteS8(f3e);
        EndHostMsg();
    }
}

// Everything, to the players just addressed (a player entering the zone).
void ZoneSound::SendAll() {
    SendSoundList(sSoundCount);
    SendSoundState(mMusic[0].mTrack, mMusic[0].mMode, mMusic[0].mTime, mMusic[1].mTrack,
                   mMusic[1].mMode, mMusic[1].mTime, mMusic[2].mTrack, mMusic[2].mMode,
                   mMusic[2].mTime, mAmbience, mJingle.mTrack, mJingle.mMode, mJingle.mTime,
                   mVolume, m3C, mPaused, m3E);
}
