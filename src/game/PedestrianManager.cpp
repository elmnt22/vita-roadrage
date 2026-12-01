// The game's global singletons: their definitions, the __sinit that constructs them (0x80018C60)
// and the weak inlines that the __sinit pulls in (0x80019240-0x800197A4).
// UNIT-NOTE: this is the tail of the CGameSettings TU (.text 0x8001757C-0x800197A4): its
// .bss/.sbss/.sdata/.data follow CGameSettings' directly. It is kept as separate provisional units
// (PedestrianManager.cpp, PedestrianManager_2.cpp, CAIMessageRouter.cpp 0x800193DC-0x800197A4)
// until the header consolidation pass can fold it into CGameSettings.cpp (the TODO(header) stand-ins
// below conflict with the real headers). CGameSettings is 0x2F0 bytes, not 0x2FC.
#include "game/VehicleDB.h"

// TODO(header): Task (as in the block in game/DBLoader.h; slots 1-5 are only overridden here)
#ifndef GAME_TASK_TODO_DECLARED
#define GAME_TASK_TODO_DECLARED
class Task {
public:
    Task() {}
    virtual ~Task() {}
    virtual void fn_slot1() = 0;
    virtual void fn_slot2() = 0;
    virtual void fn_slot3() = 0;
    virtual void fn_slot4() = 0;
    virtual void fn_slot5() = 0;
    virtual const char* GetName() { return 0; }
};
#endif
// end TODO(header)

// TODO(header): EventListener / EventManager / MSL map+set. include/game/EventListener.h has the
// same templates, but declares ~EventManager() out of line and EventManager as 0x20 bytes: here
// the destructor is an inline (weak, emitted at 0x80019438) and EventManager is 0x14 bytes (the
// next object's destructor chain record is at +0x14). The tree's destroy() also has to run the
// value's destructor (the map's values are sets).
namespace std {

template <class T>
struct less {};

template <class T1, class T2>
struct pair {
    T1 first;
    T2 second;
};

template <class T1, class T2>
class __tree_pair : public T1 {
public:
    __tree_pair(const T1& a) : T1(a), second_(0) {}
    T2 second_;
};

struct __tree_size {
    __tree_size(const unsigned int& n) : n_(n) {}
    unsigned int n_;
};

struct __tree_allocator {};

struct __tree_node_base {
    __tree_node_base* left_;   // 0x0
    __tree_node_base* right_;  // 0x4
    __tree_node_base* parent_; // 0x8
};

struct __tree_header {
    __tree_header() : left_(0) {}
    __tree_node_base* left_; // root
};

template <class T, class Compare>
class __tree {
public:
    typedef __tree_node_base node_base;

    struct node : public node_base {
        node(); // never constructed as a whole
        T value_; // 0xc
    };

    __tree(const Compare& comp, const __tree_allocator& a);
    ~__tree() { clear(); }
    void clear() {
        if (root()) {
            destroy((node*)root());
        }
    }
    node_base* root() const { return header_.left_; }
    void destroy(node* x);

    __tree_size size_;                           // 0x0
    __tree_header header_;                       // 0x4
    __tree_pair<Compare, node_base*> leftmost_;  // 0x8
};

template <class T, class Compare>
__tree<T, Compare>::__tree(const Compare& comp, const __tree_allocator&) : size_(0), leftmost_(comp) {
    leftmost_.second_ = (node_base*)&header_;
}

template <class T>
inline void __destroy(T* p) {
    p->~T();
}

template <class T, class Compare>
void __tree<T, Compare>::destroy(node* x) {
    if (x->left_) {
        destroy((node*)x->left_);
    }
    if (x->right_) {
        destroy((node*)x->right_);
    }
    __destroy(&x->value_);
    ::operator delete(x);
}

template <class Key, class Compare = less<Key> >
class set {
public:
    typedef __tree<Key, Compare> tree_type;
    set(const Compare& comp = Compare(), const __tree_allocator& a = __tree_allocator()) : tree_(comp, a) {}
    tree_type tree_; // 0x0
};

template <class Key, class T, class Compare = less<Key> >
class map {
public:
    typedef pair<const Key, T> value_type;

    class value_compare {
    public:
        value_compare(Compare c) : comp(c) {}
        Compare comp;
    };

    typedef __tree<value_type, value_compare> tree_type;

    map(const Compare& comp = Compare(), const __tree_allocator& a = __tree_allocator()) : tree_(value_compare(comp), a) {}

