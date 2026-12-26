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
		// HYPOTHESIS: on the same class: it reads the request at +0x44 that 0x0059661f answers.
		void fn_0059655f( const nDataStore::tBuffer* pBuffer );
		void fn_0059661f( const nDataStore::tBuffer* pBuffer );
		virtual ~tGetLoggedOnAICharactersAnyForUpdate();	// 0x00596524

	protected:
		// HYPOTHESIS: a tGetAllLoggedOnAICharactersForUpdate, from the response the callback
		// reads. Kept as bytes: the destructor and the callbacks reach it through casts.
		int8u field_44[4];
		// HYPOTHESIS: the rest of the 0x60 bytes.
		int8u field_48[0x18];
	};

#endif
