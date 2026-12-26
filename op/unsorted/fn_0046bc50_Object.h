//	fn_0046bc50_Object.h: the class 0x0046bc50 is recorded under.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046bc50_Object_h
#define fn_0046bc50_Object_h 1

#include "unsorted/fn_005717f7_vector.h"

class tMapObject;

// HYPOTHESIS: the symbol table gives no class for 0x0046bc72 or 0x0046be61. The vector at 0x1c
// suggests the class above, but 0x0046bc50 is recorded under this name; the two arguments' types
// are not known. The vector's elements are taken to be tMapObjects, as 0x0046bb9c adds them.
class fn_0046bc50_Object {
public:
	void fn_0046bc50( int param1, int param2 );
	void fn_0046bc72( int index, int param1, int param2 );
	void fn_0046be61( int param1, int param2, tMapObject* object );
	char pad00[0x1c];
	fn_005717f7_vector m1c;
};

#endif	// fn_0046bc50_Object_h
