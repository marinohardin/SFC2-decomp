#include <string>

#include "Switch/AsyncProcedure.h"

// Names from the exe's RTTI. HYPOTHESIS: the event's size is the space up to the next member;
// only its destructor (0x00550a7f) is used here.
namespace nStoredProcedureArguments { class tForfeitEvent
	{
	public:
		~tForfeitEvent();
	protected:
		int8u field_00[0x30];
	};
}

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
