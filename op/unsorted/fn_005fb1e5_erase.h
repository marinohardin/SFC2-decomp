//	fn_005fb1e5_erase.h: the library's range erase of std::map<int, int> (0x005fb1e5).

#ifndef fn_005fb1e5_erase_h
#define fn_005fb1e5_erase_h 1

#include <map>

// MATCH-ONLY: the library member claimed at 0x0060ac82, by a name of its own: named as the library's, VC6 would emit a second copy here.
typedef std::map<int, int>::_Imp fn_005fb1e5_tree;
struct fn_0060ac82_owner { fn_005fb1e5_tree::iterator fn_0060ac82( fn_005fb1e5_tree::iterator _P ); };

// MATCH-ONLY: written as a specialization, as the unit that claims it (unsorted/fn_005FB000.cpp)
// writes it, so that the copy the including unit compiles is the same.
template<> inline std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::iterator std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_0060ac82_owner*)this )->fn_0060ac82( _F++ );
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

#endif	// fn_005fb1e5_erase_h
