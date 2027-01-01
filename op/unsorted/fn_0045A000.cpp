// Unit:      unsorted/fn_0045A000.cpp
// Functions: 0x0045a0f1 to 0x0045a37b, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the message's inline destructor, which 0x0045a112 has expanded.
#define CREATE_SHIP_INLINE_DTOR
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00419be0_owner.h"
#include "unsorted/tNetMsg_kSelectMap.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"
#include "unsorted/tNetControl.h"

int fn_0043244f();
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
const char *fn_0060e0cf( short aIndex );

#include "unsorted/fn_0045a0f1_owner.h"

extern tEntityMgr g_008e1060;
extern fn_0040a621_List g_008949a0;

// MATCH-ONLY: reads a value for 0x0045a112, which never sets the values before it sends them. It
// loads two of them, each on its own from the same address, as when each read has an array of its
// own. With the index by reference the index gets edi and gNetControl's address ebx, as in the
// original; with arrays in the function itself the two registers are exchanged.
// HYPOTHESIS: three values, by the room on the stack; what the original had here is not known.
inline int fn_inline_value( const int &index )
{
	int values[3];
	return values[index];
}

// FUNCTION: STARFLEETOP 0x0045a0f1
void fn_0045a0f1_owner::fn_0045a0f1()
{
	// MATCH-ONLY: the original loads gNetControl into ecx for the call, as for a member of
	// tNetControl that never reads this; the callee is claimed as a free function.
	if ( m_c >= ((int (__fastcall *)(tNetControl *))fn_0043244f)( &gNetControl ) && m_0 )
	{
		m_8 = 1;
		m_12 = 1;
	}
}

// Sends a player the message that creates each ship of the local team's list, then the one that
// names the session's script.
// FUNCTION: STARFLEETOP 0x0045a112
void fn_004587a5_Object::fn_0045a112( int aPlayer )
{
	tNetMsg_kSelectMap mapMsg;
	char *session = gNetControl.fn_00432cea();
	if( session )
	{
		std::vector<int> *ships = gObject_0090be60->fn_00426f1a( gObject_0092deb4->vfunction33() );
		if( ships )
		{
			int index = 0;
			for( std::vector<int>::iterator it = ships->begin(); it != ships->end(); ++it )
			{
				tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( *it );
				tNetMsg_kCreateShipFromSpec msg;
				tShipSpecs specs;
				if( g_008949a0.dc_FindShipSpecs( ship->field_87d, &specs ) )
				{
					msg.field_0x4 = ship->fCurrPos;
					msg.field_0x10.mSet( 0.0f, 0.0f, 0.0f );
					msg.field_0x1c = ship->field_0x90;
					msg.field_0x20 = ship->fID;
					msg.field_0x40 = ship->fField5C;
					msg.field_0x41 = ship->fBelongsToHumanFleet;
					msg.field_0x44 = ship->fTeam;
					msg.field_0x4c = ship->vfunction44();
					strcpy( msg.field_0x74, ship->vfunction42() );
					msg.field_0x274 = fn_inline_value( index );
					msg.field_0x48 = fn_inline_value( index );
					msg.field_0x27c = ( (fn_00419be0_owner *)ship )->fn_00419be0();
					specs.fn_00408ff5( &msg.field_0x24, 2 );
					gNetControl.mQueueMsg( &msg, 0xd, aPlayer, -1, 0.0 );
					index++;
				}
			}
		}
		mapMsg.field_10 = "";
		if( *(short *)( session + 0xe0 ) )
		{
			mapMsg.field_38 = fn_0060e0cf( *(short *)( session + 0xe0 ) );
			gNetControl.mQueueMsg( &mapMsg, 0x3c, aPlayer, -1, 100.0 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0045a37b
tNetMsg_kSelectMap::tNetMsg_kSelectMap()
{
}
