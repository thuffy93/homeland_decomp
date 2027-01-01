// The server's auth message (mtStreamOutputBuffer.cpp).

u8 WriteAuth(mtStreamOutputBuffer* out, MpsAuth* auth) {
    out->Write(auth->len1);
    if (auth->len1 && auth->len1 != out->Write(auth->data1, auth->len1, 0, 2)) {
        return 0;
    }
    out->Write(auth->len2);
    if (auth->len2 && auth->len2 != out->Write(auth->data2, auth->len2, 0, 2)) {
        return 0;
    }
    if (mtStreamOutputBuffer::sError != -1) {
        return 0;
    }
    return 1;
}

static inline mpsPlayerServerSystem* Server() {
    return gServerSystem;
}

// The master-server link's messages.
static inline mpsMessage* NewLinkMessage(mpsPlayerServerSystem* server) {
    return server->mLinkMessages.Create(0);
}

static inline void FreeLinkMessage(mpsPlayerServerSystem* server, mpsMessage* msg) {
    server->mLinkMessages.Release(msg);
}

u8 mpsSendAuth(MpsAuth* auth) {
    mpsPlayerServerSystem* server = Server();
    mpsMessage* msg = NewLinkMessage(server);
    if (!msg) {
        return 0;
    }
    msg->mId = 0x7000;
    u8 ok = WriteAuth(msg->Writer(), auth);
    msg->Finish();
    if (ok) {
        ok = SendLinkMessage(server, msg);
    }
    FreeLinkMessage(server, msg);
    return ok;
}
