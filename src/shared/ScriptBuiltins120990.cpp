// The script builtin table (alone ScriptBuiltins120990, server ScriptBuiltins120990): 876
// builtins of the form ScriptValue F(int argc, ScriptValue* argv). Each
// converts its arguments, calls one game function and wraps the result.
// Generated from the assembly; the callees are reached through
// game/ScriptBuiltinCallees.h by their alone address (SBC_<address>),
// which configure.py regenerates from symbols.txt, so renaming a callee
// anywhere needs no change here. Builtin names are placeholders (their
// alone address).
#include "types.h"
#include "game/ScriptBuiltinCallees.h"

struct ScriptValue {
    ScriptValue() { mRaw = -1; }

    int mRaw;

    static ScriptValue Make(int raw);
    static ScriptValue FromText(const char* text);
    int ToInt() const;
    f32 ToFloat() const;
};
extern ScriptValue gScriptEmpty;

struct ScriptManager {
    void* mThreads;
    u8 unk4[4];
    void* mStrings;
};
extern ScriptManager* gScriptManager;

void* ScriptValueText(ScriptValue* v);
const char* ScriptValueString(const ScriptValue* v, void* context);
int ScriptRawOf(void* p);
int ScriptFloatRaw(f32 f);

static inline ScriptValue IntValue(int n) {
    return ScriptValue::Make((n << 2) | 1);
}

static inline ScriptValue TextValue(const char* text) {
    return ScriptValue::FromText(text);
}

static inline ScriptValue PointerValue(void* p) {
    return ScriptValue::Make(ScriptRawOf(p));
}

static inline ScriptValue FloatValue(f32 f) {
    return ScriptValue::Make(ScriptFloatRaw(f));
}

static inline void* ScriptStrings() {
    return gScriptManager->mStrings;
}

ScriptValue Builtin120990(int argc, ScriptValue* argv) {
    SBC_1470F0();
    return gScriptEmpty;
}

ScriptValue Builtin1209C8(int argc, ScriptValue* argv) {
    return FloatValue(SBC_1470F4(argv[0].ToInt()));
}

ScriptValue Builtin120A0C(int argc, ScriptValue* argv) {
    return IntValue(SBC_147130(argv[0].ToInt(), argv[1].ToFloat()));
}

ScriptValue Builtin120A78(int argc, ScriptValue* argv) {
    return PointerValue(SBC_140F24());
}

