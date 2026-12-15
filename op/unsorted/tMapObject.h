//	tMapObject.h: tMapObject, an object placed on a mission map.
// Evidence:  class (RTTI .?AVtMapObject@@, vtable 0x007b040c; original file unknown)

#ifndef tMapObject_h
#define tMapObject_h 1

#include <string>

// HYPOTHESIS: declared only as far as 0x0046bb9c needs it: the size it allocates and the
// constructor it calls (0x0052998f; the symbol gives the parameter types). The first 0xc bytes
// hold the vtable pointer (RTTI) and two words not recovered.
class tMapObject {
public:
	tMapObject( int param1, int param2, int param3, bool param4, int param5, int param6, std::string param7 );
	char pad00[0x0c];
	int m0c;
	char pad10[0x18];
	bool m28;
};

// 0x2c: the size 0x0046bb9c allocates (RTTI class recovery: 44).
typedef char tMapObject_size_is_0x2c[sizeof(tMapObject) == 0x2c ? 1 : -1];

#endif	// tMapObject_h
