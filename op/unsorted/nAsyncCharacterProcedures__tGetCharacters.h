//	unsorted/nAsyncCharacterProcedures__tGetCharacters.h
//
//	nAsyncCharacterProcedures::tGetCharacters, a procedure of the character server. Its functions
//	are in unsorted/nAsyncCharacterProcedures__tGetCharacters.cpp; its constructor (0x00595271,
//	which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_GetCharacters.cpp.
//	Not the database procedure nAsyncDatabaseProcedure::tGetCharacters.
//
//	Name from the exe's RTTI (.?AVtGetCharacters@nAsyncCharacterProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b3570 replaces only the destructor (slot 0,
//	0x0059536a); the destructor is 0x00595386.

#if !defined( nAsyncCharacterProcedures__tGetCharacters_h )
#define nAsyncCharacterProcedures__tGetCharacters_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"

namespace nAsyncCharacterProcedures { class tGetCharacters; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetCharacters : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacters();
		// HYPOTHESIS: the callback for the answer (0x005954b7).
		void fn_005954b7( const nDataStore::tBuffer* pBuffer );

	protected:
		int8u field_44[0x4c - 0x44];
		// The destructor 0x00595386 destroys a request here inline: a vector at the request's
		// +0x18 (0x0053d691, ~vector<tID>), then ~tRequestWithResponse.
		// HYPOTHESIS: the type. tGetClientCharacterRequest has this layout; the request may
		// instead be tGetCharactersRequest, whose members are not declared yet.
		nStoredProcedureArguments::tGetClientCharacterRequest field_4c;
	};

#endif
