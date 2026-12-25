// main.dol 0x800287C0-0x8002A3F8: the sound system on MusyX: the sound
// groups (pushed and popped as a stack, their sample data streamed from the
// disc through a 256 KiB window), the two background music channels (tunes
// named in sBgmNames, each with its own volume) and 64 sound effect slots
// (delayed starts, fades). An alarm runs the fades every 50 ms. Everything is
// called by address (the RELs too), so the address names are kept.

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
void DCStoreRange(void* addr, u32 n);
void OSYieldThread();
s64 OSGetTime();
int OSGetSoundMode();
void AIInit(u8* stack);

struct OSAlarm {
    u8 _00[0x28];
};
typedef void (*OSAlarmHandler)(OSAlarm* alarm, void* context);
void OSCreateAlarm(OSAlarm* alarm);
void OSSetPeriodicAlarm(OSAlarm* alarm, s64 start, s64 period, OSAlarmHandler handler);
void OSCancelAlarm(OSAlarm* alarm);

struct SND_HOOKS {
    void* (*malloc)(u32 size);
    void (*free)(void* p);
};
void sndSetHooks(SND_HOOKS* hooks);
int sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize);
void sndQuit();
void sndSetSampleDataUploadCallback(void* (*callback)(u32 offset, u32 bytes), u32 chunkSize);
void sndOutputMode(int mode);
void sndVolume(u8 volume, u16 time, u8 volGroup);
void sndMasterVolume(u8 volume, u16 time, u8 music, u8 fx);
bool sndPushGroup(void* prj, u16 gid, void* samples, void* sdir, void* pool);
bool sndPopGroup();
u32 sndFXStartEx(u16 fid, u8 vol, u8 pan, u8 studio);
u32 sndFXCheck(u32 vid);
bool sndFXKeyOff(u32 vid);
bool sndFXCtrl(u32 vid, u8 ctrl, u8 value);

// The heaps (heaps.cpp).
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
// The interrupt lock (interrupt_lock.cpp).
void LockInterrupts();
void UnlockInterrupts();
// The disc (unk_800231B0).
void BeginDiscReads(); // lock
u32 DiscFileSizeAligned(int file); // size
void* QueueDiscReadHeap1(int file, int a);
void QueueDiscReadPartHeap2(int file, int a, void* dst, u32 size, u32 offset);
void QueueDiscReadPartHeap4(int file, int a, void* dst, u32 size, u32 offset);
void WaitDiscReads(); // unlock
void WaitDiscReadsSystemDraw();
u8 IsDiscDriveError();
// The streamed file cache (stream_cache.cpp) and the DSP streams (bgm_stream.cpp).
void InitStreamCaches();
void FreeStreamCacheBuffers();
void CacheStreamFile(const char* name, int index);
void ClearBgmStreams();
}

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

// One channel's DSP stream (bgm_stream.cpp).
struct BgmStream {
    BgmStream() { m118 = 0; }

    /* 0x000 */ u8 _000[0x118];
    /* 0x118 */ int m118;
    /* 0x11C */ u8 _11C[0x140 - 0x11C];
};

// A tune player (bgm_player.cpp).
struct Bgm {
    /* 0x000 */ u32 mId;
    /* 0x004 */ u8 _004[0x20 - 0x4];
    /* 0x020 */ BgmStream mLeft;
    /* 0x160 */ BgmStream mRight;
    /* 0x2A0 */ u8 _2A0[0x340 - 0x2A0];
    /* 0x340 */ int mState; // 0: idle
    /* 0x344 */ int m344;
};

// A background music channel.
struct BgmChannel {
    /* 0x000 */ int mId; // the tune (0xFF: free)
    /* 0x004 */ u8 _004[0x20 - 0x4];
    /* 0x020 */ Bgm mBgm;
    /* 0x368 */ u8 _368[0x380 - 0x368];
    /* 0x380 */ u8 mVolume;
    /* 0x381 */ u8 _381[0x3A0 - 0x381];
};

// A sound group on the stack.
struct SoundGroup {
    /* 0x0 */ int mId;
    /* 0x4 */ void* mProject;
    /* 0x8 */ void* mPool;
    /* 0xC */ void* mSampleDir;
};

struct SoundGroupStack {
    SoundGroupStack() : mCount(0) {}

    void Push(SoundGroup g) {
        if (mCount >= sizeof(mGroups) / sizeof(mGroups[0])) {
            while (true) {}
        }
        mGroups[mCount++] = g;
    }
    SoundGroup Pop() {
        if (mCount <= 0) {
            while (true) {}
        }
        return mGroups[--mCount];
    }

    /* 0x000 */ SoundGroup mGroups[20];
    /* 0x140 */ int mCount;
};

