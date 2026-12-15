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

namespace nAsyncCharacterProcedures { class tGetCharactersForUpdate; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetCharactersForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharactersForUpdate();

	protected:
		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		int8u field_44[0x54 - 0x44];
	};

// HYPOTHESIS: 0x54 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncCharacterProcedures_tGetCharactersForUpdate_size_is_0x54[ sizeof( nAsyncCharacterProcedures::tGetCharactersForUpdate ) == 0x54 ? 1 : -1 ];

#endif
