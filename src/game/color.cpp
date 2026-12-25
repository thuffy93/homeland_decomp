// main.dol 0x80007CF4-0x800081BC: Color's constructor and colour
// interpolation: between two colours, and along a list of keyed colours
// (ending with a negative key). The REL sources call BlendColors and
// SampleColorKeys by address. Other names are guesses.

// The colours the interpolation works on: Color's layout, copied member by
// member (by-value arguments, assignments), as fades.cpp's LayerColor. The
// header's Color has implicit copy members: mwcc copies arguments with them by
// words and defers every function that uses them to the end of the TU, where
// the original keeps these functions in source order. Giving Color itself
// these copy members loses 15 exact functions in 13 other units (KtieEditor,
// MenuFrameSpiral, ...; measured 2026-12-20), so those rely on Color's
// implicit copies. Both functions return their colour through out with one
// word copy (the REL callers see a Color returned by value: the same call).
struct LerpColor {
    LerpColor() {}
    LerpColor(const LerpColor& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
    LerpColor& operator=(const LerpColor& o) {
        r = o.r;
        g = o.g;
        b = o.b;
        a = o.a;
        return *this;
    }

    u8 r, g, b, a;
};

// A colour at a key position.
struct ColorKey {
    /* 0x0 */ f32 t; // negative: the end of the list
    /* 0x4 */ LerpColor color;

    bool IsValid() const { return t >= 0.0f; }
};

extern "C" {
void BlendColors(LerpColor* out, LerpColor a, LerpColor b, f32 t);
void SampleColorKeys(LerpColor* out, f32 t, const ColorKey* keys);
f32 GetColorKeysEnd(const ColorKey* keys);
}

Color::Color(u8 r, u8 g, u8 b, u8 a) {
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
}

static inline void Clear(LerpColor* c) {
    c->r = 0;
    c->g = 0;
    c->b = 0;
    c->a = 0;
}

static inline u8 LerpChannel(u8 a, u8 b, f32 t) {
    f32 v = (f32)a + t * ((f32)b - (f32)a);
    v = v < 255.0f ? v : 255.0f;
    v = v > 0.0f ? v : 0.0f;
    return v; // straight to u8: through (int) the channels' loads schedule differently
}

// The colour t of the way from a to b.
extern "C" void BlendColors(LerpColor* out, LerpColor a, LerpColor b, f32 t) {
    LerpColor c;
    Clear(&c);
    c.r = LerpChannel(a.r, b.r, t);
    c.g = LerpChannel(a.g, b.g, t);
    c.b = LerpChannel(a.b, b.b, t);
    c.a = LerpChannel(a.a, b.a, t);
    *(u32*)out = *(const u32*)&c; // a word copy, as the original
}

// The colour at t (0 to 1) along keys.
extern "C" void SampleColorKeys(LerpColor* out, f32 t, const ColorKey* keys) {
    if (!(keys[0].t >= 0.0f)) {
        while (true) {
        }
    }
    f32 f = 0.0f;
    int i = 0;
    if (t > keys[0].t) {
        for (;; i++) {
            f32 next = keys[i + 1].t;
            if (next < 0.0f) {
                break;
            }
            if (t < next) {
                f = (t - keys[i].t) / (next - keys[i].t);
                break;
            }
        }
    }
    if (!(f >= 0.0f)) {
        while (true) {
        }
    }
    if (!(f < 1.0f)) {
        while (true) {
        }
    }
    LerpColor c;
    Clear(&c);
    if (f == 0.0f) {
        c = keys[i].color;
    } else {
        LerpColor tmp;
        BlendColors(&tmp, keys[i].color, keys[i + 1].color, f);
        c = tmp;
    }
    *(u32*)out = *(const u32*)&c; // a word copy, as the original
}

// The key position of the end of the list (the last key's).
extern "C" f32 GetColorKeysEnd(const ColorKey* keys) {
    f32 t = keys[0].t;
    int i = 0;
    while (keys[i].IsValid()) {
        t = keys[i].t;
        i++;
    }
    return t;
}
