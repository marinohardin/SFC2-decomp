//	nStoredProcedureArguments__tPushMatchedMission.cpp
//
//	Original file unknown.
//
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"
#include "unsorted/nSwitch__tAddress.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00551017
void fn_00551017() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00551023
nStoredProcedureArguments::tPushMatchedMission::tPushMatchedMission()
	: field_14c( 30000 )
{
}

// FUNCTION: STARFLEETOP 0x00551064 ??_GtPushMatchedMission@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00551080 ??1tPushMatchedMission@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005510b5
nStoredProcedureArguments::tPushMatchedMission::tPushMatchedMission( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tMatchedMission param_3, long param_4 )
	: tRequestWithResponse( replyAddress, param_2 ), m_18( param_3 ), field_14c( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x00551138
void nStoredProcedureArguments::tPushMatchedMission::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	switch( fObjectVersion )
	{
	case 0:
		input >> m_18;
		field_14c = 30000;
		break;

	case 1:
		input >> m_18 >> field_14c;
		break;
	}
}
