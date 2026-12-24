//	nAsyncCharacterProcedures__tGetCharacterPosition.h
//
#if !defined( nAsyncCharacterProcedures__tGetCharacterPosition_h )
#define nAsyncCharacterProcedures__tGetCharacterPosition_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterPosition : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterPosition();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterPositionRequest field_48;

	public:
		tGetCharacterPosition();
		// HYPOTHESIS: the callback for the request: reads it and sends its own to the address
		// 0x005d2d7e returns.
		void fn_00594b3b( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer, which the constructor registers under 0x11.
		void fn_00594c11( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
