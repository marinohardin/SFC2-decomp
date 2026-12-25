//	tSpriteCntl.cpp: tSpriteCntl.
// Unit:      unsorted/tSpriteCntl.cpp (original file unknown)

#include "unsorted/tSpriteCntl_dtor.h"

// MATCH-ONLY: never called; it makes VC6 emit 0x004c1919 and its deleting destructor, claimed on
// the inline definition in the header.
void fn_004c1919_emit( tSpriteCntl* p )
{
	p->tSpriteCntl::~tSpriteCntl();
}
