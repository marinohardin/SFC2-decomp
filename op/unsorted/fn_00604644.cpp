// Unit:      unsorted/fn_00604644.cpp
// Functions: 0x00604644 to 0x00604764, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/nAsyncClientHelpListProcedures__tGetEmpireInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0054ba13_owner.h"
#include "unsorted/tGetPoliticalTensionResponse.h"
#include "unsorted/tMetaClientHelpListPanelCreator.h"

// Passes the political tension the map server answers with to the help list panel.
// HYPOTHESIS: fRelay is the help list panel, which passes itself to the constructor.
// MATCH-ONLY: the response's getter of its text (+0x10) is claimed on an unnamed class.
// FUNCTION: STARFLEETOP 0x00604764
void nAsyncClientHelpListProcedures::tGetEmpireInfo::fn_00604764( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse response;
	input >> response;

	fn_00719050();

	( (tMetaClientHelpListPanel*)fRelay )->fn_00605c6b( field_48, ( (const fn_0054ba13_owner&)response ).fn_0054ba13() );
}
