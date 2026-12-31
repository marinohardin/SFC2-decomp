#pragma once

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
