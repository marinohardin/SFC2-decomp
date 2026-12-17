#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tShip.h"
#include "unsorted/nSwitch__tAddress.h"
#include <vector>

// Name from the exe's RTTI (.?AVtRequestPostMissionTeamUpdate@nStoredProcedureArguments@@),
// vftable 0x007b1d8c. Declared nowhere else yet; the layout is read from 0x0059f653.
// HYPOTHESIS: the member types: +0x18 and +0x3c get the vftables of tID (0x00798244) and
// tCompressedPosition (0x007b084c); +0x2c is copied by vector<tShip>'s copy constructor.
// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tRequestPostMissionTeamUpdate : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: the original's copy constructor is the compiler's; written out here to claim it.
	tRequestPostMissionTeamUpdate( const tRequestPostMissionTeamUpdate& copy );
	virtual ~tRequestPostMissionTeamUpdate();

protected:
	nDatabase::tID field_18;
	bool field_28;
	std::vector<tShip> field_2c;
	tCompressedPosition field_3c;
	int32 field_50;
};

};

// HYPOTHESIS: the original copies tCompressedPosition inline with only tStreamable's vftable
// between; tCompressedPosition.h's tHexPoint base makes this call tHexPoint's copy constructor.
// FUNCTION: STARFLEETOP 0x0059f653
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::tRequestPostMissionTeamUpdate( const tRequestPostMissionTeamUpdate& copy )
	: nSwitch::tRequestWithResponse( copy ), field_18( copy.field_18 ), field_28( copy.field_28 ), field_2c( copy.field_2c ), field_3c( copy.field_3c ), field_50( copy.field_50 )
{
}

// MATCH-ONLY: the original's smart pointer assignment is inline (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	operator=( copy.fObject );
	return *this;
}

// HYPOTHESIS: tRequestWithResponse's assignment; the members and their sizes are that class's.
// FUNCTION: STARFLEETOP 0x0059f6eb
nSwitch::tRequestWithResponse& nSwitch::tRequestWithResponse::operator=( const tRequestWithResponse& copy )
{
	tStreamable::operator=( copy );
	field_0c = copy.field_0c;
	field_10 = copy.field_10;
	field_14 = copy.field_14;
	return *this;
}
