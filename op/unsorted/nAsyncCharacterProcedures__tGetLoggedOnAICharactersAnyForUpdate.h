//	nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.h
//
#if !defined( nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate_h )
#define nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate_h

#include "Switch/AsyncProcedure.h"

class fn_0059af50_owner;

namespace nAsyncCharacterProcedures { class tGetLoggedOnAICharactersAnyForUpdate; }

// HYPOTHESIS: the callback belongs to tGetLoggedOnAICharactersAnyForUpdate (RTTI name): it
// follows that class's destructor, as 0x005954b7 follows tGetCharacters. Defined by its
// qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		// 0x0059646b; 0x0059aeec allocates 0x60 bytes for one.
		tGetLoggedOnAICharactersAnyForUpdate( fn_0059af50_owner* owner );
		void fn_0059661f( const nDataStore::tBuffer* pBuffer );
		virtual ~tGetLoggedOnAICharactersAnyForUpdate();	// 0x00596524

	protected:
		// HYPOTHESIS: a tGetAllLoggedOnAICharactersForUpdate, from the response the callback
		// reads; that class declares no stream functions yet, so no member of it can be.
		int8u field_44[4];
		// HYPOTHESIS: the rest of the 0x60 bytes.
		int8u field_48[0x18];
	};

#endif
