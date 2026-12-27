//	fn_006d5fe0_value.h: the element of the list of byte blocks as unsorted/fn_006D5000.cpp and
//	unsorted/fn_006D6000.cpp make it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d5fe0_value_h
#define fn_006d5fe0_value_h 1

#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/tObject_006e3240.h"

// HYPOTHESIS: the list's element as the reader makes it: the number and the counted block.
class fn_006d5fe0_value
{
public:
	fn_006d5fe0_value( unsigned long id, tObject_006e15b0* block ) :
		field_0( id ),
		field_4( reinterpret_cast< const fn_006d4b60_ref< fn_0046de63_Object >& >( block ) )
	{
	}

	unsigned long field_0;
	fn_006d4b60_ref< fn_0046de63_Object > field_4;
};

#endif	// fn_006d5fe0_value_h
