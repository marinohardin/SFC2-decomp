// Unit:      unsorted/fn_00613000.cpp
// Functions: 0x00613240 to 0x00613f80, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006137d0_Tree.h"
#include <map>
#include <new>
#include "unsorted/Integer.h"
#include "unsorted/fn_00613850_tree.h"

















// HYPOTHESIS: a map's lower_bound, keyed by an unsigned 32-bit value; the map's types are not known.
class fn_00613240_tree : public std::map<unsigned long, long>::_Imp
{
public:
	iterator	fn_00613240( const unsigned long& key );
};

// HYPOTHESIS: the 0x10-byte element of the vector helpers and the copy below; its type is not known.
struct fn_00613be0_entry
{
	long	m_pad[4];
};

// HYPOTHESIS: the library vector's _Ucopy and _Ufill for those elements.
struct fn_00613be0_vector
{
	fn_00613be0_entry*	fn_00613be0( const fn_00613be0_entry* first, const fn_00613be0_entry* last, fn_00613be0_entry* dest );
	void	fn_00613c30( fn_00613be0_entry* first, unsigned int n, const fn_00613be0_entry& value );
};

// FUNCTION: STARFLEETOP 0x00613240
fn_00613240_tree::iterator fn_00613240_tree::fn_00613240( const unsigned long& key )
{
	return lower_bound( key );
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

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the library allocator construct() instantiation for the string class at 0x0060f640.
// FUNCTION: STARFLEETOP 0x00613e50
void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V )
{
	new ( (void*)_P ) fn_0060f640_str( _V );
}
