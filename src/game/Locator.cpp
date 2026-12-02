// UNIT-NOTE: the Locator TU is .text 0x800A4F90-0x800A533C: this provisional unit
// (0x800A4F90-0x800A5238) and game/TimedTriggerLocator.cpp (the weak TimedTriggerLocator dtor
// 0x800A5238), which #includes this file. .data 0x80214FF0-0x802150F8 (RTTI glue, the
// TimedTriggerLocator / Locator / TriggerLocator vtables, the msl list strings), .sdata
// 0x802A3320-0x802A3358. No __sinit.
#include "game/Locator.h"

// TODO(header): TriggerVolume (game/TriggerVolume.cpp): the locator it belongs to
class TriggerVolume : public tEntity {
public:
    Locator* m_locator; // 0x10
};
// end TODO(header)

// TODO(header): msl/list. The original's std::list<T*> builds its iterators through
// out-of-line weak helpers that msl/list inlines (see docs/re/header_todo.md, msl/list):
// begin() 0x800A51BC and an iterator copy 0x800A51C8 (both emitted in this TU), the
// iterator conversion 0x8003924C, end() 0x800396E0 and iterator(node*) 0x800396EC (all in the
// CGuiScreenCredits TU). They are modelled here as extern "C" functions on a stand-in iterator.
struct LocatorPtrIterator {
    std::__list_node_base* node_;
};
extern "C" void fn_800A51BC(LocatorPtrIterator* out, LocatorPtrList* list);
extern "C" void fn_800A51C8(LocatorPtrIterator* out, const LocatorPtrIterator* x);
extern "C" void fn_8003924C(LocatorPtrIterator* out, const LocatorPtrIterator* x);
extern "C" void fn_800396EC(LocatorPtrIterator* out, std::__list_node_base* node);
inline std::__list_node_base* LocatorPtrEnd(std::__list_node_base* end) {
    LocatorPtrIterator it;
    fn_800396EC(&it, end);
    return it.node_;
}
inline Scrooby::Drawable*& LocatorPtrValue(std::__list_node_base* node) {
    return ((LocatorPtrList::node*)node)->value_;
}
// end TODO(header)

// 0x800A4F90
// NONMATCHING: frame 0x38 vs 0x50 (the target's out-of-line iterator temporaries, fn_800A51BC/fn_8003924C); code otherwise identical
TriggerLocator::~TriggerLocator() {
    LocatorPtrIterator it;
    LocatorPtrIterator first;
    fn_800A51BC(&first, &m_volumes);
    fn_8003924C(&it, &first);
    std::__list_node_base* node = it.node_;
    std::__list_node_base* end = &m_volumes.end_;
    for (; node != LocatorPtrEnd(end); node = node->next_) {
        fn_8015A4C0((tRefCounted*)LocatorPtrValue(node));
    }
    m_volumes.clear();
}

// 0x800A5084
// NONMATCHING: frame 0x28 vs 0x30 (push_back's inline temporaries from the real MSL list)
void TriggerLocator::AddTriggerVolume(TriggerVolume* volume) {
    m_volumes.push_back((Scrooby::Drawable*&)volume);
    volume->m_locator = this;
}

// 0x800A50DC
TimedTriggerLocator::TimedTriggerLocator() {
    m_time = 0;
    m_time = (unsigned int)&m_time % 0x7FFF;
}

// 0x800A5190
void TimedTriggerLocator::Update(unsigned int elapsed) {
    m_time += elapsed;
    if (m_time > 0x7FFF) {
        m_time -= 0x7FFF;
    }
}

// 0x800A51B4
unsigned int TimedTriggerLocator::GetTime() {
    return m_time;
}

// 0x800A51BC
void fn_800A51BC(LocatorPtrIterator* out, LocatorPtrList* list) {
    out->node_ = list->end_.next_;
}

// 0x800A51C8
void fn_800A51C8(LocatorPtrIterator* out, const LocatorPtrIterator* x) {
    out->node_ = x->node_;
}

// (merged from game/TimedTriggerLocator.cpp)
// @rename 0x800A5238 __dt__19TimedTriggerLocatorFv

// Shared weak std::list<T*> implementation (__list_imp<const void*>, include/msl/list):
// @rename 0x800396F4 clear__Q23std38__list_imp<PCv,Q23std14allocator<PCv>>Fv
// @rename 0x8003976C insert__Q23std38__list_imp<PCv,Q23std14allocator<PCv>>FQ33std38__list_imp<PCv,Q23std14allocator<PCv>>8iteratorRCPCv
// @rename 0x80039838 __ct__Q23std38__list_imp<PCv,Q23std14allocator<PCv>>FRCQ23std14allocator<PCv>
