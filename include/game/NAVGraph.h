#ifndef GAME_NAVGRAPH_H
#define GAME_NAVGRAPH_H

// TODO(header): pure3d tRefCounted / tEntity (ctor 0x80146E40, dtor 0x80146E88)
#ifndef PURE3D_TENTITY_NAV_TODO
#define PURE3D_TENTITY_NAV_TODO
class tRefCounted {
public:
    virtual ~tRefCounted() {}
    int m_refCount; // 0x4
};
class tEntity : public tRefCounted {
public:
    tEntity();
    virtual ~tEntity();
    unsigned long long m_uid; // 0x8
};
#endif
// end TODO(header)

class TriggerLocator;

// One edge of the navigation graph: the two trigger locators it joins.
struct NAVEdge {
    TriggerLocator* m_from; // 0x0
    TriggerLocator* m_to;   // 0x4
};

// The navigation graph loaded from a NAV chunk (0x1006). vtable 0x80210B68, size 0x18
class NAVGraph : public tEntity {
public:
    NAVGraph() : m_edges(0), m_count(0) {}
    virtual ~NAVGraph() {
        if (m_edges) {
            delete[] m_edges;
        }
    }
    void SetEdges(NAVEdge* edges, unsigned int count);

    NAVEdge* m_edges;     // 0x10
    unsigned int m_count; // 0x14
};

#endif
