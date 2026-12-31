//	fn_0060fd00_tree.h: the map tree that the destructors at STARFLEETOP 0x0060fd00 and 0x006780a0 expand.

#ifndef fn_0060fd00_tree_h
#define fn_0060fd00_tree_h

#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"

// HYPOTHESIS: the SDK library match names 0x0060fd00 and the three after it ~map of
// map<char, eMapObjectType>. Each has an _Erase of its own, so the original's maps differ in type;
// the key and value types are not recovered, and the four are written on that one map's tree.
// tMap is the class derived from this one that names the map's own _Erase, as eraseRight.
typedef std::map<char, eMapObjectType>::_Imp fn_0060fd00_imp;
#ifndef fn_0060fd00_tree_ERASE_BODY	// MATCH-ONLY: VC6 emits no body for one declared first
template<> void fn_0060fd00_imp::_Erase( _Nodeptr _X );	// 0x00613280
#endif
#ifndef fn_0060fd00_tree_SINGLE_ERASE_BODY	// MATCH-ONLY: as above
template<> fn_0060fd00_imp::iterator fn_0060fd00_imp::erase( iterator where );	// 0x00612e70
#endif
// MATCH-ONLY: declared as a specialization; the copy is 0x00678710 (unsorted/fn_00678270.cpp).
template<> fn_0060fd00_imp::iterator fn_0060fd00_imp::iterator::operator++( int );
template<class tMap>
class fn_0060fd00_tree : public fn_0060fd00_imp
{
public:
	// MATCH-ONLY: __forceinline, for 0x0060f950, which expands four of these.
	__forceinline fn_0060fd00_tree() :fn_0060fd00_imp(std::less<char>(), false, std::allocator<eMapObjectType>() ) {}
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			( (tMap *)this )->eraseRight( _Right( next ) );
			next = _Left( next );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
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
	// MATCH-ONLY: the library's range erase with its own begin(), as 0x006128a0 and 0x00612950
	// expand it.
	iterator	eraseSpan( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
			return first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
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
};

#endif // fn_0060fd00_tree_h
