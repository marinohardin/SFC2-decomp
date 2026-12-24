//	unsorted/nAsyncCharacterProcedures__tKillCharacters.h
//
//	nAsyncCharacterProcedures::tKillCharacters, a procedure of the character server. Its
//	functions are in unsorted/nAsyncCharacterProcedures__tKillCharacters.cpp; its constructor
//	(0x00596cf0, which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_KillCharacters.cpp.
//	Not the database procedure nAsyncDatabaseProcedure::tKillCharacters.
//
//	Name from the exe's RTTI (.?AVtKillCharacters@nAsyncCharacterProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b36a4 replaces only the destructor (slot 0,
//	0x00596de9); the destructor is 0x00596e05.

#if !defined( nAsyncCharacterProcedures__tKillCharacters_h )
#define nAsyncCharacterProcedures__tKillCharacters_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"

namespace nAsyncCharacterProcedures { class tKillCharacters; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tKillCharacters : public nSwitch::tAsyncProcedure
	{
	public:
		tKillCharacters( void* relay, void* ctlr );
		virtual ~tKillCharacters();
		// The handlers of messages 0xb and 0xc.
		void fn_00596e58( const nDataStore::tBuffer* buffer );
		void fn_00596f43( const nDataStore::tBuffer* buffer );

	protected:
		void* field_44;
		void* field_48;
		// HYPOTHESIS: the destructor (0x00596e05) destroys +0x4c+0x18 and then calls
		// tRequestWithResponse's destructor on +0x4c, which is what an inlined
		// tKillCharactersRequest destructor does; the class would then end at 0x74.
		nStoredProcedureArguments::tKillCharactersRequest field_4c;
	};

// HYPOTHESIS: 0x74 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncCharacterProcedures_tKillCharacters_size_is_0x74[ sizeof( nAsyncCharacterProcedures::tKillCharacters ) == 0x74 ? 1 : -1 ];

#endif
