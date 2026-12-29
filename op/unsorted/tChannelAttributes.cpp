// Unit:      unsorted/tChannelAttributes.cpp
// The class's other members are in Tiger/tgSound.cpp.

#include "Tiger/tgSound.h"

// MATCH-ONLY: never called; the call makes this unit emit the deleting destructor (0x00646550),
// which Tiger/tgSound.h claims.
void fn_00646550_emit( tChannelAttributes* p )
{
	p->tChannelAttributes::~tChannelAttributes();
}
