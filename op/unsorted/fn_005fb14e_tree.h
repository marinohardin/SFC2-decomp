//	fn_005fb14e_tree.h: the tree of std::map<std::string, int> and the one-node erase it shares.
// Evidence:  shape (original file unknown)

#ifndef fn_005fb14e_tree_h
#define fn_005fb14e_tree_h 1

#include <map>
#include <string>

// HYPOTHESIS: the name of the tree's one-node erase, 0x0055dd78, which another tree shares: the
// comparison is a type of its own. The body is in unsorted/fn_0055DC6C.cpp.
struct fn_0055dd78_less : public std::less<std::string> {};
typedef std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int, fn_0055dd78_less>::_Kfn, fn_0055dd78_less, std::allocator<int> > fn_0055dd78_tree;
// MATCH-ONLY: keeps the units that only call that erase from emitting the library's.
extern template class std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int, fn_0055dd78_less>::_Kfn, fn_0055dd78_less, std::allocator<int> >;

// The game's out-of-line copy of the library's tree range erase, for the tree keyed by a string.
// HYPOTHESIS: the tree is the one of 0x005fb2cd; it calls 0x005fb377, that tree's _Erase.
// MATCH-ONLY: a specialization, since it names the one-node erase as its claim does; emitted by
// unsorted/fn_005FB000.cpp.
// FUNCTION: STARFLEETOP 0x005fb14e
template<> inline std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::iterator std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			// MATCH-ONLY: the cast names the one-node erase by the one symbol it has.
			((fn_0055dd78_tree*)this)->erase( *(fn_0055dd78_tree::iterator*)&( _F++ ) );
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

// MATCH-ONLY: the library's _Construct for this tree's value is defined in unsorted/fn_005FB000.cpp
// (0x005fba9d); declared here so that no unit emits the template's.
namespace std
{
void _Construct( std::pair<const std::string, int> *_P, const std::pair<const std::string, int>& _V );
}

#endif	// fn_005fb14e_tree_h
