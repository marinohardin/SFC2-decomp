//	nAsyncCharacterProcedures__tGetCharacterPrestige.h
//
#if !defined( nAsyncCharacterProcedures__tGetCharacterPrestige_h )
#define nAsyncCharacterProcedures__tGetCharacterPrestige_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterPrestige : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterPrestige();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterPrestigeRequest field_48;

	public:
		tGetCharacterPrestige();
		// HYPOTHESIS: the callback for the request: reads it and sends its own to the address
		// 0x005d2d7e returns.
		void fn_00594e0c( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer, which the constructor registers under 0x13.
		void fn_00594ee2( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
