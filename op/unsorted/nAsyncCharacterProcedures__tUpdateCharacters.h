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

namespace nAsyncCharacterProcedures { class tUpdateCharacters; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tUpdateCharacters : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tUpdateCharacters();

	protected:
		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		int8u field_44[0x54 - 0x44];
	};

// HYPOTHESIS: 0x54 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncCharacterProcedures_tUpdateCharacters_size_is_0x54[ sizeof( nAsyncCharacterProcedures::tUpdateCharacters ) == 0x54 ? 1 : -1 ];

#endif
