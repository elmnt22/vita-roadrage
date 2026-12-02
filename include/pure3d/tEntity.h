#ifndef PURE3D_TENTITY_H
#define PURE3D_TENTITY_H

// pure3d tEntity: ctor 0x80146E40, dtor 0x80146E88, SetName 0x80146EEC. vtable { dtor }; size 0x10.
// The UID (tUID) is two words: a u64 member would make every derived class 8-byte aligned and
// add tail padding (tWorldObjectPrimaryCollisionSound::m_unk1C would move from 0x1C to 0x20).
//
// Older TODO(header) copies (guard PURE3D_TENTITY_PE_TODO, in several game headers) still declare
// the UID as one u64; whichever comes first wins.
#include "pure3d/tRefCounted.h"

#if !defined(PURE3D_TENTITY_PE_TODO) && !defined(PURE3D_TCHUNKHANDLER_SGEO_TODO) && \
    !defined(PURE3D_TENTITY_UID2_TODO)
#define PURE3D_TENTITY_PE_TODO
#define PURE3D_TENTITY_UID2_TODO
class tEntity : public tRefCounted {
public:
    tEntity();
    virtual ~tEntity();

    unsigned int m_uid[2]; // 0x8 (tUID)
};
#endif

extern "C" void fn_80146EEC(tEntity* entity, const char* name); // tEntity::SetName

#endif
