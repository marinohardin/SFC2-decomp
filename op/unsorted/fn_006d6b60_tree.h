//	fn_006d6b60_tree.h: the tree whose destructor (STARFLEETOP 0x006d6b60) and single-element erase
//	(STARFLEETOP 0x006dcfd0) sit in two units.

#ifndef fn_006d6b60_tree_h
#define fn_006d6b60_tree_h 1

#include <map>

#include "unsorted/MapObject.h"
// MATCH-ONLY: the unit of the erase leaves the destructor's helpers out: it needs none of them, and
// <vector>, which their header brings in, does not compile beside that unit's string.
#ifndef FN_006D6B60_TREE_NO_DESTROY
#include "unsorted/fn_006dc5c0_tree.h"
#endif

// HYPOTHESIS: the SDK library match names 0x006d6b60 ~map of map<char, eMapObjectType>. Its erase
// and _Erase are copies of their own, so the original's map differs in type; the key and value
// types are not recovered, and it is written on that map's tree.
class fn_006d6b60_tree : public std::map<char, eMapObjectType>::_Imp
{
public:
	void		fn_006d6b60();
	iterator	fn_006dcfd0( iterator where );
	void		fn_006dd3e0( _Nodeptr root );

#ifndef FN_006D6B60_TREE_NO_DESTROY
	// MATCH-ONLY: the library's _Erase, which the original expanded here, on fn_006dd3e0.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			fn_006dd3e0( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, on fn_006dcfd0; it ends in the begin() the original
	// shares between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				fn_006dcfd0( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree, inline as in the original's ~map: one level of nesting
	// less and VC6 expands the last begin().
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
#endif
};

#endif	// fn_006d6b60_tree_h
