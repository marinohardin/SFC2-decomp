// Unit:      unsorted/tMetaClientMissionPanel.cpp
// Functions: 0x005ed022 to 0x005ed351, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"

#include "Tiger/tstring.h"

class fn_004d3ef7_object;

char fn_0040503b( const std::string& param_1, char* param_2 );
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );
void fn_004d33d4( long id, tString text );

extern const char* g_00876e44[7];
extern const char* g_00876e60[7];
extern std::string g_00c39410;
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

// FUNCTION: STARFLEETOP 0x005ed21c
void tMetaClientMissionPanel::fn_slot18( void )
{
    tOptex::tGuard guard( &field_b8 );

    fn_004d31ed( g_00c39410.c_str(), 1, g_00876e80, 800, 600 );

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
