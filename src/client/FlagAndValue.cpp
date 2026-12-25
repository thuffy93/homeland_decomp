// A flag byte and a 0-100 value (placeholder names).
#include "types.h"

struct FlagAndValue {
    u8 IsSet();
    void SetChecked(u16 value);
    u16 Get();
    void Set(u16 value);

    /* 0x0 */ s8 mFlag;
    /* 0x2 */ u16 mValue;
};

u8 FlagAndValue::IsSet() {
    return mFlag != 0;
}

void FlagAndValue::SetChecked(u16 value) {
    if (value > 100) {
        while (true) {
        }
    }
    mValue = value;
}

u16 FlagAndValue::Get() {
    return mValue;
}

void FlagAndValue::Set(u16 value) {
    mValue = value;
}
