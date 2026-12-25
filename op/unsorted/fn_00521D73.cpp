// Unit:      unsorted/fn_00521D73.cpp
// Functions: 0x00521d73 to 0x00521e22, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/fn_00521e11_owner.h"
#include <list>
#include <vector>

// HYPOTHESIS: the eight-byte element of the vector 0x00521db5 assigns to; 0x00521e22 copies it as
// two dwords. What they hold is not known.
struct fn_00521e22_elem
{
	int field_0;
	int field_4;
};

// Defined below; specialised here before its first use.
template<> void std::vector< fn_00521e22_elem >::insert( iterator _P, const_iterator _F, const_iterator _L );

#include "unsorted/fn_0051cb7d_element.h"

// The range assign (0x0051cb7d) is defined in fn_0051C000.cpp.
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

struct fn_00521db5_owner {
	void fn_00521db5(int param_1, int param_2);
	// HYPOTHESIS: the owner is the vector itself; this forwards to its range insert (0x00521e22).
	void fn_00521e22(int a, int b, int c)
	{
		((std::vector< fn_00521e22_elem > *)this)->insert((fn_00521e22_elem *)a, (const fn_00521e22_elem *)b, (const fn_00521e22_elem *)c);
	}
	int field_0;
	int field_4;
	int field_8;
};

// FUNCTION: STARFLEETOP 0x00521db5
void fn_00521db5_owner::fn_00521db5(int param_1, int param_2)
{
	fn_00488e97(field_4, field_8);
	fn_00521e22(field_4,param_1, param_2);
}

// MATCH-ONLY: the library's single-element erase (0x005220d5), a member of its own so that the
// destructor below calls it; the compiler expands the library's.
struct fn_005220d5_list
{
	std::list< void* >::iterator fn_005220d5( std::list< void* >::iterator _P );
};

// The library's destructor of std::list<void*>, with its range erase expanded.
// FUNCTION: STARFLEETOP 0x00521dd9
template<> std::list< void* >::~list()
{
	// MATCH-ONLY: the range erase, written out: the compiler does not expand its own copy here.
	iterator _F = begin(), _L = end();
	while (_F != _L)
		( (fn_005220d5_list*)this )->fn_005220d5( _F++ );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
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
