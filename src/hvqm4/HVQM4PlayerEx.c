/*
 * The HVQM4 movie player (Hudson Soft middleware, "HVQM4PlayerEx.c"), as
 * linked into start.rel. Based on ShulkMaster/mk-da (CC0-1.0), commit
 * 3d6f17751309eb5e7cb5b6162c21360cbb5a35bf, src/hvqm4/HVQM4PlayerEx.c (API
 * names from there); Homeland's is a different version: its player struct
 * is larger, it streams through HVQM4Dvd.c and allocates through HVQM4Alloc.
 * Built with deferred inlining, so functions come out in reverse order.
 * NONMATCHING: draft. Still to write (linked from asm): HVQM4PlayerExCreate
 * (0xEE84), the player thread (0xE988), gop_decode (0xE530), decv_decode
 * (0xE374), decv_init (0xE1D8) and HVQM4PlayerExViRetrace (0xDF84).
 */
#include "hvqm4buf.h"
#include "hvqm4snd.h"
#include <dolphin/os.h>

typedef struct SeqFile SeqFile;
s32 SeqFileGetDvdStatus(SeqFile* file);
s32 SeqFileClose(SeqFile* file);
void SeqFileShutdown(void);

typedef struct HVQM4PlayerEx {
  SeqFile* file;                 /* 0x000 */
  u8 header[0x50];               /* 0x004 */
  s32 width;                     /* 0x054 */
  s32 height;                    /* 0x058 */
  s32 bufferCount;               /* 0x05C */
  void* work;                    /* 0x060 */
  HVQM4Bufv* video;              /* 0x064 */
  HVQM4Bufa* audio;              /* 0x068 */
  HVQM4SoundContext* sound;      /* 0x06C */
  u8 _070[8];                    /* 0x070 */
  OSThread thread;               /* 0x078 */
  void* stack;                   /* 0x390 */
  u32 readSize;                  /* 0x394 */
  void* readBuffer;              /* 0x398 */
  s32 started;                   /* 0x39C */
  s32 executing;                 /* 0x3A0 */
  s32 buffering;                 /* 0x3A4 */
  s32 loop;                      /* 0x3A8 */
  s32 control;                   /* 0x3AC */
  u8 _3B0[4];                    /* 0x3B0 */
  s32 skip;                      /* 0x3B4 */
  u8 _3B8[4];                    /* 0x3B8 */
  s32 drop;                      /* 0x3BC */
  s32 exit;                      /* 0x3C0 */
  u8 _3C4[0x444 - 0x3C4];        /* 0x3C4 */
  s32 missedFrames;              /* 0x444 */
} HVQM4PlayerEx;

static s32 sPaused[2];
static volatile s32 lib_link_counter;
static s32 shutdown_request;

static s32 _HVQM4PlayerExClose(HVQM4PlayerEx* player, s32* error);

s32 HVQM4PlayerExControlExit(HVQM4PlayerEx* player)
{
  player->exit = 1;
  player->skip = 1;
  return 1;
}

s32 HVQM4PlayerExControlCheckNormal(HVQM4PlayerEx* player)
{
  return player->control == 0;
}

u32 HVQM4PlayerExGetSoundFormat(HVQM4PlayerEx* player)
{
  return player->header[0x3F] & 0xF;
}

HVQM4BufaNode* HVQM4PlayerExBufaGetSend(HVQM4PlayerEx* player)
{
  HVQM4BufaNode* node;
  HVQM4BufaNode* next;
  if (player->buffering || !player->started) {
    return NULL;
  }
  if (player->audio == NULL) {
    return NULL;
  }
  if (shutdown_request) {
    while ((node = HVQM4BufaGetSend(player->audio)) != NULL) {
      HVQM4BufaSetFree(player->audio, node);
    }
  } else {
    node = HVQM4BufaGetSend(player->audio);
    if (node != NULL && player->drop) {
      while ((next = HVQM4BufaGetSend(player->audio)) != NULL) {
        HVQM4BufaSetFree(player->audio, node);
        node = next;
      }
    }
  }
  return node;
}

void HVQM4PlayerExBufaSetFree(HVQM4PlayerEx* player, HVQM4BufaNode* node)
{
  HVQM4BufaSetFree(player->audio, node);
}

u32 HVQM4PlayerExBufaGetSize(HVQM4BufaNode* node)
{
  return node->size;
}

void* HVQM4PlayerExBufaGetBuff(HVQM4BufaNode* node)
{
  return node->data;
}

