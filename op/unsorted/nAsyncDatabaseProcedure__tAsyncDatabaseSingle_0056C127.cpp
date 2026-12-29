//	nAsyncDatabaseProcedure__tAsyncDatabaseSingle_0056C127.cpp
//
//	The destructor of nAsyncDatabaseProcedure::tAsyncDatabaseSingle (RTTI) and the function that
//	loads or creates its database.

#include <fstream>
#include <string>
#include <vector>

#include "unsorted/fn_00404230_open.h"

#include "Common/Settings.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// FUNCTION: STARFLEETOP 0x0056c127
// FUNCTION: STARFLEETOP 0x0056c143
nAsyncDatabaseProcedure::tAsyncDatabaseSingle::~tAsyncDatabaseSingle()
{
	if( fField20 && fField1C )
	{
		fn_00576475()->Save( fField08 );
	}
	fn_00576475()->CloseCurDB();
}

// Loads the saved database with this one's name, or makes a new one from the campaign file and
// saves it under that name.
// FUNCTION: STARFLEETOP 0x0056c1af
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::fn_0056c1af()
{
	fField20 = true;

	std::string directory;
	fn_005d481f()->GetValue( "Database/FileDB/Path", &directory );

	tSFCFileDatabaseMgr* manager = fn_00576475();
	manager->SetPath( directory );

	const std::vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo>& databases = manager->GetListOfDatabases( true );
	const nDatabase::tFileDatabaseMgr::tDatabaseInfo* found = 0;
	for( std::vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo>::const_iterator it = databases.begin(); it != databases.end(); ++it )
	{
		if( it->fField0c == fField08 )
		{
			found = it;
			break;
		}
	}

	if( found )
	{
		manager->Load( *found );
	}
	else
	{
		std::string path;
		fn_005d481f()->GetValue( "Assets/Paths/Campaigns", &path );
		std::string file;
		fn_005d481f()->GetValue( "ServerSetup/Settings/CampaignFile", &file );
		path += file;
		std::ifstream in( path.c_str(), std::ios::in | std::ios::binary );
		tCampaignInfo info( in );
		manager->fn_00576602( info );
		manager->Save( fField08 );
	}

	fDatabase = static_cast<fn_0056c414_Database*>( manager->GetCurDB() );
}
