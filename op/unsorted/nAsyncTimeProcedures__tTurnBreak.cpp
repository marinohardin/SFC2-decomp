// Unit:      unsorted/nAsyncTimeProcedures__tTurnBreak.cpp
// Functions: 0x005c6090 to 0x005c60ac, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncTimeProcedures__tTurnBreak.h"

// FUNCTION: STARFLEETOP 0x005c6090
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nAsyncTimeProcedures::tTurnBreak* nAsyncTimeProcedures::tTurnBreak::scalar_deleting_destructor( unsigned char flags )
{
	this->tTurnBreak::~tTurnBreak();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor: the original's stores no vtable.
// FUNCTION: STARFLEETOP 0x005c60ac ??1tTurnBreak@nAsyncTimeProcedures@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
using nAsyncTimeProcedures::tTurnBreak;
void fn_emit_005c60ac( tTurnBreak* p )
{
	p->tTurnBreak::~tTurnBreak();
}
