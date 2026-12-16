//	tTeamMissionCompleteResults.h
//
//	Name from the exe's RTTI (.?AVtTeamMissionCompleteResults@@), whose only base is
//	nDataStore::tStreamable. Vftable 0x007b09f4: the scalar deleting destructor 0x0053d342,
//	StreamOut 0x005412e5 and StreamIn 0x00541353. Constructors 0x0054121a and the copy
//	constructor 0x0053d27e, destructor 0x0054128d.
//
#if !defined( tTeamMissionCompleteResults_h )
#define tTeamMissionCompleteResults_h

#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"

namespace nDataStore
{
	// 0x0053e950
	tInput& operator>>( tInput& input, std::vector< tShip >& ships );
}

// HYPOTHESIS: the class named in RTTI (vtable 0x007b09f4); the layout is read from its copy
// constructor at 0x0053d27e, and the member types of the scalars are not known.
// StreamOut 0x005412e5 agrees: +0xc through operator<<( int32u ), the identifier at +0x10, the
// ships at +0x20 through 0x0053e8db, the dwords at +0x30, +0x34 and +0x38, the string at +0x3c
// through 0x0042a116, then the dwords at +0x4c, +0x50 and +0x54.
class tTeamMissionCompleteResults : public nDataStore::tStreamable
{
public:
	// HYPOTHESIS: 0x0054121a takes no argument.
	tTeamMissionCompleteResults();
	tTeamMissionCompleteResults( const tTeamMissionCompleteResults& source );
	virtual	~tTeamMissionCompleteResults();

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	int32u				field_0xc;
	nDatabase::tID		field_0x10;
	std::vector< tShip >	field_0x20;
	int32u				field_0x30;
	int32u				field_0x34;
	int32u				field_0x38;
	std::string			field_0x3c;
	int32u				field_0x4c;
	int32u				field_0x50;
	int32u				field_0x54;
};

typedef char tTeamMissionCompleteResults_size_is_0x58[ sizeof( tTeamMissionCompleteResults ) == 0x58 ? 1 : -1 ];

#endif
