// main.dol 0x80016DDC-0x800176F0: ChargeSheet, the base of the text sheets:
// splitting a message into lines of up to 50 bytes (keeping Shift-JIS
// characters whole) and appending them to the ring of lines, plus its
// save/load. mCount is the next slot to write, mHead the number of lines.
// Names are guesses.
#include "game/main/Sheet.h"
#include "game/main/mpsStream.h"

class PlayTime {
public:
    void Format(char* out);
};

extern "C" {
void* memset(void* dst, int c, unsigned long n);
unsigned long strlen(const char* s);
void CopyStringBounded(char* dst, const char* src, int n); // bounded copy
void StreamReadRaw(mpsStream* stream, char* out, u32 size);

void ClearChargeSheet(ChargeSheet* sheet);
const char* ChargeSheetLine(ChargeSheet* sheet, const char* text, int line, int* len);
void AppendChargeText(ChargeSheet* sheet, u16 len, const char* text, PlayTime* time);
void AppendTimedChargeLine(ChargeSheet* sheet, int len, const char* line, PlayTime* time);
void AppendChargeContinuation(ChargeSheet* sheet, int len, const char* line);
void AppendTaggedChargeLine(ChargeSheet* sheet, int len, const char* line, u16 tag);
void WriteChargeSheet(ChargeSheet* sheet, mpsStream* stream);
void ReadChargeSheet(ChargeSheet* sheet, mpsStream* stream);
}

#define LINE_SIZE 0x3B
#define LINE_WIDTH 50
#define MAX_LINES 10

static inline bool IsLeadByte(u8 b) {
    u32 c = b;
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xEF) || c == 0xFD || c == 0xFE ||
           c >= 0x100;
}

// Advances the write slot and the line count after a line is written.
static inline void Advance(ChargeSheet* sheet) {
    sheet->mCount++;
    if (sheet->mCount >= sheet->GetCapacity()) {
        sheet->mCount = 0;
    }
    if (sheet->mHead >= sheet->GetCapacity()) {
        sheet->mHead = sheet->GetCapacity();
    } else {
        sheet->mHead++;
    }
}

extern "C" void ClearChargeSheet(ChargeSheet* sheet) {
    for (int i = 0; i < sheet->GetCapacity(); i++) {
        memset(sheet->GetEntry(i), 0, LINE_SIZE);
    }
    sheet->mCount = 0;
    sheet->mHead = 0;
}

// The line'th line of text, its length in *len, or 0 if there are fewer.
extern "C" const char* ChargeSheetLine(ChargeSheet* sheet, const char* text, int line, int* len) {
    int cur = 0;
    s16 i;
    s16 col;
    s16 start;
    u16 size;
    u8 lead;
    size = strlen(text);
    lead = false;
    i = 0;
    col = 0;
    start = 0;
    for (; i < size; i++) {
        int c = (u8)text[i];
        if (c == '\n') {
            *len = col;
            const char* p = text + start;
            if (cur == line) {
                return p;
            }
            start = i + 1;
            col = 0;
            cur++;
            continue;
        }
        if (lead) {
            lead = false;
        } else if (IsLeadByte(c)) {
            lead = true;
        }
        col++;
        if (col >= LINE_WIDTH) {
            if (lead) {
                *len = col - 1;
            const char* p = text + start;
            if (cur == line) {
                return p;
            }
                start = i;
                col = 1;
                cur++;
            } else {
                *len = col;
            const char* p = text + start;
            if (cur == line) {
                return p;
            }
                start = i + 1;
                col = 0;
                cur++;
            }
        }
    }
    if (col != 0) {
        *len = col;
            const char* p = text + start;
            if (cur == line) {
                return p;
            }
    }
    return 0;
}

// Appends text with the play time in front of its first line.
extern "C" void AppendChargeText(ChargeSheet* sheet, u16 len, const char* text, PlayTime* time) {
    for (int n = 0; n < MAX_LINES; n++) {
        int lineLen = 0;
        const char* line = ChargeSheetLine(sheet, text, n, &lineLen);
        if (!line || lineLen >= 101) {
            break;
        }
        if (n == 0) {
            AppendTimedChargeLine(sheet, lineLen, line, time);
        } else {
            AppendChargeContinuation(sheet, lineLen, line);
        }
    }
}

extern "C" void AppendTimedChargeLine(ChargeSheet* sheet, int len, const char* line, PlayTime* time) {
    char* entry = sheet->GetEntry(sheet->mCount);
    time->Format(entry);
    int n = strlen(entry);
    entry[n] = ' ';
    if (len < LINE_SIZE - (n + 1)) {
        CopyStringBounded(&entry[n + 1], line, len + 1);
        Advance(sheet);
    }
}

// A continuation line, indented by one space.
extern "C" void AppendChargeContinuation(ChargeSheet* sheet, int len, const char* line) {
    char* entry = sheet->GetEntry(sheet->mCount);
    entry[0] = ' ';
    if (len < LINE_SIZE - 1) {
        CopyStringBounded(entry + 1, line, len + 1);
        Advance(sheet);
    }
}

void ChargeSheet::Load(u16 len, const char* text, u16 tag) {
    for (int n = 0; n < MAX_LINES; n++) {
        int lineLen = 0;
        const char* line = ChargeSheetLine(this, text, n, &lineLen);
        if (!line || lineLen >= 101) {
            break;
        }
        AppendTaggedChargeLine(this, lineLen, line, tag);
    }
}

extern "C" void AppendTaggedChargeLine(ChargeSheet* sheet, int len, const char* line, u16 tag) {
    char* entry = sheet->GetEntry(sheet->mCount);
    if (len <= LINE_WIDTH) {
        sheet->SetTag(sheet->mCount, tag);
        CopyStringBounded(entry, line, len + 1);
        Advance(sheet);
    }
}

const char* ChargeSheet::GetLine(int i) {
    if (i < 0) {
        return "";
    }
    int index = mCount - 1 - i;
    if (index < 0) {
        index += GetCapacity();
    }
    return GetEntry(index);
}

extern "C" void WriteChargeSheet(ChargeSheet* sheet, mpsStream* stream) {
    stream->WriteS16(sheet->mHead);
    stream->WriteS16(sheet->mCount);
    u32 size = sheet->GetCapacity() * LINE_SIZE;
    stream->WriteData(sheet->GetEntry(0), size);
}

extern "C" void ReadChargeSheet(ChargeSheet* sheet, mpsStream* stream) {
    stream->ReadU16((u16*)&sheet->mHead);
    stream->ReadU16((u16*)&sheet->mCount);
    u32 size = sheet->GetCapacity() * LINE_SIZE;
    StreamReadRaw(stream, sheet->GetEntry(0), size);
}

u16 ChargeSheet::GetLine2(int i) {
    if (i < 0) {
        return 0;
    }
    int index = mCount - 1 - i;
    if (index < 0) {
        index += GetCapacity();
    }
    return GetTag(index);
}
