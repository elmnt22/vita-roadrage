// UNIT-NOTE: the pure3d load manager TU: .text 0x80151BF0-0x80153368, .ctors 0x801FC554,
// .data 0x8024F428-0x8024F660, .sdata 0x802A5A28-0x802A5AB8, .bss 0x8029B888, .sbss 0x802A9930.

// TODO(header): tPlatform's thread / yield members (the stand-in in pure3d/tEntityStore.h only
// has Get; pure3d/tPlatform.h cannot be included next to the new pure3d headers). Its tThread
// is tTask here.
#define PURE3D_TPLATFORM_GET_TODO
class tContext;
class tThread;
class tPlatform {
public:
    static tPlatform* Get();           // 0x801402F0
    void StartThread(tThread* thread); // 0x801402F8
    void StopThread(tThread* thread);  // 0x801403CC
    void Yield();                      // 0x80140468
    tContext* m_context;               // 0x0
};
// end TODO(header)

#include "pure3d/tLoadManager.h"
#include "pure3d/tChunkFile.h"

extern "C" char* strcpy(char* dst, const char* src);
extern "C" unsigned long strlen(const char* s);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int fn_800653D8(const char* a, const char* b); // stricmp
extern "C" void fn_801DA94C();                            // services the file system while waiting

// TODO(header): pure3d tEntityTable (TU pure3d/tFile.cpp, ctor 0x801472E4, size 0x30) and its
// iterators.
class tEntityTable : public tEntity {
public:
    tEntityTable(); // 0x801472E4
    unsigned char m_pad10[0x20];
};
extern "C" void fn_80147868(tEntityTable* table, tEntity* entity); // store
extern "C" void fn_80147414(tEntityTable* table);                  // remove all

struct tEntityTableIterator {
    unsigned char m_data[0x1C];
};
extern "C" void fn_80146FA4(tEntityTableIterator* it, tEntityTable* table);
extern "C" void fn_80146FD0(tEntityTableIterator* it, int flags);
extern "C" tEntity* fn_80147024(tEntityTableIterator* it, unsigned long long uid);
extern "C" tEntity* fn_80147128(tEntityTableIterator* it);

struct tEntityTableRawIterator {
    unsigned char m_data[0x8];
};
extern "C" void fn_801471C8(tEntityTableRawIterator* it, tEntityTable* table);
extern "C" void fn_801471E8(tEntityTableRawIterator* it, int flags);
extern "C" tEntity* fn_8014723C(tEntityTableRawIterator* it); // first
extern "C" tEntity* fn_80147264(tEntityTableRawIterator* it); // next
// end TODO(header)

// TODO(header): tInventory section selection (pure3d/tEntityStore.h, TU of 0x8014FD2C)
extern "C" unsigned long long fn_80150778(tInventory* inventory);       // current section UID
extern "C" int fn_801505F4(tInventory* inventory, unsigned long long uid); // select section
// end TODO(header)

// TODO(header): the p3d:: accessors (p3d::platform, p3d::context, p3d::inventory,
// p3d::loadManager). Each is an inline with a named local, which is what gives the callers their
// frame slots; the tPlatform-level variant (P3DContextViaPlatform) adds one more slot.
inline tPlatform* P3DPlatform() {
    tPlatform* p = tPlatform::Get();
    return p;
}
inline tContext* P3DContext() {
    tContext* c = tPlatform::Get()->m_context;
    return c;
}
inline tContext* P3DContextViaPlatform() {
    tContext* c = P3DPlatform()->m_context;
    return c;
}
inline tInventory* P3DInventory() {
    tInventory* i = P3DContext()->m_inventory;
    return i;
}
inline tInventory* P3DInventoryViaPlatform() {
    tInventory* i = P3DContextViaPlatform()->m_inventory;
    return i;
}
inline tLoadManager* P3DLoadManager() {
    tLoadManager* m = P3DContext()->m_loadManager;
    return m;
}
// end TODO(header)

// The store an asynchronous load fills before its entities move into the inventory.
class tBufferStore : public tEntityStore {
public:
    tBufferStore() {
        m_table = new tEntityTable;
        m_table->AddRef();
    }
    virtual ~tBufferStore();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid);
    virtual void Store(tEntity* entity);

    tEntityTable* m_table; // 0x8
};

// Progress callback: called with 1 before and 0 after a chunk handler runs.
void (*lbl_802A9930)(int begin, unsigned int chunkID);

