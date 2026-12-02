#include "Switch/AsyncProcedure.h"

namespace nAsyncCharacterProcedures
{

class tCreateAICharacter : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tCreateAICharacter();
};

}

using namespace nAsyncCharacterProcedures;

// HYPOTHESIS: the original destructor (0x005922b3, 167 bytes) also destroys members at +0x4c..+0x80
// whose types are not recovered; they are left out here and that address is not claimed.
// MATCH-ONLY: the body is empty only because those members are unknown; the deleting destructor
// (call the destructor, test the flag, delete) is exact from it.
// FUNCTION: STARFLEETOP 0x00592297
tCreateAICharacter::~tCreateAICharacter()
{
}
