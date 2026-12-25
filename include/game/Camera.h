#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "types.h"
#include "game/common.h"
#include "game/CameraOfs.h"

class CCreature;


// The camera's state: its mode, field of view, distance and pitch, the eye
// and the target (CameraFollow has the current and a saved one; copied member
// by member, as the Vec3s have constructors).
struct CameraState {
    /* 0x00 */ u8 mMode; // 2 = scripted (placeholder)
    /* 0x04 */ f32 mFov; // degrees
    /* 0x08 */ f32 mDistance;
    /* 0x0C */ f32 mPitch;
    /* 0x10 */ Vec3 mFocus; // the eye
    /* 0x1C */ Vec3 mTarget;
    /* 0x28 */ u8 mHeld;
};

// A value moving to a target over some frames (copied as a block).
struct CameraTween {
    /* 0x0 */ f32 mTarget;
    /* 0x4 */ f32 mStep;
    /* 0x8 */ s16 mFrames;
    /* 0xA */ s16 mTotal;
    /* 0xC */ int mEase;
};

// The roll's tween and whether the camera spins.
struct CameraRollTween {
    /* 0x00 */ CameraTween mTween;
    /* 0x10 */ u8 mSpinning;
};

// The part of the camera that follows the local player (gCamera+0x110 in
// client, +0xCC in alone; CameraFollow.cpp). Placeholder names.
struct CameraFollow {
    void Hold();    // fn_3_17C70: stop following
    void Release(); // fn_3_17A30: follow again
    void MoveTo(const Vec3* pos, int frames, int a);              // fn_3_17DC4
    void Follow(CCreature* creature, const Vec3* focus, int a, int b); // fn_3_17EE4
    void Track(CCreature* creature, int a, int b);                // fn_3_18000
    void SetDistance(f32 distance, int frames, int a);            // fn_3_180A0
    void SetPitch(f32 pitch, int frames, int a);                  // fn_3_18130
    void SetRoll(f32 roll, int frames, int a);                    // fn_3_181A8
    void ResetDistance();                                         // fn_3_18364 (placeholder)
    bool ShakeAt(const Vec2* pos, f32 radius); // fn_3_17D68 (placeholder)
    void Reset();                                                 // fn_3_183F4

    CameraFollow();  // fn_3_172C4
    ~CameraFollow(); // fn_3_172F0

    /* 0x00 */ struct ModelSkeleton* mModel;    // the camera model
    /* 0x04 */ struct ModelSkeleton* mOverride; // a model's camera in use instead
    /* 0x08 */ CameraState mCur;   // the camera's state
    /* 0x34 */ CameraState mSaved; // saved while scripted (its distance and pitch are the defaults)
    /* 0x60 */ u8 m60;
    // Tweens: the target, the distance, the pitch and the roll.
    /* 0x64 */ Vec3 mMoveTo;
    /* 0x70 */ Vec3 mMoveFrom;
    /* 0x7C */ Vec3 mMoveStep;
    /* 0x88 */ s16 mMoveFrames;
    /* 0x8A */ s16 mMoveTotal;
    /* 0x8C */ int mMoveEase;
    /* 0x90 */ u8 m90;
    /* 0x94 */ CameraTween mDistTween;
    /* 0xA4 */ u8 mZoomed;
    /* 0xA8 */ f32 mZoomDistance;
    /* 0xAC */ CameraTween mPitchTween;
    /* 0xBC */ CameraRollTween mRollTween;
    /* 0xD0 */ u8 mShaking;
    /* 0xD4 */ f32 mShake;
    /* 0xD8 */ Vec3 mFollowPos; // the followed point, less mHeight
    /* 0xE4 */ f32 mRoll;
    /* 0xE8 */ f32 mHeight;
#ifndef MODULE_SERVER
    /* 0xEC */ CCreature* mFollowed; // (the server's CameraFollow ends at 0xEC)
#endif
};

// An object of the zone map (0x3C bytes; LoadFile3).
struct FieldObject {
    /* 0x00 */ u32 mModelId;  // 0xFFFFFFFF: none
    /* 0x04 */ u32 mAnimId;   // 0xFFFFFFFF: none
    /* 0x08 */ class TFHModelSubstance* mModel;
    /* 0x0C */ void* mAnim;
    /* 0x10 */ u32 mFlags; // 0x10: no walls
    /* 0x14 */ f32 mAnimTime;

    u8 HasWalls() const {
        return ((mFlags >> 4) & 1) ^ 1;
    }
    /* 0x18 */ Vec3 mPos;
    /* 0x24 */ Vec3 mRot;
    /* 0x30 */ Vec3 mScale;
};

// A cell of the ground mesh (0x1C bytes): its bounds on x/z, its triangles
// (three vertex indices each) and their attributes.
struct FieldCell {
    /* 0x00 */ f32 mMinX;
    /* 0x04 */ f32 mMinZ;
    /* 0x08 */ f32 mMaxX;
    /* 0x0C */ f32 mMaxZ;
    /* 0x10 */ u16 mTriCount;
    /* 0x14 */ u16* mTris;
    /* 0x18 */ u8* mAttrs;
};

// A wall of the zone map (0x20 bytes): an object's triangles on the x/z
// plane, with their bounds.
struct FieldWall {
    /* 0x00 */ u16 mObject;
    /* 0x02 */ u16 mTriCount;
    /* 0x04 */ u16 mVertCount;
    /* 0x08 */ Vec2* mVerts;
    /* 0x0C */ u16* mTris;
    /* 0x10 */ f32 mMinX;
    /* 0x14 */ f32 mMinZ;
    /* 0x18 */ f32 mMaxX;
    /* 0x1C */ f32 mMaxZ;
};

