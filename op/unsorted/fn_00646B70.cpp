// Unit:      unsorted/fn_00646B70.cpp
// Functions: 0x00646b70 to 0x00646b90, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tSndMemMgr.h"
#include "Tiger/tgSound.h"

// MATCH-ONLY: never called; the call makes this unit emit the deleting destructor (0x00646b70),
// which Tiger/tgSound.h claims.
void fn_00646b70_emit( tSoundChannel* p )
{
	p->tSoundChannel::~tSoundChannel();
}

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit the implicit destructor.
#pragma inline_depth( 0 )
void fn_00646b90_use( tSoundMemoryBlockList* p )
{
	p->tSoundMemoryBlockList::~tSoundMemoryBlockList();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00646b90 ??1tSoundMemoryBlockList@@UAE@XZ