// A sound effect slot.
struct SoundSlot {
    SoundSlot() {}

    /* 0x00 */ int mDelay; // counts up to 0, then the sound starts
    /* 0x04 */ int mSound; // -1: free
    /* 0x08 */ u32 mVoice; // -1: none
    /* 0x0C */ u8 mVolume;
    /* 0x0D */ u8 mPan;
    /* 0x0E */ s8 mForce;
    /* 0x10 */ int mFade;
    /* 0x14 */ IntTween mTween;
};

extern "C" {
void BuildBgmStreamPaths(const char* name, char* left, char* right);
void InitBgm(Bgm* bgm, u32 id);
void FreeBgmStreams(Bgm* bgm);
void PlayBgm(Bgm* bgm, const char* name, u8 volume);
void StopBgm(Bgm* bgm);
void SetBgmVolume(Bgm* bgm, u8 volume);
void FadeBgmVolume(Bgm* bgm, u8 volume, int fade);
void PlayBgmFadeIn(Bgm* bgm, const char* name, u8 volume, int fade);
void FadeOutBgm(Bgm* bgm, int fade);
void UpdateBgm(Bgm* bgm);
void IntTweenStart(IntTween* t, s32 target, u32 steps);
s32 IntTweenStep(IntTween* t);

void* SoundHeapAlloc(u32 size);
void SoundHeapFree(void* p);
void LoadSoundIdTable();
void ParseSoundIdTable();
u16 SoundGroupMusyxId(int group);
u16 SoundMusyxFxId(int sound);
void InitSoundSystem();
void ShutdownSoundSystem();
void ClearSoundSlot(SoundSlot* s);
void UpdateSoundSystem();
void SoundFadeAlarm(OSAlarm* alarm, void* context);
int SoundGroupFirstFile(int group);
void SetMusicVolume(int volume);
u8 ScaleTuneVolume(int id, int volume);
void SetSoundEffectsVolume(int volume);
u8 ScaleSoundEffectVolume(int volume);
const char* TuneName(int id);
void CacheTuneFiles(int id, int slot);
u8 IsSoundGroupLoaded(int group);
void LoadSoundGroup(int group, int mode);
void PopSoundGroup();
void PopSoundGroupIfTop(int group);
void SetListedSoundGroups(int count, const int* groups);
void PopListedSoundGroups();
void LoadSoundGroups(int count, const int* groups, int mode);
void UnloadSoundGroups(int count, const int* groups);
void LoadCommonSoundGroup();
void LoadServerSoundGroups();
void UnloadServerSoundGroups();
void LoadStageSoundGroups();
void UnloadStageSoundGroups();
void SetGameSoundMuted(u8 mute);
void PlayTune(int id, u8 volume, u8 force);
void StopTune(int id);
void StopAllTunes();
void FadeTuneVolume(int id, u8 volume, int fade);
void PlayTuneFadeIn(int id, u8 volume, int fade, u8 force);
void FadeOutTune(int id, int fade);
void FadeOutAllTunes(int fade);
SoundSlot* QueueSound(int sound, u8 volume, u8 pan, int delay, int fade, s8 force);
int StartSoundVoice(int sound, u8 volume, u8 pan, u8 force);
void UpdateSoundSlots();
void PlaySystemSound(int sound);
void StopSound(int sound);
void StopAllSounds();
void SetMasterMute(u8 mute);
int FindTuneChannel(int id);
int FindFreeTuneChannel();
int StartFadeInSound(SoundSlot* s);
void FadeSoundVolume(int sound, u8 volume, int fade);
void FadeOutSound(int sound, int fade);
void* StreamSoundSampleWindow(u32 offset, u32 bytes);
SoundGroup SoundGroupBelowTop(SoundGroupStack* st, int i);
SoundGroup SoundGroupFromBottom(SoundGroupStack* st, int i);
}

static const int sGroupIds[29] = {
    0x392D, 0x3931, 0x3935, 0x3939, 0x393D, 0x3941, 0x3945, 0x3949, 0x394D, 0x3951,
    0x3955, 0x3959, 0x395D, 0x3961, 0x3965, 0x3969, 0x396D, 0x3971, 0x3975, 0x3979,
    0x397D, 0x3981, 0x3985, 0x3989, 0x398D, 0x3991, 0x3995, 0x3999, 0x399D,
};

