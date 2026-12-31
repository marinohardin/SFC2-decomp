//	tCompressedPosition.cpp
//

#include "unsorted/tCompressedPosition.h"
#include "unsorted/fn_004232aa_List.h"

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// the global itself is not identified.
// FUNCTION: STARFLEETOP 0x00538b59
void fn_00538b59()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00538b65
tCompressedPosition::tCompressedPosition( int x, int y )
	: m_0c( x ), m_10( y )
{
}

// MATCH-ONLY: the destructor itself (0x00538bf6) is the exe's jump to ~tStreamable.
// FUNCTION: STARFLEETOP 0x00538b89
// FUNCTION: STARFLEETOP 0x00538bf6
tCompressedPosition::~tCompressedPosition()
{
}

// HYPOTHESIS: the packed value is read through 0x00423402, a one-dword getter the list class shares.
// FUNCTION: STARFLEETOP 0x00538ba5
tCompressedPosition::tCompressedPosition( const fn_00538c23_class& compressed )
{
	m_0c = (unsigned int)( (fn_004232aa_List*) &compressed )->fn_00423402() >> 16;
	m_10 = (unsigned int)( (fn_004232aa_List*) &compressed )->fn_00423402() & 0xffff;
}
