//	tHKEntry.h: tHKEntry, a static text entry of the hot key panel.
// Evidence:  class (RTTI: tHKEntry is a tSFCStatic; vftable 0x007a52e8, and 0x007a52dc for the
// tVisNotifiee part at +0x70; destructor 0x004ccc7d; original file unknown)

#ifndef tHKEntry_h
#define tHKEntry_h 1

#include "unsorted/tSFCStatic.h"

class tHKEntry;

// The entry the destructor (0x004ccc7d) compares itself with and clears when it is that one.
extern tHKEntry *g_00925540;

// The destructor (0x004ccc7d) stores both vftables, clears g_00925540 when it points at this
// entry, and jumps to tSFCStatic's (0x004cc17e).
class tHKEntry : public tSFCStatic
{
public:
	virtual ~tHKEntry();

	unsigned char field_b4[ 0xbc - 0xb4 ];	// HYPOTHESIS: not read by the functions seen
	bool field_bc;	// HYPOTHESIS: a flag 0x004ccd50 tests first
};

// HYPOTHESIS: the size; no constructor or allocation of the class has been read.
typedef char tHKEntry_size_is_0xc0[ sizeof( tHKEntry ) == 0xc0 ? 1 : -1 ];

#endif	// tHKEntry_h
