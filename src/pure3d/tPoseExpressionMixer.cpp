// UNIT-NOTE: the tPoseExpressionMixer TU: .text 0x80172EBC-0x801738F8 (ctor .. ComposePose, then the
// weak GetTarget 0x801738F0), .data 0x802546C8-0x80254870 (RTTI names, vtable 0x80254848),
// .sdata2 0x802ABA50-0x802ABA58.
#ifndef RMT_QUATERNION_TODO
#define RMT_QUATERNION_TODO
// TODO(header): radmath Quaternion (the real one has an empty inline ctor, emitted weak here)
namespace rmt {
class Quaternion {
public:
    Quaternion() {}
    float w, x, y, z;
};
} // namespace rmt
// end TODO(header)
#endif

#include "pure3d/tPoseExpressionMixer.h"
#include "pure3d/tPoseAnimation.h"
#include "pure3d/tPose.h"
#include "pure3d/tDrawablePose.h"
#include "pure3d/tEntityStore.h"
#include "pure3d/tContext.h"

// TODO(header): radmath (out-of-line code)
extern "C" void fn_801A2E08(rmt::Quaternion* q);                                  // identity
extern "C" void fn_801A2E24(rmt::Quaternion* q, const rmt::Quaternion* other);    // multiply
extern "C" void fn_801A3084(const rmt::Quaternion* q, rmt::Matrix* out);         // to rotation matrix
extern "C" void fn_801A3374(rmt::Quaternion* q, const rmt::Quaternion* ref);      // same hemisphere as ref
extern "C" void fn_801A3430(rmt::Quaternion* out, float t, const rmt::Quaternion* a,
                            const rmt::Quaternion* b);                            // slerp
// end TODO(header)

template <class T>
inline T* p3dFindUID(tUID uid) {
    return p3dContext()->GetInventory()->FindUID<T>(uid);
}

// 0x80172EBC
tPoseExpressionMixer::tPoseExpressionMixer() {
    m_target = 0;
    m_pose = 0;
    for (int i = 0; i < 2; i++) {
        m_counts[i] = 0;
        m_translations[i] = 0;
        m_rotations[i] = 0;
        m_weights[i] = 0;
    }
}

// NONMATCHING: this/flag register pair swapped (r30/r31) around the FreeSet loop (92.4%).
// 0x80172F24
tPoseExpressionMixer::~tPoseExpressionMixer() {
    if (m_target) {
        m_target->Release();
        m_target = 0;
    }
    if (m_pose) {
        m_pose->Release();
        m_pose = 0;
    }
    for (int i = 0; i < 2; i++) {
        FreeSet(i);
    }
}

// NONMATCHING: frame 0x58 vs 0x50 and minor regalloc (98.6%).
// 0x80173048
void tPoseExpressionMixer::SetTarget(tDrawable* target) {
    if (target) {
        target->AddRef();
    }
    if (m_target) {
        m_target->Release();
    }
    m_target = target;
    tPose* pose = ((tDrawablePose*)m_target)->GetPose();
    if (pose) {
        pose->AddRef();
    }
    if (m_pose) {
        m_pose->Release();
    }
    m_pose = pose;
    int numJoints = m_pose->GetNumJoints();
    for (int i = 0; i < 2; i++) {
        FreeSet(i);
        m_counts[i] = new int[numJoints];
        m_translations[i] = new rmt::Vector[numJoints];
        m_rotations[i] = new rmt::Quaternion[numJoints];
        m_weights[i] = new float[numJoints];
    }
    ClearAccumulators();
    m_upToDate = false;
}

// @rename 0x801731E8 __ct__Q23rmt10QuaternionFv

// 0x801731EC
bool tPoseExpressionMixer::ValidGroup(tExpressionGroup* group) {
    bool ok = true;
    int count = group->GetNumStages();
    for (int i = 0; i < count; i++) {
        tAnimation* stage = group->m_stages[i];
        if (dynamic_cast<tPoseAnimation*>(stage) == 0) {
            ok = false;
        }
    }
    return ok;
}

