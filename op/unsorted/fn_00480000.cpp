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
