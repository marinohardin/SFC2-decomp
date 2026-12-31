// Unit:      unsorted/fn_00612000.cpp
// Functions: 0x0061233e to 0x00612e70, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>
#include <vector>
#include <exception>
#include <list>
#include <stdarg.h>
#include <stdio.h>
#define CryptoPP_Integer_DESTRUCTOR	// MATCH-ONLY: for 0x00612750
#include "unsorted/Integer.h"
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/tGLDC.h"

// The element copy construction 0x00613d40 (the library's _Construct).
namespace std
{
template<> void _Construct( CryptoPP::Integer* _P, const CryptoPP::Integer& _V );
};

#include "unsorted/fn_00612b10_vector.h"
#include "unsorted/fn_00612b50_vector.h"
// The classes are in the headers above; empty lines keep the line numbers.

#define fn_0060f950_Object_TREE_DESTRUCTOR_BODY	// MATCH-ONLY: this unit defines 0x006127d0
#define fn_0060fd00_tree_SINGLE_ERASE_BODY	// MATCH-ONLY: this unit defines 0x00612e70
#include "unsorted/fn_0060f950_Object.h"












// HYPOTHESIS: the same helper for a 0xc-byte element copied by 0x00613e50; its type is unknown.
struct fn_00612be0_vector
{
	struct entry
	{
		char	m_pad[0xc];
	};

	entry* fn_00612be0( entry* first, entry* last, entry* dest );
};

// HYPOTHESIS: the owner of a vector of 0xc-byte elements at its start; only its capacity is read.
class fn_00612b90_Owner
{
public:
	int fn_00612b90();

	std::vector<fn_00612be0_vector::entry> field_0;
};

// HYPOTHESIS: the library vector's _Destroy for the string class at 0x0060f640; the element type
// is read from its size and its virtual destructor.
struct fn_00612bb0_vector
{
	void fn_00612bb0( fn_0060f640_str* first, fn_0060f640_str* last );
};

void fn_00613d90( fn_00612b50_vector::entry* dest, fn_00612b50_vector::entry* src );
void fn_00613e50( fn_00612be0_vector::entry* dest, fn_00612be0_vector::entry* src );

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA( const char* pText );

extern char g_00c3ac98[];	// the message buffer
extern fn_0060f640_str g_00c3b468;	// the log file's name; empty for the debugger

extern long g_00c3b634;
#include "unsorted/fn_00614330_Owner.h"

extern bool g_00c3b630;	// HYPOTHESIS: set once the sessions were looked for over a modem

// FUNCTION: STARFLEETOP 0x00612390
long fn_0060f950_Object::fn_00612390()
{
	if ( field_40 == 3 )
		g_00c3b630 = false;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006123a0
int tGLDC::mDrawText( const unsigned short *text, tGLRectI &rect, unsigned long format, int count )
{
	return 0;
}

// HYPOTHESIS: formats as printf does, then appends to the log file or writes to the debugger.
// The callers declare one parameter.
// FUNCTION: STARFLEETOP 0x006123b0
void fn_006123b0( const char* pText )
{
	va_list args;
	va_start( args, pText );
	vsprintf( g_00c3ac98, pText, args );
	if ( g_00c3b468.fn_0060f6e0() )
	{
		FILE* file = fopen( g_00c3b468.fn_0060f6d0(), "a+" );
		fprintf( file, g_00c3ac98 );
		fclose( file );
	}
	else
	{
		OutputDebugStringA( g_00c3ac98 );
		OutputDebugStringA( "\n" );
	}
}

// HYPOTHESIS: a DirectPlay COM interface; slot 50 fits IDirectPlay4::GetMessageQueue
// (from, to, flags, messages, bytes), with 1 for the send queue and 2 for the receive queue.
class fn_00612420_DirectPlayObject
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual long __stdcall GetMessageQueue( int from, int to, unsigned long flags, unsigned long* pMessages, unsigned long* pBytes );
};

// HYPOTHESIS: the class holding the DirectPlay object at +0x44, as
// fn_00616000_DirectPlayHolder does; 0x00617960 takes the call's result, as a member of
// fn_0060f950_Object, which is most likely this class too.
class fn_00612420_owner
{
public:
	void fn_00612420( unsigned long* pMessages, unsigned long* pBytes );
	void fn_006124c0( unsigned long* pMessages, unsigned long* pBytes );

