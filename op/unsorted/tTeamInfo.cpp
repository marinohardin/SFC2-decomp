//
//	tTeamInfo.cpp
//
//	tTeamInfo, declared in tMissionProfile.h.
//
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "unsorted/tMissionProfile.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0053e0e7_assign.h"

// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x0053dec1
tTeamInfo::tTeamInfo( const tTeamInfo& source )
	: nDataStore::tStreamable( source ),
	  field_0c( source.field_0c ),
	  field_10( source.field_10 ),
	  field_14( source.field_14 ),
	  field_18( source.field_18 ),
	  field_1c( source.field_1c ),
	  field_40( source.field_40 ),
	  field_50( source.field_50 ),
	  field_60( source.field_60 )
{
}

#include "unsorted/fn_0053df72_owner.h"

// HYPOTHESIS: the compiler's implicit memberwise copy assignment of tTeamSlot, written out under
// the name its caller (0x0053de56) uses.
// FUNCTION: STARFLEETOP 0x0053df72
fn_0053df72_owner& fn_0053df72_owner::fn_0053df72( const fn_0053df72_owner& other )
{
	tTeamSlot* to = (tTeamSlot*)this;
	const tTeamSlot* from = (const tTeamSlot*)&other;

	to->fObjectID = from->fObjectID;
	to->fObjectVersion = from->fObjectVersion;
	to->field_0xc = from->field_0xc;
	to->field_0x10 = from->field_0x10;
	to->field_0x14 = from->field_0x14;
	to->field_0x18 = from->field_0x18;
	to->field_0x1c = from->field_0x1c;
	to->field_0x2c = from->field_0x2c;
	return *this;
}

// The compiler's deleting destructor (0x0053dfc1), emitted with the vftable the constructors here store.
#define TTEAMINFO_DESTRUCTOR_ELSEWHERE	// unsorted/fn_0053D691.cpp
#include "unsorted/tTeamInfo_destructor.h"


// FUNCTION: STARFLEETOP 0x00540bff
tTeamInfo::tTeamInfo()
{
	field_0c = false;
	field_10 = 0.0f;
	field_14 = 0;
	field_18 = 0;
}

// FUNCTION: STARFLEETOP 0x00540cc1
void tTeamInfo::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_10 << field_14 << field_18 << field_1c << field_60 << field_50 << field_40;
}

// MATCH-ONLY: the vector reader (0x00540df8) is declared here, not instantiated from
// DataStoreInput.h's template: its body is claimed in unsorted/fn_00540000.cpp.
namespace nDataStore
{
tInput& operator>>( tInput& input, std::vector< tCharacterScore >& value );
}

// FUNCTION: STARFLEETOP 0x00540d38
void tTeamInfo::StreamIn( nDataStore::tInput& input )
{
	field_0c = input.Get() != 0;
	// HYPOTHESIS: the casts; the original calls the signed reader (0x00535998) for these words.
	input >> field_10 >> (int32s&)field_14 >> (int32s&)field_18 >> field_1c >> field_60 >> field_50 >> field_40;
}