// 0x80151BF0
tP3DFileHandler::tP3DFileHandler(int maxHandlers) {
    m_handlers = new tChunkHandler*[maxHandlers];
    m_maxHandlers = maxHandlers;
    m_numHandlers = 0;
    for (int i = 0; i < maxHandlers; i++) {
        m_handlers[i] = 0;
    }
    m_numExtensions = 1;
    strcpy(m_extensions[0], ".p3d");
}

// 0x80151D58
tP3DFileHandler::~tP3DFileHandler() {
    RemoveAllHandlers();
    delete[] m_handlers;
}

// 0x80151DE0
bool tP3DFileHandler::CheckExtension(const char* filename) {
    for (int i = 0; i < m_numExtensions; i++) {
        int len = strlen(filename);
        int extLen = strlen(m_extensions[i]);
        if (len >= extLen && fn_800653D8(m_extensions[i], &filename[len - extLen]) == 0) {
            return true;
        }
        if (len == extLen - 1) {
            const char* name = &filename[len - extLen + 1];
            if (strcmp(m_extensions[i] + 1, name) == 0) {
                return true;
            }
            if (fn_800653D8(m_extensions[i] + 1, name) == 0) {
                return true;
            }
        }
    }
    return false;
}

// 0x80151EC4
// NONMATCHING: the target frame is 8 bytes larger and this/store/handler/status/i use other callee-saved registers.
int tP3DFileHandler::Load(tFile* file, tEntityStore* store) {
    tChunkFile chunkFile(file);
    int status = 0;
    while (chunkFile.ChunksRemaining()) {
        chunkFile.BeginChunk();
        for (int i = 0; m_handlers[i] != 0; i++) {
            tChunkHandler* handler = m_handlers[i];
            if (handler->CheckChunkID(chunkFile.GetCurrentID())) {
                if (lbl_802A9930) {
                    lbl_802A9930(1, chunkFile.GetCurrentID());
                }
                int result = handler->Load(&chunkFile, store);
                if (lbl_802A9930) {
                    lbl_802A9930(0, chunkFile.GetCurrentID());
                }
                if (status == 1) {
                    status = result;
                }
                break;
            }
        }
        chunkFile.EndChunk();
    }
    return status;
}

// 0x80151FF8
tChunkHandler* tP3DFileHandler::AddHandler(tChunkHandler* handler) {
    handler->AddRef();
    for (int i = 0; i < m_numHandlers; i++) {
        if (m_handlers[i] == 0) {
            m_handlers[i] = handler;
            return handler;
        }
    }
    m_handlers[m_numHandlers++] = handler;
    return handler;
}

// 0x80152068
tChunkHandler* tP3DFileHandler::GetHandler(unsigned int chunkID) {
    for (int i = 0; i < m_numHandlers; i++) {
        if (m_handlers[i] && m_handlers[i]->CheckChunkID(chunkID)) {
            return m_handlers[i];
        }
    }
    return 0;
}

// 0x8015210C
void tP3DFileHandler::RemoveAllHandlers() {
    for (int i = 0; i < m_numHandlers; i++) {
        tChunkHandler*& handler = m_handlers[i];
        if (handler) {
            handler->Release();
            handler = 0;
        }
    }
}

inline tLoadManager::LoadTask::LoadTask(tLoadManager* manager) {
    m_tail = 0;
    m_head = 0;
    m_manager = manager;
    m_store = new tBufferStore;
    m_store->AddRef();
    m_quit = false;
    m_numDone = 0;
}

inline void tLoadManager::LoadTask::WaitIdle() {
    while (m_head != m_tail) {
        tPlatform::Get()->Yield();
        fn_801DA94C();
    }
}

// 0x80152174
// NONMATCHING: the tBufferStore temporary sits 4 bytes lower in the target frame.
tLoadManager::tLoadManager(int maxHandlers) {
    m_handlers = new tFileHandler*[maxHandlers];
    m_maxHandlers = maxHandlers;
    m_numHandlers = 0;
    m_lock = 0;
    for (int i = 0; i < maxHandlers; i++) {
        m_handlers[i] = 0;
    }
    m_defaultStore = 0;
    m_task = new LoadTask(this);
    m_task->AddRef();
    m_task->m_running = true;
    P3DPlatform()->StartThread((tThread*)m_task);
}

// 0x80152430
tLoadManager::~tLoadManager() {
    m_task->WaitIdle();
    m_task->m_quit = true;
    P3DPlatform()->Yield();
    tPlatform::Get()->StopThread((tThread*)m_task);
    m_task->Release();
    RemoveAllHandlers();
    delete[] m_handlers;
}

// 0x801524F8
void tLoadManager::SwitchTask() {
    if (m_lock) {
        m_lock->vf0C(true);
        m_lock->vf10(false);
    }
    P3DPlatform()->Yield();
    if (m_lock) {
        m_lock->vf0C(false);
        m_lock->vf10(true);
    }
}

