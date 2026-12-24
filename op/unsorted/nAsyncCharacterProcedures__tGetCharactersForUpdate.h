//	unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate.h
//
//	nAsyncCharacterProcedures::tGetCharactersForUpdate, a procedure of the character server. Its
//	functions are in unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate.cpp; its
//	constructor (0x00595595, which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_GetCharactersForUpdate.cpp.
//	Not the database procedure nAsyncDatabaseProcedure::tGetCharactersForUpdate.
//
//	Name from the exe's RTTI (.?AVtGetCharactersForUpdate@nAsyncCharacterProcedures@@, derived
//	from nSwitch::tAsyncProcedure). Its vtable 0x007b359c replaces only the destructor (slot 0,
//	0x005956a2); the destructor is 0x005956be.

#if !defined( nAsyncCharacterProcedures__tGetCharactersForUpdate_h )
#define nAsyncCharacterProcedures__tGetCharactersForUpdate_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

namespace nAsyncCharacterProcedures { class tGetCharactersForUpdate; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetCharactersForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameters' types and names, as in tGetCharacters.
		tGetCharactersForUpdate( void* relay, void* ctlr );
		virtual ~tGetCharactersForUpdate();
		// The callback the constructor registers for message 9.
		void fn_00595724( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the characters' answer (0x005957e5).
		void fn_005957e5( const nDataStore::tBuffer* pBuffer );

	protected:
		// The names are from the constructor's validates; the types are not known.
		void* fMyRelay;
		void* fMyCtlr;
		// The destructor 0x005956be releases a counted address here.
		tSmartPtr<tObject_005d3679> field_4c;
		// The destructor destroys a request here inline: a vector at the request's +0x18
		// (0x0053d691, ~vector<tID>), then ~tRequestWithResponse.
		// The type is the one whose constructor (0x00553757) this class's constructor calls.
		nStoredProcedureArguments::tGetCharactersRequest field_50;
	};

#endif
