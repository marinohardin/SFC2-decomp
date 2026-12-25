// Unit:      unsorted/fn_00561192.cpp
// Functions: 0x00561192 to 0x005613a2, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <vector>

#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/tServCharacter.h"

// The library's insert for the same vector (0x0054091e); the resize calls it.
template<> void std::vector<tServCharacter>::insert( iterator _P, size_type _M, const tServCharacter& _X );

// MATCH-ONLY: a name for the claimed instance; inside a member of vector, `allocator` is the data
// member and the default template argument does not compile.
typedef std::vector<fn_0054340c_owner> fn_00561330_erased;

// The library's vector::resize for the 0x160-byte character record.
// MATCH-ONLY: written as a specialization so the body sits in this unit. The range erase
// (0x0053fd7e) is claimed on the placeholder class of the same record, which the casts name.
// FUNCTION: STARFLEETOP 0x00561330
template<> void std::vector<tServCharacter>::resize( size_type _N, const tServCharacter& _X )
{
	if (size() < _N)
		insert( end(), _N - size(), _X );
	else if (_N < size())
		((fn_00561330_erased*)this)->erase( (fn_0054340c_owner*)(begin() + _N), (fn_0054340c_owner*)end() );
}

// MATCH-ONLY: never called; makes VC6 emit the resize above out of line.
void fn_00561330_use( std::vector<tServCharacter> * characters, const tServCharacter& value )
{
	characters->resize( 0, value );
}

// HYPOTHESIS: the function at 0x005610f5 that the predicate calls on itself is named after a
// library function it is folded with; only as much of that class is declared as the call needs.
namespace CryptoPP { class PolynomialMod2;
class GF2NP
{
public:
	virtual bool IsUnit( const PolynomialMod2& a ) const;
};
}

// HYPOTHESIS: the predicate of the remove_if below; its name is unknown.
struct fn_005610f5_predicate
{
	// MATCH-ONLY: the cast makes the call name the symbol the original's address is known by.
	bool operator()( const tServCharacter& character ) const
	{
		return ((const CryptoPP::GF2NP*)this)->GF2NP::IsUnit( *(const CryptoPP::PolynomialMod2*)&character );
	}
};

// The library's remove_if over the character records.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{

// FUNCTION: STARFLEETOP 0x005613a2
template<> tServCharacter* remove_if( tServCharacter* _F, tServCharacter* _L, fn_005610f5_predicate _P )
{
	_F = find_if( _F, _L, _P );
	if( _F == _L )
		return (_F);
	else
	{
		tServCharacter* _Fb = _F;
		return (remove_copy_if( ++_F, _L, _Fb, _P ));
	}
}

}

// MATCH-ONLY: never called; makes VC6 emit the function above.
tServCharacter* fn_005613a2_use( tServCharacter* first, tServCharacter* last )
{
	return std::remove_if( first, last, fn_005610f5_predicate() );
}
