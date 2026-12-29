// Unit:      unsorted/nAsyncMapProcedures__tRandomNews_005B286E.cpp
// Functions: 0x005b286e to 0x005b2d56, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include <string>

#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/nAsyncMapProcedures__tRandomNews.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tMapRelayS.h"

// Gives out one of 21 news texts, chosen at random, about a random empire and map position.
// HYPOTHESIS: field_44 is the map relay; the object 0x005c19a3 returns makes the texts.
// FUNCTION: STARFLEETOP 0x005b286e
void nAsyncMapProcedures::tRandomNews::fn_005b286e( const nDataStore::tBuffer* pBuffer )
{
	int story = rand() % 21;
	fn_005c19a3_Object* texts = (fn_005c19a3_Object*)field_44->fn_005c19a3();
	std::string name = fn_005b2d2c();
	tHexPoint position = fn_005b2d56();

	switch( story )
	{
	case 0:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bea13( name, position ), 1, 2, 4, 0 );
		break;
	case 1:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bebef( position ), 1, 3, 4, 0 );
		break;
	case 2:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bed95( position ), 1, 0, 4, 0 );
		break;
	case 3:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bef3b( position ), 1, 4, 4, 0 );
		break;
	case 4:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf0e1( position ), 1, 0, 4, 0 );
		break;
	case 5:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf287(), 1, 5, 4, 0 );
		break;
	case 6:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf35d( position ), 1, 4, 4, 0 );
		break;
	case 7:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf503( position ), 1, 4, 4, 0 );
		break;
	case 8:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf6a9( position ), 1, 3, 4, 0 );
		break;
	case 9:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf84f( position ), 1, 4, 4, 0 );
		break;
	case 10:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bf9f5( position ), 1, 4, 4, 0 );
		break;
	case 11:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bfb9b( position ), 1, 4, 4, 0 );
		break;
	case 12:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bfd41( position ), 1, 3, 4, 0 );
		break;
	case 13:
		fn_005a616c_class().fn_005a61c0( texts->fn_005bfee7( position ), 1, 2, 4, 0 );
		break;
	case 14:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c008d( position ), 1, 3, 4, 0 );
		break;
	case 15:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c0233( position ), 1, 2, 4, 0 );
		break;
	case 16:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c03d9( position ), 1, 4, 4, 0 );
		break;
	case 17:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c057f( position ), 1, 4, 4, 0 );
		break;
	case 18:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c0725( name ), 1, 4, 4, 0 );
		break;
	case 19:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c087e( position ), 1, 3, 4, 0 );
		break;
	case 20:
		fn_005a616c_class().fn_005a61c0( texts->fn_005c0a24(), 1, 2, 4, 0 );
		break;
	}

	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x005b2d2c
std::string nAsyncMapProcedures::tRandomNews::fn_005b2d2c()
{
	return ( (tMapCtlrS*)field_48 )->fn_005bac96( rand() % 16 );
}

// FUNCTION: STARFLEETOP 0x005b2d56
tHexPoint nAsyncMapProcedures::tRandomNews::fn_005b2d56()
{
	return tHexPoint(
		(unsigned int)rand() % ( (fn_005b789c_owner*)field_48 )->fn_005b789c(),
		(unsigned int)rand() % ( (fn_005b78b9_owner*)field_48 )->fn_005b78b9() );
}
