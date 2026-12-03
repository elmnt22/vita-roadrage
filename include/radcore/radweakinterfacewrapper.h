#ifndef RADCORE_RADWEAKINTERFACEWRAPPER_H
#define RADCORE_RADWEAKINTERFACEWRAPPER_H

// radcore radWeakInterfaceWrapper: a ref-counted holder for a non-ref-counted (weak) interface
// pointer.

#include "game/duckInfo.h" // TODO(header): radObject, radRefCount, radMemoryAllocator (radobject.hpp)
#include "radcore/IRefCount.h"

class IRadWeakInterfaceWrapper : public IRefCount {
public:
    virtual void SetWeakInterface(void* weakInterface) = 0; // 0x10
    virtual void* GetWeakInterface() = 0;                   // 0x14
};

class radWeakInterfaceWrapper : public IRadWeakInterfaceWrapper, public radRefCount {
public:
    radWeakInterfaceWrapper();
    virtual ~radWeakInterfaceWrapper();

    virtual void AddRef();
    virtual void Release();
    virtual void SetWeakInterface(void* weakInterface);
    virtual void* GetWeakInterface();

    void* m_pWeakInterface; // 0x10
};

void radWeakInterfaceWrapperCreate(IRadWeakInterfaceWrapper** wrapper, radMemoryAllocator allocator);

#endif
