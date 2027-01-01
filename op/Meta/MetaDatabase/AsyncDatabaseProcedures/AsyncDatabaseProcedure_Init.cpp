// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDatabaseProcedure_Init.cpp
// Functions: 0x00573e8e to 0x00573f6d, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDatabaseProcedure_Init.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Settings.h"
#include "unsorted/fn_00549d90_owner.h"
#include "unsorted/fn_00549df6_owner.h"
#include "unsorted/fn_0054a64b_owner.h"
#include "unsorted/fn_00574fc1_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/tCampaignInfo.h"
#include <fstream>
#include "unsorted/fn_00404230_open.h"	// MATCH-ONLY: the claimed basic_filebuf::open
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00573e82 _$E25
fn_004bd431_Object g_00573e82_object;

// The SDK's template bodies, left by Common/Callback.h and Common/MemberCallback.h to their users.
template< typename tnResult >
tCallback<tnResult>::~tCallback() {}
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction ) {}
// The original's assertions record the validates on lines 34, 35 and 82.
// FUNCTION: STARFLEETOP 0x00573e8e
nAsyncDatabaseProcedure::tInit::tInit( tAsyncDatabase* pDB, void* relay ) : tAsyncDatabaseProcedure( pDB ),
	field_48( relay )
{
	validate( pDB );
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInit,const nDataStore::tBuffer*>( this, fn_00573f6d ) );
	fn_00719050();
}

// MATCH-ONLY: only the deleting destructor is claimed. The call at 0x00573f54 goes to
// 0x00560585, which the harness knows as the base's destructor.
// FUNCTION: STARFLEETOP 0x00573f51
nAsyncDatabaseProcedure::tInit::~tInit()
{
}

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();
// MATCH-ONLY: defined in unsorted/fn_0047D000.cpp (0x0047dd68); declared before its first use.
template<> std::vector<tCampaignInfo>::~vector();

// HYPOTHESIS: the callback that starts the database: stores the campaign file's info when the
// database has none, brings it up to date with the file and the settings, and tells the relay.
// FUNCTION: STARFLEETOP 0x00573f6d
void nAsyncDatabaseProcedure::tInit::fn_00573f6d( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();

	std::vector<tCampaignInfo> dbCampaignInfo;
	fpAsyncDatabase->vfunction20( &dbCampaignInfo, 0 );
	std::vector<tCampaignInfo>::iterator campaignInfo = dbCampaignInfo.begin();

	std::string path;
	std::string fileName;
	std::istream* file = NULL;

	fn_005d481f()->GetValue( "Assets/Paths/Campaigns", &path );
	if( fn_005d481f()->CheckSectionName( "ServerSetup/Settings/CampaignFile" ) )
	{
		fn_005d481f()->GetValue( "ServerSetup/Settings/CampaignFile", &fileName );
		path += fileName;
		file = new std::ifstream( path.c_str(), std::ios::in | std::ios::binary );
	}

	if( campaignInfo == dbCampaignInfo.end() )
	{
		tCampaignInfo newCampaignInfo( *file );
		fpAsyncDatabase->vfunction35( &newCampaignInfo );

		fpAsyncDatabase->vfunction20( &dbCampaignInfo, 0 );
		campaignInfo = dbCampaignInfo.begin();
		validate( campaignInfo != dbCampaignInfo.end() );
	}

	if( file )
	{
		((fn_00549d90_owner*)campaignInfo)->fn_00549d90( file );
		delete file;
	}

	long playersMax = 0;
	long playersLoggedOnMax = 0;
	fn_005d481f()->GetValue( "Character/General/PlayersMax", &playersMax );
	fn_005d481f()->GetValue( "Character/General/PlayersLoggedOnMax", &playersLoggedOnMax );
	((fn_00549df6_owner*)campaignInfo)->fn_00549df6( playersMax );
	((fn_0054a64b_owner*)campaignInfo)->fn_0054a64b( playersLoggedOnMax );
	fpAsyncDatabase->vfunction48( campaignInfo );

	tCampaignInfo currentCampaignInfo;
	fpAsyncDatabase->vfunction2( &currentCampaignInfo );
	((fn_00574fc1_owner*)field_48)->fn_00574fc1();
}
