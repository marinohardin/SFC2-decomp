//	fn_006cefc0_ref.h: a counted pointer whose assignment calls the release of the old object.
//	Include <winsock2.h> first.

#ifndef fn_006cefc0_ref_h
#define fn_006cefc0_ref_h 1

#include "unsorted/fn_0046de63_Object.h"

class fn_006cefc0_ref
{
public:
	fn_006cefc0_ref& operator=(fn_0046de63_Object* object)
	{
		if (mPtr != object)
		{
			if (mPtr)
				mPtr->fn_0046de63();
			mPtr = object ? (::InterlockedIncrement(reinterpret_cast<LONG*>(object) + 1), object) : 0;
		}
		return *this;
	}

	fn_0046de63_Object* mPtr;
};

#endif	// fn_006cefc0_ref_h
