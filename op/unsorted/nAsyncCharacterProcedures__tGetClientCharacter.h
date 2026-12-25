//	unsorted/nAsyncCharacterProcedures__tGetClientCharacter.h
//
//	nAsyncCharacterProcedures::tGetClientCharacter, a procedure of the character server. Its
//	constructor (0x00595b91, which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_GetClientCharacter.cpp.
//
#if !defined( nAsyncCharacterProcedures__tGetClientCharacter_h )
#define nAsyncCharacterProcedures__tGetClientCharacter_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddItem.h"

class tServCharacter;

// Name from the exe's RTTI (.?AVtGetClientCharacter@nAsyncCharacterProcedures@@).
namespace nAsyncCharacterProcedures { class tGetClientCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameters' types; the constructor checks them as "relay" and "ctlr".
		tGetClientCharacter( void* relay, void* ctlr );
		virtual ~tGetClientCharacter();
		// The callbacks the constructor registers for messages 9 and 10. The one for 8 is
		// claimed as fn_00595d6a_object::fn_00595d6a.
		void fn_00595e48( const nDataStore::tBuffer* pBuffer );
		void fn_00595f23( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the parameters and results of these three, from the calls in the two
		// callbacks. The names are not known.
		void fn_00595feb();
		void fn_0059607d();
		void fn_00596119( std::vector<tServCharacter>& characters, tAddItem& clientCharacters );

		// HYPOTHESIS: the types of the first two. The destructor destroys a counted address at
		// +0x4c, the request at +0x50 and a tAddItem at +0x80. The word between is not known.
		void* field_44;
		void* field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		nStoredProcedureArguments::tGetClientCharacterRequest field_50;
		int32u field_7c;
		tAddItem field_80;
		// The character in field_80 that waits for its map hex: 0x00595e48 sets it to the first,
		// 0x00595f23 steps it by 0xf8 bytes and compares it with the end.
		tClientCharacter* field_90;
	};
}

#endif
