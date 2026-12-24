// Unit:      unsorted/fn_0055EB16.cpp
// Functions: 0x0055eb16 to 0x0055eec6, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include <xmemory>
#include "unsorted/tNotify.h"
#include "unsorted/fn_0055f15e_owner.h"

// HYPOTHESIS: the library's _Construct for a tNotify element.
// FUNCTION: STARFLEETOP 0x0055ece2
void fn_0055ece2(tNotify* _P, const tNotify& _V)
{
	new ((void*)_P) tNotify(_V);
}

// HYPOTHESIS: the library's vector::insert(iterator, size_type, const T&) for tNotify; the
// vector's class is not recovered.
class fn_0055eec6_vector
{
public:
	void fn_0055eec6( tNotify* pos, unsigned int m, const tNotify& x );
	void fn_0055ed77( unsigned int n );

	char		pad00[0x4];
	tNotify*	first;
	tNotify*	last;
	tNotify*	limit;

	// MATCH-ONLY: the library vector's members that reserve inlines.
	unsigned int capacity() const { return first == 0 ? 0 : limit - first; }
	unsigned int size() const { return first == 0 ? 0 : last - first; }
	tNotify* _Ucopy( const tNotify* _F, const tNotify* _L, tNotify* _P )
		{for( ; _F != _L; ++_P, ++_F )
			fn_0055ece2( _P, *_F );
		return _P; }
	void _Destroy( tNotify* _F, tNotify* _L )
		{for( ; _F != _L; ++_F )
			_F->~tNotify(); }
};

// HYPOTHESIS: the library's vector::reserve for tNotify.
// FUNCTION: STARFLEETOP 0x0055ed77
void fn_0055eec6_vector::fn_0055ed77( unsigned int _N )
{
	if( capacity() < _N )
	{
		tNotify* _S = std::_Allocate( (int)_N, (tNotify*)0 );
		_Ucopy( first, last, _S );
		_Destroy( first, last );
		operator delete( first );
		limit = _S + _N;
		last = _S + size();
		first = _S;
	}
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055ee52_owner
{
public:
	int fn_0055ee52(int a1);
	int fn_0055eec6(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0055ee52
int fn_0055ee52_owner::fn_0055ee52(int a1)
{
	return fn_0055eec6(m_8, 1, a1);
}

inline void fn_00571e33_construct( tNotify* p, const tNotify& v )
{
	fn_0055ece2( p, v );
}

// HYPOTHESIS: 0x0055f15e is tNotify's copy assignment (unsorted/fn_0055F000.cpp).
inline void fn_00571e33_assign( tNotify* p, const tNotify& v )
{
	( (fn_0055f15e_owner*)p )->fn_0055f15e( *(const fn_0055f15e_owner*)&v );
}

#include "unsorted/fn_00571e33_insert.h"

// FUNCTION: STARFLEETOP 0x0055eec6
void fn_0055eec6_vector::fn_0055eec6( tNotify* pos, unsigned int m, const tNotify& x )
{
	FN_00571E33_INSERT_BODY( tNotify, first, last, limit, size(), pos, m, x )
}