static const u8 sBgmVolumes[120] = {
    75, 85, 80, 80, 80, 80, 80, 70, 80, 100, 75, 75, 70, 66, 80,
    70, 75, 75, 70, 70, 72, 75, 75, 65, 70, 67, 75, 75, 65, 75,
    70, 67, 67, 65, 70, 70, 67, 75, 68, 80, 85, 75, 60, 80, 75,
    70, 75, 85, 65, 75, 85, 70, 85, 70, 65, 80, 75, 60, 70, 65,
    70, 82, 70, 65, 73, 80, 80, 70, 90, 80, 100, 70, 100, 100, 110,
    100, 100, 100, 100, 100, 100, 100, 90, 100, 100, 100, 100, 100, 100, 100,
    100, 100, 100, 100, 100, 90, 90, 90, 85, 60, 60, 60, 70, 70, 70,
    85, 95, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 100,
};

static const int sStageGroups[6] = {1, 2, 3, 4, 5, 6};

static const char* sBgmNames[120] = {
    "2nd_event_dungeon_collapse",
    "2nd_event_yumemino_fue",
    "JK11_kamisama",
    "JK12_sad_situation",
    "JK13_inside_boss",
    "JK14_bright_situation",
    "JK15_general",
    "JK16_sad_scene",
    "JK17_dark_room",
    "JK18_yumedamari",
    "JK19_sound_of_lava",
    "JK20_yumedamari_fue_plus",
    "JK21_neru_voice",
    "M02_system",
    "M03_school",
    "M04_home",
    "M05_croats",
    "M06_field_01",
    "M07_battle_def",
    "M08_kaneltown",
    "M09_dungeon_iseki",
    "M10_dungeon_kousyo",
    "M11_dungeon_doukutu",
    "M12_dungeon_comical",
    "M13_book_01",
    "M14_ilmina",
    "M15_seadungeon",
    "M16_kiro",
    "M17_apricant",
    "M18_palmalla",
    "M19_field_02",
    "M20a_valktown",
    "M20b_valktown",
    "M21_valk",
    "M22_eggshelltown",
    "M23_kasarina",
    "M24_rao",
    "M25_battle_middle",
    "M26_comical2",
    "M27_dungeon_last",
    "M28_battle_boss",
    "M29_event_epilogue",
    "M30_ending_first",
    "M31_steward",
    "M32_field09",
    "M33_polkatown",
    "M34_romsite",
    "M35_master_play",
    "M36_polka_forest",
    "M37_event_comical",
    "M38_event_serious",
    "M39_event_sadly",
    "M40_event_tension",
    "M41_event_memory",
    "M42_event_alone",
    "M43_event_happy",
    "M44_baddie",
    "M45_tetunagi_field",
    "M46_tetunagi_dungeon",
    "M47_quiet_town",
    "M48_battle_wizard",
    "M49_tetunagi_town_softly",
    "M50_battle_02",
    "M51_gameover",
    "M52_suspension",
    "M53_event_festa",
    "box0_event_2nd_warp_1st",
    "box1_event_donsaku",
    "box1_event_ido_uwabami",
    "box1_event_uru_takara",
    "box2_event_polka_daichi",
    "box2_event_polka_flute",
    "box2_polkanonoroitoku",
    "box3_event_110",
    "box3_event_devil",
    "box3_event_elza_appear",
    "box3_event_elza_dooropen",
    "box3_event_fuurinmix",
    "box3_event_key_drumrool",
    "box3_event_kujira_appear",
    "box3_event_kujira_horagai",
    "box3_event_motion_enigma",
    "box3_event_romsite_appear",
    "box3_event_yumedamari_enter",
    "box3_maou_ball",
    "box4_event_alien_boss_grow",
    "box4_event_bohyo_01",
    "box4_event_bohyo_02",
    "box4_event_boxopen",
    "box4_event_capsule",
    "box4_event_effect_golem",
    "box4_event_fanfare",
    "box4_event_land_capsule_break",
    "box4_event_uru_stairs",
    "box4_land_capsule_light",
    "effect_sentinel_be_white_camera",
    "effect_sentinel_event_camera02",
    "effect_sentinel_event_camera03",
    "effect_sentinel_event_camera04",
    "j01_quest",
    "j04_fellow",
    "j07_item",
    "kk01_space_ship",
    "kk02_lab",
    "kk03_forest",
    "kk04_dark_cloud",
    "kk05_kobito_magic",
    "ma_01_jumps_to_a_hole",
    "ma_02_rainbow",
    "ma_03_enigma",
    "ma_04_continent_movement",
    "ma_05_oasis_revival",
    "ma_06_takarabako",
    "ma_07_madousi",
    "ma_08_sadra_revival",
    "ma_09_goodbye_maou",
    "ma_10_last_takarabako",
    "ma_11_ruki_siromaou",
    "ma_12_graveyard_of_wish",
    "st_sentinel_emergence",
};

// OSMillisecondsToTicks(50).
#define TICKS_50MS ((u32)((*(u32*)0x800000F8 / 4 / 1000) * 50))

