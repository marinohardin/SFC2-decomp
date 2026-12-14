#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddItem.h"

// Name from the exe's RTTI (.?AVtGetClientCharacter@nAsyncCharacterProcedures@@). Only what the
// destructor needs is declared yet.
namespace nAsyncCharacterProcedures
{

	class tGetClientCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetClientCharacter();

		// HYPOTHESIS: the destructor shows only the members it destroys: a counted address at
		// +0x4c, the request at +0x50 and a tAddItem at +0x80. The words between are not known.
		int32u field_44;
		int32u field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		nStoredProcedureArguments::tGetClientCharacterRequest field_50;
		int32u field_7c;
		tAddItem field_80;
	};

	// FUNCTION: STARFLEETOP 0x00595cda
	// FUNCTION: STARFLEETOP 0x00595cf6
	tGetClientCharacter::~tGetClientCharacter()
	{
	}

}
