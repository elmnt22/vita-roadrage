#ifndef SCROOBY_FEDRAWABLETODO_H
#define SCROOBY_FEDRAWABLETODO_H

// Formerly a stand-in for FeDrawable with slot +0x10 as DrawDirect(tColour). scrooby/FeDrawable.h
// now declares it (and has the real base order: virtual Scrooby::Drawable first, so the Drawable
// base precedes FeAllocatesMemory). Kept only so existing includes still work; include
// scrooby/FeDrawable.h directly instead.
#include "scrooby/FeDrawable.h"

#endif
