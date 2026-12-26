// Unit:      unsorted/nException__tBaseException.cpp
// Functions: 0x004283d4 to 0x004283fb, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define EXCEPTION_BASE_DELETING_DESTRUCTOR
#include "Common/Exceptions/BaseException.h"

// The compiler's implicit copy constructor: std::exception's, then the file name and line.
// FUNCTION: STARFLEETOP 0x004283d4 ??0tBaseException@nException@@QAE@ABV01@@Z

// MATCH-ONLY: never called; makes VC6 emit the copy constructor above.
#pragma inline_depth(0)
nException::tBaseException* fn_004283d4_use( const nException::tBaseException& source )
{
	return new nException::tBaseException( source );
}
#pragma inline_depth()

namespace nException
{

// MATCH-ONLY: spells out the compiler-generated deleting destructor. The destructor's own unit is
// built for speed and pops the argument with an add; the copy the game kept is this unit's.
// FUNCTION: STARFLEETOP 0x004283fb
tBaseException* tBaseException::scalar_deleting_destructor( unsigned char flags )
{
	this->tBaseException::~tBaseException();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
