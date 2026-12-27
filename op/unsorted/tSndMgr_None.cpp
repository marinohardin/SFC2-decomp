// Unit:      unsorted/tSndMgr_None.cpp
// Functions: 0x0048402c to 0x00484057, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSndMgr_Base.h"

// HYPOTHESIS: the three longs at +4 to +0xc probably belong to tSndMgr_Base (tSndMgr_Miles pads
// the same range); they are declared here while the base header declares no members.
class tSndMgr_None : public tSndMgr_Base
{
public:
	tSndMgr_None()
	{
		field_4 = 100;
		field_8 = 100;
		field_c = 100;
	}
	virtual ~tSndMgr_None();

	// HYPOTHESIS: slot 7 of the sound manager vtable (tSndMgr_Miles::vfunction7); the slots before
	// it are not declared on this class.
	virtual long vfunction7( long param_1, long param_2 );
	// HYPOTHESIS: slot 13 (tSndMgr_Miles::vfunction13 takes one long); slots 8 to 12 are not declared.
	virtual long vfunction13( long param_1 );

	long field_4;
	long field_8;
	long field_c;
};

// The range the analysis gives 0x0048402c is two functions: this global's 10-byte dynamic
// initializer, then the 21-byte constructor at 0x00484036.
// FUNCTION: STARFLEETOP 0x0048402c
tSndMgr_None g_00915608;

// FUNCTION: STARFLEETOP 0x0048404b
long tSndMgr_None::vfunction7( long param_1, long param_2 )
{
	return 1;
}

// FUNCTION: STARFLEETOP 0x00484051
long tSndMgr_None::vfunction13( long param_1 )
{
	return 1;
}

// The destructor adds nothing: it stores only tSndMgr_Base's vftable, whose empty destructor it
// expands. The deleting destructor calls it (0x0050ed4b).
// HYPOTHESIS: inline, as the global above registers no atexit destructor.
// MATCH-ONLY: the empty definition only carries the claims; the original may have left the
// destructor implicit.
// FUNCTION: STARFLEETOP 0x00484057
// FUNCTION: STARFLEETOP 0x0050ed4b
inline tSndMgr_None::~tSndMgr_None()
{
}
