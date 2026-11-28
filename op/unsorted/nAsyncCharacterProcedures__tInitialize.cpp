#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncCharacterProcedures@@).
namespace nAsyncCharacterProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	};
}

using namespace nAsyncCharacterProcedures;

// FUNCTION: STARFLEETOP 0x00596858
// FUNCTION: STARFLEETOP 0x00596874
tInitialize::~tInitialize()
{
}
