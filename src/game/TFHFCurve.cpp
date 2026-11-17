// main.dol 0x80032C28-0x800335D4: TFHFCurve, the base of the TFH animation
// curves: key loading and evaluation (step, linear or Hermite spline per key),
// plus the TFHFCurveState playback cache and the out-of-line destructors of
// TFHBase and TFHReference.
#include "game/main/TFHFCurve.h"

extern "C" {
double cos(double x);
double sin(double x);
// TFHReference load/skip (unk_80042580).
void fn_800425C8(TFHReference* ref, DataStream* stream);
void fn_80042634(u32* size, DataStream* stream);
}

f32 TFHFCurve::Evaluate(TFHFCurveData* data, TFHFCurveState* state, f32 time) {
    if (data == 0) {
        while (true) {}
    }
    TFHFCurveKey* keys = data->GetKeys();
    u32 count = data->GetCount();
    u32 i;
    bool found;
    u32 index;
    if (count == 1) {
        return keys[0].mValue;
    }

    found = false;
    if (time < keys[0].mFrame / 10.0f) {
        return keys[0].mValue;
    }
    if (time > keys[count - 1].mFrame / 10.0f) {
        return keys[count - 1].mValue;
    }

    if (state->mKey != 0) {
        f32 cur = state->mKey->mFrame / 10.0f;
        i = state->mIndex;
        if (i < count - 1 && time > cur) {
            u32 n = i + 1;
            TFHFCurveKey* next = &keys[n];
            f32 t = next->mFrame / 10.0f;
            if (time == t) {
                state->mKey = next;
                state->mIndex++;
                return state->mKey->mValue;
            }
            if (time < t) {
                index = n;
                found = true;
            }
        } else if (i != 0 && time < cur) {
            TFHFCurveKey* prev = &keys[i - 1];
            f32 t = prev->mFrame / 10.0f;
            if (time > t) {
                index = i;
                found = true;
            }
            if (time == t) {
                state->mKey = prev;
                state->mIndex--;
                return state->mKey->mValue;
            }
        }
    }

    if (!found) {
        if (data->FindKey(&index, time)) {
            state->mKey = &keys[index];
            state->mIndex = index;
            return state->mKey->mValue;
        }
        if (index == count) {
            state->mKey = keys;
            state->mIndex = 0;
            return keys[count - 1].mValue;
        }
    }

    u32 seg = index - 1;
    TFHFCurveKey* k0 = &keys[seg];
    TFHFCurveKey* k1 = &keys[index];
    f32 t0 = k0->mFrame / 10.0f;
    f32 t1 = k1->mFrame / 10.0f;
    switch (k0->mInterp) {
    case 0:
        return k0->mValue;
    case 1:
        return k0->mValue + (k1->mValue - k0->mValue) * ((time - t0) / (t1 - t0));
    case 2:
        if (state->mSegment != seg) {
            state->mSegment = seg;
            state->mIndex = state->mSegment;
            state->mKey = k0;
            f32 t[4];
            f32 v[4];
            t[0] = t0;
            f32 scale = data->mAngleScale;
            v[0] = k0->mValue;
            f32 a1;
            f32 a0;
            a1 = k1->mInAngle / scale;
            a0 = k0->mOutAngle / scale;
            t[1] = t[0] + (f32)cos(a0);
            v[1] = v[0] + (f32)sin(a0);
            t[3] = t1;
            v[3] = k1->mValue;
            t[2] = t[3] - (f32)cos(a1);
            v[2] = v[3] - (f32)sin(a1);
            state->InitSpline(t, v);
        }
        return state->EvalSpline(time);
    default:
        while (true) {}
    }
}

void TFHFCurve::Load(DataStream* stream, u32* heap) {
    fn_800425C8(&mRef, stream);
}

void TFHFCurve::CalcSize(u32* size, DataStream* stream) {
    fn_80042634(size, stream);
}

void TFHFCurve::CalcDataSize(u32* size, DataStream* stream) {
    u32 count;
    stream->Read(&count, 4);
    *size += (count * sizeof(TFHFCurveKey) + 3) & ~3;
    stream->Seek(count * sizeof(TFHFCurveKey) + 4, 0);
}

void TFHFCurveState::Reset() {
    mKey = 0;
    mIndex = -1;
    mSegment = -1;
}

void TFHFCurve::LoadData(DataStream* stream, u32* heap, TFHFCurveData* data) {
    stream->Read(&data->mCount, 4);
    stream->Read(&data->mAngleScale, 4);
    data->mKeys = (TFHFCurveKey*)*heap;
    *heap += (data->mCount * sizeof(TFHFCurveKey) + 3) & ~3;
    TFHFCurveKey* key = data->mKeys;
    for (u32 i = 0; i < data->mCount; i++, key++) {
        stream->Read(&key->mFrame, 2);
        stream->Read(&key->mValue, 4);
        stream->Read(&key->mInAngle, 1);
        stream->Read(&key->mOutAngle, 1);
        stream->Read(&key->mInterp, 4);
    }
}

bool TFHFCurveData::FindKey(u32* index, f32 time) const {
    u32 count = mCount;
    int mid;
    int lo;
    int hi;
    *index = 0;
    if (count != 0) {
        hi = count - 1;
        lo = 0;
        do {
            mid = (lo + hi) >> 1;
            if (time < mKeys[mid].mFrame / 10.0f) {
                hi = mid - 1;
            } else if (time > mKeys[mid].mFrame / 10.0f) {
                lo = mid + 1;
            } else {
                *index = mid;
                return true;
            }
        } while (lo <= hi);
        *index = lo;
    }
    return false;
}

void TFHFCurveState::InitSpline(f32* t, f32* v) {
    mStart = t[0];
    f32 dt;
    f32 dv;
    f32 dt0;
    f32 s0;
    f32 s1;
    s1 = 5729578.0f;
    s0 = 5729578.0f;
    dt = t[3] - t[0];
    dt0 = t[1] - t[0];
    dv = v[3] - v[0];
    if (0.0 != dt0) {
        s0 = (v[1] - v[0]) / dt0;
    }
    f32 dt1 = t[3] - t[2];
    if (0.0 != dt1) {
        s1 = (v[3] - v[2]) / dt1;
    }
    f32 m0 = dt * s0;
    f32 m1 = dt * s1;
    mA = (m0 + m1 - dv - dv) / (dt * (dt * dt));
    mB = (dv + (dv + dv) - m0 - m0 - m1) / (dt * dt);
    mC = m0 / dt;
    mD = v[0];
}

f32 TFHFCurveState::EvalSpline(f32 time) {
    f32 x = time - mStart;
    return mD + x * (mC + x * (mB + x * mA));
}
