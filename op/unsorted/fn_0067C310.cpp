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












// FUNCTION: STARFLEETOP 0x0067c580
fn_0067c580_Record& fn_0067c580_Record::fn_0067c580( const fn_0067c580_Record& x )
{
	m_name = x.m_name;
	m_28 = x.m_28;
	m_2c = x.m_2c;
	return *this;
}

#include <vector>
#include "unsorted/ProjectivePoint.h"

namespace std {
// The out-of-line element copy construction 0x0067c520 (the library's _Construct).
void _Construct( CryptoPP::ProjectivePoint* dest, const CryptoPP::ProjectivePoint& src );
}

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

#include "unsorted/fn_0067c740_vector.h"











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

// MATCH-ONLY: the library's _Construct of a tGroupCell, under the signature its caller uses.
// FUNCTION: STARFLEETOP 0x0067ca90
void fn_0067ca90( fn_0067c740_vector::entry* dest, fn_0067c740_vector::entry* src )
{
	new ( (tGroupCell*)dest ) tGroupCell( *(tGroupCell*)src );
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

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0067cb50 is not defined in a unit yet.
void fn_0067cb50();

// FUNCTION: STARFLEETOP 0x0067cb40
void fn_0067cb40()
{
	atexit(fn_0067cb50);
}
