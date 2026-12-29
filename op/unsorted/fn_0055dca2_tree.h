//	fn_0055dca2_tree.h: the tree of std::map<unsigned long, unsigned long>, the two members of it
//	the exe has out of line.
// Evidence:  shape (original file unknown)

#ifndef fn_0055dca2_tree_h
#define fn_0055dca2_tree_h 1

#include <map>

#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_0055e064_tree.h"

typedef std::map<unsigned long, unsigned long>::_Imp fn_0055dca2_tree;
template<> fn_0055dd78_tree::iterator fn_0055dd78_tree::erase( iterator _P );

// HYPOTHESIS: the library's range erase of the tree of a map of two 4-byte types; 0x0055e064 is its _Erase.
// MATCH-ONLY: written as a specialization that unsorted/fn_0055DC6C.cpp emits.
// FUNCTION: STARFLEETOP 0x0055dca2
template<> inline fn_0055dca2_tree::iterator fn_0055dca2_tree::erase( iterator _F, iterator _L )
{
	// MATCH-ONLY: the size sits at +0x10 and the nil node at +0x8 in the original's library.
	if ( *(size_type*)( (char*)this + 0x10 ) == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			// MATCH-ONLY: the one-node erase is the body claimed at 0x0055dd78.
			((fn_0055dd78_tree*)this)->erase( *(fn_0055dd78_tree::iterator*)&( _F++ ) );
		return ( _F );
	}
	else
	{
		((fn_0055e064_tree*)this)->fn_0055e064( (fn_0055e064_node*)_Root() );
		_Root() = *(_Nodeptr*)( (char*)this + 8 ), *(size_type*)( (char*)this + 0x10 ) = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// The game's out-of-line copy of the library's tree destructor.
// HYPOTHESIS: the key and value are two 4-byte types; the body does not show them, and the
// destructors of the int and long maps are bound to other addresses.
// MATCH-ONLY: written as a specialization that unsorted/nChat__tServerInfo_005C89BE.cpp emits.
// FUNCTION: STARFLEETOP 0x005c8a22
template<> inline std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	// MATCH-ONLY: the original's library kept a per-instance nil node at +0x8 and the size at
	// +0x10; the toolchain's xtree has neither there.
	_Head = 0, *(size_type*)( (char*)this + 0x10 ) = 0;
	_Freenode( *(_Nodeptr*)( (char*)this + 8 ) );
	*(_Nodeptr*)( (char*)this + 8 ) = 0;
}

#endif
