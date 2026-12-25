//	fn_00603351_vector.h: the list 0x00603351 empties, whose unit is unsorted/fn_00603000.cpp.

#if !defined( fn_00603351_vector_h )
#define fn_00603351_vector_h

#include "Common/BaseTypes.h"

// HYPOTHESIS: a vector of owned pointers (begin at +4, end at +8); the class is not recovered.
class fn_00603351_vector
{
public:
	void fn_00603dee( void** it );
	void fn_00603e35();
	void** fn_00603ebe( void** dest, void** src );

	int32u	field_00;
	void**	field_04;
	void**	field_08;
};

#endif
