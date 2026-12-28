// Unit:      Meta/Servers/ServerManager.cpp
// Functions: 0x005d428b to 0x005d4523, 4 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#define SWITCH_UNNAMED_MEMBERS 1
#define SWITCH_CREATE_MEMBERS 1
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/WON/WONInterSwitchConnection.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/fn_005d3c8b_Record.h"
#include "unsorted/fn_005d479b_owner.h"
#include "unsorted/fn_005d5643_object.h"
#include "unsorted/fn_005d580b_owner.h"
#include "unsorted/fn_00727a30_owner.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tServerManager.h"
#include "unsorted/tServerWatchdog.h"

// MATCH-ONLY: the original inlines the smart pointer's constructor (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Starts the thread pool and the switch: a central switch, one connected to the campaign's
// address, or one connected to the central switch the settings name.
// HYPOTHESIS: field_34 is the list iterator 0x00714130 returns; the header has it as a long.
// MATCH-ONLY: the casts reach the callees on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005d428b
void tServerManager::fn_005d428b()
{
	long createCentralSwitch = 0;

	tThreadPool::Instance()->Startup();
	nLog::report( nLog::info << "ServerManager started" );

	fn_005d481f()->GetValue( "ServerSetup/Settings/CreateCentralSwitch", &createCentralSwitch );
	if( createCentralSwitch )
	{
		nSwitch::tSwitch::fn_00713b60();
	}
	else if( field_14 )
	{
		fn_006cf290_object address( ( (fn_00727a30_owner*)&field_14->m_178 )->fn_00727a30() );
		nSwitch::tSwitch::fn_00713c60( new tWONInterSwitchConnection( address ) );
	}
	else
	{
		fn_005d481f()->GetValue( "ServerSetup/Settings/CentralSwitchName", &field_20 );
		field_1d = true;
		if( !( ( (fn_005d479b_owner*)( (fn_005d580b_owner*)(tOptex*)fn_005d5643() )->fn_005d580b() )->fn_005d479b() == 0 ) )
		{
			nException::tValidationFailed failed(
				"*( tWonLogon::Instance()->SetupComplete() ) == WONAPI::WS_Success",
				"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\ServerManager.cpp", 307 );
			failed.ReportException();
		}
		nSwitch::tSwitch::fn_00713c60( new tWONInterSwitchConnection( field_20 ) );
		(std::list< tCallback< long >* >::iterator&)field_34 = nSwitch::tSwitch::fn_00713b20()->fn_00714130( field_30 );
	}

	( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2a41();
}

// False while the switch's address for a running watchdog passes the test of 0x00717950.
// HYPOTHESIS: the elements of field_04 are the watchdogs 0x005d3cc3 puts there.
// FUNCTION: STARFLEETOP 0x005d449a
bool tServerManager::fn_005d449a()
{
	for( tServerWatchdog** i = (tServerWatchdog**)field_04.m_first; i != (tServerWatchdog**)field_04.m_last; ++i )
	{
		if( (*i)->vfunction8() )
		{
			tSmartPtr<nSwitch::tAddress> address = nSwitch::tSwitch::fn_00713b20()->fn_00713fd0(
				*(const nSwitch::tUniqueName*)(*i)->vfunction7() );
			if( address.Get()->fn_00717950() )
			{
				return false;
			}
		}
	}
	return true;
}

// Starts the watchdogs the settings switch on, and tells the callback how far the start has come.
// MATCH-ONLY: the casts: 0x005d46a1 is claimed on fn_0090e008_class, another view of this class, and
// the vector's one destructor (0x00571a7a) on fn_005717f7_vector. fn_005d3c8b_Record is
// tServerInitInfo, whose constructor (0x005d3c8b) is claimed on it with flags where this passes
// counts: the bool references hand over the low bytes unconverted, as the original does.
// FUNCTION: STARFLEETOP 0x005d4523
void tServerManager::fn_005d4523( tCallback<tServerInitInfo>* callback )
{
	fn_005717f7_vector launch;
	std::vector<std::string> names;
	fn_005d481f()->GetList( "ServerSetup/Launch", (std::vector<long>*)&launch, &names );

	for( unsigned int i = 0; i < ( (std::vector<long>&)launch ).size(); i++ )
	{
		if( ( (std::vector<long>&)launch )[i] )
		{
			tServerWatchdog* serverWatchdog = (tServerWatchdog*)( (fn_0090e008_class*)this )->fn_005d46a1( names[i] );
			// MATCH-ONLY: validate(), written out for the original's file name and line.
			if( !serverWatchdog )
			{
				nException::tValidationFailed failed( "serverWatchdog",
					"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\ServerManager.cpp", 377 );
				failed.ReportException();
			}
			if( callback )
			{
				unsigned int steps = ( (std::vector<long>&)launch ).size();
				fn_005d3c8b_Record info( *(const std::string*)serverWatchdog->vfunction6(), (bool&)i, (bool&)steps );
				callback->Callback( (tServerInitInfo&)info );
			}
			serverWatchdog->vfunction4();
		}
	}
}
