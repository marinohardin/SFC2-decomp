// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_CreateCharacter.cpp
// Functions: 0x005609ee to 0x005609ee, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tCreateCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0040503b.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/fn_0054a624_owner.h"
#include "unsorted/fn_0054a637_owner.h"
#include "unsorted/fn_00555759_owner.h"
#include "unsorted/fn_00555ba7_owner.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tServCharacter.h"

// MATCH-ONLY: defined in unsorted/fn_0047D000.cpp (0x0047dd68) and unsorted/fn_0053F000.cpp
// (0x0053f4ea); declared before their first use, so that they are called out of line.
template<> std::vector<tCampaignInfo>::~vector();
template<> std::vector<tServCharacter>::~vector();

namespace nAsyncDatabaseProcedure
{

// The callback for the request: creates the character the request describes and answers with it.
// The status says why it was refused: 4 for a text that differs from the campaign's (+0xf8), 3 when
// the campaign's count at +0x138 has reached +0x13c, 7 when vfunction60 finds a character for the log
// on name, 1 for a number that is not in the campaign's list at +0xa8, 6 for a name with a reserved
// prefix, 5 when vfunction61 finds a character for the name. The flag 0x0042a41a skips the checks.
// MATCH-ONLY: the linker folded getters this calls with others of the same code; the casts reach
// them under the names the symbol table has: the request's character (+0x18, 0x0055e877) and the
// request's vfunction9 (+0x14, 0x00716950). The other casts reach functions claimed on stand-ins for
// tClientCharacter, tServCharacter, tCampaignInfo, the request and the response.
// HYPOTHESIS: the response's constructor takes the request; its parameter is declared as a number.
// FUNCTION: STARFLEETOP 0x005609ee
void tCreateCharacter::fn_005609ee( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tCharacterRequest request;
	input >> request;

	fn_00719050();
	fn_0042a480_object& requested = (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
	int32 status = 0;
	std::vector<tCampaignInfo> campaignInfos;
	tCampaignInfo* campaignInfo = NULL;
	std::vector<tServCharacter> characters;

	if( !requested.FUN_0042a41a() )
	{
		fpAsyncDatabase->vfunction20( &campaignInfos, 0 );
		campaignInfo = campaignInfos.begin();
#line 66
		validate( campaignInfo );
#line 64 "AsyncDatabaseProcedure_CreateCharacter.cpp"
		if( !campaignInfo->m_f8.empty() && campaignInfo->m_f8.compare( *(const std::string*)( (fn_00555ba7_owner&)request ).fn_00555ba7() ) != 0 )
		{
			status = 4;
		}
		else if( !( (fn_0054a637_owner*)campaignInfo )->fn_0054a637() )
		{
			status = 3;
		}
		else
		{
			( (std::vector<fn_0054340c_owner>&)characters ).clear();
			fpAsyncDatabase->vfunction60( requested.FUN_0042a99a(), &characters );
			if( characters.size() != 0 )
			{
				status = 7;
			}
			else
			{
				for( std::vector<long>::iterator it = campaignInfo->m_a8.begin(); it != campaignInfo->m_a8.end(); ++it )
				{
					status = 1;
					if( requested.FUN_0042aa2b() == *it )
					{
						status = 0;
						break;
					}
				}
				if( status == 0 )
				{
					char* serverPrefix = " *~Server~* ";
					int serverLength = strlen( serverPrefix );
					char* aiPrefix = " *~AICharacter~* ";
					int aiLength = strlen( aiPrefix );
					if( fn_0040503b( requested.FUN_0042aa0b().substr( 0, serverLength ), serverPrefix )
						|| fn_0040503b( requested.FUN_0042aa0b().substr( 0, aiLength ), aiPrefix ) )
					{
						status = 6;
					}
					else
					{
						( (std::vector<fn_0054340c_owner>&)characters ).clear();
						fpAsyncDatabase->vfunction61( requested.FUN_0042aa0b(), &characters );
						if( characters.size() != 0 )
							status = 5;
					}
				}
			}
		}
	}

	nStoredProcedureArguments::tCharacterRequest::tCharacterResponse response( (int32)&request );
	if( status == 0 )
	{
		tServCharacter character( false );
		( (fn_005430ad_owner&)character ).fn_005435ca( requested.FUN_0042a99a() );
		( (fn_005430ad_owner&)character ).fn_005436bf( requested.FUN_0042aa0b() );
		( (fn_005430ad_owner&)character ).fn_00543702( requested.FUN_0042aa2b() );
		( (fn_005430ad_owner&)character ).fn_00543a02( requested.FUN_0042aa2b() );
		( (fn_005430ad_owner&)character ).fn_00543720( 0 );
		( (fn_005430ad_owner&)character ).fn_00543671( requested.FUN_0042a41a() );
		( (fn_005430ad_owner&)character ).fn_00543ae2( requested.FUN_0042ada1() );
		fpAsyncDatabase->vfunction29( &character );
		if( campaignInfo )
			( (fn_0054a624_owner*)campaignInfo )->fn_0054a624();
		( (fn_00555759_owner&)response ).fn_00555759( (const tObject_00543551*)&character );
	}
	if( campaignInfo )
		fpAsyncDatabase->vfunction48( campaignInfo );
	response.fn_00716310( status );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
