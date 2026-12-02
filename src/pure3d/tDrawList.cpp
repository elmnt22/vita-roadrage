// UNIT-NOTE: a depth-sorted draw list (class name unknown; used by tCompoundMesh,
// tCompositeDrawable, tDrawable_5 and Scenegraph::Transform): .text 0x80146390-0x80146A00, no
// .data, .sdata2 0x802AB878 (1.0f).
#include "pure3d/tRefCounted.h"
#include "pure3d/tFile.h"
#include "radmath/radmath.hpp"

extern "C" void* fn_801634D8(unsigned long size); // pure3d malloc
extern "C" void fn_80163500(void* p);             // its free
extern "C" void fn_800FF7DC(void* base, unsigned long n, unsigned long size,
                            int (*cmp)(const void*, const void*)); // qsort

// TODO(header): tPlatform / tContext matrix stack accessors (see game/CNis.h)
class tMatrixStack {
public:
    virtual void vf08();
    virtual void Load(const rmt::Matrix& m);     // 0x0C
    virtual void LoadIdentity();                 // 0x10
    virtual void Push();                         // 0x14
    virtual void Pop();                          // 0x18
    virtual void Multiply(const rmt::Matrix& m); // 0x1C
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
    virtual rmt::Matrix* Top();                  // 0x48
};
struct tContextB;
extern "C" tMatrixStack* fn_80143198(tContextB* context, int i);
class tPlatform {
public:
    static tPlatform* Get();
    tContextB* m_context; // 0x0
};
inline tMatrixStack* p3dStack() {
    tMatrixStack* stack = fn_80143198(tPlatform::Get()->m_context, 0);
    return stack;
}
// end TODO(header)

// TODO(header): tDrawable (implemented in pure3d/tDirectionalLight.cpp), rmt::Sphere
namespace rmt {
struct Sphere {
    Vector centre;
    float radius;
};
} // namespace rmt
class tDrawableB : public tRefCounted {
public:
    virtual void Display();                              // 0x0C
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void GetBoundingSphere(rmt::Sphere* sphere); // 0x1C
};
// end TODO(header)

// TODO(header): the draw-list entry (a drawable plus an optional transform)
class tDrawListEntry {
public:
    virtual tDrawableB* GetDrawable();         // 0x08
    virtual const rmt::Matrix* GetMatrix();    // 0x0C
};
// end TODO(header)

class tDrawList {
public:
    tDrawList();
    ~tDrawList();
    void Display(const rmt::Matrix* m);
    void Display();
    void Add(tDrawListEntry* e);
    void Clear();
    void Resize(int size);
    void Sort();

    int m_size;                // 0x0
    int m_count;               // 0x4
    tDrawListEntry** m_items;  // 0x8
    float m_unkC;              // 0xC
};

static int CompareDepth(const void* a, const void* b);

// 0x80146390
tDrawList::tDrawList() {
    m_size = 0;
    m_count = 0;
    m_items = 0;
    m_unkC = 1.0f;
}

// 0x801463AC
tDrawList::~tDrawList() {
    delete[] m_items;
}

// 0x80146400
void tDrawList::Display(const rmt::Matrix* m) {
    p3dStack()->Load(*m);
    Sort();
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]) {
            p3dStack()->Push();
            rmt::Matrix t;
            t.Mult(*m_items[i]->GetMatrix(), *m);
            p3dStack()->Load(t);
            m_items[i]->GetDrawable()->Display();
            p3dStack()->Pop();
        }
    }
    Clear();
}

// 0x8014655C
void tDrawList::Display() {
    Sort();
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]) {
            p3dStack()->Push();
            if (m_items[i]->GetMatrix()) {
                p3dStack()->Multiply(*m_items[i]->GetMatrix());
            }
            m_items[i]->GetDrawable()->Display();
            p3dStack()->Pop();
        }
    }
    Clear();
}

// 0x801466A4
void tDrawList::Add(tDrawListEntry* e) {
    if (m_count < m_size) {
        m_items[m_count] = e;
        m_count++;
    }
}

// 0x801466D0
void tDrawList::Clear() {
    for (int i = 0; i < m_size; i++) {
        m_items[i] = 0;
    }
    m_count = 0;
}

// 0x80146708
void tDrawList::Resize(int size) {
    if (m_items) {
        delete[] m_items;
    }
    m_size = size;
    m_items = new tDrawListEntry*[m_size];
}

// 0x80146760
void tDrawList::Sort() {
    fn_800FF7DC(m_items, m_count, 4, CompareDepth);
}

// 0x80146798
static int CompareDepth(const void* a, const void* b) {
    tDrawListEntry** pa = (tDrawListEntry**)a;
    tDrawListEntry* ea = *pa;
    tDrawListEntry** pb = (tDrawListEntry**)b;
    tDrawListEntry* eb = *pb;
    p3dStack()->Push();
    const rmt::Matrix* m = ea->GetMatrix();
    if (m == 0) {
        rmt::Sphere s;
        ea->GetDrawable()->GetBoundingSphere(&s);
        rmt::Matrix t;
        t.Identity();
        t.FillTranslate(s.centre);
        p3dStack()->Multiply(t);
    } else {
        p3dStack()->Multiply(*m);
    }
    float za = p3dStack()->Top()->Row(3).z;
    p3dStack()->Pop();

    p3dStack()->Push();
    const rmt::Matrix* m2 = eb->GetMatrix();
    if (m2 == 0) {
        rmt::Sphere s;
        eb->GetDrawable()->GetBoundingSphere(&s);
        rmt::Matrix t;
        t.Identity();
        t.FillTranslate(s.centre);
        p3dStack()->Multiply(t);
    } else {
        p3dStack()->Multiply(*m2);
    }
    float zb = p3dStack()->Top()->Row(3).z;
    p3dStack()->Pop();
    return za < zb;
}
