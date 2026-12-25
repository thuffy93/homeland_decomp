// main.dol 0x8003A200-0x8003AC5C: TFHModelSubstance, the instance of a
// model: one TFHSubstNode per node of its module, plus helpers that apply a
// setting to all of its material substances (type 5). The live instances
// are kept in the renderer's list (Renderer), whose pool-list code is
// inlined here (see MenuList.h). The functions the RELs call keep their
// fn_ names; other names are guesses. The weak TFHSubstNode vtable and
// inline virtuals kept in main.dol are this TU's copies.
#include "game/main/TFHSubstNode.h"

// The renderer's list of live model instances (Renderer's .bss).
class TFHModelList {
public:
    typedef TFHModelSubstance* T;
    enum { N = 1000 };
    struct Node {
        /* 0x0 */ Node* mNext;
        /* 0x4 */ s8 mUsed;
        /* 0x8 */ T mValue;
    };

    struct Iterator {
        Iterator() : mList(0), mNode(0) {}
        Iterator(TFHModelList* list, Node* node) : mList(list), mNode(node) {}
        Iterator& operator=(const Iterator& o) {
            mList = o.mList;
            mNode = o.mNode;
            return *this;
        }

        T& operator*() {
            if (!mNode) {
                while (true) {
                }
            }
            return mNode->mValue;
        }
        void operator++() {
            if (mNode) {
                mNode = mNode->mNext;
            }
        }
        bool IsEnd() const { return mNode == 0; }

        /* 0x0 */ TFHModelList* mList;
        /* 0x4 */ Node* mNode;
    };

    Iterator Begin() { return Iterator(this, mHead); }

    Iterator Find(const T& value) {
        for (Iterator it = Begin(); !it.IsEnd(); ++it) {
            if (*it == value) {
                return it;
            }
        }
        return Iterator();
    }

    bool Erase(Iterator it) {
        if (!it.mList) {
            return false;
        }
        Node** p = &mHead;
        while (*p) {
            if (*p == it.mNode) {
                *p = it.mNode->mNext;
                if (it.mNode) {
                    it.mNode->mUsed = 0;
                    it.mNode->mNext = 0;
                }
                return true;
            }
            p = &(*p)->mNext;
        }
        return false;
    }

    bool Remove(const T& value) { return Erase(Find(value)); }

    /* 0x0 */ Node* mHead;
    /* 0x4 */ Node mNodes[N];
};

extern TFHModelList gDrawnModels;

// A three-word argument block for CallQueuedNodes (Renderer).
struct TFHRenderArgs {
    u32 mThisDelta;
    u32 mVtableEntry;
    u32 mVtableOffset;
};

static TFHRenderArgs sRenderArgs = {0, 0x20, 0};

extern "C" {
void QueueVisibleNodeUpdate(TFHSubstNode* node, int arg);
void QueueNodeUpdate(TFHSubstNode* node, int arg);
void CallQueuedNodes(TFHRenderArgs* args);

int InitModelSubstance(TFHModelSubstance* m, TFHModule* module, u32* heap);
void DestroySubstanceNodes(TFHModelSubstance* m);
}

// The original's functions here were C++ ones, after each of which mwcc
// emits the inline virtuals it has called so far (the weak TFHSubstNode
// methods); the RELs call these by their fn_ names, so they are extern "C"
// and an unused inline C++ function after each does the same.
#define FLUSH_INLINES(n) static inline void FlushInlines##n() {}

TFHModelSubstance::TFHModelSubstance(TFHModule* module, u32* heap)
    : mModule(0), mNodes(0), mOwnsBlock(0), mForceTranslucent(0), mLightMask(1), mShadowJoint(-1), mShadowSize(0.0f), mShadowAlpha(1.0f) {
    if (InitModelSubstance(this, module, heap) < 0) {
        DestroySubstanceNodes(this);
    }
}

TFHModelSubstance::~TFHModelSubstance() {
    gDrawnModels.Remove(this);
    DestroySubstanceNodes(this);
}

// The blend mode all the materials share (9 if they differ or there are
// none).
extern "C" int SharedMaterialBlendMode(TFHModelSubstance* m) {
    TFHSubstNode** nodes = m->mNodes;
    int mode = 9;
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        TFHSubstNode* node = nodes[i];
        if (node->mType == 5) {
            int v = ((TFHSubstNodeMaterial*)node)->mNode->mBlendMode;
            if (mode == 9) {
                mode = v;
            } else if (mode != v) {
                return 9;
            }
        }
    }
    return mode;
}

extern "C" void SetSubstanceVariant(TFHModelSubstance* m, u32 variant) {
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        TFHSubstNode* node = m->mNodes[i];
        if (node->mType == 5) {
            ((TFHSubstNodeMaterial*)node)->mVariant = variant;
        }
    }
}

extern "C" void UpdateSubstanceNodes(TFHModelSubstance* m) {
    if (m->mNodes) {
        QueueNodeUpdate(m->mNodes[0], 0);
        TFHRenderArgs args = sRenderArgs;
        CallQueuedNodes(&args);
    }
}

extern "C" void QueueVisibleSubstanceUpdate(TFHModelSubstance* m) {
    if (m->mNodes) {
        QueueVisibleNodeUpdate(m->mNodes[0], 0);
    }
}