    tree_type tree_; // 0x0
};

} // namespace std

class EventManager;

#ifndef GAME_EVENTLISTENER_H
class EventListener {
public:
    EventListener();
    virtual ~EventListener();
    virtual void HandleEvent(int id, void* data, unsigned int userData) = 0;

    EventManager* m_manager; // 0x4
};
#endif

struct EventListenerEntry {
    EventListener* listener; // 0x0
    unsigned int userData;   // 0x4
};

typedef std::set<EventListenerEntry> EventListenerSet;
typedef std::map<int, EventListenerSet> EventListenerMap;

// size 0x14
// NONMATCHING: the weak ~EventManager (0x80019438) has a 0x20 stack frame in the original and 0x18
// here (code otherwise identical); no inline-depth/temporary variant tried reproduced the 8 bytes.
class EventManager {
public:
    virtual ~EventManager() {}

    EventListenerMap m_listeners; // 0x4
};
// end TODO(header)

// TODO(header): GameStateWatcher / CMemoryCard (see include/game/GameStateWatcher.h and
// include/game/CMemoryCard.h; only the constructor, destructor and size matter here)
class GameStateWatcher { public: GameStateWatcher(); ~GameStateWatcher(); unsigned char m_pad[0xC]; };
class CMemoryCard { public: CMemoryCard(); ~CMemoryCard(); unsigned char m_pad[0x32B0]; };
class DBLoader { public: DBLoader(); ~DBLoader(); unsigned char m_pad[0x128]; };
// end TODO(header)

// The small singletons are declared (extern, incomplete type) before their classes are seen, so
// they are placed in .bss rather than .sbss.
class GameLoopInfo;
class LaneManager;
class CAIMessageRouter;
class LanguageSelectControllerWatcher;
extern "C" GameLoopInfo lbl_8026ABB0;
extern "C" LaneManager lbl_8026ABDC;
extern "C" CAIMessageRouter lbl_8026A6D8;
extern "C" LanguageSelectControllerWatcher lbl_8027ADAC;

