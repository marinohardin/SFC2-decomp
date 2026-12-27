//	fn_007225c0_tree.h
//
//	The library tree whose destructor is 0x007225c0.
//
#if !defined( fn_007225c0_tree_h )
#define fn_007225c0_tree_h

#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"

// HYPOTHESIS: a library tree with the erase, _Erase and _Inc of the language tags' multimap.
class fn_007225c0_tree : public fn_00613c70_tree
{
public:
	void	fn_007225c0();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );	// calls the pair's deleting destructor (0x007225a0)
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
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The map of that tree. The SDK library match names 0x007225c0 as its destructor.
// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
typedef std::multimap< tLanguageTag::eType, tSmartPtr<tLanguageTag> > fn_007225c0_map;
template<> fn_007225c0_map::~multimap();

#endif
