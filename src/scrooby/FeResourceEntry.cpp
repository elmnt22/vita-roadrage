// TODO(flags): scrooby/ TUs are built optimised for size (-O4,s gives the stmw/lmw prologues);
// configure.py builds them with -O4,p. Remove the pragma once the flags are fixed.
#pragma optimize_for_size on

#include "scrooby/FeResourceEntry.h"

// 0x80111208
FeResourceEntry::FeResourceEntry(const char* name, int resource) {
    m_resource = resource;
    m_uid = MakeUID(name);
}

// 0x80111280
FeResourceEntry::~FeResourceEntry() {}
