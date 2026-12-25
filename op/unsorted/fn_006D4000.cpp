// Unit:      unsorted/fn_006D4000.cpp
// Functions: 0x006d4050 to 0x006d4ee0, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <set>

// HYPOTHESIS: the _Min of a tree, as 0x00672510: a node starts with its left pointer and has its
// nil flag at +0x15; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x006d4050
char **fn_006d4050(char **node)
{
	while (!(*node)[0x15])
		node = (char **)*node;
	return node;
}

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4 bytes) stands for it.
class fn_006d4160_elem
{
public:
	int	m_0;
	bool operator<( const fn_006d4160_elem & other ) const { return m_0 < other.m_0; }
};

typedef std::set<fn_006d4160_elem>::_Imp fn_006d4160_tree;

// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that the copy below
// expands it; the header's own is defined out of the class and stays a call.
template<> inline void fn_006d4160_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::_Distance over the iterators of a tree of 0x4-byte values.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006d4160
template<> void _Distance( set<fn_006d4160_elem>::iterator _F, set<fn_006d4160_elem>::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

#include "unsorted/fn_006dd420_tree.h"
extern template class std::_Tree< fn_006dbcb0_Value, fn_006dbcb0_Value, std::set< fn_006dbcb0_Value >::_Kfn, std::less< fn_006dbcb0_Value >, std::allocator< fn_006dbcb0_Value > >;	// MATCH-ONLY: emitted by unsorted/fn_006DD000.cpp
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006dd800_Tree.h"

// HYPOTHESIS: the value the call at 0x006de330 destroys; its class is not known.
struct fn_006de330_type
{
	void* fn_006de330( unsigned int flags );
};

// HYPOTHESIS: a library tree with the erase 0x006dd420; its _Erase is 0x006dd800.
class fn_006d4a00_tree : public fn_006dd420_tree
{
public:
	void	fn_006d4a00();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006dd800_Tree *)this)->fn_006dd800( (fn_006dd800_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006de330_type *)&_Value( root ))->fn_006de330( 0 );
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

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d4a00
void fn_006d4a00_tree::fn_006d4a00()
{
	destroy();
}
