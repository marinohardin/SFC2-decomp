// Unit:      unsorted/fn_004E988B.cpp
// Functions: 0x004e988b to 0x004e98c0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tWeaponMgr__tWeaponCreator.h"

// HYPOTHESIS: as fn_004e727d: globals 8 bytes apart whose addresses are added up, as if only to
// keep the linker from dropping them. The one at 0x0092f0f0 is a tPlasmaR_Creator.
extern char g_0092f0c0[];
extern char g_0092f0c8[];
extern char g_0092f0d0[];
extern char g_0092f0d8[];
extern char g_0092f0e0[];
extern char g_0092f0e8[];
extern tPlasmaR_Creator g_0092f0f0;

// FUNCTION: STARFLEETOP 0x004e988b
int fn_004e988b()
{
	// MATCH-ONLY: with the class object among them VC6 adds the operands up from the last to the first.
	return (int)&g_0092f0f0 + (int)g_0092f0e8 + (int)g_0092f0e0 + (int)g_0092f0d8
		+ (int)g_0092f0d0 + (int)g_0092f0c8 + (int)g_0092f0c0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004e98af_owner
{
public:
	int fn_004e98af(int a1);
	int fn_004e98c0(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x004e98af
int fn_004e98af_owner::fn_004e98af(int a1)
{
	return fn_004e98c0(m_8, 1, a1);
}

#include <vector>

// HYPOTHESIS: the element of the vector below: 16 bytes copied as four dwords, with no constructor
// or destructor of its own; its real type is not known.
struct fn_004e98c0_elem
{
	int	field_0[4];
};

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls
// under the name of a member of fn_004e98af_owner.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004e98c0
template<> void std::vector< fn_004e98c0_elem >::insert( iterator _P, size_type _M, const fn_004e98c0_elem& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: VC6 emits the specialization above only in a unit that uses it.
void fn_emit_004e98c0( std::vector< fn_004e98c0_elem > *aVector, const fn_004e98c0_elem& aElement )
{
	aVector->insert( aVector->end(), 1, aElement );
}
