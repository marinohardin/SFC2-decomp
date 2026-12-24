// Unit:      unsorted/nAsyncCharacterProcedures__tConnectPlayer.cpp
// Functions: 0x00591dae to 0x00591dae, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"

// HYPOTHESIS: only what the destructor needs is declared: the request at +0x4c, after eight bytes
// of which nothing is known here.
namespace nAsyncCharacterProcedures { class tConnectPlayer : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tConnectPlayer();

	protected:
		int32 field_44;
		int32 field_48;
		nStoredProcedureArguments::tCharacterRequest field_4c;
	};
}

// FUNCTION: STARFLEETOP 0x00591dae
nAsyncCharacterProcedures::tConnectPlayer::~tConnectPlayer()
{
}
