// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_LogOnCharacter.cpp
// Functions: 0x00564356 to 0x00564356, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tLogOnCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054a68c_owner.h"
#include "unsorted/fn_0054a6bd_owner.h"
#include "unsorted/fn_00555759_owner.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tServCharacter.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The library's members this unit calls; they are defined in unsorted/fn_0047D000.cpp (0x0047dd68,
// 0x0047ddb1) and unsorted/fn_0053F000.cpp (0x0053f4ea).
template<> std::vector<tCampaignInfo>::~vector();
template<> std::vector<tCampaignInfo>::iterator std::vector<tCampaignInfo>::erase( iterator first, iterator last );
template<> std::vector<tServCharacter>::~vector();

// MATCH-ONLY: the linker folded the getter of the request's character (+0x18) with the one claimed
// on tGetCharactersRequest (0x0055e877); the cast calls it by that name. The character's own
// members are claimed on a stand-in for tClientCharacter.
#define REQUESTED_CHARACTER ( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() )

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: answers with the status 3 when the test 0x0054a6bd of
// the campaign fails, 8 when the database does not give exactly one character, 10 when the flag
// 0x005433dd tests is set and 4 when the user is banned; otherwise it updates the character and
// the campaign in the database and tells the notifiers.
// MATCH-ONLY: the other casts reach functions claimed on stand-ins for tCampaignInfo,
// tServCharacter and the response, and the request's vfunction9 (+0x14), folded with
// tString::mStrLen (0x00716950).
// HYPOTHESIS: the response's constructor takes the request; its parameter is declared as a number.
// The original's assertions record the validates on lines 63 and 153.
// FUNCTION: STARFLEETOP 0x00564356
void tLogOnCharacter::fn_00564356( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tCharacterRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tCharacterRequest::tCharacterResponse response( (int32)&request );
	( (fn_00555759_owner&)response ).fn_005557ab( (const tClientCharacter&)REQUESTED_CHARACTER );

	int32 status = 0;
	std::vector<tCampaignInfo> campaignInfos;
	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction20( &campaignInfos, 1 );
#line 63
	validate( campaignInfos.begin() != campaignInfos.end() );
	tCampaignInfo* campaignInfo = campaignInfos.begin() != campaignInfos.end() ? campaignInfos.begin() : NULL;

	if( campaignInfo != NULL && !( (fn_0054a6bd_owner*)campaignInfo )->fn_0054a6bd() )
	{
		status = 3;
	}
	else
	{
		fn_0042a480_object& requested = REQUESTED_CHARACTER;
		fpAsyncDatabase->vfunction60( requested.FUN_0042a99a(), &characters );

		if( characters.size() != 1 )
		{
			status = 8;
		}
		else if( characters.begin()->fn_005433dd() )
		{
			status = 10;
		}
		else if( fpAsyncDatabase->vfunction66( REQUESTED_CHARACTER.FUN_0042a92f(), REQUESTED_CHARACTER.FUN_0042aa0b(), REQUESTED_CHARACTER.FUN_0042a99a() ) )
		{
			fn_00404e8a( fn_00404e8a( nLog::info << "CS:LogOnCharacter: User is banned from this server: ",
				REQUESTED_CHARACTER.FUN_0042a99a() ) << "@", REQUESTED_CHARACTER.FUN_0042a92f() ) << nLog::report;
			status = 4;
		}
		else
		{
			std::vector<tServCharacter>::iterator character = characters.begin();
			tServCharacter characterStore;
			fpAsyncDatabase->vfunction26( character, &characterStore );

			( (fn_005430ad_owner&)characterStore ).fn_00543af1( REQUESTED_CHARACTER.FUN_0042a92f() );
			( (fn_005430ad_owner&)characterStore ).fn_00543649( true );
			( (fn_005430ad_owner&)characterStore ).fn_0054360a();
			( (fn_005430ad_owner&)characterStore ).fn_00543bdd( false );
			fpAsyncDatabase->vfunction42( characterStore );
			( (fn_00555759_owner&)response ).fn_00555759( (const tObject_00543551*)&characterStore );

			campaignInfos.clear();
			fpAsyncDatabase->vfunction20( &campaignInfos, 0 );
#line 153
			validate( campaignInfos.begin() != campaignInfos.end() );
			if( campaignInfos.begin() != campaignInfos.end() )
			{
				std::vector<tCampaignInfo>::iterator currentInfo = campaignInfos.begin();
				( (fn_0054a68c_owner*)currentInfo )->fn_0054a68c();
				fpAsyncDatabase->vfunction48( currentInfo );
			}

			tNotifierAgent notifier;
			notifier.fn_005cbce6( characterStore.GetID() );
		}
	}

	response.fn_00716310( status );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}
#line 125 "AsyncDatabaseProcedure_LogOnCharacter.cpp"

}
