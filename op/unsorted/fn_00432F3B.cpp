// Unit:      unsorted/fn_00432F3B.cpp
// Functions: 0x00432f3b to 0x00432fcf, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner is unknown; both globals are the string class 0x0060f810 assigns.
#include "unsorted/fn_0060f640_str.h"

extern fn_0060f640_str g_008f5b20;
extern fn_0060f640_str g_008f5b2c;












// The class is in unsorted/fn_00432f3b_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00432f3b_owner.h"




// FUNCTION: STARFLEETOP 0x00432f3b
fn_0060f640_str &fn_00432f3b_owner::fn_00432f3b(const char *a1, const char *a2)
{
	g_008f5b20.fn_0060f810(a1);
	return g_008f5b2c.fn_0060f810(a2);
}

#include "unsorted/tNetControl.h"
#include "unsorted/c_008cc580.h"
#include "unsorted/c_0043127f_node.h"
#include "Common/Thread/Optex.h"

extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern const char *g_0083ec94;	// "Modem Session"
extern const char *g_0083ec9c;	// "Serial Session"
extern c_008cc580 *g_008cc580;
extern tOptex g_008fe8d8;
extern bool g_008f5b89;

// FUNCTION: STARFLEETOP 0x00432f5a
const char *tNetControl::fn_00432f5a()
{
	if( g_008f5b3c == 3 )
	{
		return g_0083ec94;
	}
	if( g_008f5b3c == 4 )
	{
		return g_0083ec9c;
	}
	if( !g_008f5b20.fn_0060f6e0() )
	{
		char buffer[ 260 ];
		g_008cc580->fn_vtbl_20( "Network", "SessionName", "Session", buffer, sizeof( buffer ) - 1 );
		g_008f5b20.fn_0060f810( buffer );
	}
	return g_008f5b20.fn_0060f6d0();
}

// FUNCTION: STARFLEETOP 0x00432fcf
void tNetControl::fn_00432fcf( int aPlayer, unsigned char aValue )
{
	c_0043127f_node *node = fn_004314f5( aPlayer );
	if( !node )
	{
		fn_0043127f();
		node = fn_004314f5( aPlayer );
		if( !node )
		{
			return;
		}
	}
	node->field_6C = aValue;
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}

