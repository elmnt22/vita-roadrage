#ifndef GAME_CGUISCREENLOAD_H
#define GAME_CGUISCREENLOAD_H

#include "game/CGuiScreen.h"
#include "game/CMemoryCard.h"
#include "game/CGameSettings.h"
#include "msl/mslconfig"

// TODO(header): msl/list lacks the members used here (range constructor, operator=/assign,
// splice, erase); this is the CW MSL list with them, kept here until msl/list is extended.
#ifndef GAME_MSL_LIST_LOAD_TODO
#define GAME_MSL_LIST_LOAD_TODO
struct __list_node_base_l {
    __list_node_base_l() {}
    __list_node_base_l* prev_; // 0x0
    __list_node_base_l* next_; // 0x4
};

struct __list_size_l {
    __list_size_l(const unsigned int& n) : n_(n) {}
    unsigned int n_;
};

struct __list_tag_l {};

template <class T>
class list {
public:
    typedef unsigned int size_type;
    typedef __list_node_base_l node_base;

    struct node : public node_base {
        node();
        T value_; // 0x8
    };

    class iterator {
    public:
        iterator(node_base* n) : node_(n) {}
        T& operator*() const { return ((node*)node_)->value_; }
        T* operator->() const { return &((node*)node_)->value_; }
        iterator& operator++() {
            node_ = node_->next_;
            return *this;
        }
        bool operator==(const iterator& x) const { return node_ == x.node_; }
        bool operator!=(const iterator& x) const { return node_ != x.node_; }

        node_base* node_;
    };

    list(const __list_tag_l& a = __list_tag_l());
    list(iterator first, iterator last, const __list_tag_l& a);
    ~list() { clear(); }

    list& operator=(const list& x) {
        if (this != &x) {
            assign(((list&)x).begin(), ((list&)x).end());
        }
        return *this;
    }
    void assign(iterator first, iterator last) { __assign(first, last, __list_tag_l()); }

    iterator begin() { return iterator(end_.next_); }
    iterator end() { return iterator(&end_); }
    size_type size() const { return size_.n_; }
    bool empty() const { return size_.n_ == 0; }

    iterator insert(iterator pos, const T& x);
    iterator erase(iterator first, iterator last);
    void splice(iterator pos, list& x);
    void clear();
    void __init(iterator first, iterator last, __list_tag_l);
    void __assign(iterator first, iterator last, __list_tag_l);

    void init_end() {
        node_base* e = &end_;
        e->next_ = e;
        e->prev_ = e;
    }

    __list_size_l size_; // 0x0
    node_base end_;      // 0x4
};

template <class T>
list<T>::list(const __list_tag_l& a) : size_(0), end_(node_base()) {
    init_end();
}

template <class T>
list<T>::list(iterator first, iterator last, const __list_tag_l& a) : size_(0), end_(node_base()) {
    init_end();
    __init(first, last, __list_tag_l());
}

template <class T>
void list<T>::__init(iterator first, iterator last, __list_tag_l) {
    for (; first != last; ++first) {
        insert(end(), *first);
    }
}

template <class T>
void list<T>::__assign(iterator first, iterator last, __list_tag_l) {
    iterator i = first;
    size_type n = size_.n_;
    for (; n != 0 && i != last; ++i, --n) {
    }
    list tmp(i, last, *(__list_tag_l*)this);
    if (size_.n_ > 0x7FFFFFFF - tmp.size_.n_) {
        fprintf(&__files[2], "list::assign length error\n");
        abort();
    }
    iterator j = begin();
    for (; first != i; ++first, ++j) {
        *j = *first;
    }
    if (tmp.size_.n_ != 0) {
        splice(j, tmp);
    } else {
        erase(j, end());
    }
}

template <class T>
void list<T>::splice(iterator pos, list& x) {
    if (x.size_.n_ != 0) {
        if (size_.n_ > 0x7FFFFFFF - x.size_.n_) {
            fprintf(&__files[2], "list::splice length error\n");
            abort();
        }
        node_base* first = x.end_.next_;
        node_base* last = x.end_.prev_;
        x.init_end();
        size_.n_ += x.size_.n_;
        x.size_.n_ = 0;
        node_base* p = pos.node_;
        p->prev_->next_ = first;
        first->prev_ = p->prev_;
        p->prev_ = last;
        last->next_ = p;
    }
}

