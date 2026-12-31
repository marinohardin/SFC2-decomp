// Unit:      unsorted/fn_00614210.cpp
// Functions: 0x00614210 to 0x00614f10, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00614270_owner.h"










// FUNCTION: STARFLEETOP 0x00614210
fn_00614270_owner::fn_00614270_owner()
{
	field_00 = 0;
	field_1c = 0;
	field_20 = 0;
}

// FUNCTION: STARFLEETOP 0x00614270
fn_00614270_owner::~fn_00614270_owner()
{
}

// HYPOTHESIS: the class is not known; the function frees the object it is called on.
class fn_006142c0_owner
{
public:
	void fn_006142c0();
};

// FUNCTION: STARFLEETOP 0x006142c0
void fn_006142c0_owner::fn_006142c0()
{
	if ( this )
		operator delete( this );
}

#include "unsorted/fn_00614510_owner.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/fn_00614330_Owner.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global not identified; its destructor is the shared
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006142f0
void fn_006142f0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the original stores field_0c after it pushes the call's argument; this stores it
// before. Everything else matches.
// FUNCTION: STARFLEETOP 0x00614300
fn_00614330_Owner::fn_00614330_Owner()
{
	((LARGE_INTEGER *)&field_10)->QuadPart = 0;
	if ( QueryPerformanceFrequency( (LARGE_INTEGER *)&field_10 ) )
		field_0c = true;
}

// FUNCTION: STARFLEETOP 0x00614330
long fn_00614330_Owner::fn_00614330()
{
	if ( field_0c )
	{
		LARGE_INTEGER* pCount = (LARGE_INTEGER *)pad18;
		QueryPerformanceCounter( pCount );
		return (long)( pCount->QuadPart * 1000 / ((LARGE_INTEGER *)&field_10)->QuadPart );
	}
	return timeGetTime();
}

extern long g_00c3b634;

// FUNCTION: STARFLEETOP 0x00614380
long fn_00614330_Owner::fn_00614380()
{
	g_00c3b634 = fn_00614330();
	return fn_00614330() - field_08;
}

// FUNCTION: STARFLEETOP 0x006143a0
void fn_00614330_Owner::fn_006143a0( long time )
{
	if ( !time )
		time = fn_00614330();
	field_08 = time;
}

// HYPOTHESIS: the message sent: the time, a zero and the caller's value.
struct fn_006143c0_Message
{
	long	field_0;
	long	field_4;
	int		field_8;
};

#include "unsorted/fn_00616000_DirectPlayHolder.h"

extern c_tNetControl_8D00 *g_00c3b628;

// FUNCTION: STARFLEETOP 0x006143c0
void fn_00614330_Owner::fn_006143c0( int a, int b, int c )
{
	fn_006143c0_Message message;
	message.field_0 = fn_00614330();
	message.field_8 = c;
	message.field_4 = 0;
	if ( a )
		( (fn_00616000_DirectPlayHolder *)g_00c3b628 )->fn_006161f0( b, a, &message, sizeof( message ), 0, 2 );
}

#include "unsorted/fn_00614460_Error.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"

// HYPOTHESIS: gives the text of a DirectPlay result.
fn_0060f640_str fn_006173a0( long hr );
void fn_006123b0( const char* pText );

// HYPOTHESIS: the connection callback 0x00614520 hands to EnumConnections.
int __stdcall fn_00619dc0( const GUID* pId, void* pConnection, unsigned long size, const void* pName, unsigned long flags, void* pContext );

// HYPOTHESIS: the atexit registration of a global not identified; its destructor is the shared
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00614450
void fn_00614450()
{
	atexit( fn_004bd431 );
}

// The name is not used: the base always gets the same text.
// HYPOTHESIS: the analysis ends this function at 0x006144f1, after its catch block. The bytes up
// to there match this body; the return path after it is not compared.
// FUNCTION: STARFLEETOP 0x00614460
fn_00614460_Error::fn_00614460_Error( long hr, const char* pName, const fn_00619a20_Context& context )
	: fn_00619b50_Error( "Windows API Call Failed", fn_00619a20_Context() ), fResult( hr )
{
	if ( context.fD )
	{
		try
		{
			fn_006123b0( fn_006173a0( hr ).fn_0060f6d0() );
		}
		catch ( ... )
		{
		}
	}
}

// FUNCTION: STARFLEETOP 0x00614510
void fn_00614510_owner::fn_00614510(char a1)
{
	m_4 = a1;
}

