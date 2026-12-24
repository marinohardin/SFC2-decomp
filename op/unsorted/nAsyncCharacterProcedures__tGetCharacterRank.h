//	nAsyncCharacterProcedures__tGetCharacterRank.h
//
#if !defined( nAsyncCharacterProcedures__tGetCharacterRank_h )
#define nAsyncCharacterProcedures__tGetCharacterRank_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterRank : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterRank();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterRankRequest field_48;

	public:
		tGetCharacterRank();
		// HYPOTHESIS: the callback for the request: reads it and sends its own to the address
		// 0x005d2d7e returns.
		void fn_005950ce( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer, which the constructor registers under 0x15.
		void fn_005951a4( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