// The route data (file 6): points, markers, areas and positions, and the
// links between them. Placeholder names.
struct RouteMarker {
    /* 0x00 */ f32 mFromX;
    /* 0x04 */ f32 mFromY;
    /* 0x08 */ f32 mToX;
    /* 0x0C */ f32 mToY;
    /* 0x10 */ s8 mTwoWay;
};

struct RouteArea {
    /* 0x00 */ u16 mVertCount;
    /* 0x02 */ u16 mTriCount;
    /* 0x04 */ Vec2* mVerts;
    /* 0x08 */ u16* mTris;
};

struct RouteNode {
    /* 0x00 */ u8 mUsed;
    /* 0x04 */ u32 mKind;
};

// The zone map (the loader of a zone's files; SerLoader.cpp): its objects,
// the camera that follows the player, the ground mesh and the walls.
// Returned by Camera::GetField (fn_3_BBC0); the host's SZone has one at
// +0xC4. The server has no mF8, so its fields from mModels on are 4 bytes
// lower. Placeholder names.
// The wall count and the bytes allocated for them, copied as a pair.
struct CameraWallInfo {
    /* 0x0 */ u32 mWallCount;
    /* 0x4 */ u32 mWallSize;
};

// The route data (file 6). Copied as one block, so its own struct.
struct CameraRoute {
    /* 0x00 */ u16 mPointCount;
    /* 0x02 */ u16 mMarkerCount;
    /* 0x04 */ u16 mAreaCount;
    /* 0x06 */ u16 mSpotCount;
    /* 0x08 */ u16 mLinkCount;
    /* 0x0C */ Vec2* mPoints;
    /* 0x10 */ RouteMarker* mMarkers;
    /* 0x14 */ RouteArea* mAreas;
    /* 0x18 */ Vec3* mSpots;
    /* 0x1C */ u16* mLinks;     // three each
    /* 0x20 */ u16* mLinkOf;    // per node: its link (0xFFFF: none)
    /* 0x24 */ RouteNode* mNodes; // the points, markers, areas and spots
    /* 0x28 */ u32 mRouteSize;  // the bytes allocated
};

#define HANG_CF() while (true) {}
struct CameraField {
    CameraField();
    ~CameraField();
    void Release();
    void LoadFile3(class SerLoader* loader, int heap);
    void LoadObjects(class SerLoader* loader, int heap); // the client's file 3
    void LoadFile4(class SerLoader* loader, int heap);
    void LoadFile5(class SerLoader* loader, int heap);
    void LoadFile6(class SerLoader* loader, int heap);

    f32 GroundY(const Vec3* pos, f32 fallback);         // fn_3_14148
    bool HasGround(const Vec3* pos);                      // fn_3_141B4
    u8 IsBlocked(const Vec2* from, const Vec2* to);     // fn_3_16C9C: line of sight blocked (placeholder)

    // The object count and the camera (destroyed as one member).
    struct Head {
        u32 mObjectCount;
        CameraFollow mFollow;
#ifndef MODULE_SERVER
        u32 mF8;
#else
        u32 mF0; // (the server's CameraFollow is 0xEC bytes)
        class TFHModelSubstance* mModels[4]; // the server's Head copy covers these
        u32 m104;
#endif
    };

    FieldObject* GetObject(u16 i) const {
        if (mObjects == 0) {
            HANG_CF();
        }
        if (i >= mHead.mObjectCount) {
            HANG_CF();
        }
        return &mObjects[i];
    }

    /* 0x000 */ u8 mLoaded;
    /* 0x004 */ Head mHead;
#ifndef MODULE_SERVER
    /* 0x0FC */ class TFHModelSubstance* mModels[4]; // the server's are in mHead
    /* 0x10C */ u32 m10C;
#define CF_MODELS mModels
#define CF_M10C m10C
#else
#define CF_MODELS mHead.mModels
#define CF_M10C mHead.m104
#endif
    /* 0x110 */ FieldObject* mObjects;
    // The ground mesh (file 4).
    /* 0x114 */ u16 mVertCount;
    /* 0x118 */ Vec3* mVerts;
    /* 0x11C */ u16 mEdgeCount; // the mesh's outer edges (two vertices each)
    /* 0x120 */ u16* mEdges;
    /* 0x124 */ u32 mCellCount;
    /* 0x128 */ FieldCell* mCells;
    /* 0x12C */ f32 mMinX; // the cells' bounds
    /* 0x130 */ f32 mMinZ;
    /* 0x134 */ f32 mMaxX;
    /* 0x138 */ f32 mMaxZ;
    /* 0x13C */ u32 mMeshSize; // the bytes allocated
    /* 0x140 */ CameraWallInfo mWallInfo;
    /* 0x148 */ FieldWall* mWalls;
    // The route data (file 6).
    /* 0x14C */ CameraRoute mRoute;
};

// The game camera (gCamera). Placeholder names.
struct Camera {
    CameraField* GetField(); // fn_3_BBC0

#ifdef MODULE_ALONE
    /* 0x000 */ u8 unk0[0xCC];
#else
    /* 0x000 */ u8 unk0[0x110];
#endif
    CameraFollow mFollow;
    // The field header's colour (+0x200, alone +0x1BC; CameraField's mHead.mF8).
    // More of the field follows.
    Color mFieldColor;
};

extern Camera gCamera;

#endif
