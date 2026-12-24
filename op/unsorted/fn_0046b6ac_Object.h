//	fn_0046b6ac_Object.h: the object that owns a map display's frame, which some game states embed.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046b6ac_Object_h
#define fn_0046b6ac_Object_h 1

#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tMapDisplay__tMapFrame.h"

class fn_0046bb58_Object;

// HYPOTHESIS: the symbol table gives no class for 0x0046b6ac, 0x0046b731 or 0x0046b742; they
// are taken to be one class from their adjacency. The vector member at 0x1c is destroyed after
// the destructor's call.
// HYPOTHESIS: 0x0046b800 is also a member, from its adjacency and its store of the flag at 0x10.
// HYPOTHESIS: 0x0046b650 is its constructor: it builds the vector that 0x0046b6ac destroys. The
// four-short members are taken to be tRect from the order its default constructor stores them.
// tState_Skirmish.h declares the same object as fn_0046b650_Object.
class fn_0046b6ac_Object {
public:
	fn_0046b6ac_Object();
	~fn_0046b6ac_Object();
	void fn_0046b6df( const tRect* rect, int param2, int param3 );
	void fn_0046b731();
	void fn_0046b742();
	void fn_0046b776();
	void fn_0046b800( int value );
	void fn_0046b830( int param1 );
	// HYPOTHESIS: the return type is the one tState_Skirmish.h gives it.
	int fn_0046b995();
	void fn_0046bacc();
	tPoint fn_0046bdbf( int column, int row );
	void fn_0046bb11();
	void fn_0046bb9c( fn_0046bb58_Object item, int param2, int param3, bool param4, int param5 );
	int m00;
	tMapDisplay::tMapFrame* m04;
	short m08;
	short m0a;
	int m0c;
	bool m10;
	char m11[0x01];
	tRect m12;
	fn_005717f7_vector m1c;
	char m2c[0x08];
	tRect m34;
	tRect m3c;
	tRect m44;
	int m4c;
	char m50[0x04];
	int m54;
};

#endif	// fn_0046b6ac_Object_h
