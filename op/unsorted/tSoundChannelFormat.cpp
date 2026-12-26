// Unit:      unsorted/tSoundChannelFormat.cpp
// The destructor, claimed in Tiger/tgSound.h.

#include "Tiger/tgSound.h"

// MATCH-ONLY: never called; the array new makes this unit emit the destructor (0x00646570). The
// original's function that emitted it here is not recovered.
void fn_00646570_emit() { new tSoundChannelFormat[2]; }
