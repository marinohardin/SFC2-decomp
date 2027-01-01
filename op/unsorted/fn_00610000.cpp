// Unit:      unsorted/fn_00610000.cpp
// Functions: 0x00610000 to 0x00610f50, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XTREE_OUT_OF_LINE_INSERT	// MATCH-ONLY: the tree's insert is called, never emitted here
#define XTREE_OUT_OF_LINE_RANGE_ERASE	// MATCH-ONLY: the trees' range erase is called, never emitted here
#include <windows.h>
#include <objbase.h>
#include "unsorted/fn_00619af0_owner.h"
#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_0060fd00_tree.h"
// MATCH-ONLY: the shared _Erase (0x00613280) and erase (0x00612e70) 0x00610b80 calls, declared as
// specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_0060fd00_imp::_Erase( _Nodeptr _X );
template<> fn_0060fd00_imp::iterator fn_0060fd00_imp::erase( iterator _P );
#define c_tNetControl_8D00_DESTRUCTOR	// MATCH-ONLY: for 0x00610000
#define fn_0060f950_Object_DESTRUCTOR	// MATCH-ONLY: for 0x00610000
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00613f80_Target.h"
#include "unsorted/Integer.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00618830_owner.h"

extern c_tNetControl_8D00 *g_00c3b628;

// HYPOTHESIS: the library's std::copy for the elements of field_13c, whose type is not known.
unsigned short *fn_00613d00( unsigned short *first, unsigned short *last, unsigned short *dest );

// MATCH-ONLY: the library's clear, with the copy by address. The linker shares one empty _Destroy
// (0x006dfe40) between the vectors of plain values, and the symbol table names it for unsigned
// short, hence the base class.
class fn_00610000_vector : public std::vector<unsigned short>
{
public:
	iterator	eraseRange( iterator first, iterator last )
	{
		iterator s = fn_00613d00( last, end(), first );
		_Destroy( s, end() );
		_Last = s;
		return first;
	}
	void	clearAll() { eraseRange( begin(), end() ); }
};

// HYPOTHESIS: 0x006169a0 is claimed on fn_00616000_DirectPlayHolder, which has this class's layout;
// the two are to be merged.
// The object at +0xd8 is destroyed by 0x006141b0, ~fn_006141b0_class; ~twVolume, which has the same
// form, is 0x00620ee0.
// FUNCTION: STARFLEETOP 0x00610000
fn_0060f950_Object::~fn_0060f950_Object()
{
	( (fn_00616000_DirectPlayHolder *)this )->fn_006169a0();
	if ( g_00c3b628 )
		g_00c3b628 = 0;
	if ( g_00c3b62c )
	{
		delete g_00c3b62c;
		g_00c3b62c = 0;
	}
	if ( field_ac )
		::operator delete( (void *)field_ac );
	( (fn_00612dc0_erase_tree *)&field_11c )->clear();
	( (fn_00610000_vector *)&field_13c )->clearAll();
	DeleteCriticalSection( &field_168 );
	DeleteCriticalSection( &field_180 );
	DeleteCriticalSection( &field_198 );
	CoUninitialize();
}

void fn_006123b0( const char* pText );

typedef std::map<long, long> fn_006104d0_map;

#include "unsorted/fn_00612be0_vector.h"
#include "unsorted/fn_00612bb0_vector.h"

char* fn_004307c5();
char **fn_006d4050( char **node );

#include "unsorted/tMapTerrain_vector.h"

// MATCH-ONLY: the library's functions for 0xc-byte elements that 0x00610250 calls, by the names the
// symbol table has for the folded copies. They are declared only, so that this unit emits none.
namespace std
{
template<> void fill( CryptoPP::Integer* _F, CryptoPP::Integer* _L, const CryptoPP::Integer& _X );
template<> CryptoPP::Integer* copy_backward( CryptoPP::Integer* _F, CryptoPP::Integer* _L, CryptoPP::Integer* _X );








}


// MATCH-ONLY: the library's vector of the names, with the members that 0x00610250 expands; the
// casts name the shared functions it calls.
class fn_00610250_vector : public std::vector< tMapTerrain >
{
public:
	typedef fn_0060f640_str	*iterator;
	typedef fn_00612be0_vector::entry	entry;

