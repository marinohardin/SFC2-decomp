// Unit:      unsorted/fn_00615000.cpp
// Functions: 0x00615023 to 0x00615ff0, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: these members of basic_string are called, never emitted here.
#define XSTRING_OUT_OF_LINE_ERASE
#define XSTRING_OUT_OF_LINE_FREEZE
#define XSTRING_OUT_OF_LINE_GROW
#include <windows.h>
#include <malloc.h>
#include "unsorted/fn_0060fd00_tree.h"
// MATCH-ONLY: the shared _Erase (0x00613280) and erase (0x00612e70) 0x00615a00 calls, declared as
// specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_0060fd00_imp::_Erase( _Nodeptr _X );
template<> fn_0060fd00_imp::iterator fn_0060fd00_imp::erase( iterator _P );
#define fn_006141b0_class_RECORD	// MATCH-ONLY: for 0x00615140 and 0x00615a00
#define fn_00432c88_Object_INLINE_TWIN	// MATCH-ONLY: this and the next two for 0x00615520
#define fn_00612a20_class_CONSTRUCTOR
#define fn_00612a20_class_INLINE_DESTRUCTOR
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00610860_Object.h"
#include "unsorted/fn_00612a20_class.h"
#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_00617da0_owner.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00614460_Error.h"
#include "unsorted/fn_00616d30_Data.h"
#include "unsorted/fn_006166c0_Name.h"
#include "unsorted/fn_006172c0_owner.h"
#include "unsorted/fn_00672780_tree.h"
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

// MATCH-ONLY: the insert the original calls for the map at +0x80 (0x0061b7f0), declared so that
// VC6 calls it and emits no copy.
typedef std::map<long, fn_006141b0_class *>::_Imp fn_0061b7f0_tree;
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

// MATCH-ONLY: 0x006166c0 is claimed with pointers, but the original binds a temporary string to its
// second argument, as a reference does.
static __forceinline c_004329af_entry* nameEntry( const fn_0060f640_str& name )
{
	return (c_004329af_entry *)&name;
}

// This machine's first address.
bool __stdcall fn_00618420( unsigned long* pAddress );
// HYPOTHESIS: the original passes this to 0x00618420 as well, so it is a member that does not read
// this; it is claimed as a free __stdcall function.
// MATCH-ONLY: the cast to this type puts this in ecx and names the claimed function; the address is
// in a struct because VC6 passes one on the stack and not in edx.
struct fn_00618420_argument
{
	unsigned long*	pAddress;
};
typedef bool ( __fastcall *fn_00618420_member )( fn_0060f950_Object* self, fn_00618420_argument argument );

// HYPOTHESIS: the map at +0x11c holds a value for each player, by its id.
// MATCH-ONLY: map's operator[] and insert, with the pair's constructor by its shared name.
class fn_00615520_map : public std::map<long, fn_006141b0_class*>::_Imp
{
public:
	__forceinline fn_006724f0_pair	insertValue( const value_type& value )
	{
		fn_0061b7f0_tree::_Pairib result = ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
		return fn_006724f0_pair( *(fn_006dc5c0_tree::iterator *)&result.first, result.second );
	}
	__forceinline fn_006141b0_class*&	operator[]( const long& key )
	{
		fn_006dc5c0_tree::iterator it = insertValue( value_type( key, (fn_006141b0_class *)0 ) ).first;
		return ( **(iterator *)&it ).second;
	}
};

// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
// HYPOTHESIS: the same instructions, but in the map's lookup this build stores the key before it
// takes the pair's address and the original after the two pushes, which shifts the registers up to
// the store of the zero, as in 0x006111e0 and 0x00611f90.
// FUNCTION: STARFLEETOP 0x00615520
int fn_0060f950_Object::fn_00615520( fn_0060f640_str* name, fn_0060f640_str* b, bool c, int flags )
{
	char host[200];
	fn_00615140( g_007bb028, 0, 0 );
	gethostname( host, sizeof( host ) );
	char* dot = strchr( host, '.' );
	if ( dot != 0 )
		*dot = 0;
	fn_006166c0_Name playerName = ( (fn_00616000_DirectPlayHolder *)this )->fn_006166c0( (c_004329af_entry *)name, nameEntry( host ) );
	unsigned long player = 0;
	fn_006141b0_class_record data;
	data.m04 = c;
	data.m00 = ( (fn_00617da0_owner *)this )->fn_00617da0( 0 );
	unsigned long address;
	fn_00618420_argument argument;
	argument.pAddress = &address;
	if ( ( (fn_00618420_member)fn_00618420 )( this, argument ) )
		*(unsigned long *)data.m1c = address;
	try
	{
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		long hr = pObject->CreatePlayer( &player, &playerName, (void *)field_15c, &data, sizeof( data ), flags );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "CreatePlayer failed", fn_00619a20_Context() );
		if ( field_d8.m00 == 0 )
		{
			field_d8.m00 = player;
			*(CryptoPP::Integer *)&field_d8.m04 = *(const CryptoPP::Integer *)name;
			field_d8.m10.fn_0060f810( host );
			field_d8.m20.m04 = c;
			field_d8.m20.m00 = data.m00;
			memcpy( field_d8.m20.m1c, data.m1c, sizeof( data.m1c ) );
			g_00c3b62c->fn_006143c0( field_d8.m00, 0, 10 );
			field_130 = true;
			EnterCriticalSection( &field_198 );
			( *(fn_00615520_map *)&field_11c )[ (const long &)field_d8.m00 ] = 0;
			LeaveCriticalSection( &field_198 );
		}
		if ( field_bc )
		{
			fn_0060f640_str empty( 0 );
			fn_00612a20_class created( player, *name, empty, 0, 0, data.m00, c, fn_00432c88_Object( fn_kInlineTwin ), 0, 0, 0 );
			( (fn_00610860_Object *)field_bc )->v1( 0x1388, &created );
		}
		return data.m00;
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return 0;
}

