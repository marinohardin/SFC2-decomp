// Unit:      unsorted/nAsyncCharacterProcedures__tGetClientCharacter_0059607D.cpp
// Functions: 0x0059607d to 0x00596119, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nAsyncCharacterProcedures__tGetClientCharacter.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005541af_vector.h"

// Answers the request the procedure was started with: the result and the characters found.
// FUNCTION: STARFLEETOP 0x0059607d
void nAsyncCharacterProcedures::tGetClientCharacter::fn_0059607d()
{
	fn_00719050();

	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response( field_80 );
	response.fn_00716310( field_7c );

	nSwitch::tRequestWithResponse* request = &field_50;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}

// Makes a client character of each character found and adds it to the list.
// HYPOTHESIS: the list is seen through the class that 0x005541af is claimed on.
// FUNCTION: STARFLEETOP 0x00596119
void nAsyncCharacterProcedures::tGetClientCharacter::fn_00596119( std::vector<tServCharacter>& characters, tAddItem& clientCharacters )
{
	for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
	{
		tClientCharacter character( (const tObject_00543551*)it );
		( (fn_005541af_vector*)&clientCharacters )->fn_005541af( (int)&character );
	}
}
