// Unit:      unsorted/nAsyncDatabaseProcedure__tGetAllNotifies_00572E56.cpp
// Functions: 0x00572e56 to 0x00572e56, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tGetAllNotifies.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.h"
#include "unsorted/tNotify.h"

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the vector of notifies under a type of this unit's own, so that the destructor its
// unwind code calls is not emitted here as fn_0055eb81_Member's.
struct fn_00572e56_notifies : public fn_0055eb81_Member
{
};

// HYPOTHESIS: the callback for the request: reads every notify and sends them back.
// MATCH-ONLY: the vector of notifies has the type its claimed destructor (0x0055eb81) and the
// response's constructor name; the request's vfunction9 (+0x14, 0x00716950) is folded with
// tString::mStrLen.
// FUNCTION: STARFLEETOP 0x00572e56
void tGetAllNotifies::fn_00572e56( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetNotifies request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	fn_00572e56_notifies notifies;
	fpAsyncDatabase->vfunction21( (std::vector<tNotify>*)&notifies );
	nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse response( notifies );
	response.fn_00716310( 0 );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}
