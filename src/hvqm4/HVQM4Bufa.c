/*
 * The HVQM4 player's sound frame queue (Hudson Soft middleware), as linked
 * into start.rel. Based on ShulkMaster/mk-da (CC0-1.0), commit
 * 3d6f17751309eb5e7cb5b6162c21360cbb5a35bf, src/hvqm4/HVQM4Bufa.c; Homeland's
 * version counts the queued nodes and allocates through HVQM4Alloc.
 */
#include "hvqm4buf.h"
#include <dolphin/os.h>

s32 HVQM4BufaGetSendNums(HVQM4Bufa* buf)
{
  return buf->sendCount;
}

HVQM4BufaNode* HVQM4BufaChkSend(HVQM4Bufa* buf)
{
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufaNode* node = buf->sendHead;
  OSRestoreInterrupts(enabled);
  return node;
}

HVQM4BufaNode* HVQM4BufaGetSend(HVQM4Bufa* buf)
{
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufaNode* node = buf->sendHead;
  if (node != NULL) {
    if (node->nextSend == NULL) {
      buf->sendHead = NULL;
      buf->sendTail = NULL;
    } else {
      buf->sendHead = node->nextSend;
    }
    node->nextSend = NULL;
    buf->sendCount--;
  }
  OSRestoreInterrupts(enabled);
  return node;
}

void HVQM4BufaSetSend(HVQM4Bufa* buf, HVQM4BufaNode* node)
{
  BOOL enabled = OSDisableInterrupts();
  if (buf->sendHead == NULL) {
    buf->sendHead = node;
    buf->sendTail = node;
  } else {
    buf->sendTail->nextSend = node;
    buf->sendTail = node;
  }
  node->nextSend = NULL;
  buf->sendCount++;
  OSRestoreInterrupts(enabled);
}

HVQM4BufaNode* HVQM4BufaGetFree(HVQM4Bufa* buf)
{
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufaNode* node = buf->freeHead;
  if (node != NULL) {
    if (node->nextFree == NULL) {
      buf->freeHead = NULL;
      buf->freeTail = NULL;
    } else {
      buf->freeHead = node->nextFree;
    }
    node->nextFree = NULL;
  }
  OSRestoreInterrupts(enabled);
  return node;
}

void HVQM4BufaSetFree(HVQM4Bufa* buf, HVQM4BufaNode* node)
{
  BOOL enabled = OSDisableInterrupts();
  if (buf->freeHead == NULL) {
    buf->freeHead = node;
    buf->freeTail = node;
  } else {
    buf->freeTail->nextFree = node;
    buf->freeTail = node;
  }
  node->nextFree = NULL;
  OSRestoreInterrupts(enabled);
}

s32 HVQM4BufaClose(HVQM4Bufa* buf)
{
  HVQM4Free(buf);
  return 1;
}

HVQM4Bufa* HVQM4BufaCreate(int size, unsigned int count)
{
  int nodesSize;
  int allocSize;
  HVQM4Bufa* buf;
  HVQM4BufaNode* node;
  HVQM4BufaNode* first;
  int data;
  unsigned int i;
  allocSize = ((size + 63) & ~63) * count + 64;
  nodesSize = (count * sizeof(HVQM4BufaNode) + 31) & ~31;
  allocSize += nodesSize;
  allocSize += 32;
  buf = HVQM4Alloc((allocSize + 31) & ~31);
  if (buf == NULL) {
    return NULL;
  }
  first = (HVQM4BufaNode*)((u8*)buf + 32);
  node = first;
  data = ((int)first + nodesSize + 63) & ~63;
  for (i = 0; i < count; i++) {
    if (i == count - 1) {
      node->nextFree = NULL;
    } else {
      node->nextFree = &first[i + 1];
    }
    node->nextSend = NULL;
    node->size = 0;
    node->data = (void*)data;
    node++;
    data += size;
    data = (data + 63) & ~63;
  }
  buf->freeHead = first;
  buf->freeTail = &first[count - 1];
  buf->sendHead = NULL;
  buf->sendTail = NULL;
  buf->sendCount = 0;
  return buf;
}