static u8 sUnused[0x24];
static BgmChannel sChannels[2] __attribute__((aligned(32)));
static OSAlarm sAlarm;
static SoundGroupStack sGroups;
static SoundSlot sSlots[64];

extern "C" {
u8 gSoundEnabled = 1; // sound enabled
u8 gSystemSoundsEnabled = 1; // system sounds enabled

int gLastTuneChannel; // the last channel used
int gListedSoundGroupCount; // groups pushed by SetListedSoundGroups
u8 gSoundInitialized;  // initialized
u8 gGameSoundMuted;  // unforced sound effects and tunes muted
u8 gMasterMuted;  // all muted
int gMusicVolume; // music volume (percent)
int gSoundEffectsVolume; // effects volume (0-127)
int lbl_804D7B74;
u8 lbl_804D7B78;
void* gSoundIdTable; // the group/sound id table file
u16* gMusyxGroupIds;
u16* gMusyxFxIds;
u32 gSampleWindowOffset; // the sample window's offset
u32 gSampleFileSize; // the sample file's size
int gNoSampleFile;
int gSampleReadMode; // how the samples are read
int gSampleFile = gNoSampleFile; // the sample file
void* gSampleWindow; // the sample window
}

static const int sGroup0[1] = {0};
static const int sGroup1[2] = {0x1B, 0x1C};

extern "C" void* SoundHeapAlloc(u32 size) {
    return GameHeapAlloc(1, size);
}

extern "C" void SoundHeapFree(void* p) {
    GameHeapFree(p);
}

extern "C" void LoadSoundIdTable() {
    BeginDiscReads();
    gSoundIdTable = QueueDiscReadHeap1(0x392C, 0);
    WaitDiscReads();
    ParseSoundIdTable();
}

extern "C" void ParseSoundIdTable() {
    u16* p = (u16*)gSoundIdTable;
    if (*p++ != 29) {
        while (true) {}
    }
    gMusyxGroupIds = p;
    gMusyxFxIds = p + 30;
}

extern "C" u16 SoundGroupMusyxId(int group) {
    if (group < 0 || group >= 29) {
        while (true) {}
    }
    return gMusyxGroupIds[group];
}

extern "C" u16 SoundMusyxFxId(int sound) {
    if (sound < 0 || sound >= 0x21D) {
        return 0;
    }
    return gMusyxFxIds[sound];
}

extern "C" void InitSoundSystem() {
    AIInit(0);
    if (gSoundEnabled) {
        SND_HOOKS hooks = {SoundHeapAlloc, SoundHeapFree};
        sndSetHooks(&hooks);
        sndInit(0x40, 0x10, 0x30, 1, 0, 0x900000);
        sndSetSampleDataUploadCallback(StreamSoundSampleWindow, 0x40000);
        gSampleWindowOffset = 0;
        switch (OSGetSoundMode()) {
        case 0:
            sndOutputMode(0);
            break;
        case 1:
        default:
            sndOutputMode(1);
            break;
        }
        gMusicVolume = 80;
        gSoundEffectsVolume = 101;
        lbl_804D7B74 = 0xFF;
        lbl_804D7B78 = 100;
        InitStreamCaches();
        ClearBgmStreams();
        for (int i = 0; i < 2; i++) {
            sChannels[i].mId = 0xFF;
            InitBgm(&sChannels[i].mBgm, i);
        }
        gLastTuneChannel = 0;
        sGroups.mCount = 0;
        gListedSoundGroupCount = 0;
        gSoundInitialized = 1;
        gGameSoundMuted = 0;
        gMasterMuted = 0;
        LoadSoundIdTable();
        LoadCommonSoundGroup();
        sndMasterVolume(0x7F, 50, 1, 1);
        sndVolume(0x7F, 50, 0xFF);
        sndVolume(gSoundEffectsVolume, 50, 0xFE);
        gSystemSoundsEnabled = 1;
        for (int i = 0; i < 64; i++) {
            ClearSoundSlot(&sSlots[i]);
        }
        OSCreateAlarm(&sAlarm);
        OSSetPeriodicAlarm(&sAlarm, OSGetTime() + TICKS_50MS, TICKS_50MS, SoundFadeAlarm);
    }
}

extern "C" void ShutdownSoundSystem() {
    if (gSoundInitialized) {
        OSCancelAlarm(&sAlarm);
        StopAllTunes();
        for (int i = 0; i < 2; i++) {
            while (sChannels[i].mBgm.mState != 0) {
                if (IsDiscDriveError()) {
                    break;
                }
                OSYieldThread();
            }
            FreeBgmStreams(&sChannels[i].mBgm);
            sChannels[i].mId = 0xFF;
        }
        FreeStreamCacheBuffers();
        while (sGroups.mCount > 0) {
            PopSoundGroup();
        }
        sndQuit();
        gSoundInitialized = 0;
    }
}