	char	pad00[0x44];
	fn_00612420_DirectPlayObject*	m44;
};

// HYPOTHESIS: the instructions match as far as they go; the symbol table ends this function at
// 0x00612493, inside the catch block, and the rest of the body runs on to 0x006124bb.
// FUNCTION: STARFLEETOP 0x00612420
void fn_00612420_owner::fn_00612420( unsigned long* pMessages, unsigned long* pBytes )
{
	long hr;
	*pMessages = 0;
	*pBytes = 0;
	try
	{
		if ( m44 )
			hr = m44->GetMessageQueue( 0, 0, 1, pMessages, pBytes );
	}
	catch ( exception& e )
	{
		fn_006123b0( e.what() );
	}
	( (fn_0060f950_Object*)this )->fn_00617960( hr );
}

// HYPOTHESIS: as 0x00612420; the table ends this one at 0x00612533 and it runs on to 0x0061255b.
// FUNCTION: STARFLEETOP 0x006124c0
void fn_00612420_owner::fn_006124c0( unsigned long* pMessages, unsigned long* pBytes )
{
	long hr;
	*pMessages = 0;
	*pBytes = 0;
	try
	{
		if ( m44 )
			hr = m44->GetMessageQueue( 0, 0, 2, pMessages, pBytes );
	}
	catch ( exception& e )
	{
		fn_006123b0( e.what() );
	}
	( (fn_0060f950_Object*)this )->fn_00617960( hr );
}


#include "unsorted/fn_00616000_DirectPlayHolder.h"

// FUNCTION: STARFLEETOP 0x00612560
long fn_0060f950_Object::fn_00612560( long* value )
{
	*value = (long)field_158;
	return 0;
}

#include <dplay.h>
#include <dplobby.h>
#include "unsorted/fn_006142c0_owner.h"

// Reads the settings the lobby started the game with, and sets the session's flags and size.
// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790), which the
// casts name.
// FUNCTION: STARFLEETOP 0x00612580
long fn_0060f950_Object::fn_00612580( fn_0060f640_str* sessionName, fn_0060f640_str* password, fn_0060f640_str* playerName, bool* isHost, int maxPlayers )
{
	DPLCONNECTION* settings = 0;
	long hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616b90( 0, (void**)&settings );
	if ( hr != 0 )
	{
		if ( settings )
			( (fn_006142c0_owner *)settings )->fn_006142c0();
		return fn_00617960( hr );
	}
	// 0x2000 is DPSESSION_DIRECTPLAYPROTOCOL, which the compiler's own dplay.h is too old to have.
	settings->lpSessionDesc->dwFlags = DPSESSION_KEEPALIVE | DPSESSION_MIGRATEHOST | 0x2000;
	settings->lpSessionDesc->dwMaxPlayers = maxPlayers;
	hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616c20( 0, settings );
	if ( hr != 0 )
	{
		if ( settings )
			( (fn_006142c0_owner *)settings )->fn_006142c0();
		return fn_00617960( hr );
	}
	sessionName->fn_0060f810( settings->lpSessionDesc->lpszSessionNameA );
	password->fn_0060f810( settings->lpSessionDesc->lpszPasswordA );
	playerName->fn_0060f810( settings->lpPlayerName->lpszShortNameA );
	*(CryptoPP::Integer*)&field_c0 = *(const CryptoPP::Integer*)playerName;
	if ( settings->dwFlags & DPLCONNECTION_CREATESESSION )
		*isHost = true;
	else
		*isHost = false;
	if ( settings )
		( (fn_006142c0_owner *)settings )->fn_006142c0();
	return fn_00617960( 0 );
}

// Connects to the lobby's session and creates this machine's player.
// FUNCTION: STARFLEETOP 0x00612680
long fn_0060f950_Object::fn_00612680( bool isHost )
{
	// 0x80 is DPCONNECT_RETURNSTATUS, which the compiler's own dplay.h is too old to have.
	long hr;
	if ( isHost )
		hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616c80( 0 );
	else
		hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616c80( 0x80 );
	if ( hr == 0 )
	{
		fn_00618290();
		if ( isHost )
		{
			if ( fn_00615520( &field_c0, &field_cc, true, 0 ) == 0 )
				hr = 0x8877003c;
		}
		else
		{
			if ( fn_00615520( &field_c0, &field_cc, false, 0 ) == 0 )
				hr = 0x8877003c;
		}
	}
	return fn_00617960( hr );
}

