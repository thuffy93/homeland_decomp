// CSocketPS methods and session handlers, shared by client/ and alone/
// CSocketPS.cpp (alone: no keepalive timeout, no 0x103, no shutdown notice).

CSocketPS::CSocketPS() : CSocket(0, gMsgConnectingGameServer) {}

void CSocketPS::Init() {
    CSocket::Init();
    Unk38();
    mLastSend = 0;
    mLastRecv = OSGetTime();
    mRtt = 0;
    mMaxRtt = 0;
    mSlowReplies = 0;
    unk118C = 0;
    mNotice = -1;
}

void CSocketPS::Update() {
    CSocket::Update();
    CheckTimeout();
}

// Sends the 0x108 keepalive and fails the connection when the host stops
// answering (0x3ED) or the local counters run over (0x3EF).
u8 CSocketPS::CheckTimeout() {
#ifdef MODULE_ALONE
    return 1; // local play: no keepalive
#else
    if (mState != 5) {
        return 1;
    }
    int a = DiscReadElapsedTime();
    int b = MemoryCardOpSeconds();
    if (a >= kMaxBlockingReadSeconds || b >= kMaxBlockingReadSeconds) {
        OnError(0x3EF);
        return 0;
    }
    s32 sent = (s32)mLastSend;
    s32 elapsed = OSTicksToMilliseconds((s32)OSGetTime() - sent);
    if (mLastSend < mLastRecv) {
        if (elapsed >= kPlayerKeepAliveInterval * 1000) {
            mLastSend = OSGetTime();
            if (NetMsgBegin(0x108)) {
                NetMsgEnd();
            }
        }
    } else if (elapsed >= gClientTimeout * 1000) {
        OnError(0x3ED);
        return 0;
    }
    return 1;
#endif
}

void CSocketPS::OnMessage(NetMessage* msg) {
    u16 id;
    u16 value;
    msg->ReadU16(&value);
    msg->ReadU16(&id);
    sCurMsg = msg;
    if (id <= 0xFF) {
        OnLibraryMessage(id, value, msg);
    } else {
        OnGameMessage(id, msg);
    }
    sCurMsg = 0;
}

void CSocketPS::OnLibraryMessage(u16 id, u16 value, NetMessage* msg) {
    switch (id) {
    case 0:
        OnLibrary0();
        break;
    case 0x40:
        SendPong(value);
        break;
    }
}

void CSocketPS::OnGameMessage(u16 id, NetMessage* msg) {
    if (id >= 0x16B && id <= 0x16D) {
        OnManualMessage(id, msg);
    } else if (id >= 0x16B && id <= 0x2EA) {
        PsMessageEntry* entry = &sPsMessages[id - 0x16B];
        PsReader* kind = &sPsKindReaders[entry->kind];
        if (!entry->reader) {
            DispatchLarge(id, entry, kind);
        } else {
            Dispatch(id, entry, kind);
        }
    }
}

void CSocketPS::Dispatch(u16 id, PsMessageEntry* entry, PsReader* kind) {
    u8* buf = mRecver.mBuffer;
    (*kind)(buf);
    entry->reader(buf);
    CallHandler(id, entry, kind, 0);
}

void CSocketPS::DispatchLarge(u16 id, PsMessageEntry* entry, PsReader* kind) {
    mRecver.ReadSmall();
    CallHandler(id, entry, kind, 1);
}

void CSocketPS::OnManualMessage(u16 id, NetMessage* msg) {
    switch (id) {
    case 0x16B:
        mRecver.BeginLarge();
        break;
    case 0x16C:
        mRecver.ReadChunk();
        break;
    case 0x16D: {
        u16 real = mRecver.GetLargeId();
        PsMessageEntry* entry = &sPsMessages[real - 0x16B];
        CallHandler(real, entry, &sPsKindReaders[entry->kind], 2);
        break;
    }
    }
}

void CSocketPS::CallHandler(u16 id, PsMessageEntry* entry, PsReader* kind, int large) {
    u8* msg = mRecver.mBuffer;
    void* target = 0;
    if (id >= 0x16B && id <= 0x17B) {
        target = this;
    } else if (id >= 0x187 && id <= 0x278) {
        void* obj = FindCreature(*(u16*)msg);
        if (obj) {
            target = obj;
        } else {
            return;
        }
    }
    MemReader reader(mRecver.mBuffer, -1);
    void* arg = large == 0 ? (void*)msg : (void*)&reader;
    if (target) {
        entry->handler(target, arg);
    } else {
        entry->handler(arg, arg);
    }
}

void CSocketPS::OnError(int code) {
    if (code != 0 && mNotice == 5) {
        code = 0x406;
    }
    CSocket::OnError(code);
}

void CSocketPS::Unk38() {
    CSocket::Unk38();
    mEnterCb.ctx = 0;
    mEnterCb.fn = 0;
    m105Cb.ctx = 0;
    m105Cb.fn = 0;
}

