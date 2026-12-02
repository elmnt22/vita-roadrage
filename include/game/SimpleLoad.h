#ifndef GAME_SIMPLELOAD_H
#define GAME_SIMPLELOAD_H

#include "game/Task.h"
#include "game/DBLoader.h"

// TODO(header): IRadCementLibrary (radcore)
#ifndef RAD_CEMENT_LIBRARY_TODO
#define RAD_CEMENT_LIBRARY_TODO
class IRadCementLibrary {
public:
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void vf0x10() = 0;
    virtual void vf0x14() = 0;
    virtual void vf0x18() = 0;
    virtual void vf0x1c() = 0;
    virtual void vf0x20() = 0;
    virtual void WaitForCompletion() = 0; // 0x24
};
#endif

// TODO(header): tFile (pure3d, size 0x74)
// (constructed by fn_801482F0(this, name, sync))
class tFile {
public:
    tFile(const char* name, bool sync);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void Release(); // 0x58
    unsigned char m_pad4[0x70]; // 0x4
};

// TODO(header): tFileHandler (pure3d); the three accessors are the weak inlines at
// 0x8000E47C/0x8000E484/0x8000E48C (tImageHandler).
class tFileHandler {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void SetFormat(int format) = 0;  // 0x2C
    virtual int GetFormat() = 0;             // 0x30
    virtual void SetFlag(bool flag) = 0;     // 0x34
};

// TODO(header): tInventory (pure3d); methods are called through extern "C" fn_ names (see
// SimpleLoad.cpp)
class tInventory;

// TODO(header): tLoadManager (pure3d)
class tLoadManager {
public:
    class AsyncDone {
    public:
        virtual void Done() = 0;
    };
};

// TODO(header): object at tContext+0xEC
class tContextUnkEC {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void fn_0x17C() = 0;
};

// TODO(header): tContext (pure3d)
class tContext {
public:
    tInventory* m_inventory;       // 0x0
    tLoadManager* m_loadManager;   // 0x4
    unsigned char m_pad8[0xE4];    // 0x8
    tContextUnkEC* m_unkEC;        // 0xEC
};
extern "C" tContext** fn_801402F0();

// TODO(header): tScriptLoader / tDriverScriptLoader (pure3d / game)
class tScriptLoader {
public:
    tScriptLoader();                                  // fn_800BC160
    virtual ~tScriptLoader();                         // fn_800BC1A8
    // fn_800BC2B4(this, file, inventory) loads a script
    unsigned char m_pad4[0xC];
};
class tDriverScriptLoader : public tScriptLoader {
public:
    tDriverScriptLoader() {}
    virtual ~tDriverScriptLoader() {}
};

// TODO(header): sequence file object loaded by SequenceLoader (size 0x18)
class tSequenceFile {
public:
    tSequenceFile();
    // constructed by fn_80174EF0(this); fn_80174FE4(this, file, inventory) loads it and
    // fn_8015A4C0(this) releases it.
    void AddRef() { m_refCount++; }
    void* m_vtable;   // 0x0
    int m_refCount;   // 0x4
    unsigned char m_pad8[0x10];
};

// size 1: loads the .seq files
class SequenceLoader {
public:
    SequenceLoader();
    bool Load(const char* name);
};

// size 0x34
class SimpleLoad : public Task, public tLoadManager::AsyncDone {
public:
    SimpleLoad();
    virtual ~SimpleLoad();
    void fn_8000C6A0();
    virtual void OnUpdate(FlowServer* server, int id, unsigned int elapsedMs, unsigned int y, unsigned int state, int userData) {}
    virtual void OnUpdate2(FlowServer* server, int id, unsigned int x, unsigned int y, unsigned int a, unsigned int b, int userData) {}
    virtual void OnEnter(FlowServer* server, int id, unsigned int oldState, unsigned int newState, int userData);
    virtual bool OnInput(FlowServer* server, int id, unsigned int newState, unsigned int oldState, int userData);
    virtual void Done();
    virtual void OnLeave(FlowServer* server, int id, unsigned int newState, unsigned int oldState, int userData);
    virtual const char* GetName() { return "Simple Load Task"; }

    void PushSection(const char* name);
    void PopSection();
    void LoadCharacters();
    void LoadFile(const char* name);
    void LoadFileAsync(const char* name, const char* section);

    SequenceLoader* m_sequenceLoader;  // 0x8
    IRadCementLibrary* m_libs[6];      // 0xC
    IRadCementLibrary* m_levelLib;     // 0x24
    int m_unk28;                       // 0x28
    int m_state;                       // 0x2C
    int m_waiting;                     // 0x30
};

#endif
