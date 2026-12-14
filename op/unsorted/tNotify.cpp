// Unit:      unsorted/tNotify.cpp
// Functions: 0x005475ba to 0x00547b25, 22 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/BaseTypes.h"
#include "unsorted/tNotify.h"

// FUNCTION: STARFLEETOP 0x005475ba
tNotify::tNotify()
{
}

// FUNCTION: STARFLEETOP 0x005475fa
// FUNCTION: STARFLEETOP 0x00547687
tNotify::~tNotify()
{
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