// Binds the nodes (id, index) of the model to target.
extern "C" void BindSubstanceNodes(TFHModelSubstance* m, u32 id, u32 index, TFHSubstNode* target) {
    if (m->mModule) {
        TFHSubstLink link;
        link.mId = id;
        link.mIndex = index;
        link.mTarget = target;
        for (u32 i = 0; i < m->mCount; i++) {
            m->mNodes[i]->Vfunc18(&link);
        }
    }
}
FLUSH_INLINES(1)

// Resolves the model's references to nodes of other (by its module's id if
// id is 0xFFFFFFFF).
extern "C" void ResolveSubstanceRefs(TFHModelSubstance* m, TFHModelSubstance* other, u32 id) {
    if (m->mModule) {
        if (!other) {
            while (true) {}
        }
        if (id == 0xFFFFFFFF) {
            id = other->mModule->mId;
        }
        for (u32 i = 0; i < m->mCount; i++) {
            m->mNodes[i]->Vfunc1C(other, id);
        }
    }
}
FLUSH_INLINES(2)

extern "C" int InitModelSubstance(TFHModelSubstance* m, TFHModule* module, u32* heap) {
    u32 i;
    if (!module) {
        while (true) {}
    }
    m->mModule = module;
    u32 transforms = 0;
    u32 skipped = 0;
    for (i = 0; i < m->mModule->mCount; i++) {
        switch (m->mModule->mNodes[i]->mType) {
        case 7:
            skipped++;
            break;
        case 0:
            transforms++;
            break;
        }
    }
    if (transforms == 0) {
        return -1;
    }
    m->mCount = m->mModule->mCount - skipped;
    m->mNodes = (TFHSubstNode**)*heap;
    *heap += (m->mCount * sizeof(TFHSubstNode*) + 3) & ~3;
    for (i = 0; i < m->mCount; i++) {
        m->mNodes[i] = (TFHSubstNode*)m->mModule->mNodes[i]->CreateInstance(heap, m);
        if (!m->mNodes[i]) {
            return -1;
        }
    }
    for (i = 0; i < m->mCount; i++) {
        m->mNodes[i]->Vfunc14(m);
    }
    TFHSubstNodeTransform* root = m->mNodes ? (TFHSubstNodeTransform*)m->mNodes[0] : 0;
    root->SetLayer(root->mLayer);
    return 0;
}
FLUSH_INLINES(3)

extern "C" void DestroySubstanceNodes(TFHModelSubstance* m) {
    if (m->mModule) {
        if (m->mNodes) {
            for (u32 i = 0; i < m->mCount; i++) {
                if (m->mNodes[i]) {
                    m->mNodes[i]->~TFHSubstNode();
                }
            }
            m->mNodes = 0;
        }
        m->mModule = 0;
    }
}
FLUSH_INLINES(4)

extern "C" void SetSubstanceColorMode(TFHModelSubstance* m, int mode) {
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        TFHSubstNode* node = m->mNodes[i];
        if (node->mType == 5) {
            ((TFHSubstNodeMaterial*)node)->mColorMode = mode;
            ((TFHSubstNodeMaterial*)node)->mPass = 4;
        }
    }
}

// Tints the materials.
extern "C" void TintSubstanceMaterials(TFHModelSubstance* m, TFHColor color) {
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        TFHSubstNode* node = m->mNodes[i];
        if (node->mType == 5) {
            ((TFHSubstNodeMaterial*)node)->mColor.r = color.r;
            ((TFHSubstNodeMaterial*)node)->mColor.g = color.g;
            ((TFHSubstNodeMaterial*)node)->mColor.b = color.b;
            ((TFHSubstNodeMaterial*)node)->mColor.a = color.a;
            ((TFHSubstNodeMaterial*)node)->mPass = 4;
        }
    }
}

extern "C" void SetSubstanceLayerImage(TFHModelSubstance* m, u32 value) {
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        TFHSubstNode* node = m->mNodes[i];
        if (node->mType == 5) {
            ((TFHSubstNodeMaterial*)node)->Vfunc30(value);
        }
    }
}

// The world matrix of transform node index.
extern "C" void SubstanceNodeWorldMatrix(const TFHModelSubstance* m, int index, MtxPtr out) {
    TFHSubstNode* node = m->mNodes[index];
    if (node->mType != 0) {
        while (true) {}
    }
    ((TFHSubstNodeTransform*)node)->CalcWorldMatrix(out);
}

extern "C" void SetSubstanceEnvMap(TFHModelSubstance* m, u8 envMap) {
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        TFHSubstNode* node = m->mNodes[i];
        if (node->mType == 5) {
            ((TFHSubstNodeMaterial*)node)->mEnvMap = envMap;
        }
    }
}

// The first node of the given type.
extern "C" TFHSubstNode* FindSubstanceNode(TFHModelSubstance* m, int type) {
    for (u32 i = 0; i < m->mModule->mCount; i++) {
        if (type == m->mNodes[i]->mType) {
            return m->mNodes[i];
        }
    }
    return 0;
}

// The heap size of an instance of module.
extern "C" void AddSubstanceHeapSize(u32* size, TFHModule* module) {
    if (!module) {
        while (true) {}
    }
    u32 skipped = 0;
    for (u32 i = 0; i < module->mCount; i++) {
        switch (module->mNodes[i]->mType) {
        case 7:
            skipped++;
            break;
        }
    }
    u32 count = module->mCount - skipped;
    *size += (count * sizeof(TFHSubstNode*) + 3) & ~3;
    for (u32 i = 0; i < count; i++) {
        module->mNodes[i]->CalcInstanceSize(size);
    }
}