// NONMATCHING: r29/r30 swapped for this vs the ok flag (96.7%).
// 0x80173264
bool tPoseExpressionMixer::ValidTarget(tEntity* target) {
    bool ok = dynamic_cast<tDrawablePose*>(target) != 0;
    if (ok) {
        tDrawable* drawable = p3dFindUID<tDrawable>(m_group->GetTargetUID());
        if (drawable == 0) {
            return false;
        }
        tDrawablePose* targetDrawable = (tDrawablePose*)target;
        if (target == drawable) {
            return true;
        }
        tPose* targetPose = targetDrawable->GetPose();
        tPose* drawablePose = ((tDrawablePose*)drawable)->GetPose();
        if (targetPose->GetNumJoints() != drawablePose->GetNumJoints()) {
            return false;
        }
    }
    return ok;
}

// NONMATCHING: frame 0xb0 vs 0x98 (slerp/align temporaries live in different slots) (97.2%).
// 0x8017338C
void tPoseExpressionMixer::Apply() {
    if (m_upToDate) {
        return;
    }
    ResetPose();
    ClearAccumulators();
    for (int s = 0; s < m_group->m_numStages; s++) {
        int set = m_group->m_stageIndices[s];
        float frame = m_weights0[s];
        float weight = m_weights1[s];
        tPoseAnimation* anim = (tPoseAnimation*)m_group->m_stages[s];
        int* counts = m_counts[set];
        rmt::Vector* translations = m_translations[set];
        rmt::Quaternion* rotations = m_rotations[set];
        float* weights = m_weights[set];
        for (int j = 0; j < anim->GetNumJoints(); j++) {
            bool hasTranslation = anim->HasTranslation(j);
            bool hasRotation = anim->HasRotation(j);
            if (hasTranslation || hasRotation) {
                weights[j] += weight;
                if (hasTranslation) {
                    rmt::Vector t;
                    anim->GetTranslation(j, frame, &t);
                    t.Scale(weight);
                    translations[j].Add(t);
                }
                if (hasRotation) {
                    rmt::Quaternion q;
                    anim->GetQuaternion(j, frame, &q);
                    if (counts[j] > 0) {
                        float total = weights[j];
                        if (total == 0.0f) {
                            total = 1.0f;
                        }
                        fn_801A3374(&q, &rotations[j]);
                        rmt::Quaternion prev = rotations[j];
                        fn_801A3430(&rotations[j], weight / total, &prev, &q);
                    } else {
                        rotations[j] = q;
                    }
                }
                counts[j]++;
            }
        }
    }
    ComposePose();
    m_upToDate = true;
}

// 0x80173634
void tPoseExpressionMixer::ResetPose() {
    if (m_pose) {
        m_pose->ResetToRestPose();
    }
}

// NONMATCHING: one register swap in the accumulator loop (99.6%).
// 0x80173660
void tPoseExpressionMixer::ClearAccumulators() {
    for (int j = 0; j < m_pose->GetNumJoints(); j++) {
        for (int i = 0; i < 2; i++) {
            m_counts[i][j] = 0;
            m_weights[i][j] = 0.0f;
            m_translations[i][j].Set(0.0f, 0.0f, 0.0f);
            fn_801A2E08(&m_rotations[i][j]);
        }
    }
}

// NONMATCHING: one register swap in the compose loop (99.5%).
// 0x80173714
void tPoseExpressionMixer::ComposePose() {
    rmt::Quaternion identity;
    fn_801A2E08(&identity);
    for (int j = 0; j < m_pose->GetNumJoints(); j++) {
        rmt::Vector translation(0.0f, 0.0f, 0.0f);
        rmt::Quaternion rotation;
        fn_801A2E08(&rotation);
        for (int i = 0; i < 2; i++) {
            if (m_counts[i][j] != 0) {
                float total = m_weights[i][j];
                if (total == 0.0f) {
                    total = 1.0f;
                }
                float scale = 1.0f / total;
                m_translations[i][j].Scale(scale);
                translation.Add(m_translations[i][j]);
                fn_801A2E24(&rotation, &m_rotations[i][j]);
            }
        }
        rmt::Matrix* m = &m_pose->GetJoint(j)->objectMatrix;
        if (rotation.x != identity.x || rotation.y != identity.y || rotation.z != identity.z ||
            rotation.w != identity.w) {
            fn_801A3084(&rotation, m);
        }
        if (translation.x != 0.0f || translation.y != 0.0f || translation.z != 0.0f) {
            m->FillTranslate(translation);
        }
    }
    m_pose->m_evaluated = false;
}

// @rename 0x801738F0 GetTarget__20tPoseExpressionMixerFv