	iterator	begin() { return _First; }
	iterator	end() { return _Last; }
	bool	empty() const { return ( _First == 0 ? 0 : _Last - _First ) == 0; }
	void	clear() { erase( begin(), end() ); }
	void	push_back( const fn_0060f640_str& _X ) { insert( end(), 1, _X ); }

	__forceinline iterator	erase( iterator _F, iterator _L )
	{
		iterator _S = copy( _L, end(), _F );
		destroy( _S, end() );
		_Last = _S;
		return _F;
	}
	void	insert( iterator _P, unsigned int _M, const fn_0060f640_str& _X )
	{
		if ( _End - _Last < _M )
		{
			unsigned int _N = size() + ( _M < size() ? size() : _M );
			iterator _S = allocator.allocate( _N, (void *)0 );
			iterator _Q = (iterator)( (fn_00612be0_vector *)this )->fn_00612be0( (entry *)_First, (entry *)_P, (entry *)_S );
			_Ufill( (tMapTerrain *)_Q, _M, *(const tMapTerrain *)&_X );
			( (fn_00612be0_vector *)this )->fn_00612be0( (entry *)_P, (entry *)_Last, (entry *)( _Q + _M ) );
			( (fn_00612bb0_vector *)this )->fn_00612bb0( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size() + _M;
			_First = _S;
		}
		else if ( _Last - _P < _M )
		{
			( (fn_00612be0_vector *)this )->fn_00612be0( (entry *)_P, (entry *)_Last, (entry *)( _P + _M ) );
			_Ufill( (tMapTerrain *)_Last, _M - ( _Last - _P ), *(const tMapTerrain *)&_X );
			std::fill( (CryptoPP::Integer *)_P, (CryptoPP::Integer *)_Last, *(const CryptoPP::Integer *)&_X );
			_Last += _M;
		}
		else if ( 0 < _M )
		{
			( (fn_00612be0_vector *)this )->fn_00612be0( (entry *)( _Last - _M ), (entry *)_Last, (entry *)_Last );
			std::copy_backward( (CryptoPP::Integer *)_P, (CryptoPP::Integer *)( _Last - _M ), (CryptoPP::Integer *)_Last );
			std::fill( (CryptoPP::Integer *)_P, (CryptoPP::Integer *)( _P + _M ), *(const CryptoPP::Integer *)&_X );
			_Last += _M;
		}
	}

private:
	static __forceinline iterator	copy( iterator _F, iterator _L, iterator _X )
	{
		for ( ; _F != _L; ++_X, ++_F )
			*(CryptoPP::Integer *)_X = *(const CryptoPP::Integer *)_F;
		return _X;
	}
	static __forceinline void	destroy( iterator _F, iterator _L )
	{
		for ( ; _F != _L; ++_F )
			_F->~fn_0060f640_str();
	}

	std::allocator<fn_0060f640_str>	allocator;
	iterator	_First, _Last, _End;
};

typedef char fn_00610250_vector_size_is_0x10[ sizeof( fn_00610250_vector ) == 0x10 ? 1 : -1 ];

// MATCH-ONLY: the library's _Inc (<xtree>), which 0x00610250 expands, with the shared _Min by its
// claimed name, as unsorted/fn_00611000.cpp has it for another map.
class fn_00610250_tree : public fn_006104d0_map::_Imp
{
public:
	class walker : public fn_006104d0_map::_Imp::iterator
	{
	public:
		walker( const fn_006104d0_map::_Imp::iterator& other ) : fn_006104d0_map::_Imp::iterator( other ) {}
		__forceinline void	next()
		{
			if ( !_Isnil( _Right( _Ptr ) ) )
				_Ptr = (_Nodeptr)fn_006d4050( (char **)_Right( _Ptr ) );
			else
			{
				_Nodeptr _P;
				while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
					_Ptr = _P;
				if ( _Right( _Ptr ) != _P )
					_Ptr = _P;
			}
		}
	};
	friend class walker;
};

// HYPOTHESIS: a connection description starts with its name, a string of the class at 0x0060f640.
// FUNCTION: STARFLEETOP 0x00610250
long fn_0060f950_Object::fn_00610250( std::vector< c_004329af_entry >* list )
{
	fn_00610250_vector* names = (fn_00610250_vector *)list;
	if ( !names->empty() )
		names->clear();
	std::map< long, long >* providers;
	long hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00614520( (const GUID *)fn_004307c5(), &providers, 1 );
	if ( hr == 0 )
	{
		for ( fn_00610250_tree::walker it = ( (fn_00610250_tree *)providers )->begin();
			it != ( (fn_00610250_tree *)providers )->end(); it.next() )
		{
			fn_00618830_owner* connectionDescription = (fn_00618830_owner *)( *it ).second;
			if ( connectionDescription->fn_00618830() )
				names->push_back( *(const fn_0060f640_str *)connectionDescription );
		}
	}
	return fn_00617960( hr );
}

// MATCH-ONLY: for 0x006104d0, which calls the library's insert (0x006135a0) and expands the rest.
template<> fn_006104d0_map::_Imp::_Pairib fn_006104d0_map::_Imp::insert( const value_type& _V );

// HYPOTHESIS: the string class's comparison with a C string, expanded wherever it is used: the
// original builds a named string, compares and destroys it before it tests the result.
inline bool fn_006104d0_equal( const fn_0060f640_str& a, const char* b )
{
	fn_0060f640_str other( b );
	return a.fn_0060f6f0( other );
}

// MATCH-ONLY: map's operator[] for 0x006104d0, written as the tree's insert; through the map, VC6
// leaves calls to the library's small functions that the original does not have.
inline long& fn_006104d0_at( fn_006104d0_map::_Imp& tree, const long& key )
{
	fn_006104d0_map::_Imp::_Pairib result = tree.insert( fn_006104d0_map::value_type( key, long() ) );
	return ( *result.first ).second;
}

// HYPOTHESIS: the map at +0x5c holds a description for each kind of connection (0x006135a0 is
// map<long, long>'s insert). An unknown name leaves the pointer unset, as in the original.
// FUNCTION: STARFLEETOP 0x006104d0
int fn_0060f950_Object::fn_006104d0( fn_0060f640_str* name )
{
	if ( field_40 )
		return 8;
	fn_00618830_owner *connectionDescription;
	if ( fn_006104d0_equal( *name, "IP" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 1 );
	else if ( fn_006104d0_equal( *name, "IPX" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 2 );
	else if ( fn_006104d0_equal( *name, "Modem" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 3 );
	else if ( fn_006104d0_equal( *name, "Serial" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 4 );
	else if ( fn_006104d0_equal( *name, "Null" ) )
	{
		field_40 = 5;
		return 0;
	}
	else if ( fn_006104d0_equal( *name, "DPSim" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 6 );
	try
	{
		if ( connectionDescription == 0 )
			throw fn_00616000_Error( "connectionDescription", fn_00619a20_Context() );
		if ( !connectionDescription->fn_00618830() )
			throw fn_00616000_Error( "connectionDescription->mIsValid()", fn_00619a20_Context() );
		if ( field_40 == 0 )
			field_40 = connectionDescription->m_18;
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
		return 2;
	}
	return 0;
}

// HYPOTHESIS: the error class with vtable 0x007b65f0, which has no name in the exe. It is the class
// unsorted/fn_00616000_Error.h declares without its base, so the two are to be merged.
class fn_006107f0_owner : public fn_00619af0_owner
{
public:
	fn_006107f0_owner( const fn_006107f0_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x006107f0
fn_006107f0_owner::fn_006107f0_owner( const fn_006107f0_owner& other )
	: fn_00619af0_owner( other )
{
}

char* fn_004307c5();

#include "unsorted/fn_00610860_Object.h"









// FUNCTION: STARFLEETOP 0x00610810
long fn_0060f950_Object::fn_00610810()
{
	( (fn_00616000_DirectPlayHolder *)this )->fn_00614990();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00610820
long fn_0060f950_Object::fn_00610820( int unused, std::vector< void* >* list, bool flag )
{
	unsigned long flags = 0x41;
	if ( !flag )
		flags = 0x51;
	return fn_00617960( fn_006149b0( list, flags, fn_004307c5(), "", 0 ) );
}

// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790), which the
// casts name.
// FUNCTION: STARFLEETOP 0x00610860
long fn_0060f950_Object::fn_00610860( fn_0060f640_str* name, int b, fn_0060f640_str* password, int d, void* e, int f )
{
	if ( field_40 == 5 )
	{
		field_d8.m00 = 0;
		*(CryptoPP::Integer*)&field_d8.m04 = *(const CryptoPP::Integer*)&field_c0;
		field_d8.m10.fn_0060f810( "" );
		field_d8.m24 = true;
		field_d8.m20 = 1;
		return 0;
	}
	long hr = fn_00614f10( name, password, fn_004307c5(), d, e, f );
	if ( hr == 0 && field_c0.fn_0060f6e0() )
	{
		field_d8.m00 = 0;
		field_d8.m04.fn_0060f810( "" );
		field_d8.m10.fn_0060f810( "" );
		field_d8.m24 = false;
		field_d8.m20 = 0;
		int found = fn_00615520( &field_c0, &field_cc, 1, 0 );
		if ( found == 0 )
			hr = 0x8877003c;
	}
	if ( field_138 && hr == 0 )
	{
		{
			fn_0060f640_str group( "InternalSessionGroup" );
			hr = fn_00615ec0( group, 0x1000, &field_18 );
		}
		fn_00615ff0( field_18.field_00, field_d8.m00 );
	}
	if ( hr == 0 && field_bc )
		( (fn_00610860_Object *)field_bc )->v3( 0x1450 );
	fn_00618560();
	return fn_00617960( hr );
}

#include "unsorted/fn_006181d0_owner.h"
#include "unsorted/fn_00617da0_owner.h"
#include "unsorted/fn_00617e60_owner.h"

// MATCH-ONLY: the log function takes printf's arguments, but is claimed with its first one only.
typedef void (*fn_00610a00_Print)( const char* pText, ... );

// HYPOTHESIS: joins the session with the given id, unless the list at +0x13c holds that id, then
// creates this machine's player. It does not read the second argument.
// FUNCTION: STARFLEETOP 0x00610a00
long fn_0060f950_Object::fn_00610a00( const GUID* guid, int b, fn_0060f640_str* password )
{
	std::vector<GUID>* refused = (std::vector<GUID> *)&field_13c;
	for ( std::vector<GUID>::iterator it = refused->begin(); it != refused->end(); ++it )
	{
		GUID id = *it;
		if ( id == *guid )
			return 0x4df;
	}
	long hr = fn_00615060( guid, (char *)password->fn_0060f6d0() );
	if ( hr == 0 && field_c0.fn_0060f6e0() )
	{
		field_d8.m00 = 0;
		field_d8.m04.fn_0060f810( "" );
		field_d8.m10.fn_0060f810( "" );
		field_d8.m24 = false;
		field_d8.m20 = 0;
		int found = fn_00615520( &field_c0, &field_cc, 0, 0 );
		if ( found == 0 )
			hr = 0x8877003c;
		if ( field_138 )
		{
			long group = ( (fn_006181d0_owner *)this )->fn_006181d0( "InternalSessionGroup" );
			( (fn_00610a00_Print)fn_006123b0 )( "group ID: %d", group );
			field_18.field_00 = group;
			field_18.field_04.fn_0060f810( "InternalSessionGroup" );
			fn_00615ff0( group, field_d8.m00 );
		}
		( (fn_00617e60_owner *)this )->fn_00618560();
	}
	return fn_00617960( hr );
}

// MATCH-ONLY: the library's range erase of the players' map, on the tree whose _Erase and erase the
// original shares; its increment is the shared _Inc (0x00613c70, fn_0060f950_Object.h).
class fn_00610b80_map : public fn_0060fdc0_map
{
public:
	iterator	eraseAll( iterator _F, iterator _L )
	{
		if ( size() == 0 || _F != begin() || _L != end() )
		{
			while ( _F != _L )
				erase( _F++ );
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
};

typedef std::map<long, fn_006141b0_class*>	fn_00610b80_records;

// MATCH-ONLY: the range erase of the map at +0x11c by its own name (0x00612dc0), taking the
// iterators the way the library's begin and end leave them for a map of longs.
class fn_00610b80_times : public fn_00612dc0_erase_tree
{
public:
	__forceinline void	erase( fn_006104d0_map::iterator _F, fn_006104d0_map::iterator _L )
	{
		fn_00612dc0_erase_tree::erase( *(iterator *)&_F, *(iterator *)&_L );
	}
};

// HYPOTHESIS: leaves the session: forgets the times and the records of all players, takes the
// player with the given number out of the group and closes the session.
// HYPOTHESIS: one thing differs. The original keeps the loop's iterator in the argument's stack slot
// and the erases' iterators in a local one, the rebuilt code the other way round.

// FUNCTION: STARFLEETOP 0x00610b80
long fn_0060f950_Object::fn_00610b80( long number )
{
	( (fn_00617e60_owner *)this )->fn_00618560();
	long player = ( (fn_00617da0_owner *)this )->fn_00618480( number );
	if ( player == 0 )
	{
		if ( field_d8.m20 == number )
			field_d8.m24 = false;
		fn_00615390( 10000 );
		return 0x83e;
	}
	EnterCriticalSection( &field_198 );
	( (fn_00610b80_times *)&field_11c )->erase( ( (fn_006104d0_map *)&field_11c )->begin(), ( (fn_006104d0_map *)&field_11c )->end() );
	LeaveCriticalSection( &field_198 );
	EnterCriticalSection( &field_180 );
	// MATCH-ONLY: the increment is the shared _Inc the original calls (0x00613c70).
	for ( fn_00610b80_records::iterator it = ( (fn_00610b80_records *)&field_80 )->begin(); it != ( (fn_00610b80_records *)&field_80 )->end();
			( (fn_00613c70_tree::iterator *)&it )->_Inc() )
		delete ( *it ).second;
	( (fn_00610b80_map *)&field_80 )->eraseAll( ( (fn_00610b80_map *)&field_80 )->begin(), ( (fn_00610b80_map *)&field_80 )->end() );
	LeaveCriticalSection( &field_180 );
	if ( field_138 )
		( (fn_00616000_DirectPlayHolder *)this )->fn_006160a0( field_18.field_00, player );
	fn_00615390( player );
	return 0;
}

#include "unsorted/fn_00613be0_vector.h"
#include "unsorted/fn_00677940_vector.h"

void fn_00613ea0( fn_00613be0_entry* _P, const fn_00613be0_entry& _V );

// MATCH-ONLY: the library's vector of the session ids, with the members that 0x00610d20 expands. The
// calls name the shared functions; the base class names the empty _Destroy (0x006dfe40), which it
// only declares, because VC6 drops the call when it sees the empty body.
class fn_00610d20_vector : public fn_00677940_vector
{
public:
	typedef fn_00613be0_entry	*iterator;

	iterator	first() const { return (iterator)_First; }
	iterator	last() const { return (iterator)_Last; }
	unsigned int	size() const { return first() == 0 ? 0 : last() - first(); }
	void	push_back( const fn_00613be0_entry& _X ) { insert( last(), 1, _X ); }

	__forceinline void	insert( iterator _P, unsigned int _M, const fn_00613be0_entry& _X )
	{
		if ( (iterator)_End - last() < _M )
		{
			unsigned int _N = size() + ( _M < size() ? size() : _M );
			iterator _S = std::allocator<fn_00613be0_entry>().allocate( _N, (void *)0 );
			iterator _Q = copyConstruct( first(), _P, _S );
			( (fn_00613be0_vector *)this )->fn_00613c30( _Q, _M, _X );
			( (fn_00613be0_vector *)this )->fn_00613be0( _P, last(), _Q + _M );
			_Destroy( _First, _Last );
			_Alloc.deallocate( _First, _End - _First );
			*(iterator *)&_End = _S + _N;
			*(iterator *)&_Last = _S + size() + _M;
			*(iterator *)&_First = _S;
		}
		else if ( last() - _P < _M )
		{
			( (fn_00613be0_vector *)this )->fn_00613be0( _P, last(), _P + _M );
			( (fn_00613be0_vector *)this )->fn_00613c30( last(), _M - ( last() - _P ), _X );
			fill( _P, last(), _X );
			*(iterator *)&_Last += _M;
		}
		else if ( 0 < _M )
		{
			( (fn_00613be0_vector *)this )->fn_00613be0( last() - _M, last(), last() );
			copyBackward( _P, last() - _M, last() );
			fill( _P, _P + _M, _X );
			*(iterator *)&_Last += _M;
		}
	}

private:
	static __forceinline iterator	copyConstruct( iterator _F, iterator _L, iterator _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			fn_00613ea0( _P, *_F );
		return _P;
	}
	static __forceinline void	fill( iterator _F, iterator _L, const fn_00613be0_entry& _X )
	{
		for ( ; _F != _L; ++_F )
			*_F = _X;
	}
	static __forceinline void	copyBackward( iterator _F, iterator _L, iterator _X )
	{
		while ( _F != _L )
			*--_X = *--_L;
	}
};

// FUNCTION: STARFLEETOP 0x00610d20
void fn_0060f950_Object::fn_00610d20( long number )
{
	( (fn_00610d20_vector *)&field_13c )->push_back( *(const fn_00613be0_entry *)&field_08 );
	fn_vtbl_1C( number );
}

// FUNCTION: STARFLEETOP 0x00610f20
long fn_0060f950_Object::fn_00610f20( int unused, fn_00432c88_Object** out )
{
	*out = &field_08;
	return 0;
}

// FUNCTION: STARFLEETOP 0x00610f30
long fn_0060f950_Object::fn_00610f30( int unused, long* out )
{
	*out = g_00c3b62c->fn_00614380();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00610f50
long fn_0060f950_Object::fn_00610f50( int a, fn_0060f640_str* b, unsigned short c, int d, int e )
{
	fn_00613f80_Target desc;
	long hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616540( &desc );
	if ( hr == 0 )
	{
		if ( a == 0x1000 )
			desc.m04 |= 0x24;
		desc.m28 = c;
		fn_00617cd0( &desc, d, e );
		hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616620( &desc );
	}
	return fn_00617960( hr );
}

#include "unsorted/fn_00617cd0_owner.h"
#include "unsorted/tNetSessionBase.h"

// HYPOTHESIS: finds the record of the session with the given id; 0 when the list has none.
inline fn_00617cd0_Record* fn_00611000_find( std::vector<fn_00617cd0_Record*>* records, const GUID& id )
{
	for ( std::vector<fn_00617cd0_Record*>::iterator it = records->begin(); it != records->end(); ++it )
	{
		GUID other = ( *it )->f8;
		if ( id == other )
			return *it;
	}
	return 0;
}

// MATCH-ONLY: the compiler's assignment of a session's description, written out, because the
// string's assignment is claimed as CryptoPP::Integer's (0x0060f790), which the casts name.
inline void fn_00611000_assign( tNetSessionBase& to, const tNetSessionBase& from )
{
	*(CryptoPP::Integer *)&to.field_04 = *(const CryptoPP::Integer *)&from.field_04;
	to.field_10 = from.field_10;
	to.field_20 = from.field_20;
	to.field_24 = from.field_24;
	to.field_26 = from.field_26;
	for ( unsigned int i = 0; i < sizeof( to.field_28 ); ++i )
		to.field_28[i] = from.field_28[i];
	to.field_17C = from.field_17C;
}

// FUNCTION: STARFLEETOP 0x00611000
long fn_0060f950_Object::fn_00611000( const GUID* guid, tNetSessionBase* session )
{
	if ( guid == 0 )
		return 0x16;
	fn_00613f80_Target desc;
	tNetSessionBase* found = 0;
	long hr = 0;
	GUID id = *guid;
	if ( id == field_08.m_0 )
	{
		hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616540( &desc );
		if ( hr == 0 )
			( (fn_00617cd0_owner *)this )->fn_00617bc0( (const fn_00617cd0_Record *)&desc, &found );
	}
	else
	{
		fn_00617cd0_Record* record = fn_00611000_find( (std::vector<fn_00617cd0_Record*> *)&field_70, id );
		if ( record )
			( (fn_00617cd0_owner *)this )->fn_00617bc0( record, &found );
		else
			hr = 0x887700dc;
	}
	if ( found )
	{
		fn_00611000_assign( *session, *found );
		delete found;
	}
	return fn_00617960( hr );
}