extern "C" void ClearSoundSlot(SoundSlot* s) {
    s->mSound = -1;
    s->mVoice = -1;
    s->mVolume = 0;
    s->mFade = 0;
    s->mTween.Set(0);
}

extern "C" void UpdateSoundSystem() {
    UpdateSoundSlots();
}

extern "C" void SoundFadeAlarm(OSAlarm* alarm, void* context) {
    for (int i = 0; i < 2; i++) {
        UpdateBgm(&sChannels[i].mBgm);
    }
    for (int i = 0; i < 64; i++) {
        SoundSlot* s = &sSlots[i];
        if (s->mSound == -1 || s->mVoice == -1 || s->mDelay <= 0 || s->mFade <= 0) {
            continue;
        }
        if (s->mTween.mLeft == 0) {
            s->mFade = 0;
            s32 v = s->mTween.mValue;
            s->mVolume = v;
            if (v == 0) {
                sndFXKeyOff(s->mVoice);
                s->mSound = -1;
                s->mVoice = -1;
            }
        } else {
            IntTweenStep(&s->mTween);
            sndFXCtrl(s->mVoice, 7, s->mTween.mValue);
        }
    }
}

extern "C" int SoundGroupFirstFile(int group) {
    if (group >= 29) {
        while (true) {}
    }
    return sGroupIds[group];
}

extern "C" void SetMusicVolume(int volume) {
    if (volume < 0 || volume > 100) {
        while (true) {}
    }
    gMusicVolume = volume;
    BgmChannel* c;
    for (int i = 0; i < 2; i++) {
        c = &sChannels[i];
        if (c->mId != 0xFF) {
            FadeBgmVolume(&c->mBgm, ScaleTuneVolume(c->mId, c->mVolume), 20);
        }
    }
}

extern "C" u8 ScaleTuneVolume(int id, int volume) {
    if (id >= 120) {
        return 0;
    }
    int v = volume * sBgmVolumes[id] / 100;
    v = v * gMusicVolume / 100;
    if (v > 0x7F) {
        v = 0x7F;
    }
    return v;
}

extern "C" void SetSoundEffectsVolume(int volume) {
    if (volume < 0 || volume > 100) {
        while (true) {}
    }
    gSoundEffectsVolume = volume * 0x7F / 100;
    sndVolume(gSoundEffectsVolume, 20, 0xFE);
}

extern "C" u8 ScaleSoundEffectVolume(int volume) {
    return volume * gSoundEffectsVolume / 100;
}

extern "C" const char* TuneName(int id) {
    if (id < 0 || id >= 120) {
        return 0;
    }
    return sBgmNames[id];
}

extern "C" void CacheTuneFiles(int id, int slot) {
    if (id == 0xFF) {
        return;
    }
    if (slot < 0 || slot >= 4) {
        while (true) {}
    }
    char buf[2][0x40];
    BuildBgmStreamPaths(TuneName(id), buf[0], buf[1]);
    CacheStreamFile(buf[0], slot * 2);
    CacheStreamFile(buf[1], slot * 2 + 1);
}

extern "C" u8 IsSoundGroupLoaded(int group) {
    int count = sGroups.mCount;
    for (int i = 0; i < count; i++) {
        SoundGroup g = SoundGroupFromBottom(&sGroups, i);
        if (g.mId == group) {
            return 1;
        }
    }
    return 0;
}

extern "C" void LoadSoundGroup(int group, int mode) {
    if (!gSoundInitialized) {
        return;
    }
    if (IsSoundGroupLoaded(group)) {
        return;
    }
    switch (mode) {
    case 1:
        gSampleWindow = GameHeapAlloc(3, 0x40000);
        break;
    case 0:
    case 2:
        gSampleWindow = GameHeapAlloc(4, 0x40000);
        break;
    default:
        while (true) {}
    }
    void* pool;
    void* sdir;
    void* project;
    int file = SoundGroupFirstFile(group);
    u16 gid = SoundGroupMusyxId(group);
    SoundGroup g;
    g.mId = group;
    BeginDiscReads();
    g.mPool = QueueDiscReadHeap1(file, 0);
    g.mProject = QueueDiscReadHeap1(file + 1, 0);
    g.mSampleDir = QueueDiscReadHeap1(file + 2, 0);
    u32 total = gSampleFileSize = DiscFileSizeAligned(file + 3);
    u32 size = total < 0x40000 ? total : 0x40000;
    switch (mode) {
    case 1:
        QueueDiscReadPartHeap2(file + 3, 0, gSampleWindow, size, 0);
        break;
    case 0:
    case 2:
        QueueDiscReadPartHeap4(file + 3, 0, gSampleWindow, size, 0);
        break;
    default:
        while (true) {}
    }
    pool = g.mPool;
    if (!pool || !(project = g.mProject) || !(sdir = g.mSampleDir)) {
        WaitDiscReads();
        if (g.mSampleDir) {
            GameHeapFree(g.mSampleDir);
        }
        if (g.mProject) {
            GameHeapFree(g.mProject);
        }
        if (pool) {
            GameHeapFree(pool);
        }
        GameHeapFree(gSampleWindow);
        return;
    }
    WaitDiscReadsSystemDraw();
    gSampleReadMode = mode;
    gSampleFile = file + 3;
    gSampleWindowOffset = 0;
    bool ok = sndPushGroup(project, gid, 0, sdir, pool);
    gSampleFile = gNoSampleFile;
    if (gSampleWindow) {
        GameHeapFree(gSampleWindow);
        gSampleWindow = 0;
    }
    sGroups.Push(g);
    if (!ok) {
        while (true) {}
    }
}

