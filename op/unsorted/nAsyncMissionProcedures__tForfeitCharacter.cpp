#include <string>

#include "Switch/AsyncProcedure.h"

#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"
// The class is in unsorted/nStoredProcedureArguments__tForfeitEvent.h; empty lines keep the line numbers.









// Name from the exe's RTTI (.?AVtForfeitCharacter@nAsyncMissionProcedures@@).
// HYPOTHESIS: member layout from the destructor 0x0057b021.
namespace nAsyncMissionProcedures { class tForfeitCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tForfeitCharacter();
	protected:
		int32 field_44;
		nStoredProcedureArguments::tForfeitEvent field_48;
		std::string field_78;
		std::string field_88;
	};
}

// FUNCTION: STARFLEETOP 0x0057b005
// FUNCTION: STARFLEETOP 0x0057b021
nAsyncMissionProcedures::tForfeitCharacter::~tForfeitCharacter()
{
}
