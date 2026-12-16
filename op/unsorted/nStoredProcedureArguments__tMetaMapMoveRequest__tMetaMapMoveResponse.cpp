#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054dcf0
tMetaMapMoveRequest::tMetaMapMoveResponse::tMetaMapMoveResponse()
	: nSwitch::tResponse( 0 ),
	field_10( 0 ),
	field_34( 0 ),
	field_38( "" )
{
}

// MATCH-ONLY: the class's implicit destructor (0x0054dd83, unclaimed: it stores no vtable
// pointer), written out for its deleting one.
// FUNCTION: STARFLEETOP 0x0054dd67
tMetaMapMoveRequest::tMetaMapMoveResponse::~tMetaMapMoveResponse()
{
}

// FUNCTION: STARFLEETOP 0x0054ddd5
tMetaMapMoveRequest::tMetaMapMoveResponse::tMetaMapMoveResponse( const nDatabase::tID& param_1, const tHexPoint& param_2, int32 param_3, const std::string& param_4 )
	: nSwitch::tResponse( 0 ),
	field_10( param_1 ),
	field_20( param_2 ),
	field_34( param_3 ),
	field_38( param_4 )
{
}

}
