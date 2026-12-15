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

namespace nAsyncCharacterProcedures { class tKillCharacters; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tKillCharacters : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tKillCharacters();

	protected:
		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		int8u field_44[0x50 - 0x44];
	};

// HYPOTHESIS: 0x50 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncCharacterProcedures_tKillCharacters_size_is_0x50[ sizeof( nAsyncCharacterProcedures::tKillCharacters ) == 0x50 ? 1 : -1 ];

#endif
