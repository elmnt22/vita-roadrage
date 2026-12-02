#ifndef RADCORE_IREFCOUNT_H
#define RADCORE_IREFCOUNT_H

// radcore IRefCount: the reference-counted interface at the root of the radcore objects.
// vtable { AddRef (0x8), Release (0xC) }.
//
// Older TODO(header) copies are still guarded by TODO_HEADER_RADCORE_REF (game/CUserController.h,
// game/CUserInputButton.h; together with ref<T>) and TODO_HEADER_IREFCOUNT_FERM (scrooby); this
// header skips its definition when one of those came first, and sets TODO_HEADER_IREFCOUNT_FERM so
// the scrooby copies are skipped after it.
#if !defined(RADCORE_IREFCOUNT_DEFINED) && !defined(TODO_HEADER_RADCORE_REF) && \
    !defined(TODO_HEADER_IREFCOUNT_FERM)
#define RADCORE_IREFCOUNT_DEFINED
#define TODO_HEADER_IREFCOUNT_FERM
class IRefCount {
public:
    virtual void AddRef() = 0;  // 0x8
    virtual void Release() = 0; // 0xC
};
#endif

#endif
