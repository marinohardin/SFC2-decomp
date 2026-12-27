//	fn_006cee90_ref.h: a counted pointer whose assignment expands the release of the old object.
//	Define WONAPI__SocketOp_LIBRARY_CONSTRUCTORS and include <winsock2.h> first.

#ifndef fn_006cee90_ref_h
#define fn_006cee90_ref_h 1

#include "unsorted/WONAPI__SocketOp.h"

// HYPOTHESIS: the caller's counted pointer that receives the data.
// MATCH-ONLY: two classes for what is surely one: 0x006cee90 expands the release of the old object
// and 0x006cefc0 calls it (0x0046de63, whose body is in another unit) through fn_006cefc0_ref.
class fn_006cee90_ref
{
public:
	fn_006cee90_ref& operator=(fn_0046de63_Object* object)
	{
		if (mPtr != object)
		{
			if (mPtr)
				WONAPI::SmartPtr< fn_0046de63_Object >::fn_release(mPtr);
			mPtr = object ? (::InterlockedIncrement(reinterpret_cast<LONG*>(object) + 1), object) : 0;
		}
		return *this;
	}

	fn_0046de63_Object* mPtr;
};

#endif	// fn_006cee90_ref_h
