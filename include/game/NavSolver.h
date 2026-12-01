#ifndef GAME_NAVSOLVER_H
#define GAME_NAVSOLVER_H

#include "msl/list"

// The class name is not known (no RTTI, no strings naming it); "NavSolver" comes from the
// "Solve Time" message it prints. It is embedded in CNavManager at +0xC.

// TODO(header): rmt::Vector (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector(const Vector& v) : x(v.x), y(v.y), z(v.z) {}
    void Sub(const Vector& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
    }
    float MagnitudeSqr() const { return x * x + y * y + z * z; }
    float x, y, z;
};
}
#endif
// end TODO(header)

namespace Scrooby {
class Drawable;
}
class Locator;

// The pointer list instance: the target calls the same weak std::list functions as
// CGuiScreenCredits / cGridManager (ctor 0x80039838, insert 0x8003976C, clear 0x800396F4), so
// the element type must be the same pointer type.
typedef std::list<Scrooby::Drawable*> NavPtrList;

// TODO(header): the out-of-line std::list<T*> iterator constructor (0x800396EC) that the
// original calls for end() in its loops over the pointer lists (msl/list inlines it). begin()
// is inline.
struct NavPtrIterator {
    NavPtrIterator() {}
    NavPtrIterator(std::__list_node_base* node); // 0x800396EC
    bool operator!=(const NavPtrIterator& x) const { return node_ != x.node_; }
    NavPtrIterator& operator++() {
        node_ = node_->next_;
        return *this;
    }
    std::__list_node_base* node_;
};
inline NavPtrIterator NavBegin(NavPtrList& list) {
    NavPtrIterator it;
    it.node_ = list.end_.next_;
    return it;
}
inline NavPtrIterator NavEnd(NavPtrList& list) { return NavPtrIterator(&list.end_); }
template <class T>
inline T* NavDeref(const NavPtrIterator& it) {
    return (T*)((NavPtrList::node*)it.node_)->value_;
}
// end TODO(header)

struct NavNode;

// An edge of the navigation graph (two nodes). Allocated in arrays, one per NAVGraph.
struct NavEdge {
    NavEdge();
    ~NavEdge() {}

    NavNode* m_from; // 0x0
    NavNode* m_to;   // 0x4
};

// A node of the navigation graph: one locator of the "Locators" inventory section.
// size 0x1C
struct NavNode {
    NavNode(Locator* locator) : m_locator(locator), m_prev(0), m_dist(0.0f), m_visited(false) {}
    ~NavNode() { m_edges.clear(); }

    Locator* m_locator; // 0x0
    NavNode* m_prev;    // 0x4 previous node on the shortest path
    float m_dist;       // 0x8 path length from the start node
    bool m_visited;     // 0xC
    NavPtrList m_edges; // 0x10 NavEdge*
};

// Builds a graph from the level's locators and NAVGraph edges and runs Dijkstra from a start
// locator; the route to the end locator is read back through the m_prev links.
// size 0x24
class NavSolver {
public:
    NavSolver();
    ~NavSolver();
    void Build();
    void Clear();
    void SetStart(unsigned long long uid);
    void SetEnd(unsigned long long uid);
    int GetRouteLength();
    rmt::Vector GetRoutePoint(int index);
    Locator* GetRouteLocator(int index);
    float GetEndDistance();
    float GetDistance(unsigned long long uid, bool direct);
    bool GetStartPosition(rmt::Vector* out);
    void ResetNodes();
    NavNode* FindNode(unsigned long long uid);
    NavNode* GetClosestUnvisited();
    void Relax(NavNode* node);

    NavPtrList m_nodes;      // 0x0 NavNode*
    NavPtrList m_edgeArrays; // 0xC NavEdge[] (one per NAVGraph)
    bool m_directed;         // 0x18 edges are only followed from m_from to m_to
    NavNode* m_start;        // 0x1C
    NavNode* m_end;          // 0x20
};

#endif
