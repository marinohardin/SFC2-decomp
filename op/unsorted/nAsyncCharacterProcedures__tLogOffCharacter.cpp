// Unit:      unsorted/nAsyncCharacterProcedures__tLogOffCharacter.cpp
// Functions: 0x005970fe to 0x0059711a, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is declared yet.
namespace nAsyncCharacterProcedures { class tLogOffCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tLogOffCharacter();
	};
}

// FUNCTION: STARFLEETOP 0x005970fe
// FUNCTION: STARFLEETOP 0x0059711a
nAsyncCharacterProcedures::tLogOffCharacter::~tLogOffCharacter()
{
}