ScriptValue Builtin120AB4(int argc, ScriptValue* argv) {
    SBC_140F6C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin120AF4(int argc, ScriptValue* argv) {
    return IntValue(SBC_140F98());
}

ScriptValue Builtin120B34(int argc, ScriptValue* argv) {
    SBC_140FD4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin120B74(int argc, ScriptValue* argv) {
    SBC_14102C(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin120BB4(int argc, ScriptValue* argv) {
    SBC_1410D0(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin120BF4(int argc, ScriptValue* argv) {
    SBC_14135C();
    return gScriptEmpty;
}

ScriptValue Builtin120C2C(int argc, ScriptValue* argv) {
    SBC_14142C(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin120C6C(int argc, ScriptValue* argv) {
    return IntValue(SBC_1426CC(ScriptValueString(&argv[0], ScriptStrings())));
}

ScriptValue Builtin120CC4(int argc, ScriptValue* argv) {
    const char* text = SBC_142704();
    return TextValue(text);
}

ScriptValue Builtin120D00(int argc, ScriptValue* argv) {
    return PointerValue(SBC_141660());
}

ScriptValue Builtin120D3C(int argc, ScriptValue* argv) {
    SBC_1416A8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin120D7C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1416D4());
}

ScriptValue Builtin120DB8(int argc, ScriptValue* argv) {
    return IntValue(SBC_141738(ScriptValueText(&argv[0])));
}

ScriptValue Builtin120E00(int argc, ScriptValue* argv) {
    SBC_1417DC(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin120E40(int argc, ScriptValue* argv) {
    SBC_1418A4(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin120E80(int argc, ScriptValue* argv) {
    SBC_141C3C(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin120EDC(int argc, ScriptValue* argv) {
    SBC_141D50(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin120F38(int argc, ScriptValue* argv) {
    SBC_141DC4();
    return gScriptEmpty;
}

ScriptValue Builtin120F70(int argc, ScriptValue* argv) {
    SBC_141E08();
    return gScriptEmpty;
}

ScriptValue Builtin120FA8(int argc, ScriptValue* argv) {
    SBC_141E48();
    return gScriptEmpty;
}

ScriptValue Builtin120FE0(int argc, ScriptValue* argv) {
    SBC_141E8C();
    return gScriptEmpty;
}

ScriptValue Builtin121018(int argc, ScriptValue* argv) {
    SBC_141ED0();
    return gScriptEmpty;
}

ScriptValue Builtin121050(int argc, ScriptValue* argv) {
    SBC_141F14();
    return gScriptEmpty;
}

ScriptValue Builtin121088(int argc, ScriptValue* argv) {
    SBC_141F58();
    return gScriptEmpty;
}

ScriptValue Builtin1210C0(int argc, ScriptValue* argv) {
    SBC_141F9C();
    return gScriptEmpty;
}

ScriptValue Builtin1210F8(int argc, ScriptValue* argv) {
    SBC_141FE0();
    return gScriptEmpty;
}

ScriptValue Builtin121130(int argc, ScriptValue* argv) {
    SBC_142024();
    return gScriptEmpty;
}

ScriptValue Builtin121168(int argc, ScriptValue* argv) {
    SBC_142068();
    return gScriptEmpty;
}

ScriptValue Builtin1211A0(int argc, ScriptValue* argv) {
    SBC_1420AC();
    return gScriptEmpty;
}

ScriptValue Builtin1211D8(int argc, ScriptValue* argv) {
    SBC_1420F0();
    return gScriptEmpty;
}

ScriptValue Builtin121210(int argc, ScriptValue* argv) {
    SBC_142134();
    return gScriptEmpty;
}

ScriptValue Builtin121248(int argc, ScriptValue* argv) {
    SBC_142178();
    return gScriptEmpty;
}

ScriptValue Builtin121280(int argc, ScriptValue* argv) {
    SBC_1421BC();
    return gScriptEmpty;
}

ScriptValue Builtin1212B8(int argc, ScriptValue* argv) {
    SBC_142200();
    return gScriptEmpty;
}

ScriptValue Builtin1212F0(int argc, ScriptValue* argv) {
    SBC_142250();
    return gScriptEmpty;
}

ScriptValue Builtin121328(int argc, ScriptValue* argv) {
    SBC_1422B8(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin121384(int argc, ScriptValue* argv) {
    SBC_142350(argv[0].ToInt(), ScriptValueText(&argv[1]));
    return gScriptEmpty;
}

ScriptValue Builtin1213E0(int argc, ScriptValue* argv) {
    SBC_142438(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12143C(int argc, ScriptValue* argv) {
    SBC_142488(argv[0].ToInt(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1214A0(int argc, ScriptValue* argv) {
    return IntValue(SBC_145948(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin121504(int argc, ScriptValue* argv) {
    return IntValue(SBC_14597C(argv[0].ToInt()));
}

ScriptValue Builtin12154C(int argc, ScriptValue* argv) {
    return IntValue(SBC_1459AC(argc, argv));
}

ScriptValue Builtin121594(int argc, ScriptValue* argv) {
    return IntValue(SBC_14558C(argv[0].ToInt()));
}

ScriptValue Builtin1215DC(int argc, ScriptValue* argv) {
    const char* text = SBC_1455BC(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin121620(int argc, ScriptValue* argv) {
    const char* text = SBC_145610(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin121664(int argc, ScriptValue* argv) {
    SBC_14565C(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]));
    return gScriptEmpty;
}

ScriptValue Builtin1216C0(int argc, ScriptValue* argv) {
    return IntValue(SBC_145798(argv[0].ToInt()));
}

ScriptValue Builtin121708(int argc, ScriptValue* argv) {
    return IntValue(SBC_1457C0(argv[0].ToInt()));
}

ScriptValue Builtin121750(int argc, ScriptValue* argv) {
    return FloatValue(SBC_1457E8(argv[0].ToInt()));
}

ScriptValue Builtin121794(int argc, ScriptValue* argv) {
    return IntValue(SBC_145814(argv[0].ToInt()));
}

ScriptValue Builtin1217DC(int argc, ScriptValue* argv) {
    return IntValue(SBC_145840(argv[0].ToInt()));
}

ScriptValue Builtin121824(int argc, ScriptValue* argv) {
    return IntValue(SBC_145B70(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt()));
}

ScriptValue Builtin121898(int argc, ScriptValue* argv) {
    return IntValue(SBC_145BCC(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin12191C(int argc, ScriptValue* argv) {
    return IntValue(SBC_145FE0(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin1219A0(int argc, ScriptValue* argv) {
    return IntValue(SBC_146044(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121A24(int argc, ScriptValue* argv) {
    return IntValue(SBC_1460B0(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121AA8(int argc, ScriptValue* argv) {
    return IntValue(SBC_14611C(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt()));
}

ScriptValue Builtin121B1C(int argc, ScriptValue* argv) {
    return IntValue(SBC_146168(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121BA0(int argc, ScriptValue* argv) {
    return IntValue(SBC_145F18(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121C24(int argc, ScriptValue* argv) {
    return IntValue(SBC_145F7C(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121CA8(int argc, ScriptValue* argv) {
    return IntValue(SBC_1461D4(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121D2C(int argc, ScriptValue* argv) {
    return IntValue(SBC_146238(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt()));
}

ScriptValue Builtin121DA0(int argc, ScriptValue* argv) {
    return IntValue(SBC_146294(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin121E24(int argc, ScriptValue* argv) {
    return IntValue(SBC_1462F8(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt()));
}

ScriptValue Builtin121E98(int argc, ScriptValue* argv) {
    return IntValue(SBC_146354(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin121EFC(int argc, ScriptValue* argv) {
    return IntValue(SBC_14638C(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt()));
}

ScriptValue Builtin121F70(int argc, ScriptValue* argv) {
    return IntValue(SBC_1463E8(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin121FD4(int argc, ScriptValue* argv) {
    return IntValue(SBC_146748(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin122038(int argc, ScriptValue* argv) {
    return IntValue(SBC_146788(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin12209C(int argc, ScriptValue* argv) {
    return IntValue(SBC_1467C8(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt()));
}

ScriptValue Builtin122110(int argc, ScriptValue* argv) {
    return IntValue(SBC_14682C(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin122174(int argc, ScriptValue* argv) {
    return IntValue(SBC_14686C(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin1221D8(int argc, ScriptValue* argv) {
    return IntValue(SBC_146420(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin12225C(int argc, ScriptValue* argv) {
    return IntValue(SBC_146484(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin1222E0(int argc, ScriptValue* argv) {
    return IntValue(SBC_1464E8(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt()));
}

ScriptValue Builtin122354(int argc, ScriptValue* argv) {
    return IntValue(SBC_146544(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin1223D8(int argc, ScriptValue* argv) {
    return IntValue(SBC_1465B0(ScriptValueText(&argv[0]), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt()));
}

ScriptValue Builtin12245C(int argc, ScriptValue* argv) {
    return IntValue(SBC_146654(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt()));
}

ScriptValue Builtin1224D0(int argc, ScriptValue* argv) {
    return IntValue(SBC_146700(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin122534(int argc, ScriptValue* argv) {
    return IntValue(SBC_1468A4(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), ScriptValueText(&argv[3]), argv[4].ToInt()));
}

ScriptValue Builtin1225C8(int argc, ScriptValue* argv) {
    return IntValue(SBC_14692C(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), ScriptValueText(&argv[3]), argv[4].ToInt()));
}

ScriptValue Builtin12265C(int argc, ScriptValue* argv) {
    return IntValue(SBC_1469B4(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), ScriptValueText(&argv[3]), argv[4].ToInt()));
}

ScriptValue Builtin1226F0(int argc, ScriptValue* argv) {
    return IntValue(SBC_146A58(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), ScriptValueText(&argv[3]), argv[4].ToInt()));
}

ScriptValue Builtin122784(int argc, ScriptValue* argv) {
    return IntValue(SBC_146AF8(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), ScriptValueText(&argv[3]), argv[4].ToInt()));
}

ScriptValue Builtin122818(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132450(argv[0].ToInt()));
}

ScriptValue Builtin12285C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132498(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt()));
}

ScriptValue Builtin1228E4(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132550(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat()));
}

ScriptValue Builtin122984(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132630(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt()));
}

ScriptValue Builtin122A0C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1326E8(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat()));
}

ScriptValue Builtin122AAC(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1327C8(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt()));
}

ScriptValue Builtin122B34(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132880(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat()));
}

ScriptValue Builtin122BD4(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132960(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt()));
}

ScriptValue Builtin122C5C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132A18(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat()));
}

ScriptValue Builtin122CFC(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132AF8(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToInt()));
}

ScriptValue Builtin122D74(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132B74(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToFloat()));
}

ScriptValue Builtin122E04(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132CB4(argv[0].ToFloat(), argv[1].ToInt()));
}

ScriptValue Builtin122E64(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132CF8(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat()));
}

ScriptValue Builtin122EE4(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132D44(argv[0].ToInt()));
}

ScriptValue Builtin122F28(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132DB4());
}

ScriptValue Builtin122F64(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132E00(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), argv[6].ToInt()));
}

ScriptValue Builtin12301C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_132ECC(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat()));
}

ScriptValue Builtin1230BC(int argc, ScriptValue* argv) {
    SBC_132FD4(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin1230FC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13302C(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin123168(int argc, ScriptValue* argv) {
    const char* text = SBC_133230();
    return TextValue(text);
}

ScriptValue Builtin1231A4(int argc, ScriptValue* argv) {
    SBC_133108(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin1231E4(int argc, ScriptValue* argv) {
    return IntValue(SBC_133258());
}

ScriptValue Builtin123224(int argc, ScriptValue* argv) {
    return IntValue(SBC_133310());
}

ScriptValue Builtin123264(int argc, ScriptValue* argv) {
    SBC_133338(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin1232A4(int argc, ScriptValue* argv) {
    SBC_133438(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin1232E4(int argc, ScriptValue* argv) {
    SBC_13352C();
    return gScriptEmpty;
}

ScriptValue Builtin12331C(int argc, ScriptValue* argv) {
    SBC_1335B8();
    return gScriptEmpty;
}

ScriptValue Builtin123354(int argc, ScriptValue* argv) {
    return IntValue(SBC_13363C());
}

ScriptValue Builtin123394(int argc, ScriptValue* argv) {
    SBC_133660(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1233D4(int argc, ScriptValue* argv) {
    SBC_1336A0(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123430(int argc, ScriptValue* argv) {
    SBC_1336F4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123470(int argc, ScriptValue* argv) {
    SBC_133728(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1234B0(int argc, ScriptValue* argv) {
    SBC_13375C(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12350C(int argc, ScriptValue* argv) {
    SBC_13384C(argv[0].ToInt(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin123570(int argc, ScriptValue* argv) {
    SBC_1337A0(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1235FC(int argc, ScriptValue* argv) {
    return IntValue(SBC_133890());
}

ScriptValue Builtin12363C(int argc, ScriptValue* argv) {
    SBC_1338B8();
    return gScriptEmpty;
}

ScriptValue Builtin123674(int argc, ScriptValue* argv) {
    SBC_1338C8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1236B4(int argc, ScriptValue* argv) {
    SBC_133904(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1236F4(int argc, ScriptValue* argv) {
    SBC_13395C();
    return gScriptEmpty;
}

ScriptValue Builtin12372C(int argc, ScriptValue* argv) {
    return IntValue(SBC_1339E8(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin123798(int argc, ScriptValue* argv) {
    return FloatValue(SBC_133A74(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin123800(int argc, ScriptValue* argv) {
    return FloatValue(SBC_133AE4(argv[0].ToInt()));
}

ScriptValue Builtin123844(int argc, ScriptValue* argv) {
    SBC_133B8C(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1238C0(int argc, ScriptValue* argv) {
    SBC_133C8C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123900(int argc, ScriptValue* argv) {
    SBC_133D00(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12396C(int argc, ScriptValue* argv) {
    SBC_133D54();
    return gScriptEmpty;
}

ScriptValue Builtin1239A4(int argc, ScriptValue* argv) {
    SBC_133D78(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123A10(int argc, ScriptValue* argv) {
    SBC_133DC4(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123A8C(int argc, ScriptValue* argv) {
    SBC_133E30(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123AE8(int argc, ScriptValue* argv) {
    SBC_133E74(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123B44(int argc, ScriptValue* argv) {
    return IntValue(SBC_133EB8());
}

ScriptValue Builtin123B84(int argc, ScriptValue* argv) {
    return IntValue(SBC_133EE0(argv[0].ToInt()));
}

ScriptValue Builtin123BCC(int argc, ScriptValue* argv) {
    return FloatValue(SBC_133F34(argv[0].ToInt()));
}

ScriptValue Builtin123C10(int argc, ScriptValue* argv) {
    SBC_133FC4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123C50(int argc, ScriptValue* argv) {
    SBC_133FE8(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123CAC(int argc, ScriptValue* argv) {
    SBC_1340A8();
    return gScriptEmpty;
}

ScriptValue Builtin123CE4(int argc, ScriptValue* argv) {
    SBC_1340DC();
    return gScriptEmpty;
}

ScriptValue Builtin123D1C(int argc, ScriptValue* argv) {
    SBC_134110();
    return gScriptEmpty;
}

ScriptValue Builtin123D54(int argc, ScriptValue* argv) {
    SBC_134144();
    return gScriptEmpty;
}

ScriptValue Builtin123D8C(int argc, ScriptValue* argv) {
    return IntValue(SBC_134178());
}

ScriptValue Builtin123DCC(int argc, ScriptValue* argv) {
    SBC_1341A8(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin123E0C(int argc, ScriptValue* argv) {
    SBC_1341F0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123E4C(int argc, ScriptValue* argv) {
    SBC_134220();
    return gScriptEmpty;
}

ScriptValue Builtin123E84(int argc, ScriptValue* argv) {
    SBC_13424C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123EC4(int argc, ScriptValue* argv) {
    SBC_134280();
    return gScriptEmpty;
}

ScriptValue Builtin123EFC(int argc, ScriptValue* argv) {
    SBC_1342A8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin123F3C(int argc, ScriptValue* argv) {
    SBC_1342F8();
    return gScriptEmpty;
}

ScriptValue Builtin123F74(int argc, ScriptValue* argv) {
    SBC_134320(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123FB4(int argc, ScriptValue* argv) {
    SBC_134358(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin123FF4(int argc, ScriptValue* argv) {
    SBC_134390(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124034(int argc, ScriptValue* argv) {
    SBC_1343C8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124074(int argc, ScriptValue* argv) {
    SBC_134E74();
    return gScriptEmpty;
}

ScriptValue Builtin1240AC(int argc, ScriptValue* argv) {
    SBC_134EAC(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124108(int argc, ScriptValue* argv) {
    SBC_134F24(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124148(int argc, ScriptValue* argv) {
    SBC_134F7C(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1241C4(int argc, ScriptValue* argv) {
    SBC_135024(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124204(int argc, ScriptValue* argv) {
    SBC_135080(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124244(int argc, ScriptValue* argv) {
    SBC_1350D8(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1242A0(int argc, ScriptValue* argv) {
    SBC_135150(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1242E0(int argc, ScriptValue* argv) {
    SBC_1351A8(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin124330(int argc, ScriptValue* argv) {
    SBC_134400();
    return gScriptEmpty;
}

ScriptValue Builtin124368(int argc, ScriptValue* argv) {
    SBC_134438();
    return gScriptEmpty;
}

ScriptValue Builtin1243A0(int argc, ScriptValue* argv) {
    SBC_134470();
    return gScriptEmpty;
}

ScriptValue Builtin1243D8(int argc, ScriptValue* argv) {
    SBC_1344A8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124418(int argc, ScriptValue* argv) {
    SBC_134500(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin124458(int argc, ScriptValue* argv) {
    SBC_134574(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin124498(int argc, ScriptValue* argv) {
    SBC_1345E8(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1244D8(int argc, ScriptValue* argv) {
    SBC_13465C(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin124518(int argc, ScriptValue* argv) {
    SBC_1346D0(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin124558(int argc, ScriptValue* argv) {
    SBC_134744(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1245F4(int argc, ScriptValue* argv) {
    SBC_1347E4(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124688(int argc, ScriptValue* argv) {
    SBC_1348E0(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12471C(int argc, ScriptValue* argv) {
    SBC_1349DC(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), ScriptValueText(&argv[3]));
    return gScriptEmpty;
}

ScriptValue Builtin1247A0(int argc, ScriptValue* argv) {
    SBC_134A00(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), ScriptValueText(&argv[3]));
    return gScriptEmpty;
}

ScriptValue Builtin124824(int argc, ScriptValue* argv) {
    SBC_134A24(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), ScriptValueText(&argv[3]), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1248B8(int argc, ScriptValue* argv) {
    SBC_134B34(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), ScriptValueText(&argv[3]), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12494C(int argc, ScriptValue* argv) {
    SBC_134C44(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1249D0(int argc, ScriptValue* argv) {
    SBC_134D24(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124A54(int argc, ScriptValue* argv) {
    SBC_134E04(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124A94(int argc, ScriptValue* argv) {
    SBC_134E3C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124AD4(int argc, ScriptValue* argv) {
    SBC_135228();
    return gScriptEmpty;
}

ScriptValue Builtin124B0C(int argc, ScriptValue* argv) {
    SBC_13525C();
    return gScriptEmpty;
}

ScriptValue Builtin124B44(int argc, ScriptValue* argv) {
    SBC_135290(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124B84(int argc, ScriptValue* argv) {
    SBC_1352D0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124BC4(int argc, ScriptValue* argv) {
    SBC_135320();
    return gScriptEmpty;
}

ScriptValue Builtin124BFC(int argc, ScriptValue* argv) {
    SBC_1354AC(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124C78(int argc, ScriptValue* argv) {
    SBC_135368();
    return gScriptEmpty;
}

ScriptValue Builtin124CB0(int argc, ScriptValue* argv) {
    SBC_1353E4(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin124CF0(int argc, ScriptValue* argv) {
    SBC_135504(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124D7C(int argc, ScriptValue* argv) {
    SBC_13553C(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124E08(int argc, ScriptValue* argv) {
    SBC_135684(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), ScriptValueString(&argv[5], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin124EB4(int argc, ScriptValue* argv) {
    SBC_1357D0(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124F40(int argc, ScriptValue* argv) {
    SBC_1359B0(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124F9C(int argc, ScriptValue* argv) {
    SBC_1359E0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin124FDC(int argc, ScriptValue* argv) {
    return PointerValue(SBC_136780(argv[0].ToInt()));
}

ScriptValue Builtin125020(int argc, ScriptValue* argv) {
    SBC_135A0C(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat(), argv[5].ToFloat(), argv[6].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1250DC(int argc, ScriptValue* argv) {
    SBC_135A80(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125178(int argc, ScriptValue* argv) {
    SBC_135AF0(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125214(int argc, ScriptValue* argv) {
    SBC_135B60(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125298(int argc, ScriptValue* argv) {
    SBC_135C18(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125304(int argc, ScriptValue* argv) {
    SBC_135C80(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125360(int argc, ScriptValue* argv) {
    SBC_135CC4(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1253CC(int argc, ScriptValue* argv) {
    SBC_135D34(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125428(int argc, ScriptValue* argv) {
    SBC_135D78(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125494(int argc, ScriptValue* argv) {
    SBC_135DCC(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1254F0(int argc, ScriptValue* argv) {
    SBC_135E10(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12555C(int argc, ScriptValue* argv) {
    SBC_135E64(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1255B8(int argc, ScriptValue* argv) {
    SBC_135EB4(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1255F8(int argc, ScriptValue* argv) {
    SBC_135EE8(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToFloat(), argv[4].ToFloat(), argv[5].ToFloat(), argv[6].ToInt(), argv[7].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1256C4(int argc, ScriptValue* argv) {
    SBC_135F70(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125720(int argc, ScriptValue* argv) {
    SBC_135FB4(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin125760(int argc, ScriptValue* argv) {
    SBC_136050();
    return gScriptEmpty;
}

ScriptValue Builtin125798(int argc, ScriptValue* argv) {
    SBC_13601C(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1257D8(int argc, ScriptValue* argv) {
    SBC_13607C(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin125818(int argc, ScriptValue* argv) {
    SBC_1360B8(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin125858(int argc, ScriptValue* argv) {
    SBC_1360EC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125898(int argc, ScriptValue* argv) {
    SBC_136120(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1258D8(int argc, ScriptValue* argv) {
    SBC_13615C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125918(int argc, ScriptValue* argv) {
    SBC_136198(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), argv[6].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1259C4(int argc, ScriptValue* argv) {
    SBC_136220(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), argv[6].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125A70(int argc, ScriptValue* argv) {
    SBC_1362A8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125AB0(int argc, ScriptValue* argv) {
    SBC_1362DC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125AF0(int argc, ScriptValue* argv) {
    SBC_136310(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToFloat(), argv[5].ToFloat(), argv[6].ToFloat(), argv[7].ToFloat(), argv[8].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125BCC(int argc, ScriptValue* argv) {
    SBC_136454(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToFloat(), argv[6].ToFloat(), argv[7].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125C98(int argc, ScriptValue* argv) {
    SBC_136584(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125D14(int argc, ScriptValue* argv) {
    SBC_136640(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125D70(int argc, ScriptValue* argv) {
    SBC_1366C0();
    return gScriptEmpty;
}

ScriptValue Builtin125DA8(int argc, ScriptValue* argv) {
    SBC_1366F8();
    return gScriptEmpty;
}

ScriptValue Builtin125DE0(int argc, ScriptValue* argv) {
    SBC_136730(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin125E20(int argc, ScriptValue* argv) {
    return IntValue(SBC_1368DC(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToInt()));
}

ScriptValue Builtin125E9C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136978());
}

ScriptValue Builtin125EDC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13699C());
}

ScriptValue Builtin125F1C(int argc, ScriptValue* argv) {
    SBC_1369C8();
    return gScriptEmpty;
}

ScriptValue Builtin125F54(int argc, ScriptValue* argv) {
    const char* text = SBC_1369F8();
    return TextValue(text);
}

ScriptValue Builtin125F90(int argc, ScriptValue* argv) {
    return IntValue(SBC_136A28());
}

ScriptValue Builtin125FD0(int argc, ScriptValue* argv) {
    const char* text = SBC_136A4C();
    return TextValue(text);
}

ScriptValue Builtin12600C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136AD4());
}

ScriptValue Builtin12604C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136AAC());
}

ScriptValue Builtin12608C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136B74());
}

ScriptValue Builtin1260CC(int argc, ScriptValue* argv) {
    return IntValue(SBC_136AFC());
}

ScriptValue Builtin12610C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136B38());
}

ScriptValue Builtin12614C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136BB0());
}

ScriptValue Builtin12618C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136BD4());
}

ScriptValue Builtin1261CC(int argc, ScriptValue* argv) {
    return IntValue(SBC_136BFC());
}

ScriptValue Builtin12620C(int argc, ScriptValue* argv) {
    SBC_136C3C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12624C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136D34());
}

ScriptValue Builtin12628C(int argc, ScriptValue* argv) {
    return IntValue(SBC_136D58());
}

ScriptValue Builtin1262CC(int argc, ScriptValue* argv) {
    return IntValue(SBC_136D80());
}

ScriptValue Builtin12630C(int argc, ScriptValue* argv) {
    SBC_136DC0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12634C(int argc, ScriptValue* argv) {
    SBC_136E4C(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin12638C(int argc, ScriptValue* argv) {
    SBC_136E80(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1263CC(int argc, ScriptValue* argv) {
    SBC_136ED0(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin12640C(int argc, ScriptValue* argv) {
    SBC_136F6C();
    return gScriptEmpty;
}

ScriptValue Builtin126444(int argc, ScriptValue* argv) {
    return IntValue(SBC_136FA4());
}

ScriptValue Builtin126484(int argc, ScriptValue* argv) {
    SBC_136FC8(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1264E0(int argc, ScriptValue* argv) {
    return IntValue(SBC_137028());
}

ScriptValue Builtin126520(int argc, ScriptValue* argv) {
    SBC_13704C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin126560(int argc, ScriptValue* argv) {
    return IntValue(SBC_13709C());
}

ScriptValue Builtin1265A0(int argc, ScriptValue* argv) {
    return IntValue(SBC_1370C4());
}

ScriptValue Builtin1265E0(int argc, ScriptValue* argv) {
    return IntValue(SBC_1370EC());
}

ScriptValue Builtin126620(int argc, ScriptValue* argv) {
    return IntValue(SBC_137114());
}

ScriptValue Builtin126660(int argc, ScriptValue* argv) {
    return IntValue(SBC_137140());
}

ScriptValue Builtin1266A0(int argc, ScriptValue* argv) {
    return FloatValue(SBC_137168());
}

ScriptValue Builtin1266DC(int argc, ScriptValue* argv) {
    SBC_13718C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12671C(int argc, ScriptValue* argv) {
    SBC_1371EC(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin126778(int argc, ScriptValue* argv) {
    SBC_137254(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1267B8(int argc, ScriptValue* argv) {
    SBC_1372D8();
    return gScriptEmpty;
}

ScriptValue Builtin1267F0(int argc, ScriptValue* argv) {
    return IntValue(SBC_137314(argv[0].ToInt()));
}

ScriptValue Builtin126838(int argc, ScriptValue* argv) {
    return IntValue(SBC_137370());
}

ScriptValue Builtin126878(int argc, ScriptValue* argv) {
    return IntValue(SBC_1373A0());
}

ScriptValue Builtin1268B8(int argc, ScriptValue* argv) {
    return IntValue(SBC_1373C8());
}

ScriptValue Builtin1268F8(int argc, ScriptValue* argv) {
    return IntValue(SBC_1373F0());
}

ScriptValue Builtin126938(int argc, ScriptValue* argv) {
    return IntValue(SBC_137418());
}

ScriptValue Builtin126978(int argc, ScriptValue* argv) {
    return IntValue(SBC_137458());
}

ScriptValue Builtin1269B8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13747C());
}

ScriptValue Builtin1269F8(int argc, ScriptValue* argv) {
    return IntValue(SBC_137518());
}

ScriptValue Builtin126A38(int argc, ScriptValue* argv) {
    return IntValue(SBC_1375F8());
}

ScriptValue Builtin126A78(int argc, ScriptValue* argv) {
    return IntValue(SBC_137634(ScriptValueText(&argv[0])));
}

ScriptValue Builtin126AC0(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1376A4());
}

ScriptValue Builtin126AFC(int argc, ScriptValue* argv) {
    return IntValue(SBC_1376E8(ScriptValueText(&argv[0])));
}

ScriptValue Builtin126B44(int argc, ScriptValue* argv) {
    return IntValue(SBC_137788());
}

ScriptValue Builtin126B84(int argc, ScriptValue* argv) {
    return IntValue(SBC_1377C4(ScriptValueText(&argv[0])));
}

ScriptValue Builtin126BCC(int argc, ScriptValue* argv) {
    return FloatValue(SBC_137834(ScriptValueText(&argv[0])));
}

ScriptValue Builtin126C10(int argc, ScriptValue* argv) {
    return IntValue(SBC_137880(argv[0].ToInt()));
}

ScriptValue Builtin126C58(int argc, ScriptValue* argv) {
    return IntValue(SBC_1378B8());
}

ScriptValue Builtin126C98(int argc, ScriptValue* argv) {
    return FloatValue(SBC_1378E4());
}

ScriptValue Builtin126CD4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13793C());
}

ScriptValue Builtin126D14(int argc, ScriptValue* argv) {
    SBC_137964(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin126D54(int argc, ScriptValue* argv) {
    SBC_1379BC(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin126DB8(int argc, ScriptValue* argv) {
    SBC_137A08(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin126DF8(int argc, ScriptValue* argv) {
    return IntValue(SBC_137A60(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin126E64(int argc, ScriptValue* argv) {
    return FloatValue(SBC_137ABC());
}

ScriptValue Builtin126EA0(int argc, ScriptValue* argv) {
    SBC_137AE0(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin126EE0(int argc, ScriptValue* argv) {
    SBC_137B38(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin126F20(int argc, ScriptValue* argv) {
    SBC_137B84(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin126F60(int argc, ScriptValue* argv) {
    SBC_137BDC(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin126FA0(int argc, ScriptValue* argv) {
    SBC_137C2C();
    return gScriptEmpty;
}

ScriptValue Builtin126FD8(int argc, ScriptValue* argv) {
    SBC_137C50(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin127018(int argc, ScriptValue* argv) {
    SBC_137CB8(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin12707C(int argc, ScriptValue* argv) {
    SBC_137D48(ScriptValueText(&argv[0]), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1270E0(int argc, ScriptValue* argv) {
    SBC_137DE0(argv[0].ToInt(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127144(int argc, ScriptValue* argv) {
    SBC_137EB8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin127184(int argc, ScriptValue* argv) {
    SBC_137EE0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1271C4(int argc, ScriptValue* argv) {
    SBC_137F08(argv[0].ToInt(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127228(int argc, ScriptValue* argv) {
    SBC_137FDC(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1272A4(int argc, ScriptValue* argv) {
    SBC_138094(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127320(int argc, ScriptValue* argv) {
    SBC_1385E4(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin127370(int argc, ScriptValue* argv) {
    SBC_138618(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin1273C0(int argc, ScriptValue* argv) {
    SBC_138650(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin127410(int argc, ScriptValue* argv) {
    SBC_138688(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin127460(int argc, ScriptValue* argv) {
    SBC_1386BC();
    return gScriptEmpty;
}

ScriptValue Builtin127498(int argc, ScriptValue* argv) {
    SBC_138740();
    return gScriptEmpty;
}

ScriptValue Builtin1274D0(int argc, ScriptValue* argv) {
    SBC_1386E0();
    return gScriptEmpty;
}

ScriptValue Builtin127508(int argc, ScriptValue* argv) {
    SBC_1387A0(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin127564(int argc, ScriptValue* argv) {
    SBC_1387F4(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin1275B4(int argc, ScriptValue* argv) {
    return PointerValue(SBC_138828());
}

ScriptValue Builtin1275F0(int argc, ScriptValue* argv) {
    return IntValue(SBC_138864());
}

ScriptValue Builtin127630(int argc, ScriptValue* argv) {
    SBC_13888C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin127670(int argc, ScriptValue* argv) {
    SBC_1388C8();
    return gScriptEmpty;
}

ScriptValue Builtin1276A8(int argc, ScriptValue* argv) {
    SBC_138908();
    return gScriptEmpty;
}

ScriptValue Builtin1276E0(int argc, ScriptValue* argv) {
    SBC_138948();
    return gScriptEmpty;
}

ScriptValue Builtin127718(int argc, ScriptValue* argv) {
    SBC_138988();
    return gScriptEmpty;
}

ScriptValue Builtin127750(int argc, ScriptValue* argv) {
    return IntValue(SBC_1389B8());
}

ScriptValue Builtin127790(int argc, ScriptValue* argv) {
    SBC_138A08();
    return gScriptEmpty;
}

ScriptValue Builtin1277C8(int argc, ScriptValue* argv) {
    SBC_138A38();
    return gScriptEmpty;
}

ScriptValue Builtin127800(int argc, ScriptValue* argv) {
    SBC_138A5C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin127840(int argc, ScriptValue* argv) {
    SBC_138AB8(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1278A4(int argc, ScriptValue* argv) {
    SBC_138B34(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127920(int argc, ScriptValue* argv) {
    SBC_138B84(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin127960(int argc, ScriptValue* argv) {
    SBC_138C30(argv[0].ToInt(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1279C4(int argc, ScriptValue* argv) {
    SBC_138C78(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin127A04(int argc, ScriptValue* argv) {
    SBC_138D10(ScriptValueText(&argv[0]), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127A68(int argc, ScriptValue* argv) {
    SBC_138D60(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin127AA8(int argc, ScriptValue* argv) {
    SBC_138DF8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin127AE8(int argc, ScriptValue* argv) {
    SBC_138E84(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127B28(int argc, ScriptValue* argv) {
    SBC_138EEC(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127B8C(int argc, ScriptValue* argv) {
    SBC_138F34(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127C08(int argc, ScriptValue* argv) {
    SBC_138FB4(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127C94(int argc, ScriptValue* argv) {
    SBC_13900C();
    return gScriptEmpty;
}

ScriptValue Builtin127CCC(int argc, ScriptValue* argv) {
    SBC_139068(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127D0C(int argc, ScriptValue* argv) {
    SBC_1390A0();
    return gScriptEmpty;
}

ScriptValue Builtin127D44(int argc, ScriptValue* argv) {
    SBC_13910C(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127DA8(int argc, ScriptValue* argv) {
    SBC_139184(argv[0].ToFloat(), ScriptValueString(&argv[1], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin127E14(int argc, ScriptValue* argv) {
    SBC_139218(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin127E54(int argc, ScriptValue* argv) {
    SBC_1392B4(ScriptValueText(&argv[0]), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127EB8(int argc, ScriptValue* argv) {
    SBC_139340(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127F1C(int argc, ScriptValue* argv) {
    SBC_1393BC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin127F5C(int argc, ScriptValue* argv) {
    SBC_139414(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin127FC0(int argc, ScriptValue* argv) {
    SBC_139490(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128000(int argc, ScriptValue* argv) {
    SBC_1394E8(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128064(int argc, ScriptValue* argv) {
    SBC_139564(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1280A4(int argc, ScriptValue* argv) {
    SBC_1395E8(argv[0].ToFloat(), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128108(int argc, ScriptValue* argv) {
    SBC_139684(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128148(int argc, ScriptValue* argv) {
    SBC_139750(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128188(int argc, ScriptValue* argv) {
    SBC_1397DC(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1281C8(int argc, ScriptValue* argv) {
    SBC_139880();
    return gScriptEmpty;
}

ScriptValue Builtin128200(int argc, ScriptValue* argv) {
    return IntValue(SBC_1398EC());
}

ScriptValue Builtin128240(int argc, ScriptValue* argv) {
    SBC_139928(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128280(int argc, ScriptValue* argv) {
    SBC_1399CC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1282C0(int argc, ScriptValue* argv) {
    SBC_139A70(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128300(int argc, ScriptValue* argv) {
    return IntValue(SBC_139B1C());
}

ScriptValue Builtin128340(int argc, ScriptValue* argv) {
    SBC_139AE0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128380(int argc, ScriptValue* argv) {
    return IntValue(SBC_139B44(ScriptValueText(&argv[0])));
}

ScriptValue Builtin1283C8(int argc, ScriptValue* argv) {
    SBC_139B94(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128424(int argc, ScriptValue* argv) {
    SBC_139C50();
    return gScriptEmpty;
}

ScriptValue Builtin12845C(int argc, ScriptValue* argv) {
    SBC_139CB8(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1284C8(int argc, ScriptValue* argv) {
    SBC_139D80(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128508(int argc, ScriptValue* argv) {
    SBC_139E0C();
    return gScriptEmpty;
}

ScriptValue Builtin128540(int argc, ScriptValue* argv) {
    SBC_139E98(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128580(int argc, ScriptValue* argv) {
    SBC_139ED4();
    return gScriptEmpty;
}

ScriptValue Builtin1285B8(int argc, ScriptValue* argv) {
    SBC_139F34(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), argv[6].ToInt(), argv[7].ToFloat(), argv[8].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12868C(int argc, ScriptValue* argv) {
    SBC_13A0A8();
    return gScriptEmpty;
}

ScriptValue Builtin1286C4(int argc, ScriptValue* argv) {
    SBC_13A0D0();
    return gScriptEmpty;
}

ScriptValue Builtin1286FC(int argc, ScriptValue* argv) {
    SBC_13A0F8();
    return gScriptEmpty;
}

ScriptValue Builtin128734(int argc, ScriptValue* argv) {
    SBC_13A11C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128774(int argc, ScriptValue* argv) {
    SBC_13A158(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1287B4(int argc, ScriptValue* argv) {
    SBC_13A194(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1287F4(int argc, ScriptValue* argv) {
    SBC_13A1D0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128834(int argc, ScriptValue* argv) {
    SBC_13A20C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128874(int argc, ScriptValue* argv) {
    SBC_13A248(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1288B4(int argc, ScriptValue* argv) {
    SBC_13A284(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1288F4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13A2C4());
}

ScriptValue Builtin128934(int argc, ScriptValue* argv) {
    SBC_13A2EC(argv[0].ToFloat(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128990(int argc, ScriptValue* argv) {
    SBC_13A338(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128A1C(int argc, ScriptValue* argv) {
    SBC_13A39C(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128AA8(int argc, ScriptValue* argv) {
    SBC_13A430(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128B14(int argc, ScriptValue* argv) {
    SBC_13A4B0(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat(), argv[3].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128BA0(int argc, ScriptValue* argv) {
    SBC_13A544(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128C0C(int argc, ScriptValue* argv) {
    SBC_13A6FC(argv[0].ToFloat(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128C68(int argc, ScriptValue* argv) {
    SBC_13A768(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128CDC(int argc, ScriptValue* argv) {
    SBC_13A7E4(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128D58(int argc, ScriptValue* argv) {
    SBC_13A83C(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128DB4(int argc, ScriptValue* argv) {
    SBC_13A8A4(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128E28(int argc, ScriptValue* argv) {
    SBC_13A988(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin128E9C(int argc, ScriptValue* argv) {
    SBC_13AA6C();
    return gScriptEmpty;
}

ScriptValue Builtin128ED4(int argc, ScriptValue* argv) {
    SBC_13AAD4(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128F14(int argc, ScriptValue* argv) {
    SBC_13AB54(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin128F90(int argc, ScriptValue* argv) {
    SBC_13A5C4();
    return gScriptEmpty;
}

ScriptValue Builtin128FC8(int argc, ScriptValue* argv) {
    SBC_13A624(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin129054(int argc, ScriptValue* argv) {
    SBC_13AC14(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1290C0(int argc, ScriptValue* argv) {
    SBC_13ACC4(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12912C(int argc, ScriptValue* argv) {
    SBC_13ADE4();
    return gScriptEmpty;
}

ScriptValue Builtin129164(int argc, ScriptValue* argv) {
    SBC_13AE10();
    return gScriptEmpty;
}

ScriptValue Builtin12919C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13AE38());
}

ScriptValue Builtin1291DC(int argc, ScriptValue* argv) {
    return PointerValue(SBC_13AEB4());
}

ScriptValue Builtin129218(int argc, ScriptValue* argv) {
    return IntValue(SBC_13AEF0(ScriptValueText(&argv[0])));
}

ScriptValue Builtin129260(int argc, ScriptValue* argv) {
    return PointerValue(SBC_13AF48());
}

ScriptValue Builtin12929C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13AF70());
}

ScriptValue Builtin1292DC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13AF98(ScriptValueText(&argv[0])));
}

ScriptValue Builtin129324(int argc, ScriptValue* argv) {
    SBC_13AFFC(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin129380(int argc, ScriptValue* argv) {
    SBC_13B048();
    return gScriptEmpty;
}

ScriptValue Builtin1293B8(int argc, ScriptValue* argv) {
    SBC_13B078(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1293F8(int argc, ScriptValue* argv) {
    SBC_13B440(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin129438(int argc, ScriptValue* argv) {
    SBC_13B50C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin129478(int argc, ScriptValue* argv) {
    SBC_13B5D8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1294B8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B60C(ScriptValueText(&argv[0])));
}

ScriptValue Builtin129500(int argc, ScriptValue* argv) {
    SBC_13B668();
    return gScriptEmpty;
}

ScriptValue Builtin129538(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BCB4());
}

ScriptValue Builtin129578(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BCE4());
}

ScriptValue Builtin1295B8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BD14());
}

ScriptValue Builtin1295F8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BD48(ScriptValueText(&argv[0]), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToFloat()));
}

ScriptValue Builtin12968C(int argc, ScriptValue* argv) {
    SBC_13831C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin1296CC(int argc, ScriptValue* argv) {
    SBC_13835C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12970C(int argc, ScriptValue* argv) {
    SBC_13839C(ScriptValueText(&argv[0]), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin129770(int argc, ScriptValue* argv) {
    SBC_1383EC(ScriptValueText(&argv[0]), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1297D4(int argc, ScriptValue* argv) {
    SBC_13843C(ScriptValueText(&argv[0]), argv[1].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin129838(int argc, ScriptValue* argv) {
    SBC_13848C(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin1298AC(int argc, ScriptValue* argv) {
    SBC_1384F0(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin129908(int argc, ScriptValue* argv) {
    SBC_138550(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin129964(int argc, ScriptValue* argv) {
    return IntValue(SBC_1385A4(argv[0].ToFloat()));
}

ScriptValue Builtin1299AC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B0B0());
}

ScriptValue Builtin1299EC(int argc, ScriptValue* argv) {
    SBC_13B120(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin129A3C(int argc, ScriptValue* argv) {
    SBC_13B154(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin129A8C(int argc, ScriptValue* argv) {
    SBC_13B188(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin129ACC(int argc, ScriptValue* argv) {
    SBC_13B1E8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin129B0C(int argc, ScriptValue* argv) {
    SBC_13B248();
    return gScriptEmpty;
}

ScriptValue Builtin129B44(int argc, ScriptValue* argv) {
    SBC_13B26C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin129B84(int argc, ScriptValue* argv) {
    SBC_13B2B8(argv[0].ToInt(), ScriptValueText(&argv[1]));
    return gScriptEmpty;
}

ScriptValue Builtin129BE0(int argc, ScriptValue* argv) {
    SBC_13B2E0(argv[0].ToInt(), argv[1].ToInt(), ScriptValueText(&argv[2]));
    return gScriptEmpty;
}

ScriptValue Builtin129C4C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B68C(ScriptValueText(&argv[0])));
}

ScriptValue Builtin129C94(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B6F0(argv[0].ToInt(), ScriptValueText(&argv[1])));
}

ScriptValue Builtin129CF8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B8C0(argv[0].ToInt()));
}

ScriptValue Builtin129D40(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B918(argv[0].ToInt()));
}

ScriptValue Builtin129D88(int argc, ScriptValue* argv) {
    return IntValue(SBC_13B98C(argv[0].ToInt()));
}

ScriptValue Builtin129DD0(int argc, ScriptValue* argv) {
    SBC_13B9EC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin129E10(int argc, ScriptValue* argv) {
    SBC_13BAC4();
    return gScriptEmpty;
}

ScriptValue Builtin129E48(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BBAC());
}

ScriptValue Builtin129E88(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BBF4(argv[0].ToInt(), ScriptValueText(&argv[1])));
}

ScriptValue Builtin129EEC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BC5C(ScriptValueText(&argv[0])));
}

ScriptValue Builtin129F34(int argc, ScriptValue* argv) {
    SBC_13BE7C();
    return gScriptEmpty;
}

ScriptValue Builtin129F6C(int argc, ScriptValue* argv) {
    SBC_13BEA4(argv[0].ToInt(), argv[1].ToInt(), ScriptValueText(&argv[2]));
    return gScriptEmpty;
}

ScriptValue Builtin129FD8(int argc, ScriptValue* argv) {
    SBC_13BEE0(argv[0].ToInt(), argv[1].ToInt(), ScriptValueText(&argv[2]), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A054(int argc, ScriptValue* argv) {
    SBC_13BF1C();
    return gScriptEmpty;
}

ScriptValue Builtin12A08C(int argc, ScriptValue* argv) {
    SBC_13BF30();
    return gScriptEmpty;
}

ScriptValue Builtin12A0C4(int argc, ScriptValue* argv) {
    SBC_13BF58();
    return gScriptEmpty;
}

ScriptValue Builtin12A0FC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13BFB8());
}

ScriptValue Builtin12A13C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_13BFE4());
}

ScriptValue Builtin12A178(int argc, ScriptValue* argv) {
    SBC_13C010();
    return gScriptEmpty;
}

ScriptValue Builtin12A1B0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C050(argv[0].ToInt()));
}

ScriptValue Builtin12A1F8(int argc, ScriptValue* argv) {
    SBC_13C070();
    return gScriptEmpty;
}

ScriptValue Builtin12A230(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C3CC());
}

ScriptValue Builtin12A270(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C400(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12A2B8(int argc, ScriptValue* argv) {
    return PointerValue(SBC_13C458());
}

ScriptValue Builtin12A2F4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C494(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12A33C(int argc, ScriptValue* argv) {
    SBC_13C4F4(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12A37C(int argc, ScriptValue* argv) {
    SBC_13C530(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A3BC(int argc, ScriptValue* argv) {
    SBC_13C5B4(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), argv[6].ToInt(), argv[7].ToFloat(), argv[8].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A490(int argc, ScriptValue* argv) {
    SBC_13C728(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A4D0(int argc, ScriptValue* argv) {
    SBC_13C7A8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12A510(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C880(argv[0].ToInt()));
}

ScriptValue Builtin12A558(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C8CC());
}

ScriptValue Builtin12A598(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C934(argv[0].ToInt()));
}

ScriptValue Builtin12A5E0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13CB64(argv[0].ToInt()));
}

ScriptValue Builtin12A628(int argc, ScriptValue* argv) {
    return IntValue(SBC_13CBC8(argv[0].ToInt()));
}

ScriptValue Builtin12A670(int argc, ScriptValue* argv) {
    return IntValue(SBC_13CC14());
}

ScriptValue Builtin12A6B0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13CC4C());
}

ScriptValue Builtin12A6F0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13CC84());
}

ScriptValue Builtin12A730(int argc, ScriptValue* argv) {
    SBC_13CCB8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A770(int argc, ScriptValue* argv) {
    SBC_13CD00(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A7CC(int argc, ScriptValue* argv) {
    SBC_13CD64(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A80C(int argc, ScriptValue* argv) {
    SBC_13CDAC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A84C(int argc, ScriptValue* argv) {
    SBC_13CDF4(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A8A8(int argc, ScriptValue* argv) {
    SBC_13CE58();
    return gScriptEmpty;
}

ScriptValue Builtin12A8E0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13CE94());
}

ScriptValue Builtin12A920(int argc, ScriptValue* argv) {
    SBC_13CEBC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12A960(int argc, ScriptValue* argv) {
    SBC_13CF04(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12A9A0(int argc, ScriptValue* argv) {
    SBC_13CFB8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12A9E0(int argc, ScriptValue* argv) {
    SBC_13D06C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12AA20(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D120(argv[0].ToInt()));
}

ScriptValue Builtin12AA68(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D1F8(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12AACC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D2C0(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12AB30(int argc, ScriptValue* argv) {
    SBC_13D348(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AB70(int argc, ScriptValue* argv) {
    SBC_13D384(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12ABB0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D3C0());
}

ScriptValue Builtin12ABF0(int argc, ScriptValue* argv) {
    SBC_13D3E8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AC30(int argc, ScriptValue* argv) {
    SBC_13D424(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AC70(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D464());
}

ScriptValue Builtin12ACB0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D48C());
}

ScriptValue Builtin12ACF0(int argc, ScriptValue* argv) {
    SBC_13D4F0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AD30(int argc, ScriptValue* argv) {
    SBC_13D4B4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AD70(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D540());
}

ScriptValue Builtin12ADB0(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D628());
}

ScriptValue Builtin12ADF0(int argc, ScriptValue* argv) {
    SBC_13D638(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AE30(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D568(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin12AE94(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D5F4());
}

ScriptValue Builtin12AED4(int argc, ScriptValue* argv) {
    SBC_13D658(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AF30(int argc, ScriptValue* argv) {
    SBC_13D67C(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AF9C(int argc, ScriptValue* argv) {
    SBC_13D75C(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12AFF8(int argc, ScriptValue* argv) {
    SBC_13D780(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12B064(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D8D8());
}

ScriptValue Builtin12B0A4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D910());
}

ScriptValue Builtin12B0E4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D9BC());
}

ScriptValue Builtin12B124(int argc, ScriptValue* argv) {
    return IntValue(SBC_13D9E4(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12B16C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DA3C());
}

ScriptValue Builtin12B1AC(int argc, ScriptValue* argv) {
    SBC_13DA70(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12B1EC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DAC4());
}

ScriptValue Builtin12B22C(int argc, ScriptValue* argv) {
    SBC_13DAF8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12B26C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DB48(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12B2B4(int argc, ScriptValue* argv) {
    SBC_13DBA8(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12B330(int argc, ScriptValue* argv) {
    SBC_13DBFC(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12B3AC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DC64());
}

ScriptValue Builtin12B3EC(int argc, ScriptValue* argv) {
    SBC_13DC8C(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), ScriptValueString(&argv[3], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12B478(int argc, ScriptValue* argv) {
    SBC_13DD64(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12B4C8(int argc, ScriptValue* argv) {
    SBC_13DE18(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12B508(int argc, ScriptValue* argv) {
    SBC_13DE1C(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12B564(int argc, ScriptValue* argv) {
    SBC_13DE68();
    return gScriptEmpty;
}

ScriptValue Builtin12B59C(int argc, ScriptValue* argv) {
    SBC_13DE90(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12B5DC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DED0(argv[0].ToInt()));
}

ScriptValue Builtin12B624(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DF08(argv[0].ToInt()));
}

ScriptValue Builtin12B66C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DF1C(argc, argv));
}

ScriptValue Builtin12B6B4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DF68(argc, argv));
}

ScriptValue Builtin12B6FC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13DFB4(argc, argv));
}

ScriptValue Builtin12B744(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E000(argc, argv));
}

ScriptValue Builtin12B78C(int argc, ScriptValue* argv) {
    void* ctx = ScriptStrings();
    return IntValue(SBC_13E04C(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ctx), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), ScriptValueString(&argv[6], ctx), ScriptValueString(&argv[7], ctx), ScriptValueString(&argv[8], ctx), ScriptValueString(&argv[9], ctx), ScriptValueString(&argv[10], ctx), ScriptValueString(&argv[11], ctx), ScriptValueString(&argv[12], ctx), ScriptValueString(&argv[13], ctx)));
}

ScriptValue Builtin12B8E4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E0FC(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings())));
}

ScriptValue Builtin12B968(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E164(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12B9CC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E1B0());
}

ScriptValue Builtin12BA0C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E1D8(ScriptValueText(&argv[0]), ScriptValueText(&argv[1])));
}

ScriptValue Builtin12BA70(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E23C(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12BAB8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E28C(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12BB00(int argc, ScriptValue* argv) {
    const char* text = SBC_13EC84(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), ScriptValueString(&argv[3], ScriptStrings()), ScriptValueString(&argv[4], ScriptStrings()));
    return TextValue(text);
}

ScriptValue Builtin12BBA8(int argc, ScriptValue* argv) {
    const char* text = SBC_13ECF8(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), ScriptValueString(&argv[4], ScriptStrings()), ScriptValueString(&argv[5], ScriptStrings()));
    return TextValue(text);
}

ScriptValue Builtin12BC60(int argc, ScriptValue* argv) {
    const char* text = SBC_13ED70(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), ScriptValueString(&argv[3], ScriptStrings()), ScriptValueString(&argv[4], ScriptStrings()));
    return TextValue(text);
}

ScriptValue Builtin12BD08(int argc, ScriptValue* argv) {
    return IntValue(SBC_13EDE4(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt()));
}

ScriptValue Builtin12BD9C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E2DC(argv[0].ToInt()));
}

ScriptValue Builtin12BDE4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E318(argv[0].ToInt(), argv[1].ToInt(), ScriptValueText(&argv[2])));
}

ScriptValue Builtin12BE58(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E37C(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings()), argv[3].ToInt(), argv[4].ToInt(), ScriptValueText(&argv[5])));
}

ScriptValue Builtin12BF10(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E3F8(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), ScriptValueText(&argv[3])));
}

ScriptValue Builtin12BF94(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E460(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings()), argv[3].ToInt(), argv[4].ToInt(), argv[5].ToInt(), ScriptValueText(&argv[6])));
}

ScriptValue Builtin12C05C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E4E0());
}

ScriptValue Builtin12C09C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E570());
}

ScriptValue Builtin12C0DC(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E600());
}

ScriptValue Builtin12C11C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E62C());
}

ScriptValue Builtin12C15C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E6BC(argv[0].ToInt()));
}

ScriptValue Builtin12C1A4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E6DC(argv[0].ToInt()));
}

ScriptValue Builtin12C1EC(int argc, ScriptValue* argv) {
    const char* text = SBC_13E6FC(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12C230(int argc, ScriptValue* argv) {
    const char* text = SBC_13E75C(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12C274(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E658());
}

ScriptValue Builtin12C2B4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E7C0());
}

ScriptValue Builtin12C2F4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E7F0());
}

ScriptValue Builtin12C334(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E81C());
}

ScriptValue Builtin12C374(int argc, ScriptValue* argv) {
    SBC_13E848();
    return gScriptEmpty;
}

ScriptValue Builtin12C3AC(int argc, ScriptValue* argv) {
    return PointerValue(SBC_13E84C());
}

ScriptValue Builtin12C3E8(int argc, ScriptValue* argv) {
    SBC_13E854(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C454(int argc, ScriptValue* argv) {
    SBC_13E8A8(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12C4D0(int argc, ScriptValue* argv) {
    SBC_13E8FC();
    return gScriptEmpty;
}

ScriptValue Builtin12C508(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E928(argv[0].ToInt(), argv[1].ToInt(), ScriptValueString(&argv[2], ScriptStrings())));
}

ScriptValue Builtin12C58C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13E97C(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12C5F0(int argc, ScriptValue* argv) {
    SBC_13EFD0(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C68C(int argc, ScriptValue* argv) {
    SBC_13F0C0(argv[0].ToFloat(), argv[1].ToFloat(), argv[2].ToFloat(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C728(int argc, ScriptValue* argv) {
    SBC_13F1B0(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C7AC(int argc, ScriptValue* argv) {
    SBC_13F30C(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C818(int argc, ScriptValue* argv) {
    SBC_13F3D4(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C874(int argc, ScriptValue* argv) {
    SBC_13F480(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C8E0(int argc, ScriptValue* argv) {
    SBC_13F538(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C93C(int argc, ScriptValue* argv) {
    SBC_13F5D0(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12C9A8(int argc, ScriptValue* argv) {
    SBC_13F688(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CA04(int argc, ScriptValue* argv) {
    SBC_13F720(argv[0].ToFloat(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CA70(int argc, ScriptValue* argv) {
    SBC_13F7D8(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CACC(int argc, ScriptValue* argv) {
    SBC_13F870(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin12CB0C(int argc, ScriptValue* argv) {
    SBC_13F8F0(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CB68(int argc, ScriptValue* argv) {
    SBC_13E9C8();
    return gScriptEmpty;
}

ScriptValue Builtin12CBA0(int argc, ScriptValue* argv) {
    SBC_13E9F0();
    return gScriptEmpty;
}

ScriptValue Builtin12CBD8(int argc, ScriptValue* argv) {
    return IntValue(SBC_13EA18());
}

ScriptValue Builtin12CC18(int argc, ScriptValue* argv) {
    return IntValue(SBC_13EA78(argv[0].ToInt()));
}

ScriptValue Builtin12CC60(int argc, ScriptValue* argv) {
    return IntValue(SBC_13EAB4(argv[0].ToInt()));
}

ScriptValue Builtin12CCA8(int argc, ScriptValue* argv) {
    SBC_13EAF8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CCE8(int argc, ScriptValue* argv) {
    SBC_13EF70();
    return gScriptEmpty;
}

ScriptValue Builtin12CD20(int argc, ScriptValue* argv) {
    return IntValue(SBC_13EB34(argv[0].ToInt()));
}

ScriptValue Builtin12CD68(int argc, ScriptValue* argv) {
    SBC_13EB54(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CDC4(int argc, ScriptValue* argv) {
    SBC_13EE48(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12CE04(int argc, ScriptValue* argv) {
    SBC_13EF1C(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12CE54(int argc, ScriptValue* argv) {
    return IntValue(SBC_13EF54());
}

ScriptValue Builtin12CE94(int argc, ScriptValue* argv) {
    SBC_13F974(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CED4(int argc, ScriptValue* argv) {
    SBC_13FAD8(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12CF24(int argc, ScriptValue* argv) {
    SBC_13FB30(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12CF64(int argc, ScriptValue* argv) {
    return IntValue(SBC_13FB74());
}

ScriptValue Builtin12CFA4(int argc, ScriptValue* argv) {
    SBC_13FCA4(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12CFF4(int argc, ScriptValue* argv) {
    return IntValue(SBC_13FCFC(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12D058(int argc, ScriptValue* argv) {
    SBC_13FDC8();
    return gScriptEmpty;
}

ScriptValue Builtin12D090(int argc, ScriptValue* argv) {
    return IntValue(SBC_13FE6C(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12D0F4(int argc, ScriptValue* argv) {
    SBC_13FF18();
    return gScriptEmpty;
}

ScriptValue Builtin12D12C(int argc, ScriptValue* argv) {
    return IntValue(SBC_13FFBC());
}

ScriptValue Builtin12D16C(int argc, ScriptValue* argv) {
    return IntValue(SBC_14000C());
}

ScriptValue Builtin12D1AC(int argc, ScriptValue* argv) {
    SBC_140094();
    return gScriptEmpty;
}

ScriptValue Builtin12D1E4(int argc, ScriptValue* argv) {
    SBC_1400E8();
    return gScriptEmpty;
}

ScriptValue Builtin12D21C(int argc, ScriptValue* argv) {
    SBC_140120();
    return gScriptEmpty;
}

ScriptValue Builtin12D254(int argc, ScriptValue* argv) {
    SBC_140158(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12D294(int argc, ScriptValue* argv) {
    return IntValue(SBC_14019C(argv[0].ToInt()));
}

ScriptValue Builtin12D2DC(int argc, ScriptValue* argv) {
    SBC_1402A8();
    return gScriptEmpty;
}

ScriptValue Builtin12D314(int argc, ScriptValue* argv) {
    return IntValue(SBC_1402E4(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12D35C(int argc, ScriptValue* argv) {
    SBC_140344(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12D39C(int argc, ScriptValue* argv) {
    SBC_140398();
    return gScriptEmpty;
}

ScriptValue Builtin12D3D4(int argc, ScriptValue* argv) {
    SBC_140420(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12D414(int argc, ScriptValue* argv) {
    return IntValue(SBC_1403C4(ScriptValueText(&argv[0])));
}

ScriptValue Builtin12D45C(int argc, ScriptValue* argv) {
    SBC_140520(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12D49C(int argc, ScriptValue* argv) {
    SBC_140570();
    return gScriptEmpty;
}

ScriptValue Builtin12D4D4(int argc, ScriptValue* argv) {
    SBC_1405A4();
    return gScriptEmpty;
}

ScriptValue Builtin12D50C(int argc, ScriptValue* argv) {
    SBC_1405D8();
    return gScriptEmpty;
}

ScriptValue Builtin12D544(int argc, ScriptValue* argv) {
    return IntValue(SBC_140614());
}

ScriptValue Builtin12D584(int argc, ScriptValue* argv) {
    SBC_140670();
    return gScriptEmpty;
}

ScriptValue Builtin12D5BC(int argc, ScriptValue* argv) {
    SBC_140754(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12D618(int argc, ScriptValue* argv) {
    SBC_1406BC();
    return gScriptEmpty;
}

ScriptValue Builtin12D650(int argc, ScriptValue* argv) {
    SBC_1406F4(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin12D690(int argc, ScriptValue* argv) {
    return IntValue(SBC_140798());
}

ScriptValue Builtin12D6D0(int argc, ScriptValue* argv) {
    SBC_13C158(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12D710(int argc, ScriptValue* argv) {
    return IntValue(SBC_13C280(ScriptValueText(&argv[0]), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt()));
}

ScriptValue Builtin12D794(int argc, ScriptValue* argv) {
    SBC_13C2E4();
    return gScriptEmpty;
}

ScriptValue Builtin12D7CC(int argc, ScriptValue* argv) {
    return IntValue(SBC_1408A8(argc, argv));
}

ScriptValue Builtin12D814(int argc, ScriptValue* argv) {
    return IntValue(SBC_140938(argv[0].ToInt()));
}

ScriptValue Builtin12D85C(int argc, ScriptValue* argv) {
    return IntValue(SBC_140A38(argv[0].ToInt()));
}

ScriptValue Builtin12D8A4(int argc, ScriptValue* argv) {
    SBC_140988(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12D8E4(int argc, ScriptValue* argv) {
    SBC_1409C0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12D924(int argc, ScriptValue* argv) {
    SBC_1409FC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12D964(int argc, ScriptValue* argv) {
    const char* text = SBC_140B6C(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12D9A8(int argc, ScriptValue* argv) {
    return IntValue(SBC_140B94(argv[0].ToInt()));
}

ScriptValue Builtin12D9F0(int argc, ScriptValue* argv) {
    return IntValue(SBC_140BC0(argv[0].ToInt()));
}

ScriptValue Builtin12DA38(int argc, ScriptValue* argv) {
    return IntValue(SBC_140BE0(argv[0].ToInt()));
}

ScriptValue Builtin12DA80(int argc, ScriptValue* argv) {
    return IntValue(SBC_140C04(argv[0].ToInt()));
}

ScriptValue Builtin12DAC8(int argc, ScriptValue* argv) {
    return IntValue(SBC_140C20(argv[0].ToInt()));
}

ScriptValue Builtin12DB10(int argc, ScriptValue* argv) {
    return IntValue(SBC_140C44(argv[0].ToInt()));
}

ScriptValue Builtin12DB58(int argc, ScriptValue* argv) {
    return IntValue(SBC_140C70(argv[0].ToInt()));
}

ScriptValue Builtin12DBA0(int argc, ScriptValue* argv) {
    SBC_140D98(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12DBFC(int argc, ScriptValue* argv) {
    SBC_140DDC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12DC3C(int argc, ScriptValue* argv) {
    return IntValue(SBC_140DBC());
}

ScriptValue Builtin12DC7C(int argc, ScriptValue* argv) {
    return IntValue(SBC_140DFC(argv[0].ToInt()));
}

ScriptValue Builtin12DCC4(int argc, ScriptValue* argv) {
    SBC_140E20();
    return gScriptEmpty;
}

ScriptValue Builtin12DCFC(int argc, ScriptValue* argv) {
    return IntValue(SBC_146FFC());
}

ScriptValue Builtin12DD3C(int argc, ScriptValue* argv) {
    return IntValue(SBC_147004());
}

ScriptValue Builtin12DD7C(int argc, ScriptValue* argv) {
    SBC_1431C8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12DDBC(int argc, ScriptValue* argv) {
    return IntValue(SBC_1431F4());
}

ScriptValue Builtin12DDFC(int argc, ScriptValue* argv) {
    return IntValue(SBC_143210());
}

ScriptValue Builtin12DE3C(int argc, ScriptValue* argv) {
    return IntValue(SBC_143228(argv[0].ToInt()));
}

ScriptValue Builtin12DE84(int argc, ScriptValue* argv) {
    SBC_143240(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12DEC4(int argc, ScriptValue* argv) {
    return IntValue(SBC_143260());
}

ScriptValue Builtin12DF04(int argc, ScriptValue* argv) {
    SBC_143270();
    return gScriptEmpty;
}

ScriptValue Builtin12DF3C(int argc, ScriptValue* argv) {
    SBC_143290();
    return gScriptEmpty;
}

ScriptValue Builtin12DF74(int argc, ScriptValue* argv) {
    return IntValue(SBC_1432B0());
}

ScriptValue Builtin12DFB4(int argc, ScriptValue* argv) {
    SBC_1432DC();
    return gScriptEmpty;
}

ScriptValue Builtin12DFEC(int argc, ScriptValue* argv) {
    SBC_1432FC();
    return gScriptEmpty;
}

ScriptValue Builtin12E024(int argc, ScriptValue* argv) {
    SBC_143320();
    return gScriptEmpty;
}

ScriptValue Builtin12E05C(int argc, ScriptValue* argv) {
    return IntValue(SBC_143340());
}

ScriptValue Builtin12E09C(int argc, ScriptValue* argv) {
    SBC_143358();
    return gScriptEmpty;
}

ScriptValue Builtin12E0D4(int argc, ScriptValue* argv) {
    return IntValue(SBC_143410());
}

ScriptValue Builtin12E114(int argc, ScriptValue* argv) {
    const char* text = SBC_143430();
    return TextValue(text);
}

ScriptValue Builtin12E150(int argc, ScriptValue* argv) {
    const char* text = SBC_143450(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12E194(int argc, ScriptValue* argv) {
    SBC_1434AC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12E1D4(int argc, ScriptValue* argv) {
    return IntValue(SBC_1434C0());
}

ScriptValue Builtin12E214(int argc, ScriptValue* argv) {
    return IntValue(SBC_1434D8());
}

ScriptValue Builtin12E254(int argc, ScriptValue* argv) {
    SBC_14352C(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12E2C0(int argc, ScriptValue* argv) {
    SBC_1447D4();
    return gScriptEmpty;
}

ScriptValue Builtin12E2F8(int argc, ScriptValue* argv) {
    SBC_1447F4();
    return gScriptEmpty;
}

ScriptValue Builtin12E330(int argc, ScriptValue* argv) {
    SBC_1447F8(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12E370(int argc, ScriptValue* argv) {
    const char* text = SBC_144828(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12E3B4(int argc, ScriptValue* argv) {
    return IntValue(SBC_144848(argv[0].ToInt()));
}

ScriptValue Builtin12E3FC(int argc, ScriptValue* argv) {
    SBC_144890(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12E43C(int argc, ScriptValue* argv) {
    SBC_1448B0(argv[0].ToInt(), ScriptValueText(&argv[1]));
    return gScriptEmpty;
}

ScriptValue Builtin12E498(int argc, ScriptValue* argv) {
    SBC_1448E0(ScriptValueText(&argv[0]), ScriptValueText(&argv[1]));
    return gScriptEmpty;
}

ScriptValue Builtin12E4F4(int argc, ScriptValue* argv) {
    SBC_144930();
    return gScriptEmpty;
}

ScriptValue Builtin12E52C(int argc, ScriptValue* argv) {
    SBC_144950(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12E56C(int argc, ScriptValue* argv) {
    return IntValue(SBC_144970());
}

ScriptValue Builtin12E5AC(int argc, ScriptValue* argv) {
    return IntValue(SBC_144980());
}

ScriptValue Builtin12E5EC(int argc, ScriptValue* argv) {
    return IntValue(SBC_1449A4());
}

ScriptValue Builtin12E62C(int argc, ScriptValue* argv) {
    const char* text = SBC_1449C8();
    return TextValue(text);
}

ScriptValue Builtin12E668(int argc, ScriptValue* argv) {
    const char* text = SBC_144AD0(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12E6AC(int argc, ScriptValue* argv) {
    const char* text = SBC_144AF4(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin12E6F0(int argc, ScriptValue* argv) {
    return IntValue(SBC_144BD0());
}

ScriptValue Builtin12E730(int argc, ScriptValue* argv) {
    return IntValue(SBC_144BF0());
}

ScriptValue Builtin12E770(int argc, ScriptValue* argv) {
    return IntValue(SBC_144C70());
}

ScriptValue Builtin12E7B0(int argc, ScriptValue* argv) {
    return IntValue(SBC_144EAC(argv[0].ToInt()));
}

ScriptValue Builtin12E7F8(int argc, ScriptValue* argv) {
    SBC_144B18();
    return gScriptEmpty;
}

ScriptValue Builtin12E830(int argc, ScriptValue* argv) {
    ScriptValue list = argv[1];
    SBC_144B38(argv[0].ToInt(), &list);
    return gScriptEmpty;
}

ScriptValue Builtin12E87C(int argc, ScriptValue* argv) {
    return IntValue(SBC_144BAC(argv[0].ToInt()));
}

ScriptValue Builtin12E8C4(int argc, ScriptValue* argv) {
    return IntValue(SBC_144D90(argv[0].ToInt()));
}

ScriptValue Builtin12E90C(int argc, ScriptValue* argv) {
    SBC_144CF8(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12E968(int argc, ScriptValue* argv) {
    return IntValue(SBC_144D1C(argv[0].ToInt()));
}

ScriptValue Builtin12E9B0(int argc, ScriptValue* argv) {
    return IntValue(SBC_144D40(argv[0].ToInt()));
}

ScriptValue Builtin12E9F8(int argc, ScriptValue* argv) {
    SBC_144D68(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EA54(int argc, ScriptValue* argv) {
    return IntValue(SBC_144DB8(argv[0].ToInt()));
}

ScriptValue Builtin12EA9C(int argc, ScriptValue* argv) {
    return IntValue(SBC_144DDC(ScriptValueText(&argv[0]), argv[1].ToInt()));
}

ScriptValue Builtin12EB00(int argc, ScriptValue* argv) {
    SBC_144ED0(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12EB40(int argc, ScriptValue* argv) {
    SBC_144EF4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EB80(int argc, ScriptValue* argv) {
    return IntValue(SBC_1430C4(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin12EBE4(int argc, ScriptValue* argv) {
    SBC_14280C(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EC50(int argc, ScriptValue* argv) {
    SBC_142858(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12ECBC(int argc, ScriptValue* argv) {
    SBC_1428A4(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12ED28(int argc, ScriptValue* argv) {
    SBC_1428F0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12ED68(int argc, ScriptValue* argv) {
    SBC_142930(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EDD4(int argc, ScriptValue* argv) {
    SBC_14297C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EE14(int argc, ScriptValue* argv) {
    SBC_1429BC(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EE70(int argc, ScriptValue* argv) {
    SBC_142A4C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EEB0(int argc, ScriptValue* argv) {
    SBC_142A8C();
    return gScriptEmpty;
}

ScriptValue Builtin12EEE8(int argc, ScriptValue* argv) {
    SBC_142A00(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EF28(int argc, ScriptValue* argv) {
    SBC_142ACC(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EF84(int argc, ScriptValue* argv) {
    SBC_142B10(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12EFC4(int argc, ScriptValue* argv) {
    SBC_142B50(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F040(int argc, ScriptValue* argv) {
    SBC_142BB8(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F0AC(int argc, ScriptValue* argv) {
    SBC_142C10(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F0EC(int argc, ScriptValue* argv) {
    SBC_142C50();
    return gScriptEmpty;
}

ScriptValue Builtin12F124(int argc, ScriptValue* argv) {
    SBC_142C90(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F1A0(int argc, ScriptValue* argv) {
    SBC_142CF8(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt(), argv[3].ToInt(), argv[4].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F22C(int argc, ScriptValue* argv) {
    SBC_142D70(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F288(int argc, ScriptValue* argv) {
    SBC_142DC4(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F2F4(int argc, ScriptValue* argv) {
    SBC_142E20(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F334(int argc, ScriptValue* argv) {
    SBC_142E60();
    return gScriptEmpty;
}

ScriptValue Builtin12F36C(int argc, ScriptValue* argv) {
    SBC_142EA4(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin12F3AC(int argc, ScriptValue* argv) {
    SBC_142F24();
    return gScriptEmpty;
}

ScriptValue Builtin12F3E4(int argc, ScriptValue* argv) {
    SBC_142F44(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F424(int argc, ScriptValue* argv) {
    SBC_142F90(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F480(int argc, ScriptValue* argv) {
    return IntValue(SBC_131B6C(argv[0].ToInt()));
}

ScriptValue Builtin12F4C8(int argc, ScriptValue* argv) {
    SBC_131B74(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F508(int argc, ScriptValue* argv) {
    SBC_131B78(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F548(int argc, ScriptValue* argv) {
    SBC_131B7C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F588(int argc, ScriptValue* argv) {
    return IntValue(SBC_131B80(argv[0].ToInt()));
}

ScriptValue Builtin12F5D0(int argc, ScriptValue* argv) {
    return IntValue(SBC_131B88(argv[0].ToInt()));
}

ScriptValue Builtin12F618(int argc, ScriptValue* argv) {
    const char* text = SBC_131B90();
    return TextValue(text);
}

ScriptValue Builtin12F654(int argc, ScriptValue* argv) {
    SBC_131B98(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F694(int argc, ScriptValue* argv) {
    SBC_131B9C(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F6F0(int argc, ScriptValue* argv) {
    SBC_131BA0(argv[0].ToInt(), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F74C(int argc, ScriptValue* argv) {
    SBC_131CAC();
    return gScriptEmpty;
}

ScriptValue Builtin12F784(int argc, ScriptValue* argv) {
    SBC_131CDC(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F7C4(int argc, ScriptValue* argv) {
    return IntValue(SBC_131D14());
}

ScriptValue Builtin12F804(int argc, ScriptValue* argv) {
    return IntValue(SBC_131D28());
}

ScriptValue Builtin12F844(int argc, ScriptValue* argv) {
    SBC_131D40(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12F884(int argc, ScriptValue* argv) {
    SBC_131D44();
    return gScriptEmpty;
}

ScriptValue Builtin12F8BC(int argc, ScriptValue* argv) {
    return IntValue(SBC_131D64());
}

ScriptValue Builtin12F8FC(int argc, ScriptValue* argv) {
    SBC_131E50();
    return gScriptEmpty;
}

ScriptValue Builtin12F934(int argc, ScriptValue* argv) {
    SBC_131E7C(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin12F974(int argc, ScriptValue* argv) {
    SBC_131EA8();
    return gScriptEmpty;
}

ScriptValue Builtin12F9AC(int argc, ScriptValue* argv) {
    ScriptValue v = SBC_1320D8();
    return v;
}

ScriptValue Builtin12F9E4(int argc, ScriptValue* argv) {
    SBC_132160(argv[0].ToInt(), ScriptValueString(&argv[1], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FA50(int argc, ScriptValue* argv) {
    const char* text = SBC_132320(ScriptValueText(&argv[0]));
    return TextValue(text);
}

ScriptValue Builtin12FA94(int argc, ScriptValue* argv) {
    SBC_131EC0(ScriptValueString(&argv[0], ScriptStrings()), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12FB04(int argc, ScriptValue* argv) {
    SBC_131EEC(ScriptValueText(&argv[0]), ScriptValueString(&argv[1], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FB70(int argc, ScriptValue* argv) {
    SBC_131F40(ScriptValueString(&argv[0], ScriptStrings()), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12FBE0(int argc, ScriptValue* argv) {
    SBC_131F70(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FC30(int argc, ScriptValue* argv) {
    SBC_131FA4(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin12FC70(int argc, ScriptValue* argv) {
    SBC_131FE0();
    return gScriptEmpty;
}

ScriptValue Builtin12FCA8(int argc, ScriptValue* argv) {
    SBC_13200C();
    return gScriptEmpty;
}

ScriptValue Builtin12FCE0(int argc, ScriptValue* argv) {
    SBC_13202C(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FD30(int argc, ScriptValue* argv) {
    SBC_132050(ScriptValueText(&argv[0]), ScriptValueString(&argv[1], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FD9C(int argc, ScriptValue* argv) {
    SBC_1320A0(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FDEC(int argc, ScriptValue* argv) {
    return IntValue(SBC_1320C4());
}

ScriptValue Builtin12FE2C(int argc, ScriptValue* argv) {
    return FloatValue(SBC_132164(argv[0].ToFloat()));
}

ScriptValue Builtin12FE70(int argc, ScriptValue* argv) {
    return FloatValue(SBC_13219C(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin12FED8(int argc, ScriptValue* argv) {
    return IntValue(SBC_1321C0(argv[0].ToFloat()));
}

ScriptValue Builtin12FF20(int argc, ScriptValue* argv) {
    SBC_132214(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin12FF70(int argc, ScriptValue* argv) {
    SBC_132218(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12FFB0(int argc, ScriptValue* argv) {
    SBC_132244(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin12FFF0(int argc, ScriptValue* argv) {
    SBC_132280(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130030(int argc, ScriptValue* argv) {
    return IntValue(SBC_1322B0(argv[0].ToInt()));
}

ScriptValue Builtin130078(int argc, ScriptValue* argv) {
    return IntValue(SBC_1322E8(argv[0].ToInt()));
}

ScriptValue Builtin1300C0(int argc, ScriptValue* argv) {
    return IntValue(SBC_14506C(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin13012C(int argc, ScriptValue* argv) {
    return FloatValue(SBC_1450B8(argv[0].ToInt()));
}

ScriptValue Builtin130170(int argc, ScriptValue* argv) {
    return FloatValue(SBC_1450DC(argv[0].ToInt()));
}

ScriptValue Builtin1301B4(int argc, ScriptValue* argv) {
    return IntValue(SBC_145100(argv[0].ToInt(), argv[1].ToFloat()));
}

ScriptValue Builtin130220(int argc, ScriptValue* argv) {
    return IntValue(SBC_145138(argv[0].ToInt(), argv[1].ToFloat()));
}

ScriptValue Builtin13028C(int argc, ScriptValue* argv) {
    return IntValue(SBC_14516C(argv[0].ToInt(), argv[1].ToFloat(), argv[2].ToFloat()));
}

ScriptValue Builtin130310(int argc, ScriptValue* argv) {
    return FloatValue(SBC_14520C(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin130370(int argc, ScriptValue* argv) {
    return FloatValue(SBC_145298(argv[0].ToInt(), argv[1].ToInt()));
}

ScriptValue Builtin1303D0(int argc, ScriptValue* argv) {
    return IntValue(SBC_145314(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat()));
}

ScriptValue Builtin13044C(int argc, ScriptValue* argv) {
    return IntValue(SBC_1453D0(argv[0].ToInt(), argv[1].ToInt(), argv[2].ToFloat()));
}

ScriptValue Builtin1304C8(int argc, ScriptValue* argv) {
    return FloatValue(SBC_145414(argv[0].ToFloat()));
}

ScriptValue Builtin13050C(int argc, ScriptValue* argv) {
    return IntValue(SBC_145460(argv[0].ToFloat(), argv[1].ToFloat()));
}

ScriptValue Builtin130578(int argc, ScriptValue* argv) {
    SBC_146C7C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1305B8(int argc, ScriptValue* argv) {
    SBC_146CA4(ScriptValueText(&argv[0]), argv[1].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130614(int argc, ScriptValue* argv) {
    SBC_146CF0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130654(int argc, ScriptValue* argv) {
    SBC_146D3C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130694(int argc, ScriptValue* argv) {
    SBC_146D5C();
    return gScriptEmpty;
}

ScriptValue Builtin1306CC(int argc, ScriptValue* argv) {
    SBC_146D7C(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin13070C(int argc, ScriptValue* argv) {
    SBC_146DB8();
    return gScriptEmpty;
}

ScriptValue Builtin130744(int argc, ScriptValue* argv) {
    SBC_146EF8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130784(int argc, ScriptValue* argv) {
    return IntValue(SBC_146EFC());
}

ScriptValue Builtin1307C4(int argc, ScriptValue* argv) {
    SBC_146F14(ScriptValueString(&argv[0], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin130814(int argc, ScriptValue* argv) {
    SBC_146DE4(argv[0].ToInt(), ScriptValueString(&argv[1], ScriptStrings()), argv[2].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130894(int argc, ScriptValue* argv) {
    SBC_146E18(argv[0].ToInt(), ScriptValueText(&argv[1]), ScriptValueString(&argv[2], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin130910(int argc, ScriptValue* argv) {
    SBC_146E70(argv[0].ToInt(), ScriptValueString(&argv[1], ScriptStrings()), argv[2].ToInt(), argv[3].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1309A0(int argc, ScriptValue* argv) {
    SBC_146EAC(argv[0].ToInt(), ScriptValueString(&argv[1], ScriptStrings()));
    return gScriptEmpty;
}

ScriptValue Builtin130A0C(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1437C8());
}

ScriptValue Builtin130A48(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1437EC());
}

ScriptValue Builtin130A84(int argc, ScriptValue* argv) {
    return PointerValue(SBC_143810());
}

ScriptValue Builtin130AC0(int argc, ScriptValue* argv) {
    return PointerValue(SBC_143854());
}

ScriptValue Builtin130AFC(int argc, ScriptValue* argv) {
    SBC_1438C0();
    return gScriptEmpty;
}

ScriptValue Builtin130B34(int argc, ScriptValue* argv) {
    SBC_1438F0(argc, argv);
    return gScriptEmpty;
}

ScriptValue Builtin130B74(int argc, ScriptValue* argv) {
    SBC_143A30();
    return gScriptEmpty;
}

ScriptValue Builtin130BAC(int argc, ScriptValue* argv) {
    SBC_143A58();
    return gScriptEmpty;
}

ScriptValue Builtin130BE4(int argc, ScriptValue* argv) {
    SBC_143A0C(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130C24(int argc, ScriptValue* argv) {
    return IntValue(SBC_143A80());
}

ScriptValue Builtin130C64(int argc, ScriptValue* argv) {
    return IntValue(SBC_143AA8());
}

ScriptValue Builtin130CA4(int argc, ScriptValue* argv) {
    SBC_143AC4();
    return gScriptEmpty;
}

ScriptValue Builtin130CDC(int argc, ScriptValue* argv) {
    return IntValue(SBC_143B0C());
}

ScriptValue Builtin130D1C(int argc, ScriptValue* argv) {
    SBC_143C10();
    return gScriptEmpty;
}

ScriptValue Builtin130D54(int argc, ScriptValue* argv) {
    return IntValue(SBC_143C54());
}

ScriptValue Builtin130D94(int argc, ScriptValue* argv) {
    SBC_143C6C(argv[0].ToFloat());
    return gScriptEmpty;
}

ScriptValue Builtin130DD4(int argc, ScriptValue* argv) {
    SBC_143CA4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130E14(int argc, ScriptValue* argv) {
    return PointerValue(SBC_143D9C());
}

ScriptValue Builtin130E50(int argc, ScriptValue* argv) {
    SBC_143DC0(ScriptValueText(&argv[0]));
    return gScriptEmpty;
}

ScriptValue Builtin130E90(int argc, ScriptValue* argv) {
    return IntValue(SBC_1445B4());
}

ScriptValue Builtin130ED0(int argc, ScriptValue* argv) {
    return IntValue(SBC_143EC8());
}

ScriptValue Builtin130F10(int argc, ScriptValue* argv) {
    SBC_143ED8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin130F50(int argc, ScriptValue* argv) {
    return IntValue(SBC_143EF8(argv[0].ToInt()));
}

ScriptValue Builtin130F98(int argc, ScriptValue* argv) {
    SBC_143F7C();
    return gScriptEmpty;
}

ScriptValue Builtin130FD0(int argc, ScriptValue* argv) {
    SBC_143F80();
    return gScriptEmpty;
}

ScriptValue Builtin131008(int argc, ScriptValue* argv) {
    SBC_143F84(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131048(int argc, ScriptValue* argv) {
    SBC_143FB8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131088(int argc, ScriptValue* argv) {
    SBC_143FD8();
    return gScriptEmpty;
}

ScriptValue Builtin1310C0(int argc, ScriptValue* argv) {
    SBC_143FF8();
    return gScriptEmpty;
}

ScriptValue Builtin1310F8(int argc, ScriptValue* argv) {
    return IntValue(SBC_144018());
}

ScriptValue Builtin131138(int argc, ScriptValue* argv) {
    return IntValue(SBC_144034());
}

ScriptValue Builtin131178(int argc, ScriptValue* argv) {
    return IntValue(SBC_144050());
}

ScriptValue Builtin1311B8(int argc, ScriptValue* argv) {
    SBC_144070();
    return gScriptEmpty;
}

ScriptValue Builtin1311F0(int argc, ScriptValue* argv) {
    SBC_1440E8();
    return gScriptEmpty;
}

ScriptValue Builtin131228(int argc, ScriptValue* argv) {
    SBC_144120();
    return gScriptEmpty;
}

ScriptValue Builtin131260(int argc, ScriptValue* argv) {
    SBC_144140();
    return gScriptEmpty;
}

ScriptValue Builtin131298(int argc, ScriptValue* argv) {
    SBC_144178();
    return gScriptEmpty;
}

ScriptValue Builtin1312D0(int argc, ScriptValue* argv) {
    return IntValue(SBC_1441B0());
}

ScriptValue Builtin131310(int argc, ScriptValue* argv) {
    SBC_1441CC();
    return gScriptEmpty;
}

ScriptValue Builtin131348(int argc, ScriptValue* argv) {
    SBC_144244();
    return gScriptEmpty;
}

ScriptValue Builtin131380(int argc, ScriptValue* argv) {
    SBC_14427C();
    return gScriptEmpty;
}

ScriptValue Builtin1313B8(int argc, ScriptValue* argv) {
    SBC_14429C();
    return gScriptEmpty;
}

ScriptValue Builtin1313F0(int argc, ScriptValue* argv) {
    SBC_1442D4();
    return gScriptEmpty;
}

ScriptValue Builtin131428(int argc, ScriptValue* argv) {
    SBC_14430C();
    return gScriptEmpty;
}

ScriptValue Builtin131460(int argc, ScriptValue* argv) {
    SBC_144344();
    return gScriptEmpty;
}

ScriptValue Builtin131498(int argc, ScriptValue* argv) {
    SBC_144390();
    return gScriptEmpty;
}

ScriptValue Builtin1314D0(int argc, ScriptValue* argv) {
    SBC_1443C0();
    return gScriptEmpty;
}

ScriptValue Builtin131508(int argc, ScriptValue* argv) {
    return IntValue(SBC_1443F0());
}

ScriptValue Builtin131548(int argc, ScriptValue* argv) {
    SBC_1443F8(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131588(int argc, ScriptValue* argv) {
    SBC_144430();
    return gScriptEmpty;
}

ScriptValue Builtin1315C0(int argc, ScriptValue* argv) {
    SBC_144454(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131600(int argc, ScriptValue* argv) {
    return IntValue(SBC_144474());
}

ScriptValue Builtin131640(int argc, ScriptValue* argv) {
    return IntValue(SBC_1444AC());
}

ScriptValue Builtin131680(int argc, ScriptValue* argv) {
    SBC_1444D0(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1316C0(int argc, ScriptValue* argv) {
    return IntValue(SBC_144484());
}

ScriptValue Builtin131700(int argc, ScriptValue* argv) {
    SBC_144494(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131740(int argc, ScriptValue* argv) {
    SBC_1444D4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131780(int argc, ScriptValue* argv) {
    return IntValue(SBC_144508());
}

ScriptValue Builtin1317C0(int argc, ScriptValue* argv) {
    return IntValue(SBC_14452C());
}

ScriptValue Builtin131800(int argc, ScriptValue* argv) {
    return IntValue(SBC_14453C());
}

ScriptValue Builtin131840(int argc, ScriptValue* argv) {
    return IntValue(SBC_144544());
}

ScriptValue Builtin131880(int argc, ScriptValue* argv) {
    SBC_144554(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin1318C0(int argc, ScriptValue* argv) {
    SBC_144574(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131900(int argc, ScriptValue* argv) {
    SBC_144594();
    return gScriptEmpty;
}

ScriptValue Builtin131938(int argc, ScriptValue* argv) {
    SBC_1445D4(argv[0].ToInt());
    return gScriptEmpty;
}

ScriptValue Builtin131978(int argc, ScriptValue* argv) {
    return PointerValue(SBC_1445D8(argv[0].ToInt()));
}

ScriptValue Builtin1319BC(int argc, ScriptValue* argv) {
    const char* text = SBC_144610(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin131A00(int argc, ScriptValue* argv) {
    const char* text = SBC_144660(argv[0].ToInt());
    return TextValue(text);
}

ScriptValue Builtin131A44(int argc, ScriptValue* argv) {
    const char* text = SBC_1446AC(argv[0].ToInt());
    return TextValue(text);
}
