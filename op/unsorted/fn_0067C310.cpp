// Unit:      unsorted/fn_0067C310.cpp
// Functions: 0x0067c310 to 0x0067cb40, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_0067c580_Record.h"
#include <new>
#include "unsorted/tGroupCell.h"








#include "unsorted/fn_0067caf0_Object.h"












#include "unsorted/c_00678500_assign.h"
#include "unsorted/ProjectivePoint.h"
#include <algorithm>

// The library's copy( first, last, dest ) for the 0x30-byte entries (c_00678500_assign.h).
// FUNCTION: STARFLEETOP 0x0067c390
c_00678500_members::entry* fn_0067c390( const c_00678500_members::entry* first, const c_00678500_members::entry* last, c_00678500_members::entry* dest )
{
	for( ; first != last; ++dest, ++first )
		*(fn_0067c580_Record*)dest = *(const fn_0067c580_Record*)first;
	return dest;
}

// HYPOTHESIS: the 0x34 bytes of CryptoPP::ProjectivePoint as these copies read them, a string
// and three dwords; the names are not known.
struct fn_0067c520_Record
{
	tString	m_name;
	long	m_28;
	long	m_2c;
	long	m_30;
};

namespace std {
// The library's fill and copy_backward of these elements (fn_00677000.cpp).
// FUNCTION: STARFLEETOP 0x0067c3d0
template<> void fill( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L, const CryptoPP::ProjectivePoint& _X )
{
	for( ; _F != _L; ++_F )
		*(fn_0067c520_Record*)_F = *(const fn_0067c520_Record*)&_X;
}

// FUNCTION: STARFLEETOP 0x0067c410
template<> CryptoPP::ProjectivePoint* copy_backward( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L,
	CryptoPP::ProjectivePoint* _X )
{
	while( _F != _L )
		*(fn_0067c520_Record*)--_X = *(const fn_0067c520_Record*)--_L;
	return _X;
}
}

// HYPOTHESIS: a 0x30-byte entry as 0x0067c460 copies it: the string is built empty and then
// assigned; the names are not known.
struct fn_0067c460_Entry
{
	fn_0067c460_Entry( const fn_0067c460_Entry& x )
	{
		m_name = x.m_name;
		m_28 = x.m_28;
		m_2c = x.m_2c;
	}

	tString	m_name;
	long	m_28;
	long	m_2c;
};

// The library's _Construct of that entry, under the signature its caller uses.
// FUNCTION: STARFLEETOP 0x0067c460
void fn_0067c460( fn_006791d0_vector::entry* dest, fn_006791d0_vector::entry* src )
{
	new ( (fn_0067c460_Entry*)dest ) fn_0067c460_Entry( *(const fn_0067c460_Entry*)src );
}

namespace std {
// The library's _Construct of the value of a tree keyed by tString (fn_00678ea0_tree.h).
// FUNCTION: STARFLEETOP 0x0067c4d0
template<> void _Construct( std::pair< const tString, int >* _P, const std::pair< const tString, int >& _V )
{
	new ( (void*)_P ) std::pair< const tString, int >( _V );
}
}

namespace std {
// The out-of-line element copy construction 0x0067c520 (the library's _Construct).
// FUNCTION: STARFLEETOP 0x0067c520
void _Construct( CryptoPP::ProjectivePoint* dest, const CryptoPP::ProjectivePoint& src )
{
	new ( (fn_0067c520_Record*)dest ) fn_0067c520_Record( *(const fn_0067c520_Record*)&src );
}
}

// FUNCTION: STARFLEETOP 0x0067c580
fn_0067c580_Record& fn_0067c580_Record::fn_0067c580( const fn_0067c580_Record& x )
{
	m_name = x.m_name;
	m_28 = x.m_28;
	m_2c = x.m_2c;
	return *this;
}

#include <vector>

template<> void std::vector<CryptoPP::ProjectivePoint>::reserve( size_type _N );

// MATCH-ONLY: never called; takes the address of the specialization below so that VC6 emits it.
void fn_0067c5b0_emit( std::vector<CryptoPP::ProjectivePoint>* v )
{
	void ( std::vector<CryptoPP::ProjectivePoint>::*reserve )( unsigned int ) =
		&std::vector<CryptoPP::ProjectivePoint>::reserve;
	( v->*reserve )( 0 );
}

