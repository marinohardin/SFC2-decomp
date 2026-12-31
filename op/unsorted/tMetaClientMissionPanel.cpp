// Unit:      unsorted/tMetaClientMissionPanel.cpp
// Functions: 0x005ed022 to 0x005ed351, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00607d61_class.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tSFCPushBtn.h"

#include "Tiger/tstring.h"

class fn_004d3ef7_object;

char fn_0040503b( const std::string& param_1, char* param_2 );
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );
void fn_004d33d4( long id, tString text );

extern const char* g_00876e44[7];
extern const char* g_00876e60[7];
#include "unsorted/g_00c39410_Owner.h"
// HYPOTHESIS: 22 pairs whose first word is a button's control name; the second is not read here.
extern const char* g_00876e84[22][2];
void fn_004d353e( long arg1, long arg2 );
void fn_004d32c4( const char* name );
void fn_004d3306( long name );
// HYPOTHESIS: two globals whose addresses are passed to fn_004d31ed and fn_004d3278; their types
// are not known.
extern char g_00876e80[];
extern char g_0085c9f0[];

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// HYPOTHESIS: an object with seven strings after its first word; its class is not known.
class fn_005ed03e_owner
{
public:
	~fn_005ed03e_owner();

	int field_00;
	std::string field_04[7];
};

// FUNCTION: STARFLEETOP 0x005ed03e
fn_005ed03e_owner::~fn_005ed03e_owner()
{
}

// FUNCTION: STARFLEETOP 0x005ed022
// FUNCTION: STARFLEETOP 0x005ed051
tMetaClientMissionPanel::~tMetaClientMissionPanel()
{
    tOptex::tGuard guard( &field_b8 );

    for ( int i = 0; i < 7; i++ )
    {
        fn_004d35fa( g_00876e44[i] );
    }
}

// HYPOTHESIS: the IDs are the panel's buttons: 0x1001c to 0x10022 show a mission, 0x1002a to 0x10030
// give one up, and 0x10031 redraws the list.
// FUNCTION: STARFLEETOP 0x005ed106
void tMetaClientMissionPanel::fn_slot14( long id, long, long, long, long, long, long, long )
{
    switch ( id )
    {
    case 0x10031:
        fn_slot19();
        fn_slot18();
        break;
    case 0x1002a:
    case 0x1002b:
    case 0x1002c:
    case 0x1002d:
    case 0x1002e:
    case 0x1002f:
    case 0x10030:
        fn_005ed1b7();
        field_d8.fn_005efb0d( id - 0x1002a );
        break;
    case 0x1001c:
    case 0x1001d:
    case 0x1001e:
    case 0x1001f:
    case 0x10020:
    case 0x10021:
    case 0x10022:
        fn_005ed1b7();
        field_d0->dc_ClearCurrentPanel();
        field_d8.fn_005efaf1( id - 0x1001c );
        break;
    }
}

// FUNCTION: STARFLEETOP 0x005ed188
void tMetaClientMissionPanel::fn_slot15( void )
{
    if ( field_d8.fn_005ef99f() )
    {
        if ( ( (fn_00607d61_class*) fn_00607d61() )->dc_GetCurrentPanelNumber() == 1 )
        {
            ( (fn_00607d61_class*) fn_00607d61() )->dc_SelectPanel( 0 );
        }
    }
}

// FUNCTION: STARFLEETOP 0x005ed1b7
void tMetaClientMissionPanel::fn_005ed1b7()
{
    for ( int i = 0; i < 22; i++ )
    {
        // MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
        tSFCPushBtn* button = dynamic_cast<tSFCPushBtn*>( ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c39410_Owner::g_00c39410.c_str(), (long) g_00876e84[i][0] ) );
        if ( button )
        {
            // HYPOTHESIS: the tVisNotifiee (a tNotifiee) tValueBtn holds at +0x110 (unsorted/tValueBtn.h).
            ( (tNotifiee*) ( (char*) button + 0x110 ) )->fn_004a0384();
            button->vfunction13();
            button->vfunction15( true );
        }
    }
}

// FUNCTION: STARFLEETOP 0x005ed21c
void tMetaClientMissionPanel::fn_slot18( void )
{
    tOptex::tGuard guard( &field_b8 );

    fn_004d31ed( g_00c39410_Owner::g_00c39410.c_str(), 1, g_00876e80, 800, 600 );

    // The name is destroyed before the guard leaves, so it has a scope of its own.
    {
        std::string name;
        bool flag = false;
        for ( int i = 0; i < 7; i++ )
        {
            field_d8.fn_005ef938( name, i );
            field_d8.fn_005ef958( flag, i );
            if ( !fn_0040503b( name, "" ) )
            {
                fn_004d3278( (long) g_00876e44[i], (long) g_00876e60[i], 0, (long) g_0085c9f0, (long) g_00876e80, fn_slot17(), fn_slot16() );
                fn_004d33d4( 0x10023 + i, name.c_str() );
                if ( !flag )
                {
                    fn_004d34c5( 0x1002a + i, true );
                }
            }
        }
    }

    guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005ed351
void tMetaClientMissionPanel::fn_slot19( void )
{
    tOptex::tGuard guard( &field_b8 );

    fn_004d32c4( g_0085c9f0 );

    for ( int i = 0; i < 7; i++ )
    {
        fn_004d3306( (long) g_00876e44[i] );
    }

    guard.Leave();
}
