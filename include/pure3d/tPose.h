#ifndef PURE3D_TPOSE_H
#define PURE3D_TPOSE_H

// pure3d tSkeleton (joint hierarchy with rest pose) and tPose (one evaluated set of joint matrices
// for a skeleton). tPose TU: .text 0x8017159C-0x8017198C (provisional unit pure3d/tPose.cpp, first
// five functions), .data 0x80254248-0x80254270 (RTTI, vtable 0x80254260). The tSkeleton code is
// in another TU (tSkeletonLoader, not decompiled yet); only the layout used by tPose, tPolySkin
// and the pose animations is declared here.
#include "pure3d/tEntity.h"
#include "radmath/radmath.hpp"

// size >= 0x18
class tSkeleton : public tEntity {
public:
    // size 0xF0
    struct Joint {
        tUID uid;                        // 0x0
        int parent;                      // 0x8 index of the parent joint
        int unkC;                        // 0xC
        rmt::Matrix restPose;            // 0x10 relative to the parent
        rmt::Matrix worldMatrix;         // 0x50 rest pose in object space
        rmt::Matrix inverseWorldMatrix;  // 0x90
        int mirrorJoint;                 // 0xD0 -1 = mirrors itself
        rmt::Vector mirrorScale;         // 0xD4 one axis is -1
        rmt::Vector mirrorOffset;        // 0xE0
        bool fixedTranslation;           // 0xEC translation always from the rest pose
    };

    int GetNumJoints() { return m_numJoints; }
    Joint* GetJoint(int i) { return &m_joints[i]; }

    int m_numJoints; // 0x10
    Joint* m_joints; // 0x14
};

// vtable 0x80254260 { dtor }. size 0x18
class tPose : public tRefCounted {
public:
    // size 0x90
    struct Joint {
        Joint();
        rmt::Matrix objectMatrix;  // 0x0 relative to the parent
        rmt::Matrix worldMatrix;   // 0x40 object space (after Evaluate)
        Joint* parent;             // 0x80
        unsigned char m_pad84[0xC]; // 0x84
    };

    tPose(tSkeleton* skeleton); // 0x8017159C
    virtual ~tPose();           // 0x8017164C
    Joint* FindJoint(tUID uid); // 0x801716D4
    void Evaluate(const rmt::Matrix* world = 0); // 0x80171734
    void ResetToRestPose();     // 0x8017185C

    tSkeleton* GetSkeleton() { return m_skeleton; }
    int GetNumJoints() { return m_numJoints; }
    Joint* GetJoint(int i) { return &m_joints[i]; }

    int m_numJoints;       // 0x8
    tSkeleton* m_skeleton; // 0xC (ref-counted)
    Joint* m_joints;       // 0x10
    bool m_evaluated;      // 0x14 world matrices up to date
};

#endif