// 0x80152598
int tLoadManager::Load(tFile* file, tEntityStore* store) {
    if (!m_task->IsIdle()) {
        m_task->WaitIdle();
    }
    return LoadNow(file, store);
}

// 0x80152624
int tLoadManager::LoadNow(tFile* file, tEntityStore* store) {
    if (!store) {
        store = m_defaultStore;
    }
    if (!file) {
        return 1;
    }
    file->AddRef();
    for (int i = 0; i < m_numHandlers; i++) {
        if (m_handlers[i] && m_handlers[i]->CheckExtension(file->m_name)) {
            int status = m_handlers[i]->Load(file, store);
            file->Release();
            return status;
        }
    }
    file->Release();
    return 0;
}

static unsigned int s_nextID = 1; // 0x802A5A28

// 0x80152708
// NONMATCHING: register allocation (section/callback and task/next swapped).
unsigned int tLoadManager::AsyncLoad(tFile* file, const char* section, AsyncDone* callback,
                                     void* user, int unk) {
    LoadTask* task = m_task;
    int head = task->m_head;
    unsigned int next = (head + 1) % 32;
    while (next == task->m_tail) {
        tPlatform::Get()->Yield();
    }
    file->AddRef();
    task->m_queue[task->m_head].m_file = file;
    task->m_queue[task->m_head].m_callback = callback;
    task->m_queue[task->m_head].m_user = user;
    task->m_queue[task->m_head].m_id = s_nextID++;
    unsigned long long uid;
    if (section) {
        uid = fn_80146F38(section);
    } else {
        uid = fn_80146F38("default");
    }
    task->m_queue[task->m_head].m_section = uid;
    task->m_queue[task->m_head].m_unk18 = unk;
    task->m_running = false;
    task->m_head = next;
    return task->m_queue[head].m_id;
}

// 0x80152824
int tLoadManager::WaitAsync() {
    m_task->WaitIdle();
    return 0;
}

// 0x80152870
// NONMATCHING: register allocation and the target keeps two dead branches from its loop shape.
bool tLoadManager::CancelAsync(unsigned int id, bool skipCurrent) {
    LoadTask* task = m_task;
    int i;
    if (skipCurrent) {
        i = (task->m_tail + 1) % 32;
    } else {
        i = task->m_tail;
    }
    if (i == task->m_head) {
        return false;
    }
    while (i != task->m_head) {
        if (task->m_queue[i].m_id == id) {
            tFile*& file = task->m_queue[i].m_file;
            if (file) {
                file->Release();
                file = 0;
            }
            return true;
        }
        i = (i + 1) % 32;
    }
    return false;
}

// 0x80152938
// NONMATCHING: register allocation (index / task / cursor in other registers).
void tLoadManager::ProcessAsyncCallbacks() {
    int i = 0;
    LoadTask* task = m_task;
    for (; i < task->m_numDone; i++) {
        task->m_done[i].m_callback->Done(task->m_done[i].m_status, task->m_done[i].m_id,
                                         task->m_done[i].m_user);
    }
    task->m_numDone = 0;
}

// 0x801529BC
tFileHandler* tLoadManager::AddHandler(tFileHandler* handler) {
    for (int i = 0; i < m_numHandlers; i++) {
        if (m_handlers[i] == 0) {
            m_handlers[i] = handler;
            return handler;
        }
    }
    m_handlers[m_numHandlers++] = handler;
    return handler;
}

// 0x80152A20
tFileHandler* tLoadManager::GetHandler(const char* filename) {
    for (int i = 0; i < m_numHandlers; i++) {
        if (m_handlers[i] && m_handlers[i]->CheckExtension(filename)) {
            return m_handlers[i];
        }
    }
    return 0;
}

// 0x80152AC4
void tLoadManager::RemoveAllHandlers() {
    for (int i = 0; i < m_numHandlers; i++) {
        if (m_handlers[i]) {
            m_handlers[i]->Release();
            m_handlers[i] = 0;
        }
    }
}

// 0x80152B44
tP3DFileHandler* tLoadManager::GetP3DHandler() {
    return dynamic_cast<tP3DFileHandler*>(GetHandler(".p3d"));
}

// 0x80152BF0
int tSimpleChunkHandler::Load(tChunkFile* file, tEntityStore* store) {
    m_status = 0;
    if (m_chunkID != file->GetCurrentID()) {
        return 1;
    }
    tEntity* object = LoadObject(file, store);
    if (object == 0) {
        if (m_status == 0) {
            return 1;
        }
    } else {
        store->Store(object);
        return 0;
    }
    return m_status;
}

