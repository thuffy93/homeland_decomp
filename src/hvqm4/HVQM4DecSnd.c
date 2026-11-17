/*
 * HVQM4 1.5 sound decoder (frame dispatch), as linked into start.rel.
 * Based on ShulkMaster/mk-da (CC0-1.0), commit 3d6f17751309eb5e7cb5b6162c21360cbb5a35bf,
 * src/hvqm4/, which in turn builds on the projectPiki/pikmin decomp (CC0-1.0) via
 * SomeJakeGuy/lm-decomp libs/hvqm4. See docs/code_scope.md.
 */
#include "hvqm4snd.h"


HVQM4SoundContext* HVQM4DecSoundCreate(const HVQM4SoundInfo* info) {
  HVQM4SoundContext* context = HVQM4Alloc(sizeof(HVQM4SoundContext));
  if (context == NULL) {
    return NULL;
  }
  context->info   = *info;
  context->format = context->info.format;
  return context;
}

int HVQM4DecSoundClose(HVQM4SoundContext* context) {
  if (context == NULL) {
    return 0;
  }
  HVQM4Free(context);
  return 1;
}

int HVQM4DecSoundDecode(HVQM4SoundContext* context,
                       const HVQM4SoundFrameHeader* header, u32 samples,
                       const u8* code, int track, void* out) {
  u8 format;
  u32 flags;
  u32 count;
  int size;
  u32 channels;
  if (context == NULL) {
    return 0;
  }
  if (out == NULL) {
    return 0;
  }
  format = context->info.format;
  flags = header->flags;
  if (format & 0x80) {
    count = samples >> 1;
  } else {
    count = samples;
  }
  channels = context->info.channels;
  if (channels == 1) {
    size = samples * 4;
    switch (format & 0x7f) {
    case 0:
      HVQM4DecodeAdpcmCh1(context->channel, code, out, flags, count, track);
      break;
    case 1:
      HVQM4DecodePcm16Ch1(code, out, flags, count, track);
      break;
    default:
      size = 0;
      break;
    }
  } else {
    size = samples * 4;
    switch (format & 0x7f) {
    case 0:
      HVQM4DecodeAdpcmCh2(context->channel, code, out, flags, count, track);
      break;
    case 1:
      HVQM4DecodePcm16Ch2(code, out, flags, count, track);
      break;
    case 4:
      HVQM4DecodeAdp8xCh2(context->channel, code, out, flags, count, track);
      break;
    default:
      size = 0;
      break;
    }
  }
  return size;
}
