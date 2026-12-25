// The clients' delay logs (server, "ClientInfoArray"): a pool of 35 records,
// one per account, that StateClientNone fills with each client's timings.
// Set up and released with the game (GameInit10E210.cpp); the functions keep
// their address names. Placeholder names.
#include "types.h"
#include "game/common.h"
#include "game/SSocketMS.h"
#include "game/ZonePools.h"

extern "C" void* memset(void* dst, int c, unsigned long n);
extern SSocketMS gSSocketMS; // the master-server socket (SNetStartupTask.cpp)

// A client's record (0x20 bytes).
struct ClientDelayLog {
    /* 0x00 */ int mAccount;
    /* 0x04 */ u8 unk4[0x18 - 0x4];
    /* 0x18 */ u8 mRoom; // 100 at first
    /* 0x19 */ u8 mMinRoom; // 100 at first
    /* 0x1A */ u8 unk1A[0x20 - 0x1A];
};

SSocketMS* lbl_4_bss_56C6C[0x101]; // (only the first word is set)
TCellArray<ClientDelayLog> sClientDelayLogs;
u8 sClientDelayLogsReady;

extern "C" {

void InitClientDelayLogs(void) {
    sClientDelayLogs.Create(2, 0x20, 0x23, (int)"ClientInfoArray");
    lbl_4_bss_56C6C[0] = &gSSocketMS;
    sClientDelayLogsReady = 1;
}

void ShutdownClientDelayLogs(void) {
    sClientDelayLogs.Clear();
    sClientDelayLogs.Release();
}

// The account's record, made if it has none (0 if the pool is full).
ClientDelayLog* ClientDelayLogFor(int account) {
    for (CellArray::Iterator it(&sClientDelayLogs); !it.IsEnd(); it.Next()) {
        ClientDelayLog* log = (ClientDelayLog*)it.Get();
        if (log->mAccount == account) {
            return log;
        }
    }
    ClientDelayLog* log = (ClientDelayLog*)sClientDelayLogs.Alloc(sizeof(ClientDelayLog));
    if (log) {
        memset(log, 0, sizeof(ClientDelayLog));
        log->mAccount = account;
        log->mRoom = 100;
        log->mMinRoom = 100;
    }
    return log;
}

}
