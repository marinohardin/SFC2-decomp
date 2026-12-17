// Unit:      unsorted/fn_005B4000.cpp
// Functions: 0x005b40e8 to 0x005b41fa, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/tAICharacterParameters.h"
#include <algorithm>
#include <stdlib.h>

// HYPOTHESIS: a member of tTakeCensus: it reads the character vector at 0x64, the ID vector
// at 0x98 and the pointer at 0x44 of that class's layout. It collects the IDs of the
// characters whose test at 0x00543400 is true and hands them to the object at 0x44.
// FUNCTION: STARFLEETOP 0x005b4142
void nAsyncMapProcedures::tTakeCensus::fn_005b4142()
{
	fn_0042b0fd_owner& ids = (fn_0042b0fd_owner&)field_98;
	ids.clear();
	for( tServCharacter* it = field_64.begin(); it != field_64.end(); ++it )
	{
		if( it->fn_00543400() )
			ids.fn_0042add2( it->GetID() );
	}
	field_44->fn_005bb86e( &field_98 );
}

// The library's random_shuffle helper (<algorithm>) over 0x5c-byte elements.
// HYPOTHESIS: the element is tAICharacterParameters, chosen by its size; its swap (0x005b4281)
// is not identified.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
template<> void _Iter_swap( tAICharacterParameters* _X, tAICharacterParameters* _Y, tAICharacterParameters* );

// FUNCTION: STARFLEETOP 0x005b4194
template<> void _Random_shuffle( tAICharacterParameters* _F, tAICharacterParameters* _L, int* )
{
	const int _RBITS = 15;
	const int _RMAX = (1U << _RBITS) - 1;
	tAICharacterParameters* _Next = _F;
	for (unsigned long _X = 2; ++_Next != _L; ++_X)
	{
		unsigned long _Rm = _RMAX;
		unsigned long _Rn = rand() & _RMAX;
		for (; _Rm < _X && _Rm != ~0UL; _Rm = _Rm << _RBITS | _RMAX)
			_Rn = _Rn << _RBITS | _RMAX;
		iter_swap(_Next, _F + int(_Rn % _X));
	}
}

// The same helper over 0x10-byte elements.
// HYPOTHESIS: the element is nDatabase::tID, chosen by its size; its swap (0x005b42cc) is not
// identified.
template<> void _Iter_swap( nDatabase::tID* _X, nDatabase::tID* _Y, nDatabase::tID* );

// FUNCTION: STARFLEETOP 0x005b41fa
template<> void _Random_shuffle( nDatabase::tID* _F, nDatabase::tID* _L, int* )
{
	const int _RBITS = 15;
	const int _RMAX = (1U << _RBITS) - 1;
	nDatabase::tID* _Next = _F;
	for (unsigned long _X = 2; ++_Next != _L; ++_X)
	{
		unsigned long _Rm = _RMAX;
		unsigned long _Rn = rand() & _RMAX;
		for (; _Rm < _X && _Rm != ~0UL; _Rm = _Rm << _RBITS | _RMAX)
			_Rn = _Rn << _RBITS | _RMAX;
		iter_swap(_Next, _F + int(_Rn % _X));
	}
}
};
