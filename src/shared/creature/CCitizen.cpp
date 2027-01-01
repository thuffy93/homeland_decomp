// A townsperson (alone and client): an NPC with a name, either picked from
// the citizen name table or set later, shown over its head. Names are
// placeholders.
#include "game/CCreature.h"

extern "C" {
void CopyStringBounded(char* dst, const char* src, int size); // a bounded copy (main.dol)
char* strcpy(char* dst, const char* src);
}
extern const char* gCitizenNames[0x26C];

class CCitizen : public CCreature {
public:
    CCitizen(u16 id, int name, int a, int b, int c, s16 d, f32 e);
    virtual ~CCitizen();
    virtual const char* GetName();
    virtual u8 V80();
    virtual void VBC();
    virtual bool VD0() const;
    virtual void VDC();
    virtual void VE0() = 0;

    void SetName(const char* name);
    void SetNameFrom(const char* data);

    /* 0x3B8 */ char mName[0x15];
};

CCitizen::CCitizen(u16 id, int name, int a, int b, int c, s16 d, f32 e) : CCreature(id, 0x4040, name, a, b, c, d, 0) {
    mBaseSpeed = e;
    mModel = new AppearanceCNpc(this);
    InitModel(mModelId, 0);
    if (name == 0) {
        while (true) {
        }
    }
    if (name >= 0x26C) {
        while (true) {
        }
    }
    CopyStringBounded(mName, gCitizenNames[name], 0x15);
    mLabel.SetText(mName);
}

void CCitizen::VDC() {
    CCreature::VDC();
    UpdateModel();
}

void CCitizen::SetName(const char* name) {
    strcpy(mName, name);
    mLabel.SetText(name);
}

void CCitizen::VBC() {
    if (mModel) {
        delete mModel;
        mModel = 0;
    }
    mModel = new AppearanceCNpc(this);
    if (!mModel) {
        while (true) {
        }
    }
}

void CCitizen::SetNameFrom(const char* data) {
    SetName(data + 2);
}

CCitizen::~CCitizen() {}

const char* CCitizen::GetName() {
    return mName;
}

bool CCitizen::VD0() const {
    return 1;
}

u8 CCitizen::V80() {
    return 1;
}
