//	fn_00603351_object.h: the owner of 0x00603351, whose unit is unsorted/fn_00603000.cpp.

#if !defined( fn_00603351_object_h )
#define fn_00603351_object_h

#include "Common/Thread/Optex.h"

class fn_00603351_vector;

// HYPOTHESIS: an object holding an optex at +0xb8; the owning class is not recovered.
class fn_00603351_object
{
public:
	void fn_00603351( fn_00603351_vector* list );

	int8u	field_00[0xb8];
	tOptex	field_b8;
};

#endif
