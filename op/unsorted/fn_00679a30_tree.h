//	fn_00679a30_tree.h: the tree whose destructor is STARFLEETOP 0x00679a30. Include it after the
//	declaration of fn_00684120_tree and its specializations.

#ifndef fn_00679a30_tree_h
#define fn_00679a30_tree_h 1

#include "unsorted/fn_00678aa0_Tree.h"

// HYPOTHESIS: the destructor of a library tree whose key and value types are not known. Its _Inc
// (0x00684840) and single erase (0x00684120) are folded with the map of request queues, so this is
// written on that map's tree. fn_00678aa0 is the tree's _Erase; the value's deleting destructor
// (0x006848e0) is folded with that map's pair.
class fn_00679a30_tree : public fn_00684120_tree
{
public:
	void	fn_00679a30();

	// MATCH-ONLY: the library's _Erase and range erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			( (fn_00678aa0_Tree *)this )->fn_00678aa0( (fn_00678aa0_Node *)_Right( next ) );
			next = _Left( next );
			_Destval( &_Value( root ) );
			operator delete( root );
		}
	}
	void	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
		}
	}
	// MATCH-ONLY: four more levels of inline calls, which put the value's deleting destructor past
	// VC6's inline depth, so that it is called as in the original and not expanded.
	void	eraseAll1()	{ eraseRange( begin(), end() ); }
	void	eraseAll2()	{ eraseAll1(); }
	void	eraseAll3()	{ eraseAll2(); }
	void	eraseAll4()	{ eraseAll3(); }
};

#endif	// fn_00679a30_tree_h