// Waits until the lobby has sent the connection's settings.
// FUNCTION: STARFLEETOP 0x00612710
long fn_0060f950_Object::fn_00612710( int a )
{
	return fn_00617960( ( (fn_00616000_DirectPlayHolder *)this )->fn_00616c50( true ) );
}

// HYPOTHESIS: gives the time last read by 0x00614380 and the timer's start; by its convention a
// table entry or a callback, of no known class.
// FUNCTION: STARFLEETOP 0x00612730
long __stdcall fn_00612730( long* pTime, long* pStart )
{
	*pTime = g_00c3b634;
	*pStart = g_00c3b62c->field_08;
	return 0;
}

// FUNCTION: STARFLEETOP 0x00612750
template<> std::vector< CryptoPP::Integer >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// The library's ~_Tree.
// FUNCTION: STARFLEETOP 0x006127d0
template<> fn_0060fd00_imp::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#include "unsorted/tMapTerrain.h"






// FUNCTION: STARFLEETOP 0x00612880
template<> std::vector< tMapTerrain >::size_type std::vector< tMapTerrain >::size() const
{
	return _First == 0 ? 0 : _Last - _First;
}

// The library's ~_Tree of the maps that 0x0060fe80 and 0x0060ff40 destroy.
// HYPOTHESIS: the SDK library match gives these two and 0x006127d0 one name. Each calls an _Erase
// of its own, so they are different maps' destructors, and these two keep their addresses as names.
// FUNCTION: STARFLEETOP 0x006128a0
void fn_0060fe80_map::fn_006128a0()
{
	eraseSpan( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// FUNCTION: STARFLEETOP 0x00612950
void fn_0060ff40_map::fn_00612950()
{
	eraseSpan( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

#define fn_00612a20_class_INLINE_DESTRUCTOR	// MATCH-ONLY: this unit holds the claimed copy of the destructor (0x00612a20)
#include "unsorted/fn_00612a20_class.h"
















// HYPOTHESIS: a class with a virtual destructor and no other virtual function (vftable 0x007b654c);
// its name is not known.
class fn_00612a80_owner
{
public:
	virtual ~fn_00612a80_owner();
};

// FUNCTION: STARFLEETOP 0x00612a80
fn_00612a80_owner::~fn_00612a80_owner()
{
}

// HYPOTHESIS: a table entry that takes two arguments and returns 0; its class is not known.
// FUNCTION: STARFLEETOP 0x00612a90
long __stdcall fn_00612a90( long a, long b )
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x00612ac0
template<> fn_00612ac0_list::iterator std::list< tJobManager::tJob >::erase( iterator first, iterator last )
{
	while ( first != last )
		erase( first++ );
	return first;
}

// FUNCTION: STARFLEETOP 0x00612b10
CryptoPP::Integer* fn_00612b10_vector::fn_00612b10( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest )
{
	for( ; first != last; ++first, ++dest )
		std::_Construct( dest, *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00612b50
fn_00612b50_vector::entry* fn_00612b50_vector::fn_00612b50( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_00613d90( dest, first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00612b90
int fn_00612b90_Owner::fn_00612b90()
{
	return field_0.capacity();
}

// FUNCTION: STARFLEETOP 0x00612bb0
void fn_00612bb0_vector::fn_00612bb0( fn_0060f640_str* first, fn_0060f640_str* last )
{
	for( ; first != last; ++first )
		first->~fn_0060f640_str();
}

// FUNCTION: STARFLEETOP 0x00612be0
fn_00612be0_vector::entry* fn_00612be0_vector::fn_00612be0( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_00613e50( dest, first );
	return dest;
}

// MATCH-ONLY: the iterator's _Dec (0x006d40d0), which the original shares between its trees, declared
// as a specialization, so that VC6 calls it and emits no copy of it.
typedef std::map<char, long>::_Imp fn_00612c20_decTree;
template<> void fn_00612c20_decTree::iterator::_Dec();

// HYPOTHESIS: a map with a signed 32-bit key; its value type is not known. The SDK library match
// gives this insert, 0x007060e0 and 0x00720ee0 one name, so it keeps its address as its name.
class fn_00612c20_map : public std::map<long, long>::_Imp
{
public:
	typedef std::map<long, long>::_Kfn	_Kfn;

	_Pairib	fn_00612c20( const value_type& _X );

private:
	// MATCH-ONLY: the tree's insert(_V), with _Dec by its shared name.
	_Pairib	insertValue( const value_type& _V )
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
			return _Pairib( _Insert( _X, _Y, _V ), true );
		iterator _P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( _P == begin() )
			return _Pairib( _Insert( _X, _Y, _V ), true );
		else
			( (fn_00612c20_decTree::iterator *)&_P )->_Dec();
		if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
			return _Pairib( _Insert( _X, _Y, _V ), true );
		return _Pairib( _P, false );
	}
};

// The library's map insert (<map>), with the tree's expanded.
// FUNCTION: STARFLEETOP 0x00612c20
fn_00612c20_map::_Pairib fn_00612c20_map::fn_00612c20( const value_type& _X )
{
	_Pairib _Ans = insertValue( _X );
	return _Pairib( _Ans.first, _Ans.second );
}

// The library tree's range erase, with its _Erase expanded once, of the maps at +0x5c and +0x11c of
// fn_0060f950_Object.
// HYPOTHESIS: the SDK library match gives the two one name. Each calls an _Erase of its own, so they
// are different maps' members; the first has the name, and the second keeps its address as its name.
// MATCH-ONLY: the callees by their claimed names: each map's _Erase, and the _Inc (0x00613c70) and
// the single-element erase (0x00612e70) that the original shares between its trees.
// FUNCTION: STARFLEETOP 0x00612d10
template<> std::map<long, long>::_Imp::iterator std::map<long, long>::_Imp::erase( iterator first, iterator last )
{
	if ( size() == 0 || first != begin() || last != end() )
	{
		while ( first != last )
		{
			iterator next = first;
			( (fn_00613c70_tree::iterator *)&first )->_Inc();
			( (fn_0060fd00_imp *)this )->erase( *(fn_0060fd00_imp::iterator *)&next );
		}
		return first;
	}
	else
	{
		_Nodeptr root = _Root();
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			( (fn_006137d0_Tree *)this )->fn_006137d0( (fn_006137d0_Node *)_Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return begin();
	}
}

// FUNCTION: STARFLEETOP 0x00612dc0
fn_0060ff40_map::iterator fn_0060ff40_map::fn_00612dc0( iterator first, iterator last )
{
	if ( size() == 0 || first != begin() || last != end() )
	{
		while ( first != last )
		{
			iterator next = first;
			( (fn_00613c70_tree::iterator *)&first )->_Inc();
			erase( next );
		}
		return first;
	}
	else
	{
		_Nodeptr root = _Root();
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			fn_006138b0( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return begin();
	}
}

// The library's single-element tree erase (<xtree>), the one copy the original shares between its
// trees.
// FUNCTION: STARFLEETOP 0x00612e70
template<> fn_0060fd00_imp::iterator fn_0060fd00_imp::erase( iterator where )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( where++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Freenode( _Y );
	--_Size;
	return ( where );
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the inline destructor 0x00612a20.
#pragma inline_depth( 0 )
void fn_00612a20_use( fn_00612a20_class* object )
{
	object->fn_00612a20_class::~fn_00612a20_class();
}
// MATCH-ONLY: never called; uses, so that VC6 emits the library bodies above.
typedef std::vector< CryptoPP::Integer > fn_00612750_vector;
void fn_emit_00612750( fn_00612750_vector* object )
{
	object->~fn_00612750_vector();
}
void fn_emit_006127d0( fn_0060fd00_imp* object )
{
	object->~fn_0060fd00_imp();
}
unsigned int fn_emit_00612880( const std::vector< tMapTerrain >* object )
{
	return object->size();
}
void fn_emit_00612ac0( fn_00612ac0_list* object )
{
	object->erase( object->begin(), object->end() );
}
void fn_emit_00612d10( std::map<long, long>::_Imp* object )
{
	object->erase( object->begin(), object->end() );
}
#pragma inline_depth()