// HYPOTHESIS: the map at +0x80 again, whose key is a player's id.
// MATCH-ONLY: the library's find and erase of a key, on the tree whose _Erase and erase the original
// shares; the bounds are 0x00672780 and 0x006727b0, the increment is 0x00613c70.
class fn_00615a00_map : public fn_0060fd00_imp
{
public:
	__forceinline iterator	lower( const unsigned long& key )
	{
		return iterator( (_Nodeptr)( (fn_00672780_tree *)this )->fn_00672780( key ) );
	}
	__forceinline iterator	upper( const unsigned long& key )
	{
		return iterator( (_Nodeptr)( (fn_00672780_tree *)this )->fn_006727b0( key ) );
	}
	__forceinline iterator	findKey( const unsigned long& key )
	{
		iterator _P = lower( key );
		return ( _P == end() || key < ( (fn_00672780_node *)_P._Mynode() )->m0c ? end() : _P );
	}
	static __forceinline void	inc( iterator& it ) { ( (fn_00613c70_tree::iterator *)&it )->_Inc(); }
	static __forceinline iterator	postInc( iterator& it )
	{
		iterator _Tmp = it;
		inc( it );
		return _Tmp;
	}
	__forceinline void	eraseNodes( _Nodeptr _X )
	{
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			_Erase( _Right( _Y ) );
			_Y = _Left( _Y );
			_Freenode( _X );
		}
	}
	__forceinline iterator	eraseRange( iterator _F, iterator _L )
	{
		if ( size() == 0 || _F != begin() || _L != end() )
		{
			while ( _F != _L )
				erase( postInc( _F ) );
			return _F;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
	__forceinline size_type	eraseKey( const unsigned long& key )
	{
		iterator last = upper( key );
		iterator first = lower( key );
		size_type _N = 0;
		iterator _F = first;
		for ( ; _F != last; inc( _F ) )
			++_N;
		eraseRange( first, last );
		return _N;
	}
};

// HYPOTHESIS: every byte agrees; the one difference is the name of the callee 0x006141b0, claimed as
// ~fn_006141b0_class, where a library match names it ~twVolume.
// FUNCTION: STARFLEETOP 0x00615a00
void fn_0060f950_Object::fn_00615a00( unsigned long player )
{
	try
	{
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		long hr = pObject->DestroyPlayer( player );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "DestroyPlayer failed", fn_00619a20_Context() );
		if ( player == field_d8.m00 )
		{
			field_d8.m00 = 0;
			field_d8.m04.fn_0060f810( "" );
			field_d8.m10.fn_0060f810( "" );
			field_d8.m20.m04 = false;
			field_d8.m20.m00 = 0;
		}
		fn_00615a00_map::iterator it = ( (fn_00615a00_map *)&field_80 )->findKey( player );
		if ( it != field_80.end() )
		{
			delete ( **(fn_00615140_map::iterator *)&it ).second;
			( (fn_00615a00_map *)&field_80 )->eraseKey( player );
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
}

// HYPOTHESIS: every byte agrees; the one difference is the name of the stack probe 0x007363f0, which
// _alloca calls as __alloca_probe and the symbol table has as __chkstk.
// FUNCTION: STARFLEETOP 0x00615c10
void fn_0060f950_Object::fn_00615c10( int player, fn_0060f640_str* shortName, fn_0060f640_str* longName )
{
	try
	{
		unsigned long size;
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		long hr = pObject->GetPlayerName( player, 0, &size );
		if ( hr == 0x8877001e && size != 0 )
		{
			fn_006166c0_Name* pName = (fn_006166c0_Name *)_alloca( size );
			hr = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->GetPlayerName( player, pName, &size );
			if ( hr == 0 )
			{
				shortName->fn_0060f810( pName->fShortName );
				longName->fn_0060f810( pName->fLongName );
			}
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
}

// FUNCTION: STARFLEETOP 0x00615d00
void fn_0060f950_Object::fn_00615d00( int player, fn_0060f640_str* shortName )
{
	try
	{
		if ( ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		fn_0060f640_str oldName;
		fn_0060f640_str longName;
		fn_00615c10( player, &oldName, &longName );
		fn_006166c0_Name name = ( (fn_00616000_DirectPlayHolder *)this )->fn_006166c0( (c_004329af_entry *)shortName, (c_004329af_entry *)&longName );
		( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject->SetPlayerName( player, &name, 0 );
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// FUNCTION: STARFLEETOP 0x00615e00
long fn_0060f950_Object::fn_00615e00( GUID guid, unsigned long flags )
{
	long hr;
	( (fn_006172c0_owner *)this )->fn_006172c0( (std::map< long, long > *)&field_94 );
	try
	{
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		return pObject->EnumGroups( &guid, fn_0061a180, &field_94, flags );
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}

// HYPOTHESIS: the analysis ends this function at 0x00615fcd, after its catch blocks. The bytes up to
// there match this body; the return path after it is not compared.
// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
// FUNCTION: STARFLEETOP 0x00615ec0
long fn_0060f950_Object::fn_00615ec0( const fn_0060f640_str& name, int b, fn_00614270_owner* c )
{
	long hr;
	unsigned long group;
	fn_006166c0_Name groupName = ( (fn_00616000_DirectPlayHolder *)this )->fn_006166c0( (c_004329af_entry *)&name, nameEntry( 0 ) );
	try
	{
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		hr = pObject->CreateGroup( &group, &groupName, 0, 0, b );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "CreateGroup failed", fn_00619a20_Context() );
		c->field_00 = group;
		*(CryptoPP::Integer *)&c->field_04 = *(const CryptoPP::Integer *)&name;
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