// The library's reserve (<vector>).
// MATCH-ONLY: _Ucopy and _Destroy, which the original expands here, are written out, so that this
// unit emits no copy of those claimed elsewhere. The element's destructor is folded with the
// pair's (0x006358d0).
// FUNCTION: STARFLEETOP 0x0067c5b0
template<> void std::vector<CryptoPP::ProjectivePoint>::reserve( size_type _N )
{
	if ( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _L = _Last;
		iterator _P = _S;
		for ( iterator _F = _First; _F != _L; ++_P, ++_F )
			std::_Construct( _P, *_F );
		iterator _E = _Last;
		for ( iterator _D = _First; _D != _E; ++_D )
			( (std::pair<const tString, int>*)_D )->~pair();
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}

template<> CryptoPP::ProjectivePoint* std::vector<CryptoPP::ProjectivePoint>::erase( CryptoPP::ProjectivePoint* _F,
	CryptoPP::ProjectivePoint* _L );

// MATCH-ONLY: never called; takes the address of the specialization below so that VC6 emits it.
void fn_0067c690_emit( std::vector<CryptoPP::ProjectivePoint>* v )
{
	CryptoPP::ProjectivePoint* ( std::vector<CryptoPP::ProjectivePoint>::*erase )( CryptoPP::ProjectivePoint*,
		CryptoPP::ProjectivePoint* ) = &std::vector<CryptoPP::ProjectivePoint>::erase;
	( v->*erase )( 0, 0 );
}

// The library's erase of a range (<vector>).
// MATCH-ONLY: copy and _Destroy, which the original expands here, are written out, as in reserve.
// FUNCTION: STARFLEETOP 0x0067c690
template<> CryptoPP::ProjectivePoint* std::vector<CryptoPP::ProjectivePoint>::erase( CryptoPP::ProjectivePoint* _F,
	CryptoPP::ProjectivePoint* _L )
{
	iterator _S = _F;
	iterator _M = end();
	for( iterator _P = _L; _P != _M; ++_S, ++_P )
		*(fn_0067c520_Record*)_S = *(const fn_0067c520_Record*)_P;
	iterator _E = _Last;
	for( iterator _D = _S; _D != _E; ++_D )
		( (std::pair<const tString, int>*)_D )->~pair();
	_Last = _S;
	return _F;
}

#include "unsorted/fn_0067c740_vector.h"
#define DATABASE_RAW_BLOCK_LIST	// MATCH-ONLY: fn_0067aef0_vector.h declares the block vector itself
#include "Common/Database/Database.h"
#include "unsorted/fn_0067aef0_vector.h"

// The library's size() of the 20-byte blocks (<vector>), read through fn_0067aef0_vector's layout.
// FUNCTION: STARFLEETOP 0x0067c710
unsigned int std::vector<nDatabase::tStreamDatabaseStorage::tBlock>::size() const
{
	const fn_0067aef0_vector* v = (const fn_0067aef0_vector*)this;
	return v->m_first == 0 ? 0 : v->m_last - v->m_first;
}











// The element copy 0x0067ca90, which the symbol table takes for tGroupCell's constructor; it is
// called as a plain function of two pointers.
void fn_0067ca90( fn_0067c740_vector::entry* dest, fn_0067c740_vector::entry* src );

// FUNCTION: STARFLEETOP 0x0067c740
fn_0067c740_vector::entry* fn_0067c740_vector::fn_0067c740( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_0067ca90( dest, first );
	return dest;
}

// MATCH-ONLY: the library vector's helpers that insert expands, written out: the element copy is
// the call to 0x0067ca90, and size() is expanded here where fn_0067aef0_vector's is a call.
struct fn_0067c780_helpers
{
	typedef tGroupCell* iterator;

	static unsigned int size( const fn_0067aef0_vector* v ) { return v->m_first == 0 ? 0 : v->m_last - v->m_first; }
	static iterator _Ucopy( iterator _F, iterator _L, iterator _P )
	{
		for( ; _F != _L; ++_P, ++_F )
			fn_0067ca90( (fn_0067c740_vector::entry*)_P, (fn_0067c740_vector::entry*)_F );
		return _P;
	}
	static void _Ufill( iterator _F, unsigned int _N, const tGroupCell& _X )
	{
		for( ; 0 < _N; --_N, ++_F )
			fn_0067ca90( (fn_0067c740_vector::entry*)_F, (fn_0067c740_vector::entry*)&_X );
	}
	static void fill( iterator _F, iterator _L, const tGroupCell& _X )
	{
		for( ; _F != _L; ++_F )
			*_F = _X;
	}
	static iterator copy_backward( iterator _F, iterator _L, iterator _X )
	{
		while( _F != _L )
			*--_X = *--_L;
		return _X;
	}
};

// The library's insert( iterator, size_type, const T& ) (<vector>).
// FUNCTION: STARFLEETOP 0x0067c780
void fn_0067aef0_vector::fn_0067c780( iterator where, unsigned int n, const tGroupCell& x )
{
	typedef fn_0067c780_helpers h;
	if( m_end - m_last < n )
	{
		unsigned int _N = h::size( this ) + ( n < h::size( this ) ? h::size( this ) : n );
		iterator _S = allocate( _N );
		iterator _Q = h::_Ucopy( m_first, where, _S );
		h::_Ufill( _Q, n, x );
		h::_Ucopy( where, m_last, _Q + n );
		destroyRange( m_first, m_last );
		operator delete( m_first );
		m_end = _S + _N;
		m_last = _S + h::size( this ) + n;
		m_first = _S;
	}
	else if( m_last - where < n )
	{
		h::_Ucopy( where, m_last, where + n );
		h::_Ufill( m_last, n - ( m_last - where ), x );
		h::fill( where, m_last, x );
		m_last += n;
	}
	else if( 0 < n )
	{
		h::_Ucopy( m_last - n, m_last, m_last );
		h::copy_backward( where, m_last - n, m_last );
		h::fill( where, where + n, x );
		m_last += n;
	}
}

// MATCH-ONLY: the library's _Construct of a tGroupCell, under the signature its caller uses.
// FUNCTION: STARFLEETOP 0x0067ca90
void fn_0067ca90( fn_0067c740_vector::entry* dest, fn_0067c740_vector::entry* src )
{
	new ( (tGroupCell*)dest ) tGroupCell( *(tGroupCell*)src );
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global not identified; the destructor it pushes is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0067cae0
void fn_0067cae0()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0067caf0
fn_0067caf0_Object& fn_0067caf0_Object::fn_0067caf0( const fn_0067caf0_Object& x )
{
	m_04 = x.m_04;
	m_08 = x.m_08;
	m_0c = x.m_0c;
	m_10 = x.m_10;
	return *this;
}

// HYPOTHESIS: a static tString member at 0x00c692a8 (its destructor is guarded); neither the
// class nor the name is known.
class g_00c692a8_Owner
{
public:
	static tString g_00c692a8;
};

// FUNCTION: STARFLEETOP 0x0067cb50
// FUNCTION: STARFLEETOP 0x0067cb40
// FUNCTION: STARFLEETOP 0x0067cb30
tString g_00c692a8_Owner::g_00c692a8;
