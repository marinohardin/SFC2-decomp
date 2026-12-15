// Unit:      unsorted/tNotify.cpp
// Functions: 0x005475ba to 0x00547b25, 22 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_GET
#include "Common/BaseTypes.h"
#include "unsorted/tNotify.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

// FUNCTION: STARFLEETOP 0x005475ba
tNotify::tNotify()
{
}

// FUNCTION: STARFLEETOP 0x005475fa
// FUNCTION: STARFLEETOP 0x00547687
tNotify::~tNotify()
{
}

// FUNCTION: STARFLEETOP 0x00547712
void tNotify::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	// HYPOTHESIS: the word at +0x84 is a member of tNotify after a 0x30-byte tUniqueName. The
	// shared header still gives tUniqueName 0x34 bytes, so it is read through field_54.
	output << field_48 << field_4c << field_50 << field_54
		<< *(const int32u*)( (const byte*)&field_54 + 0x30 );
}

// FUNCTION: STARFLEETOP 0x00547769
void tNotify::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	// HYPOTHESIS: the int32u members are read through the long operator (0x00535998).
	input >> (int32s&)field_48 >> field_4c >> (int32s&)field_50 >> field_54
		>> *(int32s*)( (byte*)&field_54 + 0x30 );
}

// FUNCTION: STARFLEETOP 0x00547a10
const char* tNotify::SQLTableName() const
{
	return "Notify";
}

// FUNCTION: STARFLEETOP 0x00547a16
const char* tNotify::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, Category, NotifyEvent, ExtraID, NameToNotifySize, NameToNotify, DataID ) ";
}

// HYPOTHESIS: a byte getter of a class that is not identified (no vtable slot, no caller
// recorded), so it is written as a __fastcall function taking the object; the original was
// probably an inline member emitted out of line.
// FUNCTION: STARFLEETOP 0x00547a20
byte __fastcall fn_00547a20(const void *pObject)
{
	return *((const byte *)pObject + 0x4c);
}

// HYPOTHESIS: returns the address of a member at +0x54 of an unidentified class (no vtable
// slot, no caller recorded), so it takes the object as the getter above does.
// FUNCTION: STARFLEETOP 0x00547a24
void *__fastcall fn_00547a24(void *pObject)
{
	return (byte *)pObject + 0x54;
}

// HYPOTHESIS: a dword getter at +0x84 of an unidentified class (no vtable slot, no caller
// recorded), so it takes the object as the getters above do; the member's type is not known.
// FUNCTION: STARFLEETOP 0x00547a28
unsigned long __fastcall fn_00547a28(const void *pObject)
{
	return *(const unsigned long *)((const byte *)pObject + 0x84);
}