extern "C" void PopSoundGroup() {
    if (!gSoundInitialized) {
        return;
    }
    if (sGroups.mCount < 1) {
        return;
    }
    SoundGroup g = sGroups.Pop();
    sndPopGroup();
    GameHeapFree(g.mSampleDir);
    GameHeapFree(g.mPool);
    GameHeapFree(g.mProject);
    if (gListedSoundGroupCount > 0) {
        gListedSoundGroupCount--;
    }
}

extern "C" void PopSoundGroupIfTop(int group) {
    SoundGroup g = SoundGroupBelowTop(&sGroups, 0);
    if (g.mId == group) {
        PopSoundGroup();
    }
}

extern "C" void SetListedSoundGroups(int count, const int* groups) {
    int depth = gListedSoundGroupCount;
    int i = 0;
    int k = depth - 1;
    while (depth > 0 && count > 0) {
        if (groups[i] != SoundGroupBelowTop(&sGroups, k).mId) {
            break;
        }
        depth--;
        count--;
        i++;
        k--;
    }
    while (depth-- > 0) {
        PopSoundGroup();
    }
    while (count-- > 0) {
        int g = groups[i++];
        if (g < 0 || g >= 29) {
            while (true) {}
        }
        if (!IsSoundGroupLoaded(g)) {
            LoadSoundGroup(g, 2);
            gListedSoundGroupCount++;
        }
    }
}

extern "C" void PopListedSoundGroups() {
    while (gListedSoundGroupCount > 0) {
        PopSoundGroup();
    }
}

extern "C" void LoadSoundGroups(int count, const int* groups, int mode) {
    for (int i = 0; i < count; i++) {
        LoadSoundGroup(groups[i], mode);
    }
}

extern "C" void UnloadSoundGroups(int count, const int* groups) {
    for (int i = count - 1; i >= 0; i--) {
        PopSoundGroupIfTop(groups[i]);
    }
}

extern "C" void LoadCommonSoundGroup() {
    LoadSoundGroups(1, sGroup0, 0);
}

extern "C" void LoadServerSoundGroups() {
    LoadSoundGroups(2, sGroup1, 1);
}

extern "C" void UnloadServerSoundGroups() {
    UnloadSoundGroups(2, sGroup1);
}

extern "C" void LoadStageSoundGroups() {
    LoadSoundGroups(6, sStageGroups, 2);
}

extern "C" void UnloadStageSoundGroups() {
    UnloadSoundGroups(6, sStageGroups);
}

extern "C" void SetGameSoundMuted(u8 mute) {
    gGameSoundMuted = mute;
    if (mute) {
        StopAllSounds();
    }
}

extern "C" void PlayTune(int id, u8 volume, u8 force) {
    if (!gSoundInitialized) {
        return;
    }
    if (gGameSoundMuted && !force) {
        return;
    }
    int ch = FindTuneChannel(id);
    if (ch >= 0) {
        SetBgmVolume(&sChannels[ch].mBgm, ScaleTuneVolume(id, volume));
        gLastTuneChannel = ch;
        sChannels[ch].mVolume = volume;
    } else {
        ch = FindFreeTuneChannel();
        PlayBgm(&sChannels[ch].mBgm, TuneName(id), ScaleTuneVolume(id, volume));
        sChannels[ch].mId = id;
        gLastTuneChannel = ch;
        sChannels[ch].mVolume = volume;
    }
}

extern "C" void StopTune(int id) {
    if (!gSoundInitialized) {
        return;
    }
    int ch;
    while ((ch = FindTuneChannel(id)) >= 0) {
        StopBgm(&sChannels[ch].mBgm);
        sChannels[ch].mVolume = 0;
        sChannels[ch].mId = 0xFF;
    }
}