template <class T>
typename list<T>::iterator list<T>::erase(iterator first, iterator last) {
    if (first == last) {
        return last;
    }
    first.node_->prev_->next_ = last.node_->prev_->next_;
    last.node_->prev_->next_->prev_ = first.node_->prev_;
    while (first != last) {
        node_base* t = first.node_;
        ++first;
        ::operator delete(t);
        size_.n_--;
    }
    return last;
}

template <class T>
typename list<T>::iterator list<T>::insert(iterator pos, const T& x) {
    if (size_.n_ > 0x7FFFFFFE) {
        fprintf(&__files[2], "list::insert length error\n");
        abort();
    }
    node* n = (node*)::operator new(sizeof(node));
    if (n == 0) {
        __msl_error("Memory allocation failure");
    }
    new (&n->value_) T(x);
    node_base* p = pos.node_;
    p->prev_->next_ = n;
    n->prev_ = p->prev_;
    p->prev_ = n;
    n->next_ = p;
    size_.n_++;
    return iterator(n);
}

template <class T>
void list<T>::clear() {
    if (size_.n_ != 0) {
        iterator last = end();
        for (iterator i = begin(); i != last;) {
            iterator t = i;
            ++i;
            ::operator delete(t.node_);
        }
        size_.n_ = 0;
        init_end();
    }
}
#endif
// end TODO(header)

// TODO(header): the memory card manager's card / file records (CMemoryCardManager unit)
// One memory card slot as reported by the manager. size 0x110
struct CMemoryCardSlotInfo {
    int m_unk0;               // 0x0
    int m_slot;               // 0x4 (1 = slot A, 2 = slot B)
    bool m_unk8;              // 0x8
    bool m_unformatted;       // 0x9 (meaning guessed)
    bool m_unkA;              // 0xA
    int m_status;             // 0xC (error code)
    struct {
        unsigned char m_pad[0x100];
    } m_unk10;                // 0x10
};
// end TODO(header)

// TODO(header): CMemoryCardAndFileListCallback (memory card manager)
class CMemoryCardAndFileListCallback {
public:
    virtual void OnMemoryCardAndFileList(int result, list<CMemoryCardSlotInfo>& cards,
                                         list<MemCardInfo>& files) = 0;
};
// end TODO(header)

// TODO(header): CMemoryCardManager (TU around 0x800C4E74-0x800C56B0; global lbl_8027AB68)
class CMemoryCardManagerView {
public:
    void SelectCard(MemCardInfo* info, CMemoryCardSelectCardCallback* cb); // 0x800C5040
    void GetCardsAndFiles(CMemoryCardAndFileListCallback* cb);              // 0x800C51D4
    void Cancel();                                                          // 0x800C5280

    unsigned char m_pad0[0x100]; // real size unknown (keeps it out of small data)
};
extern "C" CMemoryCardManagerView lbl_8027AB68;
// end TODO(header)

// TODO(header): CGuiSaveLoad (TU 0x8002CCF4-..., the save/load page controller) and its callback
class CGuiSaveLoadMenu {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool IsItemEnabled(int index); // +0x24
};

class CGuiSaveLoadCallback {
public:
    virtual void OnSaveLoadSelect(CGuiSaveLoadMenu* menu, int selection, int message) = 0;
    virtual void OnSaveLoadUnk1() = 0;
    virtual void OnSaveLoadConfirm() = 0;
    virtual void OnSaveLoadCardChanged(bool removed) = 0;
    virtual void OnSaveLoadBack() = 0;
    virtual void OnSaveLoadRetry() = 0;
};

class CGuiSaveLoad {
public:
    CGuiSaveLoad(CGuiWindow* owner, Scrooby::Page* page, CGuiSaveLoadCallback* callback); // 0x8002CCF4
    virtual ~CGuiSaveLoad();                                                                // 0x8002D134

