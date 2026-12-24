//	unsorted/nAsyncCharacterProcedures__tUpdateCharacters.h
//
//	nAsyncCharacterProcedures::tUpdateCharacters, a procedure of the character server. Its
//	functions are in unsorted/nAsyncCharacterProcedures__tUpdateCharacters.cpp; its constructor
//	(0x00598402, which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_UpdateCharacters.cpp.
//	Not the database procedure nAsyncDatabaseProcedure::tUpdateCharacters.
//
//	Name from the exe's RTTI (.?AVtUpdateCharacters@nAsyncCharacterProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b3780 replaces only the destructor (slot 0,
//	0x0059850f); the destructor is 0x0059852b.

#if !defined( nAsyncCharacterProcedures__tUpdateCharacters_h )
#define nAsyncCharacterProcedures__tUpdateCharacters_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"

namespace nAsyncCharacterProcedures { class tUpdateCharacters; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tUpdateCharacters : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameters' types, as in the sibling procedures.
		tUpdateCharacters( void* relay, void* ctlr );
		virtual ~tUpdateCharacters();
		// The callbacks the constructor registers for messages 10 and 11.
		void fn_00598591( const nDataStore::tBuffer* pBuffer );
		void fn_00598650( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
		void* field_48;
		// The destructor 0x0059852b releases a counted address here.
		tSmartPtr<tObject_005d3679> field_4c;
		// The destructor destroys a request here inline: a vector at the request's +0x18
		// (0x0054d244, ~vector<tDatabaseObjectUpdate>), then ~tRequestWithResponse.
		// HYPOTHESIS: the type, from the destructor's calls.
		nStoredProcedureArguments::tUpdateCharactersRequest field_50;
	};

#endif
