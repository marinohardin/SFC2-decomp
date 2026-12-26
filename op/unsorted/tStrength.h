//	tStrength.h: tStrength, a 0x24-byte streamable value.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tStrength_h
#define tStrength_h 1

#include "Common/DataStore/DataStorePre.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tShipStrength.h"

#include <vector>

#include "Tiger/tstring.h"

// Defined in unsorted/fn_00424D28.cpp (0x00424ee1).
template<> std::vector< tString >::~vector();

// MATCH-ONLY: the original's is the library's own destructor. Its body is the one at 0x00424ee1,
// which the linker shares and which is claimed under the string vector's name; the cast calls it
// by that name.
typedef std::vector< tString > fn_00424ee1_vector;
template<> inline std::vector< tShipStrength >::~vector()
{
	( (fn_00424ee1_vector*)this )->fn_00424ee1_vector::~fn_00424ee1_vector();
}

// The vtable (0x007b042c) has tStreamable's three slots: the scalar deleting destructor
// (0x00529bf7), StreamOut (0x00535756) and StreamIn (0x00535782).
// The size, 0x24, is the distance from it to the next member in tAICharacterParameters (+0x2c to
// +0x50) and the space its by-value argument takes in tAICharacterParameters's constructor
// 0x00598956 (+0x28 to +0x4c). Its own members are those the constructor 0x00535635 sets.
class tStrength : public nDataStore::tStreamable
{
public:
	tStrength(); // 0x005355b0
	tStrength(std::vector<tShipStrength> ships); // 0x00535635
	// The copy constructor, 0x00529b9e, is the compiler's own.
	virtual ~tStrength(); // 0x00535701
	tStrength& operator=(const tStrength &other); // 0x0053560a

	virtual void StreamOut(nDataStore::tOutput& output) const;
	virtual void StreamIn(nDataStore::tInput& input);

	// HYPOTHESIS: the constructor sets these two to 1 and the number of ships, at most 3, or
	// both to 0 when there are none; their names and signedness are not recovered.
	int32 field_0xc;
	int32 field_0x10;
	std::vector<tShipStrength> field_0x14;
};

typedef char tStrength_size_check[ sizeof( tStrength ) == 0x24 ? 1 : -1 ];

#endif // tStrength_h
