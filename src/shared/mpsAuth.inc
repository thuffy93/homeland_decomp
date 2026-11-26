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
    return mtStreamOutputBuffer::sError == -1;
}
