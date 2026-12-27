// Unit:      unsorted/fn_006E7E90.cpp
// Functions: 0x006e7e90 to 0x006e7fa0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006e0520_owner.h"

// HYPOTHESIS: a smart pointer's assignment from a plain pointer; the pointee is counted at +4 as
// fn_006e0520_owner is, and may be another class.
class fn_006e7f40_ref
{
public:
	fn_006e0520_owner* fn_006e7f40( fn_006e0520_owner* object );

	fn_006e0520_owner* mPtr;
};

inline fn_006e0520_owner* fn_006e7f40_addref( fn_006e0520_owner* object )
{
	InterlockedIncrement( &object->mRefCount );
	return object;
}

inline void fn_006e7f40_release( fn_006e0520_owner* object )
{
	if( InterlockedDecrement( &object->mRefCount ) <= 0 )
		delete object;
}

// FUNCTION: STARFLEETOP 0x006e7f40
fn_006e0520_owner* fn_006e7f40_ref::fn_006e7f40( fn_006e0520_owner* object )
{
	if( mPtr != object )
	{
		if( mPtr )
			fn_006e7f40_release( mPtr );
		mPtr = object ? fn_006e7f40_addref( object ) : 0;
	}
	return object;
}
