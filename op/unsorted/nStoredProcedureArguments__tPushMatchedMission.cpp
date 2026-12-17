//	nStoredProcedureArguments__tPushMatchedMission.cpp
//
//	Original file unknown.
//
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"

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