    void fn_8002D1B8(int unk1, int unk2);
    void ShowFileList(list<MemCardInfo>* files, bool haveCards); // 0x8002D76C
    void ShowMessage(const char* line1, const char* line2, const char* line3, int unk1, int unk2,
                     int unk3, int unk4);                              // 0x8002E858
    void ShowMessageEDE0(const char* line1, const char* line2, const char* line3, int unk); // 0x8002EDE0
    void ShowMessageF334(const char* line1, const char* line2, const char* line3, int unk); // 0x8002F334
    void fn_8002FCC4();
    void fn_80030074(int unk);
    void fn_80030440(int unk);
    void fn_800306F0(int unk);
    void ShowMessage092C(const char* line1, const char* line2, const char* line3, int unk); // 0x8003092C
    void ShowMessage0D84(const char* line1, const char* line2, const char* line3, int unk1,
                         int unk2);                                                      // 0x80030D84
    void SetTitle(const char* title, int unk);                         // 0x800311E0
    void fn_80031220();
    void HandleMessage(int message, unsigned int param1, unsigned int param2); // 0x80031260
    void fn_80031994();

    unsigned char m_pad4[0x1DC]; // size 0x1E0
};
// end TODO(header)

// The load-game screen (page "SaveLoad"): finds the memory cards and save files, lets the player
// pick one and loads it into the game settings. A state machine (m_state) whose states each show
// one message through the CGuiSaveLoad page controller. vtable 0x80209658. size 0x1AC
class CGuiScreenLoad : public CGuiScreen,
                       public CMemoryCardLoadCallback,
                       public CMemoryCardSelectCardCallback,
                       public CMemoryCardAndFileListCallback,
                       public CMemoryCardDeleteCallback,
                       public CMemoryCardStatusCallback,
                       public CMemoryCardFormatCallback,
                       public CGuiSaveLoadCallback {
public:
    CGuiScreenLoad(Scrooby::Screen* screen, CGuiEntity* parent);
    virtual ~CGuiScreenLoad();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void Show();
    virtual void Hide();

    virtual void OnSaveLoadSelect(CGuiSaveLoadMenu* menu, int selection, int message);
    virtual void OnSaveLoadUnk1() {}
    virtual void OnSaveLoadConfirm();
    virtual void OnSaveLoadCardChanged(bool removed);
    virtual void OnSaveLoadBack();
    virtual void OnSaveLoadRetry();
    virtual void OnMemoryCardSelectCard(int result);
    virtual void OnMemoryCardAndFileList(int result, list<CMemoryCardSlotInfo>& cards,
                                         list<MemCardInfo>& files);
    virtual void OnMemoryCardLoad(int result);
    virtual void OnMemoryCardStatus(int result, int mediaState);
    virtual void OnMemoryCardDelete(int result);
    virtual void OnMemoryCardFormat(int result);

    void Update(); // shows the current state's message

    CMemoryCardSlotInfo& GetSlotInfo() { return *(CMemoryCardSlotInfo*)&m_info; }

    CMemoryCard* m_card;                      // 0x54
    CMemoryCardManagerView* m_manager;        // 0x58
    int m_state;                              // 0x5C
    int m_nextState;                          // 0x60 (entered when m_timer runs out; 0x1A = none)
    int m_timer;                              // 0x64
    CGuiSaveLoad* m_saveLoad;                 // 0x68
    list<CMemoryCardSlotInfo> m_cards;   // 0x6C
    unsigned char m_allUnformatted;           // 0x78 (a bool combined with &)
    list<MemCardInfo> m_files;           // 0x7C
    MemCardInfo m_info;                       // 0x88 (starts with a CMemoryCardSlotInfo; name at 0x110)
    bool m_unk1A8;                            // 0x1A8
    bool m_firstScan;                         // 0x1A9
    bool m_slotAChecked;                      // 0x1AA
    bool m_slotBChecked;                      // 0x1AB
};

#endif
