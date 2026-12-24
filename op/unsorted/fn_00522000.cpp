// Unit:      unsorted/fn_00522000.cpp
// Functions: 0x0052203a to 0x005224f3, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a vector of 8-byte elements; field_8 is the end pointer, the function removes one element.
struct fn_0052203a_vector {
	int field_0;
	int* field_4;
	int* field_8;
	void fn_0052203a(int* pos);
};

// FUNCTION: STARFLEETOP 0x0052203a
void fn_0052203a_vector::fn_0052203a(int* pos)
{
	struct Elem { int a; int b; };
	Elem* dest = (Elem*)pos;
	Elem* last = (Elem*)field_8;
	for (Elem* first = dest + 1; first != last; ++first, ++dest)
		*dest = *first;
	pos = (int*)(last = (Elem*)field_8 - 1);
	field_8 = (int*)last;
}

// HYPOTHESIS: a doubly linked list container whose insert allocates a node, links it before pos and copies the value.
struct fn_00522077_node {
	fn_00522077_node* field_0;
	fn_00522077_node* field_4;
	int field_8;
};

struct fn_00522077_list {
	int field_0;
	int field_4;
	int field_8;
	fn_00522077_node* fn_005220b1(fn_00522077_node* next, fn_00522077_node* prev);
	static void fn_005223af(int* dest, int value);
	void fn_00522077(fn_00522077_node** result, fn_00522077_node* pos, int value);
};

// FUNCTION: STARFLEETOP 0x00522077
void fn_00522077_list::fn_00522077(fn_00522077_node** result, fn_00522077_node* pos, int value)
{
	fn_00522077_node* node = fn_005220b1(pos, pos->field_4);
	pos->field_4 = node;
	node->field_4->field_0 = node;
	fn_005223af(&node->field_8, value);
	field_8++;
	*result = node;
}

// FUNCTION: STARFLEETOP 0x005220b1
fn_00522077_node* fn_00522077_list::fn_005220b1(fn_00522077_node* next, fn_00522077_node* prev)
{
	fn_00522077_node* node = (fn_00522077_node*)operator new(0x40); // HYPOTHESIS: the node holds a 0x38-byte value after the two links
	node->field_0 = next ? next : node;
	node->field_4 = prev ? prev : node;
	return node;
}

#include <vector>
#include "unsorted/fn_0051cb7d_element.h"

// The library's vector::insert( iterator, size_type, const T& ), which the push_back at 0x00521e11 calls.
// MATCH-ONLY: the library's body written as an inline specialization, so that it has source lines and
// folds with the copy the unit of 0x00521e11 emits from the library header.
// FUNCTION: STARFLEETOP 0x0052210d
template<> inline void std::vector< fn_0051cb7d_element >::insert( iterator _P, size_type _M, const fn_0051cb7d_element& _X )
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

// MATCH-ONLY: never called; it makes the compiler emit the insert above out of line.
void fn_0052210d_use( std::vector< fn_0051cb7d_element >* elements, const fn_0051cb7d_element& value )
{
	elements->insert( elements->end(), 1, value );
}

#include "unsorted/fn_005223dc_value.h"

// HYPOTHESIS: the copy constructor of the list value above.
// FUNCTION: STARFLEETOP 0x005223dc
fn_005223dc_value::fn_005223dc_value(int arg)
	: field_0(((fn_005223dc_value*)arg)->field_0),
	  field_4(((fn_005223dc_value*)arg)->field_4),
	  field_8(((fn_005223dc_value*)arg)->field_8),
	  field_c(((fn_005223dc_value*)arg)->field_c),
	  field_1c(((fn_005223dc_value*)arg)->field_1c),
	  field_20(((fn_005223dc_value*)arg)->field_20),
	  field_24(((fn_005223dc_value*)arg)->field_24),
	  field_28(((fn_005223dc_value*)arg)->field_28)
{
}
