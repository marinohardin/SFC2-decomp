//	fn_0071e990_class.h: the owner of a list of counted objects, used by 0x0071e990 and its neighbours.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0071e990_class_h
#define fn_0071e990_class_h 1

#include <list>
#include "Common/SmartPtr.h"

// HYPOTHESIS: neither the class of this member nor that of the object it takes is known; the bytes
// show only that the object starts with its tRefCount.
class fn_0071e990_class
{
public:
	// HYPOTHESIS: takes the connection in; 0x005d8476 calls it on the object 0x005d8afc calls 0x0071e990 on.
	void fn_0071e8a0( tSmartPtr< tRefCount > object );
	void fn_0071e990( tSmartPtr< tRefCount > object );
	void fn_0071ea00( tSmartPtr< tRefCount > object );

	// HYPOTHESIS: what the first 0xc bytes hold is not known; 0x0071ea00 uses only the list.
	int32 field_00;
	int32 field_04;
	int32 field_08;
	std::list< tSmartPtr< tRefCount > > field_0c;
};

#endif
