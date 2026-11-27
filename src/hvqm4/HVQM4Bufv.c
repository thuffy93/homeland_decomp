/*
 * The HVQM4 player's video frame queue (Hudson Soft middleware), as linked
 * into start.rel. Based on ShulkMaster/mk-da (CC0-1.0), commit
 * 3d6f17751309eb5e7cb5b6162c21360cbb5a35bf, src/hvqm4/HVQM4Bufv.c; Homeland's
 * version counts the queued frames and allocates through HVQM4Alloc.
 */
#include "hvqm4buf.h"
#include <dolphin/os.h>

s32 HVQM4BufvGetDispNums(HVQM4Bufv* buf)
{
  return buf->dispCount;
}

HVQM4BufvNode* HVQM4BufvChkDisp(HVQM4Bufv* buf)
{
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufvNode* node = buf->dispHead;
  OSRestoreInterrupts(enabled);
  return node;
}

HVQM4BufvNode* HVQM4BufvGetDisp(HVQM4Bufv* buf)
{
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufvNode* node = buf->dispHead;
  if (node != NULL) {
    if (node->nextDisp == NULL) {
      buf->dispHead = NULL;
      buf->dispTail = NULL;
    } else {
      buf->dispHead = node->nextDisp;
    }
    node->nextDisp = NULL;
    buf->dispCount--;
  }
  OSRestoreInterrupts(enabled);
  return node;
}

void HVQM4BufvSetDisp(HVQM4Bufv* buf, HVQM4BufvNode* node)
{
  BOOL enabled = OSDisableInterrupts();
  if (buf->dispHead == NULL) {
    buf->dispHead = node;
    buf->dispTail = node;
  } else {
    buf->dispTail->nextDisp = node;
    buf->dispTail = node;
  }
  node->nextDisp = NULL;
  buf->dispCount++;
  OSRestoreInterrupts(enabled);
}

HVQM4BufvNode* HVQM4BufvGetFree(HVQM4Bufv* buf)
{
  HVQM4BufvNode* result = NULL;
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufvNode* first = buf->freeHead;
  HVQM4BufvNode* node = first;
  if (first != NULL) {
    do {
      if (node->refCount == 0) {
        result = node;
        if (node == first) {
          if (node->nextFree == node) {
            buf->freeHead = NULL;
          } else {
            buf->freeHead = node->nextFree;
            node->prevFree->nextFree = node->nextFree;
            node->nextFree->prevFree = node->prevFree;
          }
        } else {
          node->prevFree->nextFree = node->nextFree;
          node->nextFree->prevFree = node->prevFree;
        }
        node->prevFree = NULL;
        node->nextFree = NULL;
        break;
      }
      node = node->nextFree;
    } while (node != first);
  }
  OSRestoreInterrupts(enabled);
  return result;
}

void HVQM4BufvSetFree(HVQM4Bufv* buf, HVQM4BufvNode* node)
{
  BOOL enabled = OSDisableInterrupts();
  HVQM4BufvNode* first = buf->freeHead;
  if (first == NULL) {
    node->nextFree = node;
    node->prevFree = node;
    buf->freeHead = node;
  } else {
    HVQM4BufvNode* last = first->prevFree;
    first->prevFree = node;
    node->nextFree = first;
    node->prevFree = last;
    last->nextFree = node;
  }
  OSRestoreInterrupts(enabled);
}

s32 HVQM4BufvClose(HVQM4Bufv* buf)
{
  HVQM4Free(buf);
  return 1;
}

HVQM4Bufv* HVQM4BufvCreate(int size, unsigned int count)
{
  int nodesSize = (count * sizeof(HVQM4BufvNode) + 31) & ~31;
  int allocSize;
  HVQM4Bufv* buf;
  HVQM4BufvNode* node;
  HVQM4BufvNode* last;
  HVQM4BufvNode* first;
  int data;
  int i;
  allocSize = ((size + 63) & ~63) * count;
  allocSize += 64;
  allocSize += nodesSize;
  allocSize += 32;
  buf = HVQM4Alloc((allocSize + 31) & ~31);
  if (buf == NULL) {
    return NULL;
  }
  first = (HVQM4BufvNode*)((u8*)buf + 32);
  node = first;
  data = ((int)first + nodesSize + 63) & ~63;
  last = &first[count - 1];
  for (i = 0; i < count; i++) {
    if (i == 0) {
      node->prevFree = last;
      node->nextFree = &first[i + 1];
    } else if (i == count - 1) {
      node->prevFree = &first[i - 1];
      node->nextFree = first;
    } else {
      node->prevFree = &first[i - 1];
      node->nextFree = &first[i + 1];
    }
    node->nextDisp = NULL;
    node->refCount = 0;
    node->size = size;
    node->data = (void*)data;
    node++;
    data += size;
    data = (data + 63) & ~63;
  }
  buf->freeHead = first;
  buf->dispHead = NULL;
  buf->dispTail = NULL;
  buf->dispCount = 0;
  return buf;
}
