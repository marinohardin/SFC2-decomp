// Unit:      unsorted/nAsyncClientMissionProcedures__tDisplayCampaignEvent_005EBA8F.cpp
// Functions: 0x005eba8f to 0x005ebda5, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/AccessPointer.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005cf073_owner.h"
#include "unsorted/fn_005eca87_class.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/nAsyncClientMissionProcedures__tDisplayCampaignEvent.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMyApp.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tPanelMgr.h"

// HYPOTHESIS: the object at 0x00898c28 is the application, as in unsorted/fn_0040C26C.cpp.
class fn_0040c28c_object;
extern fn_0040c28c_object g_00898c28;
extern char g_00c38458;		// "ASCIICharacterSet"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// Reads the campaign event and handles it by its first value.
// MATCH-ONLY: the exe folds the arguments' two getters with tHexPoint's (0x0055f269, 0x005e8f21);
// the casts here and below call them by the names they are claimed with.
// FUNCTION: STARFLEETOP 0x005eba8f
void nAsyncClientMissionProcedures::tDisplayCampaignEvent::fn_005eba8f( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kDisplayCampaignEvent" << nLog::report;

	nDataStore::tInput input( pBuffer );
	input >> field_4c;

	fn_00719050();

	switch( ( (const tHexPoint&)field_4c ).fn_0055f269() )
	{
	case 8:
		fn_005ebc34();
		break;
	case 4:
		fn_005ebb29();
		break;
	case 2:
		fn_005ebda5();
		break;
	}
}

// Shows the event for three seconds, and a second one when the event's second value is the
// player's.
// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005ebb29
void nAsyncClientMissionProcedures::tDisplayCampaignEvent::fn_005ebb29()
{
	if( gObject_0090b730.fn_0060ca4f() == 4 )
	{
		const tHexPoint& event = (const tHexPoint&)field_4c;
		fn_005eca87_class first( event.fn_005e8f21(), event.fn_0055f269() );
		( (tMyApp*)&g_00898c28 )->vfunction24();
		Sleep( 3000 );

		if( event.fn_005e8f21() == ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b() )
		{
			fn_005eca87_class second( event.fn_005e8f21(), 4 );
			( (tMyApp*)&g_00898c28 )->vfunction24();
			Sleep( 3000 );
			( (tPanelMgr*)fn_00607d61() )->fn_00609ed4();
		}
	}
}

// Shows the event when its second value is the player's; otherwise passes its name on and gives
// a message.
// MATCH-ONLY: the casts name the folded getter of the name's string (0x005cf073) by its one symbol.
// FUNCTION: STARFLEETOP 0x005ebc34
void nAsyncClientMissionProcedures::tDisplayCampaignEvent::fn_005ebc34()
{
	bool own = ( (const tHexPoint&)field_4c ).fn_005e8f21() == ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa4b();

	if( own )
		fn_005ebb29();
	else
	{
		fn_005eca87_class name( ( (const tHexPoint&)field_4c ).fn_005e8f21(), ( (const tHexPoint&)field_4c ).fn_0055f269() );
		if( !( (std::string*)( (fn_005cf073_owner&)name ).fn_005cf073() )->empty() )
			( (tPanelMgr*)fn_00607d61() )->fn_00609ef7( *(std::string*)( (fn_005cf073_owner&)name ).fn_005cf073() );

		if( g_00c38458 )
			fn_00607d61()->fn_0060a4b8( std::string( "Dr\374cken Sie die Leertaste, um fortzufahren..." ), 0xff );
		else
			fn_00607d61()->fn_0060a4b8( std::string( "Hit spacebar to continue..." ), 0xff );
	}
}

// Passes the event's name on and gives a message.
// FUNCTION: STARFLEETOP 0x005ebda5
void nAsyncClientMissionProcedures::tDisplayCampaignEvent::fn_005ebda5()
{
	const tHexPoint& event = (const tHexPoint&)field_4c;
	fn_005eca87_class name( event.fn_005e8f21(), event.fn_0055f269() );
	if( !( (std::string*)( (fn_005cf073_owner&)name ).fn_005cf073() )->empty() )
		( (tPanelMgr*)fn_00607d61() )->fn_00609ef7( *(std::string*)( (fn_005cf073_owner&)name ).fn_005cf073() );

	if( g_00c38458 )
		fn_00607d61()->fn_0060a4b8( std::string( "Dr\374cken Sie die Leertaste, um fortzufahren..." ), 0xff );
	else
		fn_00607d61()->fn_0060a4b8( std::string( "Hit spacebar to continue..." ), 0xff );
}
