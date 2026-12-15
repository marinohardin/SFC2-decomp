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

namespace nAsyncCharacterProcedures { class tGetCharacters; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetCharacters : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacters();

	protected:
		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		int8u field_44[0x50 - 0x44];
	};

// HYPOTHESIS: 0x50 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncCharacterProcedures_tGetCharacters_size_is_0x50[ sizeof( nAsyncCharacterProcedures::tGetCharacters ) == 0x50 ? 1 : -1 ];

#endif