// 0x80152CA4
void tSimpleChunkHandler::ReleaseObject(tEntity* object) {
    object->Release();
}

// 0x80152CC8
bool tSimpleChunkHandler::CheckChunkID(unsigned int id) {
    return id == m_chunkID;
}

// 0x80152CDC
tBufferStore::~tBufferStore() {
    m_table->Release();
}

// 0x80152D5C
// NONMATCHING: stack layout only (the iterator sits 4 bytes higher in the target).
void* tBufferStore::Find(tSafeEntityCasterBase* caster, unsigned long long uid) {
    tEntityTableIterator it;
    fn_80146FA4(&it, m_table);
    tEntity* entity = fn_80147024(&it, uid);
    while (entity) {
        if (caster->Cast(entity)) {
            fn_80146FD0(&it, -1);
            return entity;
        }
        entity = fn_80147128(&it);
    }
    void* result = P3DInventoryViaPlatform()->Find(caster, uid);
    fn_80146FD0(&it, -1);
    return result;
}

// 0x80152E4C
void tBufferStore::Store(tEntity* entity) {
    fn_80147868(m_table, entity);
}

// 0x80152E70
tLoadManager::LoadTask::~LoadTask() {
    m_store->Release();
}

// 0x80152EF0
// NONMATCHING: frame 0x10 smaller than the target and register allocation (uid/store/entity/status).
void tLoadManager::LoadTask::Run() {
    while (!m_quit) {
        while (m_head == m_tail) {
            m_running = true;
            P3DLoadManager()->SwitchTask();
            if (m_quit) {
                return;
            }
        }
        Request& request = m_queue[m_tail];
        if (m_queue[m_tail].m_file) {
            if (P3DLoadManager()->m_lock) {
                P3DLoadManager()->m_lock->vf08(m_queue[m_tail].m_unk18);
            }
            int status = m_manager->LoadNow(m_queue[m_tail].m_file, m_store);
            if (!m_queue[m_tail].m_file) {
                fn_80147414(m_store->m_table);
            } else {
                unsigned long long section = fn_80150778(P3DInventory());
                fn_801505F4(P3DInventory(), m_queue[m_tail].m_section);
                tBufferStore* store = m_store;
                tEntityTableRawIterator it;
                fn_801471C8(&it, store->m_table);
                tEntity* entity = fn_8014723C(&it);
                while (entity) {
                    P3DInventory()->Store(entity);
                    entity = fn_80147264(&it);
                }
                fn_80147414(store->m_table);
                fn_801471E8(&it, -1);
                fn_801505F4(P3DInventory(), section);
                if (m_queue[m_tail].m_callback) {
                    m_done[m_numDone].m_status = status;
                    m_done[m_numDone].m_id = m_queue[m_tail].m_id;
                    m_done[m_numDone].m_user = m_queue[m_tail].m_user;
                    m_done[m_numDone].m_callback = m_queue[m_tail].m_callback;
                    m_numDone++;
                }
                m_queue[m_tail].m_file->Release();
                m_queue[m_tail].m_file = 0;
            }
        }
        m_tail = (m_tail + 1) % 32;
        P3DLoadManager()->SwitchTask();
    }
}

// Forwards an async load completion to a listener object.
class CallbackAdapter : public tLoadManager::AsyncDone {
public:
    CallbackAdapter() {
        m_listener = 0;
        m_busy = false;
    }
    virtual void Done(int status, unsigned int id, void* user) {
        if (m_listener) {
            m_listener->vf10(user);
        }
        m_busy = false;
        m_listener->vf0C();
        m_listener = 0;
    }

    // TODO(header): the listener's class (slots 0xC / 0x10)
    class Listener {
    public:
        virtual void vf08();
        virtual void vf0C();
        virtual void vf10(void* user);
    };

    bool m_busy;           // 0x4
    Listener* m_listener;  // 0x8
};

CallbackAdapter s_callbackAdapters[16]; // 0x8029B888

// @rename 0x801523CC __dt__5tTaskFv
// @rename 0x80153294 __sinit_tLoadManager_cpp
// @rename 0x801532D0 __ct__15CallbackAdapterFv
// @rename 0x801532F8 Done__15CallbackAdapterFiUiPv
// @data 0x8029B888 s_callbackAdapters
// @data 0x802A5A28 s_nextID
// @rename 0x80152E70 __dt__Q212tLoadManager8LoadTaskFv
// @rename 0x80152EF0 Run__Q212tLoadManager8LoadTaskFv
// @data 0x80204AD0 __vt__Q212tLoadManager9AsyncDone
