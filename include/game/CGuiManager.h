#ifndef GAME_CGUIMANAGER_H
#define GAME_CGUIMANAGER_H

// TODO(header): operator new[]/delete[] (MSL, 0x800F8F80 / 0x800F8F28)
void* operator new[](unsigned long size);
void operator delete[](void* p);
// end TODO(header)

// TODO(header): CGuiEntity (TU 0x8001BF0C-0x8001BF74, see CGuiHudCtf.cpp)
// vtable: { dtor, HandleMessage (pure) }
class CGuiEntity {
public:
    CGuiEntity(CGuiEntity* parent);
    virtual ~CGuiEntity();
    virtual void HandleMessage(int message, int param1, int param2) = 0;

    CGuiEntity* m_parent; // 0x4
};
// end TODO(header)

// TODO(header): CGuiWindow (implemented at 0x8004BFA8-0x8004C2D0; only what is used here)
class CGuiWindow : public CGuiEntity {
public:
    CGuiWindow(CGuiEntity* parent);
    virtual ~CGuiWindow();

    unsigned char m_pad8[0x18]; // 0x8
    int m_id;                   // 0x20
};
// end TODO(header)

// TODO(header): Scrooby (front-end library; only the slots used here)
namespace Scrooby {
class Screen;

class GotoScreenCallback {
public:
    GotoScreenCallback() : m_unk4(0) {}
    virtual void OnGotoScreenComplete() = 0;

    int m_unk4; // 0x4
};

class Project {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Screen* GetScreen(const char* name);                                // 0x18
    virtual void GotoScreen(const char* name, GotoScreenCallback* callback);   // 0x1C
};
} // namespace Scrooby
// end TODO(header)

// TODO(header): sr::CArray (radcore-style growable array; weak in every user)
namespace sr {
template <class T>
class CArray {
public:
    CArray() : m_data(0), m_count(0), m_capacity(0) {}
    virtual ~CArray() { delete[] m_data; }

    void Resize(int size) {
        T* data = new T[size];
        if (m_count > size) {
            m_count = size;
        }
        for (int i = 0; i < m_count; i++) {
            data[i] = m_data[i];
        }
        delete[] m_data;
        m_data = data;
        m_capacity = size;
    }
    void Insert(const T& item, int index);
    void Add(const T& item) { Insert(item, m_count); }
    void DeleteAll() {
        for (int i = 0; i < m_capacity; i++) {
            if (i < m_count) {
                delete m_data[i];
            }
            m_data[i] = 0;
        }
        m_count = 0;
    }

    T* m_data;      // 0x4
    int m_count;    // 0x8
    int m_capacity; // 0xC
};

template <class T>
void CArray<T>::Insert(const T& item, int index) {
    int size = m_count + 1;
    if (size > m_capacity) {
        Resize(size);
    }
    for (int i = m_count; i > index; i--) {
        m_data[i + 1] = m_data[i];
    }
    m_data[index] = item;
    m_count++;
}
} // namespace sr
// end TODO(header)

// TODO(header): unknown object passed to CGuiManager's ctor (slot 0x8 takes an int)
class CGuiManagerUnk24 {
public:
    virtual void vf08(int arg);
};
// end TODO(header)

// Owns the GUI windows of one Scrooby project. size 0x28
// vtable: { dtor, HandleMessage (pure) }, GotoScreenCallback: { OnGotoScreenComplete (pure), Populate (pure) }
class CGuiManager : public CGuiEntity, public Scrooby::GotoScreenCallback {
public:
    CGuiManager(Scrooby::Project* project, CGuiManagerUnk24* unk, CGuiEntity* parent);
    virtual ~CGuiManager();
    virtual void Populate() = 0;

    CGuiWindow* FindWindow(int id);
    void AddWindow(CGuiWindow* window);

    sr::CArray<CGuiWindow*> m_windows; // 0x10
    Scrooby::Project* m_project;       // 0x20
    CGuiManagerUnk24* m_unk24;         // 0x24
};

#endif
