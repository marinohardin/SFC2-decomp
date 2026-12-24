// Unit:      unsorted/fn_00679000.cpp
// Functions: 0x00679a30 to 0x00679a30, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "Tiger/tFSCookiePart.h"
#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include "unsorted/fn_00678aa0_Tree.h"

typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and does not expand them.
template<> void fn_00684120_tree::iterator::_Inc();
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P );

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

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x00679a30
void fn_00679a30_tree::fn_00679a30()
{
	eraseAll4();
	operator delete( _Head );
	_Head = 0, _Size = 0;
	operator delete( _Nil );
	_Nil = 0;
}
