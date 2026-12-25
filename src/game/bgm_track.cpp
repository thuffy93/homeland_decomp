// main.dol 0x8002A6D0-0x8002A8CC: the background music track: which one
// plays (0xFF: none) and at what volume. StopBgmOnDiscError runs every frame from
// the task list (the REL sources name it by address). Names are guesses.

extern "C" {
u8 IsDiscDriveError(void);                          // the disc needs attention
void FadeOutTune(int track, int fade);         // stops a track
void PlayTuneFadeIn(int track, u8 volume, int fade, int arg); // starts a track
void FadeTuneVolume(int track, u8 volume, int fade); // sets a track's volume
void StopBgmOnDiscError(void);
}

static int sTrack = 0xFF;
static u8 sVolume;

void BGMInit() {
    sTrack = 0xFF;
    sVolume = 0;
}

void BGMFadeOut(int fade);

void BGMStop() {
    BGMFadeOut(0);
}

extern "C" void StopBgmOnDiscError(void) {
    if (IsDiscDriveError()) {
        BGMFadeOut(0);
    }
}

void BGMPlay(int track, u8 volume, int fade) {
    if ((u32)track < 0x78) {
        if (track != sTrack) {
            FadeOutTune(sTrack, fade);
            PlayTuneFadeIn(track, volume, fade, 0);
        } else if (volume != sVolume) {
            FadeTuneVolume(track, volume, fade);
        }
        sTrack = track;
        sVolume = volume;
    }
}

void BGMFadeOut(int fade) {
    if (sTrack != 0xFF) {
        FadeOutTune(sTrack, fade);
    }
    sTrack = 0xFF;
}
