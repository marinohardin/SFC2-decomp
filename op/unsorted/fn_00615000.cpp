// Unit:      unsorted/fn_00615000.cpp
// Functions: 0x00615023 to 0x00615ff0, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#define fn_006141b0_class_RECORD	// MATCH-ONLY: for 0x00615140
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00614460_Error.h"
#include "unsorted/fn_00616d30_Data.h"
#include "Common/DataStore/Streamable.h"
#include <dplay.h>

extern c_tNetControl_8D00 *g_00c3b628;

void fn_006123b0( const char* pText );

// HYPOTHESIS: the analysis ends this function at 0x00615123, after its catch block. The bytes up to
// there match this body; the return path after it, and so the result, is not compared.
// FUNCTION: STARFLEETOP 0x00615060
long fn_0060f950_Object::fn_00615060( const GUID* guid, char* password )
{
	long hr;
	DPSESSIONDESC2 desc;
	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	desc.guidInstance = *guid;
	desc.lpszPasswordA = password;
	try
	{
		hr = ( (fn_0060f950_Object *)g_00c3b628 )->fn_00614d70( &desc, 1 );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "mDPJoinSession failed", fn_00619a20_Context() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}

// HYPOTHESIS: gives the text of a DirectPlay result.
fn_0060f640_str fn_006173a0( long hr );

// HYPOTHESIS: the player callback 0x00615140 hands to EnumPlayers.
int __stdcall fn_0061a180( unsigned long player, unsigned long type, const void* pName, unsigned long flags, void* pContext );

// MATCH-ONLY: the insert the original calls for the map at +0x80, under the name the symbol table
// has for it.
typedef std::map<const type_info *, nDataStore::tStreamable::tObjectIDInfo>::_Imp fn_0061b7f0_tree;
template<> fn_0061b7f0_tree::_Pairib fn_0061b7f0_tree::insert( const value_type& _V );

// HYPOTHESIS: the map at +0x80 holds a record for each player, by its id.
// MATCH-ONLY: map's operator[], written on that insert.
class fn_00615140_map : public std::map<long, fn_006141b0_class*>::_Imp
{
public:
	__forceinline fn_0061b7f0_tree::_Pairib	insertValue( const value_type& value )
	{
		return ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
	}
	__forceinline fn_006141b0_class*&	operator[]( const long& key )
	{
		return ( **(iterator *)&insertValue( value_type( key, (fn_006141b0_class *)0 ) ).first ).second;
	}
};

// HYPOTHESIS: 0x200 is a flag of GetPlayerFlags's result, kept in the record as 0 or 1.
// FUNCTION: STARFLEETOP 0x00615140
long fn_0060f950_Object::fn_00615140( GUID guid, unsigned long flags, int c )
{
	long hr;
	try
	{
		EnterCriticalSection( &field_180 );
		fn_00617210( &field_80 );
		LeaveCriticalSection( &field_180 );
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		if ( c == 0 )
			hr = pObject->EnumPlayers( &guid, fn_0061a180, &field_80, flags );
		else
			hr = pObject->EnumPlayers( &guid, fn_0061a180, (void *)c, flags );
		if ( hr != 0 )
			throw fn_00614460_Error( hr, "mDPEnumPlayers failed", fn_00619a20_Context() );
		// MATCH-ONLY: the increment is the shared _Inc the original calls (0x00613c70).
		for ( fn_00615140_map::iterator it = ( (fn_00615140_map *)&field_80 )->begin(); it != ( (fn_00615140_map *)&field_80 )->end();
			( (fn_00613c70_tree::iterator *)&it )->_Inc() )
		{
			fn_006141b0_class* record = ( *it ).second;
			int player = record->m00;
			unsigned long playerFlags;
			( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->GetPlayerFlags( player, &playerFlags );
			if ( playerFlags & 0x200 )
				record->m1c = 1;
			else
				record->m1c = 0;
			fn_006141b0_class_record data;
			( (fn_00616000_DirectPlayHolder *)this )->fn_00616d30( player, (fn_00616d30_Data *)&data );
			// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
			*(fn_00616d30_Data *)&record->m20 = *(const fn_00616d30_Data *)&data;
			EnterCriticalSection( &field_180 );
			( *(fn_00615140_map *)&field_80 )[ player ] = record;
			LeaveCriticalSection( &field_180 );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}

// FUNCTION: STARFLEETOP 0x00615390
void fn_0060f950_Object::fn_00615390( int a )
{
	if ( field_44 != 0 )
	{
		unsigned long count;
		unsigned long bytes;
		long hr;
		( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->CancelMessage( 0, 0 );
		fn_0061a610();
		fn_0060f640_str text;
		// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
		do
		{
			hr = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->GetMessageQueue( 0, 0, 1, &count, &bytes );
			*(CryptoPP::Integer *)&text = *(const CryptoPP::Integer *)&fn_006173a0( hr );
		}
		while ( hr == 0 && count != 0 );
		do
		{
			hr = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->GetMessageQueue( 0, 0, 2, &count, &bytes );
			*(CryptoPP::Integer *)&text = *(const CryptoPP::Integer *)&fn_006173a0( hr );
		}
		while ( hr == 0 && count != 0 );
		if ( a != 0 )
			fn_00615a00( a );
		fn_0061a610();
		Sleep( 1000 );
		( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->Close();
		EnterCriticalSection( &field_180 );
		fn_00617210( &field_80 );
		LeaveCriticalSection( &field_180 );
		fn_00617140( &field_70 );
	}
	field_08.m_0 = g_007bb028;
}

// HYPOTHESIS: adds a player to a group (slot 3 fits IDirectPlay4::AddPlayerToGroup). The bytes
// compared end before the catch block's return path, so the result after a catch is not compared.
// FUNCTION: STARFLEETOP 0x00615ff0
long fn_0060f950_Object::fn_00615ff0( int a, int b )
{
	long hr;
	try
	{
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		return pObject->v3( a, b );
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}
