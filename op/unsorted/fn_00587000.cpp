// Unit:      unsorted/fn_00587000.cpp
// Functions: 0x00587100 to 0x0058730c, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tAssignShip.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00527afe_Holder.h"
#include "unsorted/fn_00557dc2_owner.h"
#include "unsorted/fn_005a8a34_owner.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tMetaSpecLoader.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tShipRelayS.h"
#include "unsorted/tSpecEntry.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: asks for the ship to be created, with two values of the request, scaled by the factor
// when the economic status counts, and two of the relay's settings.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x0055e617,
// 0x00559cb4, 0x0055e877, 0x00527afe, 0x00719490) and the vector's push_back as the claim of its
// body (0x00557dc2) declares it; tObject_005d27f1 is laid out as fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x00587100
void nAsyncShipProcedures::tAssignShip::fn_00587100()
{
	fn_00719050();

	int first = ( (tObject_00528ddb&)field_44 ).fn_0055e617();
	int second = ( (tSpecEntry&)field_44 ).fn_00559cb4();
	if( field_80 == 1 )
	{
		first = first * field_7c;
		second = second * field_7c;
	}

	tMetaSpecLoader::tCreateShipParams params;
	params.field_0c = first;
	params.field_10 = second;
	params.field_14 = ( (fn_005a8a34_owner&)( (tShipRelayS*)field_84 )->fn_0058dbc3() ).fn_005a8a51();
	params.field_18 = ( (fn_005a8a34_owner&)( (tShipRelayS*)field_84 )->fn_0058dbc3() ).fn_005a8a6e();
	params.field_1c = 0x76;
	params.field_20 = 1;

	fn_005578b0_Vector ships;
	( (fn_00557dc2_owner*)&ships )->fn_00557dc2( (int)&params );

	nStoredProcedureArguments::tCreateShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xa ), (int32u)( (fn_00527afe_Holder&)field_44 ).fn_00527afe(), ships, (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2bdc().Get(), 2, &request );
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005872f4
void fn_005872f4()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00587300
void fn_00587300()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058730c
void fn_0058730c()
{
	atexit(fn_004bd431);
}
