//	tAIManager.h: tAIManager, the object the pointer at 0x0090bed4 names.
// Evidence:  class name from the exe's RTTI (vftable 0x007b025c); original file unknown

#ifndef tAIManager_h
#define tAIManager_h 1

#include <stddef.h>

#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_00524daa_Class.h"
#include "unsorted/tAIDesignateTargetsCalcResult.h"
#include "unsorted/tAIUnitData.h"
#include "unsorted/tObject_00523644.h"

// HYPOTHESIS: an entry of the table at +0x16dc, as 0x00523370 fills it: a flag, a time and an ID,
// -1 when the entry is free.
struct tAIManager_16dc_entry
{
	tAIManager_16dc_entry() : field_8( -1 ) {}

	char field_0;
	float field_4;
	int field_8;
};

// HYPOTHESIS: the members are those the constructor and the destructor show; their names are not
// recovered. fn_0090bed4_Object is the same class as its other members' units see it.
class tAIManager
{
public:
	tAIManager();
	virtual ~tAIManager();
	tAIManager* scalar_deleting_destructor( unsigned char flags );

	double field_8;
	tObject_00523644 field_10;
	char field_214[0x218 - 0x214];
	tAIUnitData field_218;
	char* field_1688;
	tAIDesignateTargetsCalcResult field_168c;
	char field_16b4;
	char field_16b5;
	char field_16b6;
	char* field_16b8;
	char* field_16bc;
	fn_0052090a_list field_16c0;
	float field_16cc;
	float field_16d0;
	char field_16d4;
	char field_16d5;
	unsigned int field_16d8;
	tAIManager_16dc_entry field_16dc[100];
	float field_1b8c;
	fn_00424ea9_map field_1b90;
};

typedef char tAIManager_218_check[ offsetof( tAIManager, field_218 ) == 0x218 ? 1 : -1 ];
typedef char tAIManager_16c0_check[ offsetof( tAIManager, field_16c0 ) == 0x16c0 ? 1 : -1 ];
typedef char tAIManager_1b90_check[ offsetof( tAIManager, field_1b90 ) == 0x1b90 ? 1 : -1 ];

#endif // tAIManager_h
