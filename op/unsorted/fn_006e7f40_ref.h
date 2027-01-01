//	fn_006e7f40_ref.h: the counted pointer whose assignment is 0x006e7f40.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e7f40_ref_h
#define fn_006e7f40_ref_h 1

#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_0046de63_Object.h"

#ifdef WONAPI_HTTPGETOP_MEMBERS
namespace WONAPI { class HTTPGetOp; }
#endif

// HYPOTHESIS: a smart pointer's assignment from a plain pointer; the pointee is counted at +4 as
// fn_006e0520_owner is, and may be another class.
class fn_006e7f40_ref
{
public:
	fn_006e0520_owner* fn_006e7f40( fn_006e0520_owner* object );
#ifdef WONAPI_HTTPGETOP_MEMBERS	// MATCH-ONLY: for unsorted/fn_006E5000.cpp, where HTTPGetOp has its real base
	fn_006e0520_owner* fn_006e7f40( class WONAPI::HTTPGetOp* object )
	{
		return fn_006e7f40( reinterpret_cast< fn_006e0520_owner* >( object ) );
	}
#endif
	// MATCH-ONLY: the same body, for 0x006df130, which calls the assignment to clear the pointer and
	// expands it to set it.
	void set( fn_006e0520_owner* object )
	{
		if( mPtr != object )
		{
			if( mPtr )
				reinterpret_cast< fn_0046de63_Object* >( mPtr )->fn_0046de63();
			mPtr = object ? ( ::InterlockedIncrement( &object->mRefCount ), object ) : 0;
		}
	}

	fn_006e0520_owner* mPtr;
};

#endif	// fn_006e7f40_ref_h