extern "C" void StopAllTunes() {
    if (gSoundInitialized) {
        for (int i = 0; i < 2; i++) {
            StopBgm(&sChannels[i].mBgm);
            sChannels[i].mVolume = 0;
            sChannels[i].mId = 0xFF;
        }
    }
}

extern "C" void FadeTuneVolume(int id, u8 volume, int fade) {
    if (!gSoundInitialized) {
        return;
    }
    int ch = FindTuneChannel(id);
    if (ch >= 0) {
        FadeBgmVolume(&sChannels[ch].mBgm, ScaleTuneVolume(id, volume), fade);
        gLastTuneChannel = ch;
        sChannels[ch].mVolume = volume;
    }
}

extern "C" void PlayTuneFadeIn(int id, u8 volume, int fade, u8 force) {
    if (gGameSoundMuted && !force) {
        return;
    }
    if (fade <= 0) {
        PlayTune(id, volume, force);
        return;
    }
    if (!gSoundInitialized) {
        return;
    }
    int ch = FindTuneChannel(id);
    if (ch >= 0) {
        sChannels[ch].mVolume = volume;
        FadeBgmVolume(&sChannels[ch].mBgm, ScaleTuneVolume(id, volume), fade);
        gLastTuneChannel = ch;
    } else {
        ch = FindFreeTuneChannel();
        PlayBgmFadeIn(&sChannels[ch].mBgm, TuneName(id), ScaleTuneVolume(id, volume), fade);
        sChannels[ch].mId = id;
        gLastTuneChannel = ch;
        sChannels[ch].mVolume = volume;
    }
}

extern "C" void FadeOutTune(int id, int fade) {
    if (!gSoundInitialized) {
        return;
    }
    int ch = FindTuneChannel(id);
    if (ch >= 0) {
        FadeOutBgm(&sChannels[ch].mBgm, fade);
        sChannels[ch].mVolume = 0;
    }
}

extern "C" void FadeOutAllTunes(int fade) {
    if (gSoundInitialized) {
        for (int i = 0; i < 2; i++) {
            FadeOutBgm(&sChannels[i].mBgm, fade);
            sChannels[i].mVolume = 0;
        }
    }
}

extern "C" SoundSlot* QueueSound(int sound, u8 volume, u8 pan, int delay, int fade, s8 force) {
    bool exact = sound == 19 ? true : false;
    SoundSlot* free = 0;
    for (int i = 0; i < 64; i++) {
        SoundSlot* s = &sSlots[i];
        if (s->mSound == -1) {
            if (!free) {
                free = s;
            }
            continue;
        }
        if (s->mSound != sound) {
            continue;
        }
        int d = delay + s->mDelay;
        if (exact) {
            if (d != 0) {
                continue;
            }
        } else if (d < -1 || d > 1) {
            continue;
        }
        if (fade != s->mFade) {
            continue;
        }
        if (s->mVolume >= volume) {
            return 0;
        }
        if (s->mDelay > 0) {
            continue;
        }
        s->mVolume = volume;
        s->mPan = pan;
        s->mFade = fade;
        s->mForce = force;
        return s;
    }
    if (!free) {
        return 0;
    }
    free->mSound = sound;
    free->mVolume = volume;
    free->mPan = pan;
    free->mForce = force;
    free->mFade = fade;
    free->mDelay = -delay;
    return free;
}

extern "C" int StartSoundVoice(int sound, u8 volume, u8 pan, u8 force) {
    if (!gSoundInitialized) {
        return -1;
    }
    if (gGameSoundMuted && !force) {
        return -1;
    }
    if (!volume) {
        return -1;
    }
    return sndFXStartEx(SoundMusyxFxId(sound), volume, pan, 0);
}

extern "C" void UpdateSoundSlots() {
    LockInterrupts();
    for (int i = 0; i < 64; i++) {
        SoundSlot* s = &sSlots[i];
        if (s->mSound == -1) {
            continue;
        }
        if (s->mDelay++ == 0) {
            u32 voice;
            if (s->mFade > 0) {
                voice = StartFadeInSound(s);
            } else {
                voice = StartSoundVoice(s->mSound, s->mVolume, s->mPan, s->mForce != 0);
            }
            s->mVoice = voice;
            if (voice == -1) {
                s->mSound = -1;
            }
        } else if (s->mDelay > 2) {
            if (sndFXCheck(s->mVoice) == -1) {
                ClearSoundSlot(s);
            }
        }
    }
    UnlockInterrupts();
}

extern "C" void PlaySystemSound(int sound) {
    if (gSystemSoundsEnabled) {
        StartSoundVoice(sound, 100, 64, 1);
    }
}