HVQM4BufvNode* HVQM4PlayerExBufvGetDisp(HVQM4PlayerEx* player)
{
  HVQM4BufvNode* node;
  HVQM4BufvNode* next;
  if (player->buffering) {
    return NULL;
  }
  if (shutdown_request || player->exit || sPaused[0]) {
    while ((node = HVQM4BufvGetDisp(player->video)) != NULL) {
      node->refCount = 0;
    }
  } else {
    node = HVQM4BufvGetDisp(player->video);
    if (node != NULL && player->drop) {
      while ((next = HVQM4BufvGetDisp(player->video)) != NULL) {
        node->refCount = 0;
        node = next;
      }
    }
    if (node == NULL) {
      player->missedFrames++;
    }
  }
  return node;
}

void HVQM4PlayerExBufvSetBusyFlag(HVQM4BufvNode* node, s32 busy)
{
  node->refCount = busy;
}

void* HVQM4PlayerExBufvGetBuff(HVQM4BufvNode* node)
{
  return node->data;
}

s32 HVQM4PlayerExGetHeight(HVQM4PlayerEx* player)
{
  return player->height;
}

s32 HVQM4PlayerExGetWidth(HVQM4PlayerEx* player)
{
  return player->width;
}

s32 HVQM4PlayerExCheckExecute(HVQM4PlayerEx* player)
{
  return player->executing;
}

s32 HVQM4PlayerExStart(HVQM4PlayerEx* player)
{
  OSResumeThread(&player->thread);
  return 1;
}

s32 HVQM4PlayerExClose(HVQM4PlayerEx* player, s32* error)
{
  void* result;
  s32 success = 1;
  OSJoinThread(&player->thread, &result);
  if (!_HVQM4PlayerExClose(player, error)) {
    success = 0;
  }
  if (shutdown_request) {
    if (error != NULL) {
      *error = 13;
    }
    success = 0;
  }
  return success;
}

void HVQM4PlayerExSetLoop(HVQM4PlayerEx* player, s32 loop)
{
  player->loop = loop;
}

static s32 _HVQM4PlayerExClose(HVQM4PlayerEx* player, s32* error)
{
  s32 success = 1;
  BOOL enabled;
  if (player->readBuffer != NULL) {
    HVQM4Free(player->readBuffer);
    player->readBuffer = NULL;
    player->readSize = 0;
  }
  if (player->file != NULL) {
    if (SeqFileGetDvdStatus(player->file) == -1) {
      if (error != NULL) {
        *error = 12;
      }
      success = 0;
    }
    SeqFileClose(player->file);
    player->file = NULL;
  }
  if (player->work != NULL) {
    HVQM4Free(player->work);
    player->work = NULL;
  }
  if (player->video != NULL) {
    HVQM4BufvClose(player->video);
    player->video = NULL;
  }
  if (player->audio != NULL) {
    HVQM4BufaClose(player->audio);
    player->audio = NULL;
  }
  if (player->sound != NULL) {
    HVQM4DecSoundClose(player->sound);
    player->sound = NULL;
  }
  if (player->stack != NULL) {
    HVQM4Free(player->stack);
    player->stack = NULL;
  }
  HVQM4Free(player);
  enabled = OSDisableInterrupts();
  if (lib_link_counter > 0) {
    lib_link_counter--;
  }
  OSRestoreInterrupts(enabled);
  return success;
}

s32 HVQM4PlayerExIsActive(void)
{
  return lib_link_counter > 0;
}

void HVQM4PlayerExShutdown(void)
{
  shutdown_request = 1;
  SeqFileShutdown();
}

/* The sound buffer size for samples samples of a stream (header at info). */
u32 HVQM4PlayerExSoundBufferSize(const u8* info, u32 samples, u32 frames)
{
  u32 bits;
  u32 size;
  if (info == NULL) {
    return 0;
  }
  if (samples == 0) {
    return 0;
  }
  if (frames == 0) {
    return 0;
  }
  switch (*(u32*)(info + 0x20) & 0x7F) {
  case 0:
    bits = 4;
    break;
  case 1:
    bits = 16;
    break;
  case 4:
    bits = 8;
    break;
  default:
    bits = 4;
    break;
  }
  size = samples * 8 / bits;
  size += 2;
  size /= frames;
  if (info[0] == 1) {
    size *= 2;
  }
  size *= 2;
  size += 31;
  size &= ~31;
  if (*(u32*)(info + 0x20) & 0x80) {
    size *= 2;
  }
  return size;
}
