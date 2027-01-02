//	tMapObject.h: tMapObject, an object placed on a mission map.
// Evidence:  class (RTTI .?AVtMapObject@@, vtable 0x007b040c; original file unknown)

#ifndef tMapObject_h
#define tMapObject_h 1

#include <string>

#include "unsorted/MapObject.h"
#include "unsorted/fn_005298A6.h"

// HYPOTHESIS: declared only as far as matched code needs it: the size 0x0046bb9c allocates, the
// constructors (0x00529952; 0x0052998f, whose symbol gives the parameter types) and the destructor
// (0x00529a1d), which destroys the string at +0x10 (in the object at +0x04). That is where the SDK's
// layout puts the spec record of the object's type; the other words are not recovered.
class tMapObject {
public:
	tMapObject();
	tMapObject( int param1, int param2, int param3, bool param4, int param5, int param6, std::string param7 );
	virtual ~tMapObject();
	tMapObjectType m04;                     // +0x04, its string at +0x10
	fn_005298a6_Object m20;                 // +0x20
	bool m28;

	// MATCH-ONLY: the word at +0x0c is m04.fTacticalMapIcon; the property keeps the name 0x0046bc72 reads it by.
	int mGet0c() const { return m04.fTacticalMapIcon; }
	__declspec(property(get=mGet0c)) int m0c;
};

// 0x2c: the size 0x0046bb9c allocates (RTTI class recovery: 44).
typedef char tMapObject_size_is_0x2c[sizeof(tMapObject) == 0x2c ? 1 : -1];

#endif	// tMapObject_h
