#ifndef GAME_GEOSORTER_H
#define GAME_GEOSORTER_H

#include "msl/list"

// A list of geometry to sort before drawing. Only the ctor and dtor are known so far.
// vtable 0x8020C794. size 0xC
class GeoSorter {
public:
    GeoSorter();
    virtual ~GeoSorter();

    std::list<void*> m_list; // 0x4
};

#endif
