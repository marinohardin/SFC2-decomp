// Unit:      Source/MetaClient/MetaClientCharacter/CharacterLogOnRelayC.cpp
// Functions: 0x005f132a to 0x005f15a5, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

class tCharacterLogOnRelayC;

namespace nAsyncClientCharacterProcedures
{
	// HYPOTHESIS: the callee at 0x005f0baf is this class's constructor; the symbol table
	// lists it under the member callback template whose vtable it stores. Only the size
	// (0x4c) and the two constructor arguments are known.
	class tCharacterLoggedOn
	{
	public:
		tCharacterLoggedOn( tCharacterLogOnRelayC* relay, void* arg );

		char	pad00[0x4c];
	};
}

// HYPOTHESIS: only the members this function reads are declared; names and types unknown.
class tCharacterLogOnRelayC
{
public:
	void fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out );

	char	pad00[0xd0];
	void*	field_d0;
};

// FUNCTION: STARFLEETOP 0x005f144d
void tCharacterLogOnRelayC::fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out )
{
	*out = new nAsyncClientCharacterProcedures::tCharacterLoggedOn( this, field_d0 );
}
