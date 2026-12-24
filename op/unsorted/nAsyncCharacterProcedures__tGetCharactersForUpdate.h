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
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"

namespace nAsyncCharacterProcedures { class tGetCharactersForUpdate; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetCharactersForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		// 0x00595595
		tGetCharactersForUpdate( void* relay, void* ctlr );
		virtual ~tGetCharactersForUpdate();
		// HYPOTHESIS: the callback for the characters' answer (0x005957e5).
		void fn_005957e5( const nDataStore::tBuffer* pBuffer );

	protected:
		int8u field_44[0x4c - 0x44];
		// The destructor 0x005956be releases a counted address here.
		tSmartPtr<tObject_005d3679> field_4c;
		// The destructor destroys a request here inline: a vector at the request's +0x18
		// (0x0053d691, ~vector<tID>), then ~tRequestWithResponse.
		// HYPOTHESIS: the type. tGetClientCharacterRequest has this layout; the original's
		// request class for this procedure is not declared yet.
		nStoredProcedureArguments::tGetClientCharacterRequest field_50;
	};

#endif
