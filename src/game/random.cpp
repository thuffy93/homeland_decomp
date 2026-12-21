// main.dol 0x8001A608-0x8001AD78: a Tausworthe ("taus88") random number
// generator and its range helpers, with the game's generator (lbl_801ACAA4,
// seeded from the clock at startup). The RELs call RandomPercent,
// fn_8001A938 and RandomRangeU32 by address; other names are guesses.

extern "C" double __frsqrte(double);

typedef s64 OSTime;
extern "C" OSTime OSGetTime(void);

struct Random {
    u32 s1;
    u32 s2;
    u32 s3;
};

extern "C" {
void SeedRandom(Random* r, u32 seed);
void SeedRandomFromTime(Random* r);
u16 RandomU16(Random* r);
u32 RandomU32(Random* r);
bool RandomPercent(Random* r, int percent);
bool RandomChanceF32(Random* r, f32 chance);
s8 RandomRangeS8(Random* r, s8 lo, s8 hi);
u8 RandomRangeU8(Random* r, u8 lo, u8 hi);
s16 RandomRangeS16(Random* r, s16 lo, s16 hi);
u16 RandomRangeU16(Random* r, u16 lo, u16 hi);
int fn_8001A938(Random* r, int lo, int hi);
u32 RandomRangeU32(Random* r, u32 lo, u32 hi);
f32 RandomRangeFrac(Random* r, int lo, int hi);
f32 RandomRangeF32(Random* r, f32 lo, f32 hi);
int RandomSpreadInt(Random* r, int range);
f32 RandomSpreadF32(Random* r, f32 range);
int RandomRangeOrMiddle(Random* r, int lo, int hi, u8 middle);
f32 RandomSpreadOrZero(Random* r, u8 zero, f32 range);
f32 RandomTowardOne(Random* r);
u32 RandomTimeSeed(void);
}

// The game's generator (read by the RELs).
Random lbl_801ACAA4;

// sqrtf with the Newton constants as literals.
static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

extern "C" void SeedRandom(Random* r, u32 seed) {
    r->s1 = seed ^ 0xE14F56C6;
    if (r->s1 < 2) {
        r->s1 = 0xE14F56C6;
    }
    r->s2 = seed ^ 0x35E73091;
    if (r->s2 < 8) {
        r->s2 = 0x35E73091;
    }
    r->s3 = seed ^ 0x4AEDDA63;
    if (r->s3 < 16) {
        r->s3 = 0x4AEDDA63;
    }
}

extern "C" void SeedRandomFromTime(Random* r) {
    SeedRandom(r, RandomTimeSeed());
}

extern "C" u16 RandomU16(Random* r) {
    return RandomU32(r);
}

extern "C" u32 RandomU32(Random* r) {
    u32 b = ((r->s1 << 13) ^ r->s1) >> 19;
    r->s1 = ((r->s1 & 0xFFFFFFFE) << 12) ^ b;
    b = ((r->s2 << 2) ^ r->s2) >> 25;
    r->s2 = ((r->s2 & 0xFFFFFFF8) << 4) ^ b;
    b = ((r->s3 << 3) ^ r->s3) >> 11;
    r->s3 = ((r->s3 & 0xFFFFFFF0) << 17) ^ b;
    return r->s1 ^ r->s2 ^ r->s3;
}

// True with the given chance in percent.
extern "C" bool RandomPercent(Random* r, int percent) {
    return (int)(RandomU32(r) % 100) < percent;
}

extern "C" bool RandomChanceF32(Random* r, f32 chance) {
    return chance > RandomRangeF32(r, 0.0f, 1.0f);
}

// Uniform in [lo, hi].
extern "C" s8 RandomRangeS8(Random* r, s8 lo, s8 hi) {
    return lo + RandomU32(r) % (hi - lo + 1);
}

extern "C" u8 RandomRangeU8(Random* r, u8 lo, u8 hi) {
    return lo + RandomU32(r) % (hi - lo + 1);
}

extern "C" s16 RandomRangeS16(Random* r, s16 lo, s16 hi) {
    return lo + RandomU32(r) % (hi - lo + 1);
}

extern "C" u16 RandomRangeU16(Random* r, u16 lo, u16 hi) {
    return lo + RandomU32(r) % (hi - lo + 1);
}

extern "C" int fn_8001A938(Random* r, int lo, int hi) {
    return lo + RandomU32(r) % (hi - lo + 1);
}

extern "C" u32 RandomRangeU32(Random* r, u32 lo, u32 hi) {
    return lo + RandomU32(r) % (hi - lo + 1);
}

// Uniform in [lo, hi) with a fraction in 1/65536 steps.
extern "C" f32 RandomRangeFrac(Random* r, int lo, int hi) {
    f32 frac = RandomU16(r) / 65536.0f;
    f32 base = (f32)lo + (f32)(RandomU32(r) % (hi - lo));
    return base + frac;
}

// Uniform in [lo, hi).
extern "C" f32 RandomRangeF32(Random* r, f32 lo, f32 hi) {
    return lo + (hi - lo) * RandomU32(r) / 4294967296.0f;
}

extern "C" int RandomSpreadInt(Random* r, int range) {
    if (range < 0) {
        while (true) {
        }
    }
    return fn_8001A938(r, -range, range);
}

extern "C" f32 RandomSpreadF32(Random* r, f32 range) {
    if (!(range >= 0.0f)) {
        while (true) {
        }
    }
    return RandomRangeF32(r, -range, range);
}

extern "C" int RandomRangeOrMiddle(Random* r, int lo, int hi, u8 middle) {
    if (middle) {
        return (lo + hi) / 2;
    }
    return fn_8001A938(r, lo, hi);
}

extern "C" f32 RandomSpreadOrZero(Random* r, u8 zero, f32 range) {
    if (zero) {
        return 0.0f;
    }
    return RandomSpreadF32(r, range);
}

// Weighted toward 1 (the square root of a uniform value).
extern "C" f32 RandomTowardOne(Random* r) {
    return SqrtF(RandomU32(r) / 4294967296.0f);
}

extern "C" u32 RandomTimeSeed(void) {
    return OSGetTime();
}
