#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// FUNCTION: STARFLEETOP 0x0054121a
tTeamMissionCompleteResults::tTeamMissionCompleteResults()
	: field_0xc( -1 ),
	  field_0x30( 0 ),
	  field_0x34( 0 ),
	  field_0x38( 0 ),
	  field_0x4c( 0 ),
	  field_0x50( 0 ),
	  field_0x54( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0053d342
// FUNCTION: STARFLEETOP 0x0054128d
tTeamMissionCompleteResults::~tTeamMissionCompleteResults()
{
}
