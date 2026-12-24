//	tAICharacterParameters.h: tAICharacterParameters, 0x5c bytes.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tAICharacterParameters_h
#define tAICharacterParameters_h 1

#include "Common/DataStore/DataStorePre.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tStrength.h"

// The vtable (0x007b158c) has tStreamable's three slots: the scalar deleting destructor
// (0x005528ea), StreamOut (0x005989ee) and StreamIn (0x00598a73). The copy constructor
// (0x00552861) copies every member from the same offset of its source, which gives the layout;
// the constructors 0x005988f7 and 0x00598956 and the two stream functions agree with it.
class tAICharacterParameters : public nDataStore::tStreamable
{
public:
	tAICharacterParameters(); // 0x005988f7
	// HYPOTHESIS: 0x00598956 takes every member by value, in member order (the hex point and the
	// strength are destroyed on return); the integer types are not known.
	tAICharacterParameters(long a0c, tHexPoint a10, long a24, long a28, tStrength a2c,
		long a50, long a54, bool a58, bool a59);
	// MATCH-ONLY: the copy constructor (0x00552861) is written out so that it can carry its
	// address; the constructed object of 0x0055279d is copied through it.
	tAICharacterParameters(const tAICharacterParameters &other);
// MATCH-ONLY: fn_00552000.cpp takes the implicit destructor, which stores no vftable as 0x005527c0 does.
#ifndef tAICharacterParameters_IMPLICIT_DESTRUCTOR
	virtual ~tAICharacterParameters(); // 0x005527c0
#endif
	// MATCH-ONLY: the compiler's deleting destructor (0x005528ea), written out as a member.
	tAICharacterParameters* scalar_deleting_destructor( unsigned char flags );

	virtual void StreamOut(nDataStore::tOutput& output) const;
	virtual void StreamIn(nDataStore::tInput& input);

	// Getters 0x00598aed..0x00598b10 return the strength at +0x2c by copy (through tStrength's
	// copy constructor 0x00529b9e), the longs at +0x50 and +0x54 and the byte at +0x59.
	// HYPOTHESIS: the byte getter's return type; the bytes are those of a char or a bool.
	tStrength fn_00598aed();
	long fn_00598b08();
	long fn_00598b0c();
	char fn_00598b10();

	// StreamIn reads +0x0c, +0x24, +0x28, +0x50 and +0x54 as long (0x00535998), StreamOut writes
	// them as unsigned long (0x00535919).
	long field_0xc;
	tHexPoint field_0x10;
	long field_0x24; // -1 in the default constructor
	long field_0x28;
	tStrength field_0x2c;
	long field_0x50;
	long field_0x54;
	bool field_0x58;
	bool field_0x59;
};

typedef char tAICharacterParameters_size_check[ sizeof( tAICharacterParameters ) == 0x5c ? 1 : -1 ];

#endif // tAICharacterParameters_h
