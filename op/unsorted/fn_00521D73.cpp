// Unit:      unsorted/fn_00521D73.cpp
// Functions: 0x00521d73 to 0x00521e22, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/fn_00521e11_owner.h"
#include <list>
#include <vector>

// The element and 0x00521db5's owner are in unsorted/fn_00521db5_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00521db5_owner.h"









#include "unsorted/fn_0051cb7d_element.h"

// The range assign (0x0051cb7d) is defined in tAIAdmiral_0051C5D1.cpp.
template<> void std::vector< fn_0051cb7d_element >::assign( const_iterator _F, const_iterator _L );

// HYPOTHESIS: a hand-written assignment: a dword at +4 and two vectors at +8.
// FUNCTION: STARFLEETOP 0x00521d73
tObject_00521d73 *tObject_00521d73::fn_00521d73(int param_1)
{
	if (this != (tObject_00521d73*)param_1) {
		*(int*)((char*)this + 4) = *(int*)(param_1 + 4);
		// HYPOTHESIS: the class's own layout; the header does not declare the members.
		struct tLayout { int m_0; int m_4; std::vector< fn_0051cb7d_element > m_8[2]; };
		for (int i = 0; i < 2; i++)
			((tLayout*)this)->m_8[i].assign(((tLayout*)param_1)->m_8[i].begin(), ((tLayout*)param_1)->m_8[i].end());
	}
	return this;
}

// HYPOTHESIS: signature and calling convention of the callees are unknown.
void __stdcall fn_00488e97(int a, int b);













// FUNCTION: STARFLEETOP 0x00521db5
void fn_00521db5_owner::fn_00521db5(int param_1, int param_2)
{
	fn_00488e97(field_4, field_8);
	fn_00521e22(field_4,param_1, param_2);
}

#include "unsorted/fn_00521dd9_list.h"


















// MATCH-ONLY: a user so that the destructor in that header is emitted out of line.
void fn_emit_00521dd9( std::list< void* >* list )
{
	list->~list();
}


// The callee is the library's vector insert, reached through the member in fn_00521e11_owner.h.


// FUNCTION: STARFLEETOP 0x00521e11
void fn_00521e11_owner::fn_00521e11(int param_1)
{
	fn_0052210d(field_8, 1, param_1);
}

// The library's range insert, written out as this instance's explicit specialization.
// FUNCTION: STARFLEETOP 0x00521e22
template<> void std::vector< fn_00521e22_elem >::insert( iterator _P, const_iterator _F, const_iterator _L )
{
	size_type _M = 0;
	_Distance( _F, _L, _M );
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Q = _Ucopy( _F, _L, _Q );
		_Ucopy( _P, _Last, _Q );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ucopy( _F + ( _Last - _P ), _L, _Last );
		copy( _F, _F + ( _Last - _P ), _P );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		copy( _F, _L, _P );
		_Last += _M;
	}
}
