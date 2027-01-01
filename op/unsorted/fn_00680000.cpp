// Unit:      unsorted/fn_00680000.cpp
// Functions: 0x00680100 to 0x00680130, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE_NODES	// MATCH-ONLY: the map's _Erase is 0x00682e90, claimed in unsorted/fn_00682000.cpp
#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: and its single-element erase the shared copy (0x00612e70), never emitted here
#include "unsorted/MapObject.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00682e90_Tree.h"
#include "unsorted/g_00c692d8_Owner.h"

// MATCH-ONLY: the constructor is 0x00682b80, claimed in unsorted/fn_00682000.cpp.
template<> std::map<char, long>::map( const std::less<char>& _Pred, const std::allocator<long>& _Al );

// MATCH-ONLY: the map type the executable's one copy of erase (0x00612e70) is named for; declared as
// a specialization, so that VC6 calls it and emits no copy of it.
typedef std::map<char, eMapObjectType>::_Imp fn_00680130_base;
template<> fn_00680130_base::iterator fn_00680130_base::erase( iterator _P );

// MATCH-ONLY: the library's _Erase, range erase and ~_Tree, by the copies of erase, begin
// (0x006dc5c0), _Inc (0x00613c70) and _Erase that the original calls.
class fn_00680130_tree : public fn_00680130_base
{
public:
	static iterator	next( iterator& it )
	{
		iterator old = it;
		( (fn_00613c70_tree::iterator&)it )._Inc();
		return old;
	}
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr y = root; y != _Nil; root = y )
		{
			( (fn_00682e90_Tree *)this )->fn_00682e90( (fn_00682e90_Node *)_Right( y ) );
			y = _Left( y );
			_Freenode( root );
		}
	}
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( next( first ) );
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
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};
typedef std::map<char, long>::_Imp fn_00680130_named;
template<> inline fn_00680130_named::~_Tree()
{
	( (fn_00680130_tree *)this )->destroy();
}

// The atexit destructor is 0x00680130, 31 bytes that end in a jump to the map's own destructor at
// 0x00680150. The function list joins the two in one row, so neither can be claimed yet.
// FUNCTION: STARFLEETOP 0x00680120
// FUNCTION: STARFLEETOP 0x00680100
std::map<char, long> g_00c692d8_Owner::g_00c692d8;
