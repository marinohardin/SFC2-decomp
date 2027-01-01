// Unit:      unsorted/tNotify.cpp
// Functions: 0x005475ba to 0x00547b25, 22 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_GET
// MATCH-ONLY: the two SQL functions destroy the buffer's vector through the folded 0x00571a7a,
// claimed as fn_005717f7_vector's destructor. The buffer's member is declared as that type, as in
// tNewsStory.cpp, and the buffer's functions that use the vector's own are left out.
#include "unsorted/fn_005717f7_vector.h"
#define DATASTORE_FOLDED_BUFFER_VECTOR
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "Common/BaseTypes.h"
#include "unsorted/tNotify.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tState_Tactical.h"
#include "Common/DynamicAllocator.h"
#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/fn_00715ac0_object.h"

#include "unsorted/fn_00402fe2_sstream.h"

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL functions
// below as in the original.
inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

// MATCH-ONLY: the vector's clear (0x0053f461) is claimed on a placeholder class of the same
// layout; the cast reaches it under that name, for 0x005477b6 and 0x005478ba.
inline void nDataStore::tBuffer::Clear()
{
	((fn_0053f5ad_owner*)&fBuffer)->fn_0053f461();
}

// MATCH-ONLY: the SDK's inline Put, which the header leaves out with the vector's type above;
// StreamOut (0x00547712) expands it.
inline void nDataStore::tBuffer::Put( byte data )
{
	((std::vector<byte>*)&fBuffer)->push_back( data );
}

// FUNCTION: STARFLEETOP 0x005475ba
tNotify::tNotify()
{
}

// FUNCTION: STARFLEETOP 0x00547616
tNotify::tNotify( int32 category, int32 notifyEvent, int32 extraID,
	nSwitch::tUniqueName nameToNotify, int32 dataID )
	: field_48( category ), field_4c( notifyEvent ), field_50( extraID ),
	  field_54( nameToNotify ), field_84( dataID )
{
}

// FUNCTION: STARFLEETOP 0x005475fa
// FUNCTION: STARFLEETOP 0x00547687
tNotify::~tNotify()
{
}

// HYPOTHESIS: the parameter is the other tNotify; it is a long because the caller at 0x005cc8a2
// passes one.
// FUNCTION: STARFLEETOP 0x005476c9
char tNotify::fn_005476c9( long other )
{
	const tNotify* pOther = (const tNotify*)other;
	if( field_48 == pOther->field_48 && field_4c == pOther->field_4c && field_50 == pOther->field_50
		&& ((fn_00715ac0_object*)&field_54)->fn_00715ac0( (long)&pOther->field_54 )
		&& *(const int32u*)( (const byte*)&field_54 + 0x30 )
			== *(const int32u*)( (const byte*)&pOther->field_54 + 0x30 ) )
	{
		return 1;
	}
	return 0;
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

// FUNCTION: STARFLEETOP 0x005477b6
void tNotify::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillInsertStream( SQL );

	// HYPOTHESIS: the casts; the exe writes the category and the event as ints, the extra ID as
	// a long.
	*SQL << (int)field_48 << ", " << (int)field_4c << ", " << (int32s)field_50 << ", ";

	output << field_54;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	buffer.Clear();

	*SQL << field_84 << " )";
}

// FUNCTION: STARFLEETOP 0x005478ba
void tNotify::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	*SQL << "Category=" << (int)field_48 << ", NotifyEvent=" << (int)field_4c
		 << ", ExtraID=" << (int32s)field_50 << ", ";

	output << field_54;
	fn_00573882()->fn_00573a8a( SQL, "NameToNotifySize", "NameToNotify", buffer, 0 );
	buffer.Clear();

	*SQL << "DataID=" << field_84;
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

// The linker shares it with tCameraMgrEx::vfunction9, which reads the same offset.
// FUNCTION: STARFLEETOP 0x00547a1c
eNotifyCategory tNotify::fn_00547a1c() const
{
	return *(const eNotifyCategory*)( (const char*)this + 0x48 );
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

template<> void tClassAllocator<tNotify>::mAssignAllocID( iAllocatorID allocID );

// MATCH-ONLY: the SDK's template constructor, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x00547a2f
template<>
tClassAllocator<tNotify>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tNotify ), this );
}

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x00547a6b
template<>
tAllocatedClass* tClassAllocator<tNotify>::mAllocate()
{
	tNotify* pClass = new tNotify();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// FUNCTION: STARFLEETOP 0x00547ab7
template<>
void tClassAllocator<tNotify>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not
// defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00547b01
void fn_00547b01()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00547b0d
void fn_00547b0d()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00547b19
void fn_00547b19()
{
	atexit(fn_004bd431);
}

// The adjustor thunk of the deleting destructor, in the tStreamable vftable.
// FUNCTION: STARFLEETOP 0x00547b25 ??_EtNotify@@W7AEPAXI@Z