extern "C" void StopSound(int sound) {
    if (!gSoundInitialized) {
        return;
    }
    if (sound == -1) {
        return;
    }
    for (int i = 0; i < 64; i++) {
        SoundSlot* s = &sSlots[i];
        if (s->mSound == sound) {
            if (s->mDelay > 0 && s->mVoice != -1) {
                sndFXKeyOff(s->mVoice);
            }
            ClearSoundSlot(s);
            return;
        }
    }
}

extern "C" void StopAllSounds() {
    if (gSoundInitialized) {
        for (int i = 0; i < 64; i++) {
            SoundSlot* s = &sSlots[i];
            if (s->mSound != -1 && s->mDelay > 0 && s->mVoice != -1) {
                sndFXKeyOff(s->mVoice);
            }
            ClearSoundSlot(s);
        }
    }
}

extern "C" void SetMasterMute(u8 mute) {
    if (!gSoundInitialized) {
        return;
    }
    gMasterMuted = mute;
    if (mute) {
        sndMasterVolume(0, 20, 1, 1);
    } else {
        sndMasterVolume(0x7F, 100, 1, 1);
    }
}

extern "C" int FindTuneChannel(int id) {
    BgmChannel* c;
    for (int i = 0; i < 2; i++) {
        c = &sChannels[i];
        if (id == c->mId) {
            if (c->mBgm.mState != 0) {
                return i;
            }
            c->mId = 0xFF;
        }
    }
    return -1;
}

extern "C" int FindFreeTuneChannel() {
    for (int i = 0; i < 2; i++) {
        BgmChannel* c = &sChannels[i];
        if (c->mId == 0xFF) {
            return i;
        }
        if (c->mBgm.mState == 0) {
            c->mId = 0xFF;
            return i;
        }
    }
    return (gLastTuneChannel + 1) % 2;
}

extern "C" int StartFadeInSound(SoundSlot* s) {
    if (s->mSound == -1) {
        return -1;
    }
    u32 voice = StartSoundVoice(s->mSound, 0x7F, s->mPan, s->mForce != 0);
    s->mVoice = voice;
    if (voice == -1) {
        return -1;
    }
    sndFXCtrl(voice, 7, 0);
    s->mTween.Set(0);
    IntTweenStart(&s->mTween, ScaleSoundEffectVolume(s->mVolume), s->mFade);
    return voice;
}

extern "C" void FadeSoundVolume(int sound, u8 volume, int fade) {
    for (int i = 0; i < 64; i++) {
        SoundSlot* s = &sSlots[i];
        if (s->mSound == sound) {
            s->mFade = fade;
            s->mTween.Set(ScaleSoundEffectVolume(s->mVolume));
            IntTweenStart(&s->mTween, ScaleSoundEffectVolume(volume), fade);
        }
    }
}

extern "C" void FadeOutSound(int sound, int fade) {
    FadeSoundVolume(sound, 0, fade);
}

// Streams the sample data through the 256 KiB window as MusyX uploads it.
extern "C" void* StreamSoundSampleWindow(u32 offset, u32 bytes) {
    u32 end = gSampleWindowOffset + 0x40000;
    if (offset + bytes > end && end < gSampleFileSize) {
        u32 kept = end - offset;
        memcpy(gSampleWindow, (u8*)gSampleWindow + 0x40000 - kept, kept);
        DCStoreRange(gSampleWindow, kept);
        u32 pos = offset + kept;
        u32 size = 0x40000 - kept;
        gSampleWindowOffset = offset;
        if (pos + size > gSampleFileSize) {
            size = gSampleFileSize - pos;
        }
        BeginDiscReads();
        u8* dst = (u8*)gSampleWindow + kept;
        switch (gSampleReadMode) {
        case 1:
            QueueDiscReadPartHeap2(gSampleFile, 0, dst, size, pos);
            break;
        case 0:
        case 2:
            QueueDiscReadPartHeap4(gSampleFile, 0, dst, size, pos);
            break;
        default:
            while (true) {}
        }
        WaitDiscReads();
        return gSampleWindow;
    }
    return (u8*)gSampleWindow + offset - gSampleWindowOffset;
}

// The group i places below the top.
extern "C" SoundGroup SoundGroupBelowTop(SoundGroupStack* st, int i) {
    if (i < 0) {
        while (true) {}
    }
    if (i >= st->mCount) {
        while (true) {}
    }
    return st->mGroups[st->mCount - i - 1];
}

extern "C" SoundGroup SoundGroupFromBottom(SoundGroupStack* st, int i) {
    if (i < 0) {
        while (true) {}
    }
    if (i >= st->mCount) {
        while (true) {}
    }
    return st->mGroups[i];
}
