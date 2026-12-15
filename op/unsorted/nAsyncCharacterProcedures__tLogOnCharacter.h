//	unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h
//
//	nAsyncCharacterProcedures::tLogOnCharacter, a procedure of the character server. Its
//	functions are in unsorted/nAsyncCharacterProcedures__tLogOnCharacter.cpp; its constructor
//	(0x005974ed, which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_LogOnCharacter.cpp.
//	Not the database procedure nAsyncDatabaseProcedure::tLogOnCharacter.
//
//	Name from the exe's RTTI (.?AVtLogOnCharacter@nAsyncCharacterProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b36fc replaces only the destructor (slot 0,
//	0x00597621); the destructor is 0x0059763d.

#if !defined( nAsyncCharacterProcedures__tLogOnCharacter_h )
#define nAsyncCharacterProcedures__tLogOnCharacter_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"

namespace nAsyncCharacterProcedures { class tLogOnCharacter; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tLogOnCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tLogOnCharacter();

	protected:
		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		int8u field_44[0x274 - 0x44];
	};

// HYPOTHESIS: 0x274 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncCharacterProcedures_tLogOnCharacter_size_is_0x274[ sizeof( nAsyncCharacterProcedures::tLogOnCharacter ) == 0x274 ? 1 : -1 ];

#endif
