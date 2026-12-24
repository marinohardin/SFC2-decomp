// Unit:      unsorted/tAIManager.cpp
// Functions: 0x005225e2 to 0x005225fe, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_005d6a72_list.h"
#include "unsorted/tAIDesignateTargetsCalcResult.h"
#include "unsorted/tAIUnitData.h"

// HYPOTHESIS: declared only as far as its destructors need; the members' names are not
// recovered.
class tAIManager
{
public:
	virtual ~tAIManager();
	tAIManager* scalar_deleting_destructor( unsigned char flags );

	char field_4[0x214];
	tAIUnitData field_218;
	long field_1688;
	tAIDesignateTargetsCalcResult field_168c;
	long field_16b4;
	char* field_16b8;
	char* field_16bc;
	fn_005d6a72_list field_16c0;
	char field_16cc[0x4c4];
	fn_00424ea9_map field_1b90;
};

// FUNCTION: STARFLEETOP 0x005225e2
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tAIManager* tAIManager::scalar_deleting_destructor( unsigned char flags )
{
	this->tAIManager::~tAIManager();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005225fe
tAIManager::~tAIManager()
{
	delete field_16bc;
	delete field_16b8;
}