// Header-level statics seen in many game TUs (each TU has its own copy). They are copy-initialised
// from temporaries: the temporaries are optimised away but still take __sinit stack space.
// TODO(header): unknown 4-byte type whose constructor sets it to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id; // 0x0
};
// end TODO(header)
static rmt::Vector s_unkVector0 = rmt::Vector(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle = UnkHandle();
static rmt::Vector s_unkVector1 = rmt::Vector(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2 = rmt::Vector(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector3(4.3f, 1.4f, -9.08f);

// TODO(header): IRenderable
#ifndef GAME_IRENDERABLE_TODO_DECLARED
#define GAME_IRENDERABLE_TODO_DECLARED
class IRenderable {
public:
    virtual ~IRenderable() {}
};
#endif
// end TODO(header)

// TODO(header): object owned by the GameLoopInfo TU (ctor 0x800132D8, dtor 0x80013370), size 0x64
class Unk80269D14 {
public:
    Unk80269D14();
    ~Unk80269D14();
    unsigned char m_pad[0x64];
};
// end TODO(header)

class GameLoopInfo : public IRenderable {
public:
    virtual ~GameLoopInfo();
};

// TODO(header): CGameSettings (include/game/CGameSettings.h declares size 0x2FC, which does not fit
// the .bss layout here)
class CGameSettings {
public:
    CGameSettings();
    virtual ~CGameSettings();
    unsigned char m_pad[0x2EC];
};
// end TODO(header)

// TODO(header): the remaining global singletons' classes (ctor/dtor live in their own TUs)
class CSoundWrapper { public: CSoundWrapper(); ~CSoundWrapper(); unsigned char m_pad[0x70]; };
class CGameControllerSystem { public: CGameControllerSystem(); ~CGameControllerSystem(); unsigned char m_pad[0x48]; };
class CPresentationManager { public: CPresentationManager(); ~CPresentationManager(); unsigned char m_pad[0x18]; };
class LoadManager { public: LoadManager(); ~LoadManager(); unsigned char m_pad[0x44]; };
class CGuiSystem { public: CGuiSystem(); ~CGuiSystem(); unsigned char m_pad[0x6C]; };
class CNisManager { public: CNisManager(); ~CNisManager(); double m_pad[0x60 / 8]; };
class CNisPlayer { public: CNisPlayer(); ~CNisPlayer(); unsigned char m_pad[0x2C]; };
class PhizSim { public: PhizSim(); ~PhizSim(); unsigned char m_pad[0x10C]; };
class CGameTimer { public: CGameTimer(); ~CGameTimer(); unsigned char m_pad[0xC]; };
class TripManager { public: TripManager(); ~TripManager(); unsigned char m_pad[0x78]; };
class CtfManager { public: CtfManager(); ~CtfManager(); unsigned char m_pad[0x70]; };
class SimpleLoad { public: SimpleLoad(); ~SimpleLoad(); unsigned char m_pad[0x34]; };
class VehicleRender { public: VehicleRender(); ~VehicleRender(); unsigned char m_pad[0xC]; };
class cRenderEngine { public: cRenderEngine(); ~cRenderEngine(); unsigned char m_pad[0x220]; };
class cGridManager { public: cGridManager(); ~cGridManager(); unsigned char m_pad[0x94]; };
class CNavManager { public: CNavManager(); ~CNavManager(); unsigned char m_pad[0x70]; };
class Player { public: Player(); ~Player(); unsigned char m_pad[0x30]; };
class cProfiler { public: cProfiler(); ~cProfiler(); unsigned char m_pad[0x28]; };
class DebugInfo { public: DebugInfo(); ~DebugInfo(); unsigned char m_pad[0xBC]; };
class GeoSorter { public: GeoSorter(); ~GeoSorter(); unsigned char m_pad[0x10]; };
class LaneManager { public: LaneManager(); ~LaneManager(); unsigned char m_pad[0x8]; };
class TrafficManager { public: TrafficManager(); ~TrafficManager(); unsigned char m_pad[0x124]; };
class SFXManager { public: SFXManager(); ~SFXManager(); unsigned char m_pad[0x4C]; };
class DialogManager { public: DialogManager(); ~DialogManager(); unsigned char m_pad[0x24]; };
class FMVPlayer { public: FMVPlayer(); ~FMVPlayer(); unsigned char m_pad[0x30]; };
class AiPlayer { public: AiPlayer(); ~AiPlayer(); unsigned char m_pad[0x38]; };
class TriggerVolumeTracker { public: TriggerVolumeTracker(); ~TriggerVolumeTracker(); unsigned char m_pad[0x158]; };
class DataLoadManager { public: DataLoadManager(); ~DataLoadManager(); unsigned char m_pad[0xBBC0]; };
class DynamicEventTriggerMaker { public: DynamicEventTriggerMaker(); ~DynamicEventTriggerMaker(); double m_pad[0x890 / 8]; };
class DrawTrigger { public: DrawTrigger(); ~DrawTrigger(); unsigned char m_pad[0x2C]; };
class GCNManager { public: GCNManager(); ~GCNManager(); double m_pad[0x68 / 8]; };
class BootCheck { public: BootCheck(); ~BootCheck(); unsigned char m_pad[0x34]; };
class LanguageSelect { public: LanguageSelect(); ~LanguageSelect(); unsigned char m_pad[0x2C]; };
class LanguageSelectControllerWatcher { public: LanguageSelectControllerWatcher(); ~LanguageSelectControllerWatcher(); unsigned char m_pad[0x4]; };
// end TODO(header)

// TODO(header): MissionManager (ctor inline; dtor 0x8009DBE4)
class MissionManager : public EventListener, public Task {
public:
    MissionManager() : m_unkC(0), m_unk18(0) {}
    virtual ~MissionManager();
    virtual void HandleEvent(int id, void* data, unsigned int userData);
    virtual void fn_slot1();
    virtual void fn_slot2();
    virtual void fn_slot3();
    virtual void fn_slot4();
    virtual void fn_slot5();

    int m_unkC;      // 0xC
    double m_unk10;  // 0x10
    int m_unk18;  // 0x18
    int m_unk1C;  // 0x1C
};
// end TODO(header)

// TODO(header): CAIMessageRouter
class CAIMessageRouter : public Task {
public:
    virtual ~CAIMessageRouter() {}
    virtual void fn_slot1();
    virtual void fn_slot2();
    virtual void fn_slot3();
    virtual void fn_slot4();
    virtual void fn_slot5();
};
// end TODO(header)

// TODO(header): PedestrianManager
class PedestrianManager : public Task, public IRenderable {
public:
    virtual ~PedestrianManager() {}
    virtual void fn_slot1();
    virtual void fn_slot2();
    virtual void fn_slot3();
    virtual void fn_slot4();
    virtual void fn_slot5();
    virtual const char* GetName();

    unsigned char m_pad8[0x10]; // 0x8
};
// end TODO(header)

// TODO(header): std::list as laid out in this game (only what the inlines here need)
struct __list_node_base {
    __list_node_base* m_prev; // 0x0
    __list_node_base* m_next; // 0x4
};

template <class T>
struct __list_node : public __list_node_base {
    T m_value; // 0x8
};

template <class T>
class list {
public:
    typedef __list_node<T> node;
    class iterator {
    public:
        iterator(__list_node_base* n) : m_node(n) {}
        iterator& operator++() {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator& x) const { return m_node != x.m_node; }
        __list_node_base* m_node;
    };
    ~list() { clear(); }
    static void destroy_range(iterator i, iterator last) {
        while (i != last) {
            __list_node_base* t = i.m_node;
            ++i;
            delete (node*)t;
        }
    }
    void init_end() {
        __list_node_base* e = &m_end;
        e->m_next = e;
        e->m_prev = e;
    }
    iterator begin() { return iterator(m_end.m_next); }
    iterator end() { return iterator(&m_end); }
    void clear() {
        if (m_size != 0) {
            iterator last = end();
            for (iterator i = begin(); i != last;) {
                iterator t = i;
                ++i;
                delete (node*)t.m_node;
            }
            m_size = 0;
            init_end();
        }
    }

    unsigned int m_size;     // 0x0
    __list_node_base m_end;  // 0x4
};
// end TODO(header)

// TODO(header): CMemoryCardManager (ctor 0x800C4FA8, rest in its own TU)
class CMemoryCardInitializationCallback {
public:
    virtual void fn_slot0() = 0;
};

struct CMemoryCardManagerEntryA {
    int m_unk0;
};
struct CMemoryCardManagerEntryB {
    int m_unk0;
};

class CMemoryCardManager : public CMemoryCardInitializationCallback {
public:
    CMemoryCardManager();
    virtual void fn_slot0();
    virtual ~CMemoryCardManager() {}

    int m_unk4;                               // 0x4
    int m_unk8;                               // 0x8
    list<CMemoryCardManagerEntryA> m_listC;   // 0xC
    list<CMemoryCardManagerEntryB> m_list18;  // 0x18
    unsigned char m_pad24[0x124];             // 0x24
};
// end TODO(header)

Unk80269D14 lbl_80269D14;
EventManager lbl_80269D84;
CGameSettings lbl_80269DA4;
CSoundWrapper lbl_8026A0A0;
CGameControllerSystem lbl_8026A11C;
CPresentationManager lbl_8026A170;
LoadManager lbl_8026A194;
CGuiSystem lbl_8026A1E4;
CNisManager lbl_8026A260;
CNisPlayer lbl_8026A2CC;
PhizSim lbl_8026A304;
CGameTimer lbl_8026A41C;
TripManager lbl_8026A434;
CtfManager lbl_8026A4B8;
MissionManager lbl_8026A538;
SimpleLoad lbl_8026A564;
DBLoader lbl_8026A5A4;
CAIMessageRouter lbl_8026A6D8;
VehicleRender lbl_8026A6E8;
cRenderEngine lbl_8026A700;
cGridManager lbl_8026A92C;
CNavManager lbl_8026A9CC;
Player lbl_8026AA48[2];
cProfiler lbl_8026AAB4;
DebugInfo lbl_8026AAE8;
GameLoopInfo lbl_8026ABB0;
GeoSorter lbl_8026ABC0;
LaneManager lbl_8026ABDC;
TrafficManager lbl_8026ABF0;
PedestrianManager lbl_8026AD20;
SFXManager lbl_8026AD44;
DialogManager lbl_8026AD9C;
FMVPlayer lbl_8026ADCC;
GameStateWatcher lbl_8026AE08;
AiPlayer lbl_8026AE20[2];
TriggerVolumeTracker lbl_8026AE9C[4];
DataLoadManager lbl_8026B408;
DynamicEventTriggerMaker lbl_80276FD8;
DrawTrigger lbl_80277874;
CMemoryCard lbl_802778AC;
CMemoryCardManager lbl_8027AB68;
GCNManager lbl_8027ACC0;
BootCheck lbl_8027AD34;
LanguageSelect lbl_8027AD74;
LanguageSelectControllerWatcher lbl_8027ADAC;

// @rename 0x80018C60 __sinit_PedestrianManager_cpp
