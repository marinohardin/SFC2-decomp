//	fn_0052a30b_elem.h: a set key stand-in of unsorted/fn_0052A000.cpp.

#ifndef fn_0052a30b_elem_h
#define fn_0052a30b_elem_h 1

#include <set>

// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it (0x0052a64a is its range erase).
class fn_0052a30b_elem
{
public:
	int	m_0;
	bool operator<( const fn_0052a30b_elem & other ) const { return m_0 < other.m_0; }
};

// HYPOTHESIS: the node's value, at +0xc, is destroyed as an nChat::tChannelSeed (unsorted/nChat__tChannelSeed.h).
struct fn_0052aa9b_node
{
	fn_0052aa9b_node*	left;
	fn_0052aa9b_node*	parent;
	fn_0052aa9b_node*	right;
};

#include "unsorted/fn_0052aa9b_value.h"

// The subtree erase of that set, inline here so that every unit that calls it has the same copy.
// FUNCTION: STARFLEETOP 0x0052aa9b
template<> inline void std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::_Erase( _Nodeptr _X )
{
	// MATCH-ONLY: the argument's own slot is the node pointer, as in the library's loop.
	fn_0052aa9b_node*& node = (fn_0052aa9b_node*&)_X;
	fn_0052aa9b_node* next = node;
	if( node != (fn_0052aa9b_node*)_Nil )
	{
		do
		{
			_Erase( (_Nodeptr)next->right );
			next = next->left;
			((fn_0052aa9b_value*)( node + 1 ))->~fn_0052aa9b_value();
			::operator delete( node );
			node = next;
		} while( next != (fn_0052aa9b_node*)_Nil );
	}
}

// The single-element erase of that set is claimed in unsorted/fn_0060B7F4.cpp.
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::iterator std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::erase( iterator _P );

// MATCH-ONLY: the library member claimed at 0x0060ba35, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_0060ba35_owner { std::set<fn_0052a30b_elem>::iterator fn_0060ba35( std::set<fn_0052a30b_elem>::iterator _P ); };
// The game's out-of-line copy of the library's tree range erase, inline as above.
// FUNCTION: STARFLEETOP 0x0052a64a
template<> inline std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::iterator std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_0060ba35_owner*)this )->fn_0060ba35( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

#endif
