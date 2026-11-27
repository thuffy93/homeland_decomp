/* Dolphin SDK MDM, the modem adapter driver (Aug 2004). No public header;
 * names are placeholders (see src/mdm/mdm.c). */
#ifndef _MDM_MDM_H_
#define _MDM_MDM_H_

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The connection's reported settings, copied out by fn_800A8200. */
typedef struct MDMStatus {
    /* 0x00 */ s32 speed;  /* CONNECT <speed> */
    /* 0x04 */ s32 txRate; /* +MRR: <tx>,<rx> */
    /* 0x08 */ s32 rxRate;
    /* 0x0C */ char mcr[5]; /* +MCR: (modulation) */
    /* 0x11 */ char er[5];  /* +ER: (error control) */
    /* 0x16 */ char dr[6];  /* +DR: (compression) */
} MDMStatus;

s32 fn_800A6920(const char* country); /* init */
s32 fn_800A6F1C(char* command);       /* AT command, waits for the result */
void fn_800A7084(void);               /* hang up */
s32 fn_800A7260(u8* buf);             /* receive */
s32 fn_800A77F0(u8* buf, s32 len, void (*callback)(s32));
BOOL fn_800A7C04(void);               /* transmit FIFO has room */
s32 fn_800A7DA0(const char* number, s32 mode, void (*callback)(s32)); /* dial */
void fn_800A7F20(s32 volume);
s32 fn_800A8014(s32 mode);            /* AT+MS= modulation */
s32 fn_800A80C0(s32 mode);            /* AT+ES= error control */
s32 fn_800A815C(s32 mode);            /* AT%C compression */
s32 fn_800A8200(MDMStatus* status);
s32 fn_800A8250(s32 mode);            /* ATX */

#ifdef __cplusplus
}
#endif

#endif
