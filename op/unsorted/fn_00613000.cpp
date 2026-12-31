// Unit:      unsorted/fn_00613000.cpp
// Functions: 0x00613240 to 0x00613f80, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006137d0_Tree.h"
#include <map>
#include <new>
#include "unsorted/Integer.h"
#include "unsorted/fn_00613850_tree.h"
#include "unsorted/fn_00612b50_vector.h"
















#include "unsorted/fn_00613240_tree.h"






#include "unsorted/fn_00613be0_vector.h"












// FUNCTION: STARFLEETOP 0x00613240
fn_00613240_tree::iterator fn_00613240_tree::fn_00613240( const unsigned long& key )
{
	return lower_bound( key );
}

#include <string.h>
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00613f80_Target.h"

void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V );

#include "unsorted/fn_006132c0_vector.h"

















































// FUNCTION: STARFLEETOP 0x006132c0
void fn_006132c0_vector::fn_006132c0( fn_0060f640_str* _P, unsigned int _M, const fn_0060f640_str& _X )
{
	if ( _End - _Last < _M )
	{
		unsigned int _N = size() + ( _M < size() ? size() : _M );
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
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// FUNCTION: STARFLEETOP 0x006137d0
void fn_006137d0_Tree::fn_006137d0(fn_006137d0_Node* node)
{
	for (fn_006137d0_Node* y = node; y != Nil(); node = y) {
		fn_006137d0(y->right);
		y = y->left;
		operator delete(node);
	}
}

#include "unsorted/fn_0060fe80_map.h"
#include "unsorted/fn_0060ff40_map.h"

// The library's _Erase of the maps that 0x0060fe80 and 0x0060ff40 destroy.
// FUNCTION: STARFLEETOP 0x00613810
void fn_0060fe80_map::fn_00613810( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != _Nil; root = next )
	{
		fn_00613810( _Right( next ) );
		next = _Left( next );
		_Freenode( root );
	}
}

// FUNCTION: STARFLEETOP 0x00613850
void fn_00613850_tree::fn_00613850()
{
	_Init();
}

// FUNCTION: STARFLEETOP 0x006138b0
void fn_0060ff40_map::fn_006138b0( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != _Nil; root = next )
	{
		fn_006138b0( _Right( next ) );
		next = _Left( next );
		_Freenode( root );
	}
}

// FUNCTION: STARFLEETOP 0x00613be0
fn_00613be0_entry* fn_00613be0_vector::fn_00613be0( const fn_00613be0_entry* first, const fn_00613be0_entry* last, fn_00613be0_entry* dest )
{
	for ( ; first != last; ++dest, ++first )
		new ( (void*)dest ) fn_00613be0_entry( *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00613c30
void fn_00613be0_vector::fn_00613c30( fn_00613be0_entry* first, unsigned int n, const fn_00613be0_entry& value )
{
	for ( ; 0 < n; --n, ++first )
		new ( (void*)first ) fn_00613be0_entry( value );
}

// HYPOTHESIS: the library's std::copy for CryptoPP::Integer.
// FUNCTION: STARFLEETOP 0x00613cc0
CryptoPP::Integer* fn_00613cc0( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest )
{
	for ( ; first != last; ++dest, ++first )
		*dest = *first;
	return dest;
}

// HYPOTHESIS: the library's std::copy for the 0x10-byte elements. The signature is the one the
// caller 0x00610000 declares, whose element type is not the real one.
// FUNCTION: STARFLEETOP 0x00613d00
unsigned short* fn_00613d00( unsigned short* first, unsigned short* last, unsigned short* dest )
{
	for ( ; first != last; dest += 8, first += 8 )
		*(fn_00613be0_entry*)dest = *(const fn_00613be0_entry*)first;
	return dest;
}

// HYPOTHESIS: the 0x10-byte element of 0x00612b50's vector: a string and a byte.
struct fn_00613d90_value
{
	fn_0060f640_str	m_00;
	char			m_0c;
};

// HYPOTHESIS: the library allocator construct() instantiation for that element.
// FUNCTION: STARFLEETOP 0x00613d90
void fn_00613d90( fn_00612b50_vector::entry* _P, fn_00612b50_vector::entry* _V )
{
	new ( (void*)_P ) fn_00613d90_value( *(const fn_00613d90_value*)_V );
}

// HYPOTHESIS: the library allocator construct() instantiation for the string class at 0x0060f640.
// FUNCTION: STARFLEETOP 0x00613e50
void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V )
{
	new ( (void*)_P ) fn_0060f640_str( _V );
}

// HYPOTHESIS: the library allocator construct() instantiation for the 0x10-byte elements.
// FUNCTION: STARFLEETOP 0x00613ea0
void fn_00613ea0( fn_00613be0_entry* _P, const fn_00613be0_entry& _V )
{
	new ( (void*)_P ) fn_00613be0_entry( _V );
}

// FUNCTION: STARFLEETOP 0x00613f20
fn_00613f80_Target::fn_00613f80_Target()
{
	m50 = false;
	memset( this, 0, sizeof( *this ) );
	m40 = 0;
	m44 = 0;
	m48 = 0;
	m4c = 0;
	m00 = 0x50;
}

// FUNCTION: STARFLEETOP 0x00613f50
fn_00613f80_Target::fn_00613f80_Target( void* pDesc )
{
	m50 = false;
	memset( this, 0, sizeof( *this ) );
	fn_00613f80( pDesc );
}

// FUNCTION: STARFLEETOP 0x00613f80
fn_00613f80_Target& fn_00613f80_Target::fn_00613f80( void* pDesc )
{
	const fn_00613f80_Target* other = (const fn_00613f80_Target *)pDesc;
	if ( this == other )
		return *this;
	if ( m50 )
	{
		if ( m30 )
		{
			delete m30;
			m30 = 0;
		}
		if ( m34 )
		{
			delete m34;
			m34 = 0;
		}
		m50 = false;
	}
	m00 = other->m00;
	m04 = other->m04;
	m08 = other->m08;
	m18 = other->m18;
	m28 = other->m28;
	m2c = other->m2c;
	m38 = other->m38;
	m3c = other->m3c;
	m40 = other->m40;
	m44 = other->m44;
	m48 = other->m48;
	m4c = other->m4c;
	if ( other->m30 )
	{
		m50 = true;
		unsigned short length = strlen( other->m30 );
		m30 = new char[length + 1];
		strcpy( m30, other->m30 );
	}
	if ( other->m34 )
	{
		m50 = true;
		unsigned short length = strlen( other->m34 );
		m34 = new char[length + 1];
		strcpy( m34, other->m34 );
	}
	return *this;
}