// HYPOTHESIS: the third argument is never read (ret 0xc), so its type is a guess. After a caught
// error the function returns hr, which is not set when the first throw is taken.
// FUNCTION: STARFLEETOP 0x00614520
long fn_00616000_DirectPlayHolder::fn_00614520( const GUID* pApplication, std::map< long, long >** ppProviders, int unused )
{
	long hr;
	if ( fDirectPlayObject == 0 )
		fn_006169e0();
	std::map< long, long >* pProviders = &fProviders;
	fn_00616fd0( pProviders );
	try
	{
		if ( pProviders == 0 )
			throw fn_00616000_Error( "&fConnectionDescriptions", fn_00619a20_Context() );
		hr = fDirectPlayObject->EnumConnections( pApplication, fn_00619dc0, pProviders, 1 );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "EnumConnections failed", fn_00619a20_Context() );
		fn_00616700();
		*ppProviders = pProviders;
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

#include <malloc.h>
#include "Common/Database/DatabaseObject.h"
#include "Tiger/tgSound.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_00616000_LobbyObject.h"
#include "unsorted/fn_00618830_owner.h"
#include "unsorted/fn_00618910_owner.h"

// MATCH-ONLY: the library's _Insert (0x00613920) and the iterator's _Dec (0x006d40d0), which the
// original shares between its trees, declared as specializations, so that VC6 calls them and emits
// no copy of them.
typedef std::map<long, long>::_Imp fn_00614630_tree;
template<> fn_00614630_tree::iterator fn_00614630_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
typedef std::map<char, long>::_Imp fn_00614630_decTree;
template<> void fn_00614630_decTree::iterator::_Dec();

class fn_00614630_map : public fn_00614630_tree
{
public:
	typedef std::map<long, long>::_Kfn	_Kfn;
	// MATCH-ONLY: the library's insert(_V), which the original expanded here, with begin(), _Dec
	// and the pair's constructor by their shared names. The first pair's constructor is expanded,
	// the others are calls, as in the original.
	__forceinline fn_006724f0_pair	insertValue( const value_type& _V )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		bool _Ans = true;
		while ( _X != _Nil )
		{
			_Y = _X;
			_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
			_X = _Ans ? _Left( _X ) : _Right( _X );
		}
		if ( _Multi )
			return fn_006724f0_pair( shared( _Insert( _X, _Y, _V ) ), true, fn_006724f0_inline );
		iterator _P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( isBegin( _P ) )
			return fn_006724f0_pair( shared( _Insert( _X, _Y, _V ) ), true );
		else
			( (fn_00614630_decTree::iterator *)&_P )->_Dec();
		if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
			return fn_006724f0_pair( shared( _Insert( _X, _Y, _V ) ), true );
		return fn_006724f0_pair( shared( _P ), false );
	}
	__forceinline fn_006724f0_pair	insert( const value_type& _V ) { return insertValue( _V ); }
	// MATCH-ONLY: map's operator[].
	__forceinline long&	operator[]( const long& key )
	{
		fn_006dc5c0_tree::iterator it = insert( value_type( key, long() ) ).first;
		return ( **(iterator *)&it ).second;
	}

private:
	// MATCH-ONLY: two levels of inline calls more, without which VC6 expands the shared begin().
	__forceinline bool	equalsBegin( const iterator& _P ) { return shared( _P ) == ( (fn_006dc5c0_tree *)this )->begin(); }
	__forceinline bool	isBegin( const iterator& _P ) { return equalsBegin( _P ); }
	static const fn_006dc5c0_tree::iterator&	shared( const iterator& _P ) { return (const fn_006dc5c0_tree::iterator&)_P; }
};

