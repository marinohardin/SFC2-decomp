// Unit:      unsorted/fn_005ACD98.cpp
// Functions: 0x005acd98 to 0x005acf64, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "unsorted/nAsyncMapProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c476f_Holder.h"
#include "unsorted/fn_005e5bd7_class.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Settings.h"
#include "unsorted/fn_00406003_append.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest__tResponse.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"

// HYPOTHESIS: the classes of the two members are not recovered. +0x44 is cast to the owner of the
// getter 0x005b776b, and the relay at +0x48 to the client map relay's class for slot 8, which
// returns the relay's name there.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005acd98
void nAsyncMapProcedures::tInitialize::fn_005acd98( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), ( (fn_005e5bd7_class*)fpMyRelay )->vfunction8(), ( (fn_005c476f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c476f() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}

// FUNCTION: STARFLEETOP 0x005ace51
void nAsyncMapProcedures::tInitialize::fn_005ace51( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tCampaignInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
	field_1c->fn_00714020( field_4c.Get(), 0x40, &request );
}

#include "unsorted/fn_005b74b8_owner.h"

// The callback for the campaign's info: hands it to the controller and asks for the map's description.
// FUNCTION: STARFLEETOP 0x005acebc
void nAsyncMapProcedures::tInitialize::fn_005acebc( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_50;

	( (fn_005b74b8_owner*)field_44 )->fn_005b74b8( field_50.m_10 );

	nStoredProcedureArguments::tMetaMapDescRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), false );

	fn_00719050();

	field_1c->fn_00714020( field_4c.Get(), 0x26, &request );
}

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The callback for the map's description: with no map stored yet it loads the campaign's map file
// for the starting date, else the current one, else the default, and stores the new description.
// HYPOTHESIS: the class caught. The handlers take 0x18 bytes by value and destroy them through
// ~tBaseException, which fits tValidationFailed but also tInvalidAccess.
// HYPOTHESIS: not exact only by size. The original runs on to 0x005ad2cd (873 bytes, as here), but
// the analysis splits off its tail after the catch handlers as a function at 0x005ad1c8, so only
// the first 612 bytes are compared, and those are equal.
// FUNCTION: STARFLEETOP 0x005acf64
void nAsyncMapProcedures::tInitialize::fn_005acf64( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapDescRequest::tResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	if( response.m_0c.m_48 == 0 && response.m_0c.m_4c == 0 )
	{
		if( field_44 )
		{
			std::string path;
			fn_005d481f()->GetValue( "Assets/Paths/Maps", &path );
			try
			{
				std::string file;
				switch( field_50.m_10.m_b8 )
				{
				case 0:
					file = field_50.m_10.m_68;
					break;
				case 2:
					file = field_50.m_10.m_88;
					break;
				default:
					file = field_50.m_10.m_78;
					break;
				}
				( (fn_005b776b_owner*)field_44 )->fn_005b754a( path + file );
			}
			catch( nException::tValidationFailed failed )
			{
				try
				{
					std::string file;
					fn_005d481f()->GetValue( "Assets/Files/CurMap", &file );
					( (fn_005b776b_owner*)field_44 )->fn_005b754a( path + file );
				}
				catch( nException::tValidationFailed failed )
				{
					( (fn_005b776b_owner*)field_44 )->fn_005b754a( "Default.mvm" );
				}
			}
		}
		field_1c8 = true;
		nStoredProcedureArguments::tMetaMapDescStore request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ), tMetaMapDesc( (void**)( (fn_005b789c_owner*)field_44 )->fn_005b789c(), ( (fn_005b78b9_owner*)field_44 )->fn_005b78b9(), true ) );
		field_1c->fn_00714020( field_4c.Get(), 0x28, &request );
	}
	else
	{
		if( !response.m_0c.m_50 )
			field_1c9 = true;
		fn_005ad503( (int32)response.m_0c.m_48, response.m_0c.m_4c );
	}
}
