//	fn_006780a0_map.h: the map tCastMgr holds, whose destructor is STARFLEETOP 0x006780a0.

#ifndef fn_006780a0_map_h
#define fn_006780a0_map_h

#include "unsorted/fn_0060fd00_tree.h"
#include "unsorted/fn_006786d0_Tree.h"

// HYPOTHESIS: the SDK library match names 0x006780a0 ~map of map<char, eMapObjectType>, as it does
// 0x0060fd00. Its _Erase, 0x006786d0, is a copy of its own, so the original's map differs in type;
// the key and value types are not recovered.
class fn_006780a0_map : public fn_0060fd00_tree<fn_006780a0_map>
{
public:
	void	fn_006780a0();
	void	eraseRight( _Nodeptr root ) { ( (fn_006786d0_Tree *)this )->fn_006786d0( (fn_006786d0_Node *)root ); }
	// MATCH-ONLY: eraseRange and destroy as ~tCastMgr (0x00677ec0) expands them: one level of
	// nesting deeper, where the first begin() is the shared copy (0x006dc5c0) as well.
	fn_006dc5c0_tree::iterator	eraseRangeInMember( iterator first, iterator last )
	{
		if ( size() == 0 || *(fn_006dc5c0_tree::iterator *)&first != ( (fn_006dc5c0_tree *)this )->begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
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
	void	destroyMember()
	{
		eraseRangeInMember( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

#endif // fn_006780a0_map_h