// HYPOTHESIS: opens the connection of the given kind: with the connection data as it is, or with a
// compound address made from its elements.
// HYPOTHESIS: every byte agrees, the return path included; only the name of the callee at 0x007363f0
// differs. _alloca calls it as __alloca_probe, the symbol table has the runtime's other name for the
// address, __chkstk.
// FUNCTION: STARFLEETOP 0x00614630
long fn_0060f950_Object::fn_00614630( int kind )
{
	void* pAddress = 0;
	long hr;
	( (fn_00616000_DirectPlayHolder *)this )->fn_006169e0();
	fn_00618830_owner* connectionDescription = (fn_00618830_owner *)( *(fn_00614630_map *)&field_5c )[ kind ];
	try
	{
		if ( connectionDescription == 0 )
			throw fn_00616000_Error( "connectionDescription", fn_00619a20_Context() );
		if ( !connectionDescription->fn_00618830() )
			throw fn_00616000_Error( "connectionDescription->mIsValid()", fn_00619a20_Context() );
		// HYPOTHESIS: the address's own class is not known; its members are called by the names the
		// symbol table has for the shared bodies.
		if ( ( (fn_00618910_owner *)connectionDescription->m_1c )->fn_00618910() )
		{
			hr = ( (fn_00616000_DirectPlayObject *)field_44 )->InitializeConnection( ( (tString *)connectionDescription->m_1c )->fn_00618920(), 0 );
			if ( hr < 0 )
				throw fn_00614460_Error( hr, "InitializeConnection", fn_00619a20_Context() );
		}
		else
		{
			unsigned long size = 0;
			const void* pElements = &( (nDatabase::tDatabaseObject *)connectionDescription->m_1c )->tDatabaseObject::GetID();
			unsigned char count = ( (tSoundSelection *)connectionDescription->m_1c )->tSoundSelection::mGetSoundPartHasNoMoreUseForThis();
			( (fn_00616000_DirectPlayHolder *)this )->fn_00616ac0();
			hr = ( (fn_00616000_LobbyObject *)field_48 )->CreateCompoundAddress( pElements, count, 0, &size );
			if ( hr == 0x8877001e )
				pAddress = _alloca( size );
			else if ( hr < 0 )
				throw fn_00614460_Error( hr, "CreateCompoundAddres size failed", fn_00619a20_Context() );
			hr = ( (fn_00616000_LobbyObject *)field_48 )->CreateCompoundAddress( pElements, count, pAddress, &size );
			if ( hr < 0 )
				throw fn_00614460_Error( hr, "CreateCompoundAddres failed", fn_00619a20_Context() );
			hr = ( (fn_00616000_DirectPlayObject *)field_44 )->InitializeConnection( pAddress, 0 );
			if ( hr < 0 )
				throw fn_00614460_Error( hr, "InitializeConnection", fn_00619a20_Context() );
		}
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
		// HYPOTHESIS: 0x88770005 is DPERR_ALREADYINITIALIZED, which leaves the objects in use.
		if ( e.fResult != 0x88770005 )
		{
			( (fn_00616000_DirectPlayHolder *)this )->fn_00616aa0();
			( (fn_00616000_DirectPlayHolder *)this )->fn_00616b70();
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	return hr;
}

// FUNCTION: STARFLEETOP 0x00614990
void fn_00616000_DirectPlayHolder::fn_00614990()
{
	if ( field_40 )
		fn_00616aa0();
	field_40 = 0;
}

#include <dplay.h>
#include "unsorted/fn_00613f80_Target.h"

// HYPOTHESIS: the analysis ends this function at 0x00614eee, after its catch blocks. The bytes up
// to there match this body; the return path after it, and so the result, is not compared.
// FUNCTION: STARFLEETOP 0x00614d70
long fn_0060f950_Object::fn_00614d70( void* sessionInfo, unsigned long flags )
{
	long hr;
	if ( !field_04 )
		flags |= 0x80;
	try
	{
		if ( field_40 == 0 )
			throw fn_00616000_Error( "fCurrentConnection != kNoConnection", fn_00619a20_Context() );
		fn_00616000_DirectPlayObject* pObject = ( (fn_00616000_DirectPlayHolder *)this )->fDirectPlayObject;
		if ( pObject == 0 )
			throw fn_00616000_Error( "fDirectPlayObject", fn_00619a20_Context() );
		if ( sessionInfo == 0 )
			throw fn_00616000_Error( "sessionInfo", fn_00619a20_Context() );
		hr = pObject->Open( sessionInfo, flags );
		if ( hr >= 0 )
		{
			fn_00613f80_Target desc;
			( (fn_00616000_DirectPlayHolder *)this )->fn_00616540( &desc );
			field_08.m_0 = *(GUID *)&desc.m08;
			fn_00618290();
		}
		else
			throw fn_00614460_Error( hr, "Open failed", fn_00619a20_Context() );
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

// HYPOTHESIS: the analysis ends this function at 0x0061503a, after its catch block. The bytes up to
// there match this body; the return path after it, and so the result, is not compared.
// FUNCTION: STARFLEETOP 0x00614f10
long fn_0060f950_Object::fn_00614f10( fn_0060f640_str* name, fn_0060f640_str* password, char* c, int d, void* e, int f )
{
	long hr;
	DPSESSIONDESC2 desc;
	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	desc.dwFlags = 0x2040;
	desc.guidApplication = *(GUID *)c;
	desc.dwMaxPlayers = (unsigned short)d;
	desc.lpszSessionNameA = (char *)name->fn_0060f6d0();
	desc.lpszPasswordA = (char *)password->fn_0060f6d0();
	if ( field_138 )
		desc.dwFlags |= 0x800;
	else if ( field_40 == 1 || field_40 == 2 )
		desc.dwFlags |= 4;
	try
	{
		fn_00617cd0( (fn_00613f80_Target *)&desc, (int)e, f );
		hr = ( (fn_0060f950_Object *)g_00c3b628 )->fn_00614d70( &desc, 2 );
		if ( hr < 0 )
			throw fn_00614460_Error( hr, "mDPCreateSession failed", fn_00619a20_Context() );
	}
	catch ( fn_00614460_Error& error )
	{
		fn_006123b0( error.v1() );
	}
	return hr;
}