#ifndef MODULE_ALONE
void CSocketPS::EnterWorld(void* ctx, void (*cb)(void*, void*), s32 account, void* name, int a, s32 b,
                           void* password) {
    u8 bytes[4];
    for (int i = 0; i < 4; i++) {
        if (i >= 4) {
            HANG();
        }
        bytes[i] = gWornAccessories[i];
    }
    if (mEnterCb.fn) {
        HANG();
    }
    mEnterCb.ctx = ctx;
    mEnterCb.fn = cb;
    u8 direct = IsDirectIPMode();
    if (NetMsgBegin(0x103)) {
        NetMsgWriteU8(direct);
        NetMsgWriteS32(account);
        NetMsgWriteData(name, 0xD);
        NetMsgWriteU16(a);
        NetMsgWriteData(bytes, 4);
        NetMsgWriteS32(b);
        NetMsgWriteData(password, 0x11);
        NetMsgEnd();
    }
}

#endif

void CSocketPS::Send105(void* ctx, void (*cb)(void*, void*), s32 a, void* name, s32 b, u8 c) {
    if (PS_GET_NET_STATE(this) != 2) {
        HANG();
    }
    if (m105Cb.fn) {
        HANG();
    }
    m105Cb.ctx = ctx;
    m105Cb.fn = cb;
    u8 direct = IsDirectIPMode();
    if (NetMsgBegin(0x105)) {
        NetMsgWriteU8(direct);
        NetMsgWriteS32(a);
        NetMsgWriteData(name, 0xD);
        NetMsgWriteS32(b);
        NetMsgWriteU8(c);
        NetMsgEnd();
    }
}

void CSocketPS::FinishEnter(void* reply) {
    if (mEnterCb.fn) {
        mEnterCb.fn(mEnterCb.ctx, reply);
    }
    memset(&mEnterCb, 0, sizeof(mEnterCb));
}

void CSocketPS::Finish105(void* reply) {
    if (m105Cb.fn) {
        m105Cb.fn(m105Cb.ctx, reply);
    }
    memset(&m105Cb, 0, sizeof(m105Cb));
}

void CSocketPS::OnLibrary0() {}

void CSocketPS::SendPong(u16 value) {
    NetMessage* msg = mpsBeginSend(mSession);
    msg->WriteU16(0x41);
    msg->WriteU16(value);
    mpsEndSend(mSession);
}

void CSocketPS::Unk2C() {}

void CSocketPS::Unk30() {}

// --- session messages (0x16E-0x17B) ---

void PsOn_016E(CSocketPS* self, u8* msg) {
    self->mLastRecv = OSGetTime();
    self->mRtt = (s64)((s32)self->mLastRecv - (s32)self->mLastSend) / (OS_TIMER_CLOCK / 1000);
    if (self->mRtt >= 2000) {
        self->mSlowReplies++;
    }
    if (self->mMaxRtt < self->mRtt) {
        self->mMaxRtt = self->mRtt;
    }
}

void PsOn_016F(CSocketPS* self, u8* msg) {
    self->FinishEnter(msg);
}

void PsOn_0170(CSocketPS* self, u8* msg) {
    self->Finish105(msg);
}

void PsOn_0171(CSocketPS* self, const u8* msg) {
    ShowSystemMessageColor(gSystemMessageFrame, msg + 4, *(const u16*)(msg + 0x196), 1);
}

void PsOn_0172(CSocketPS* self, u8* msg) {
    ShowSystemMessage(gSystemMessageFrame, PS_SYSTEM_TEXTS[*(s32*)msg], 1);
}

void PsOn_0173(CSocketPS* self, u8* msg) {
    ClearSystemMessages(gSystemMessageFrame);
}

void PsOn_0174(CSocketPS* self, u8* msg) {
    s16 v = *(s32*)msg;
    u8* window = (u8*)gSystemMessageFrame;
    if (v < 0) {
        HANG();
    }
    *(s16*)(window + 0x2E) = v;
    *(s16*)(window + 0x2C) = -1 - v;
}

void PsOn_0175(CSocketPS* self, u8* msg) {
    self->ShowWaitFrame(PS_WAIT_FRAME_TIME);
}

#ifdef MODULE_ALONE
void PsOn_0176(CSocketPS* self, u8* msg) {}

void PsOn_0177(CSocketPS* self, u8* msg) {}
#else
// "Interrupting in %s seconds." (the host is shutting down)
void PsOn_0176(CSocketPS* self, u8* msg) {
    char seconds[0x64];
    char text[0xC8];
    FormatFullWidthNumber(*(s32*)msg, seconds);
    sprintf(text, "\x82\xa0\x82\xc6 %s\x82\xd1\x82\xe5\x82\xa4\x82\xc5 \x82\xbf\x82\xe3\x82\xa4\x82\xbe\x82\xf1\x82\xb5\x82\xdc\x82\xb7\x81""B", seconds, gSaveFileName);
    ShowSystemMessage(gSystemMessageFrame, text, 1);
    self->mNotice = *(s32*)msg;
}

void PsOn_0177(CSocketPS* self, u8* msg) {
    self->mNotice = -1;
}

#endif

static inline bool InMode11() {
    return gCurrentMode ? gCurrentMode->mId == 11 : false;
}

void PsOn_0178(CSocketPS* self, u8* msg) {
    if (InMode11()) {
        PS_ON_MODE11();
    }
}

void PsOn_0179(CSocketPS* self, u8* msg) {}

void PsOn_017A(CSocketPS* self, u8* msg) {}

void PsOn_017B(CSocketPS* self, u8* msg) {}
