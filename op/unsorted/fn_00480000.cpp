// Unit:      unsorted/fn_00480000.cpp
// Functions: 0x004802f4 to 0x00480ba3, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>
#include "Common/Exceptions/BaseException.h"
#include "unsorted/tShip.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/tState_Skirmish.h"
#include "Tiger/tstring.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_0058b4b8_owner.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tShipSystemMask.h"

long fn_004d338b( long arg1 );
long __fastcall fn_005c7fb3( char* param_1 );

// HYPOTHESIS: adds the ships the players chose for a team. The ship's setters are claimed on
// placeholder classes (c_00546027, c_00546296), and the ship vector's push_back on another.
// FUNCTION: STARFLEETOP 0x004802f4
void tState_Skirmish::fn_004802f4( tPlayingTeamInfo *team, int index, int *param_3 )
{
	tShip ship;
	for( int i = 0; i < 3; i++ )
	{
		if( ((fn_00482eef_Object *)field_0x1154)->fn_00482e71( index, i ) != "" && ((fn_00482eef_Object *)field_0x1154)->fn_00482f23( index, i ) )
		{
			++*param_3;
			tString name = ((fn_00482eef_Object *)field_0x1154)->fn_00482e71( index, i );
			std::string spec( name.mCharStr() );
			( (c_00546296 *)&ship )->fn_00546799( spec );
			tShipSystemMask mask = ((fn_00482eef_Object *)field_0x1154)->fn_00482f85( index, i );
			( (c_00546027 *)&ship )->fn_00546480( (int)mask.fn_00447ce4() );
			( (c_00546027 *)&ship )->fn_00546325( (int)mask.fn_00447cf2() );
			( (c_00546027 *)&ship )->fn_00546787( (int)mask.fn_00447ceb() );
			{
				nDatabase::tID id( *param_3 );
				ship.SetID( id );
			}
			( (fn_00483376_owner *)&team->field_0x3c )->fn_00483376( (int)&ship );
		}
	}
}

// HYPOTHESIS: adds the ships of a computer team, built from the setup controls, with the clock
// set to another date for the time of each build.
// FUNCTION: STARFLEETOP 0x004804c5
void tState_Skirmish::fn_004804c5( tPlayingTeamInfo *team, int index )
{
	tShip ship;
	int slot = index - 1;
	for( int i = 0; i < 3; i++ )
	{
		if( i < field_0x1200[slot] + 1 )
		{
			int low = fn_004d338b( 0x10042 + index ) + 3;
			int high = fn_004d338b( 0x10047 + index ) + 3;
			int kind = 0;
			switch( field_0x1214[slot] )
			{
			case 0:
				kind = 1;
				break;
			case 1:
				kind = 0;
				break;
			case 2:
				kind = 2;
				break;
			case 3:
				kind = 2;
				break;
			}
			if( low < 3 )
				low = 3;
			if( low > 12 )
				low = 12;
			if( high < 3 )
				high = 3;
			if( high > 12 )
				high = 12;
			tMetaSpecLoader::tCreateShipParams params( 0, 2000, low, high, kind, 0x76 );
			tCurrentTime time( fn_005c7fb3( (char*) &gObject_0090b730 ), 1, 1, 0, 0, 7, 25, 100 );
			tCurrentTime saved = field_0x12ac->fn_0058b4b8();
			field_0x12ac->fn_0058b484( time );
			field_0x12ac->fn_0058be95( ship, team->field_0x1c, params, 1 );
			field_0x12ac->fn_0058b484( saved );
			( (fn_00483376_owner *)&team->field_0x3c )->fn_00483376( (int)&ship );
		}
	}
}

// HYPOTHESIS: the object is a tSetupScript; fn_005EE000.cpp declares it with this class.
class fn_00534f60_owner;
extern fn_00534f60_owner g_00c2f468;

// HYPOTHESIS: hands the name and the ID of each ship to the setup script. The symbol table calls
// this nDataStore::tStreamable::~tStreamable, from the vftable the inlined copy of the ID stores.
// MATCH-ONLY: the original reads shipID.GetObjectID(). The linker shares that body with
// tBaseException::GetFile (0x006fd600, both return the field at +0x0c), and the symbol table has
// only the second name, so the call is written with it, as in fn_005CBA1F.cpp.
// FUNCTION: STARFLEETOP 0x00480abf
void tState_Skirmish::fn_00480abf( int param_1, const std::vector< class tShip > & ships, bool param_3 )
{
	int index = 0;
	for( std::vector< tShip >::const_iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		std::string name = ship->fn_00546296();
		nDatabase::tID shipID = ship->GetID();
		int32u id = (int32u)( (nException::tBaseException &)shipID ).tBaseException::GetFile();
		if( param_3 )
			( (tSetupScript &)g_00c2f468 ).fn_0053535f( param_1, name.c_str(), index, 0, 0, id );
		else
			( (tSetupScript &)g_00c2f468 ).fn_0053533e( name.c_str(), index, 0, 0, id );
		index++;
	}
}
