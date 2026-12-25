//	tMapObject.h: tMapObject, an object placed on a mission map.
// Evidence:  class (RTTI .?AVtMapObject@@, vtable 0x007b040c; original file unknown)

#ifndef tMapObject_h
#define tMapObject_h 1

#include <string>

// HYPOTHESIS: declared only as far as matched code needs it: the size 0x0046bb9c allocates, the
// constructor it calls (0x0052998f; the symbol gives the parameter types) and the destructor
// (0x00529a1d), which destroys the string at +0x10. That is where the SDK's layout puts the
// spec record of the object's type; the other words are not recovered.
class tMapObject {
public:
	tMapObject( int param1, int param2, int param3, bool param4, int param5, int param6, std::string param7 );
	virtual ~tMapObject();
	int m04;	// HYPOTHESIS: the type, an index into the table of names (0x0046b995)
	char pad08[0x04];
	int m0c;
	std::string m10;
	int m20;	// HYPOTHESIS: the column and row (0x0046be61)
	int m24;
	bool m28;
};

// 0x2c: the size 0x0046bb9c allocates (RTTI class recovery: 44).
typedef char tMapObject_size_is_0x2c[sizeof(tMapObject) == 0x2c ? 1 : -1];

#endif	// tMapObject_h
