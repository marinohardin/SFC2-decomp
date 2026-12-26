// Unit:      unsorted/fn_0067C000.cpp
// Functions: 0x0067c000 to 0x0067c000, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "unsorted/ProjectivePoint.h"

// The out-of-line element copy construction 0x0067c520 (the library's _Construct).
namespace std {
void _Construct( CryptoPP::ProjectivePoint* dest, const CryptoPP::ProjectivePoint& src );
}

// MATCH-ONLY: never called; reaches the protected member so that VC6 emits the specialization below.
struct fn_0067c000_use : public std::vector<CryptoPP::ProjectivePoint>
{
	void use( const CryptoPP::ProjectivePoint& x )
	{
		void ( fn_0067c000_use::*fill )( CryptoPP::ProjectivePoint*, unsigned int,
			const CryptoPP::ProjectivePoint& ) = &fn_0067c000_use::_Ufill;
		( this->*fill )( 0, 0, x );
	}
};

void fn_0067c000_emit( fn_0067c000_use *v, const CryptoPP::ProjectivePoint& x )
{
	v->use( x );
}

// HYPOTHESIS: the library's _Ufill of a vector of these elements.
// FUNCTION: STARFLEETOP 0x0067c000
template<> void std::vector<CryptoPP::ProjectivePoint>::_Ufill( CryptoPP::ProjectivePoint* _F, unsigned int _N,
	const CryptoPP::ProjectivePoint& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		std::_Construct( _F, _X );
}
