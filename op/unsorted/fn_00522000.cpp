// Unit:      unsorted/fn_00522000.cpp
// Functions: 0x0052203a to 0x005224f3, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/fn_00522441_vector.h"

template<> std::vector< fn_00522441_elem >::iterator std::vector< fn_00522441_elem >::erase( iterator _P );

// The library's vector::erase( iterator ) for an 8-byte element.
// HYPOTHESIS: the element type, by its size.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x0052203a
template<> std::vector< fn_00522441_elem >::iterator std::vector< fn_00522441_elem >::erase( iterator _P )
{
	copy( _P + 1, end(), _P );
	_Destroy( _Last - 1, _Last );
	--_Last;
	return (_P);
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_0052203a_user( std::vector< fn_00522441_elem > *v )
{
	v->erase( v->begin() );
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

#include <list>
#include "unsorted/fn_005218c3_owner.h"

template<> std::list< fn_005218c3_owner >::iterator std::list< fn_005218c3_owner >::erase( iterator _P );

// The library's list::erase( iterator ) for the value whose destructor is 0x005218c3.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005220d5
template<> std::list< fn_005218c3_owner >::iterator std::list< fn_005218c3_owner >::erase( iterator _P )
{
	_Nodeptr _S = (_P++)._Mynode();
	_Acc::_Next(_Acc::_Prev(_S)) = _Acc::_Next(_S);
	_Acc::_Prev(_Acc::_Next(_S)) = _Acc::_Prev(_S);
	allocator.destroy(&_Acc::_Value(_S));
	_Freenode(_S);
	--_Size;
	return (_P);
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_005220d5_user( std::list< fn_005218c3_owner > *l )
{
	l->erase( l->begin() );
}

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

#include "unsorted/tAIManager.h"
#include "unsorted/fn_0090bed4_Object.h"

// FUNCTION: STARFLEETOP 0x005224f3
tAIManager::tAIManager()
	: field_8( 0.0 ),
	  field_1688( 0 ),
	  field_16b4( 0 ),
	  field_16b5( 0 ),
	  field_16b6( -1 ),
	  field_16cc( 0.0f ),
	  field_16d0( 0.0f ),
	  field_16d4( 0 ),
	  field_16d5( 1 ),
	  field_16d8( 0 ),
	  field_1b8c( 1.0f )
{
	( (fn_0090bed4_Object*)this )->fn_00523222();
}
