//	tGenericRect.h: tGenericRect, the visual object drawn as a rectangle, the base of tGauge.
// Evidence:  class (RTTI: tGenericRect is a tVisObject, tObjBase; vftable 0x007a33b4, stored by
// tGauge's constructor 0x004c3e89; destructor 0x004c3f38, deleting destructor 0x004c3f1c;
// original file unknown)

#ifndef tGenericRect_h
#define tGenericRect_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: no members of its own: its destructor (0x004c3f38) only stores tVisObject's
// vftable and runs tVisObject's, and tGauge's constructor builds its tVisNotifiee part at +0x64.
class tGenericRect : public tVisObject
{
public:
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, so that no copy is made there
	virtual ~tGenericRect();
#endif
	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tGenericRect* scalar_deleting_destructor( unsigned char flags );
};

typedef char tGenericRect_size_is_0x64[ sizeof( tGenericRect ) == 0x64 ? 1 : -1 ];

#endif	// tGenericRect_h
