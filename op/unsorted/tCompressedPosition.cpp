//	tCompressedPosition.cpp
//

#include "unsorted/tCompressedPosition.h"
#include "unsorted/fn_004232aa_List.h"

// FUNCTION: STARFLEETOP 0x00538b65
tCompressedPosition::tCompressedPosition( int x, int y )
	: m_0c( x ), m_10( y )
{
}

// MATCH-ONLY: only the deleting destructor is claimed. The destructor itself (0x00538bf6) compiles
// to the exe's jump to ~tStreamable and can be stacked here.
// FUNCTION: STARFLEETOP 0x00538b89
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
