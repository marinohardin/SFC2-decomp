//	nAsyncCharacterProcedures__tGetCharacterMedals.h
#if !defined( nAsyncCharacterProcedures__tGetCharacterMedals_h )
#define nAsyncCharacterProcedures__tGetCharacterMedals_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterMedals : public nSwitch::tAsyncProcedure
	{
	public:
		tGetCharacterMedals();
		virtual ~tGetCharacterMedals();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterMedalsRequest field_48;
	};
}

#endif
