// The clients' delay logs (server, "ClientInfoArray"): a pool of 35 records,
// one per account, that StateClientNone fills with each client's timings.
// Set up and released with the game (GameInit10E210.cpp); the functions keep
// their address names. Placeholder names.
#include "types.h"
#include "game/common.h"
#include "game/SSocketMS.h"
#include "game/ZonePools.h"

extern "C" void* memset(void* dst, int c, unsigned long n);
extern SSocketMS lbl_4_bss_54548; // the master-server socket (SNetStartupTask.cpp)

// A client's record (0x20 bytes).
struct ClientDelayLog {
    /* 0x00 */ int mAccount;
    /* 0x04 */ u8 unk4[0x18 - 0x4];
    /* 0x18 */ u8 m18; // 100 at first
    /* 0x19 */ u8 m19; // 100 at first
    /* 0x1A */ u8 unk1A[0x20 - 0x1A];
};

SSocketMS* lbl_4_bss_56C6C[0x101]; // (only the first word is set)
TCellArray<ClientDelayLog> lbl_4_bss_5707C;
u8 lbl_4_bss_57094;

extern "C" {

void InitClientDelayLogs(void) {
    lbl_4_bss_5707C.Create(2, 0x20, 0x23, (int)"ClientInfoArray");
    lbl_4_bss_56C6C[0] = &lbl_4_bss_54548;
    lbl_4_bss_57094 = 1;
}

void ShutdownClientDelayLogs(void) {
    lbl_4_bss_5707C.Clear();
    lbl_4_bss_5707C.Release();
}

// The account's record, made if it has none (0 if the pool is full).
ClientDelayLog* ClientDelayLogFor(int account) {
    for (CellArray::Iterator it(&lbl_4_bss_5707C); !it.IsEnd(); it.Next()) {
        ClientDelayLog* log = (ClientDelayLog*)it.Get();
        if (log->mAccount == account) {
            return log;
        }
    }
    ClientDelayLog* log = (ClientDelayLog*)lbl_4_bss_5707C.Alloc(sizeof(ClientDelayLog));
    if (log) {
        memset(log, 0, sizeof(ClientDelayLog));
        log->mAccount = account;
        log->m18 = 100;
        log->m19 = 100;
    }
    return log;
}

}
