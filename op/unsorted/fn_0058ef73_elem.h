// HYPOTHESIS: the tree's key type is not known; a stand-in element stands for it.
#if !defined( fn_0058ef73_elem_h )
#define fn_0058ef73_elem_h

#include <set>

#include "Common/Thread/Optex.h"

class fn_0058ef73_elem
{
public:
	int	m_0;
	bool operator<( const fn_0058ef73_elem & other ) const { return m_0 < other.m_0; }
};

typedef std::_Tree<fn_0058ef73_elem, fn_0058ef73_elem, std::set<fn_0058ef73_elem>::_Kfn, std::less<fn_0058ef73_elem>, std::allocator<fn_0058ef73_elem> > fn_0058ef73_tree;

// The single-element erase (0x0058f103) is in unsorted/fn_0058F000.cpp.
template<> fn_0058ef73_tree::iterator fn_0058ef73_tree::erase( iterator _P );

// HYPOTHESIS: a pointer and the tOptex that guards it, as in the SDK's tSingleAccessWrapper.
class fn_0058efc2_wrapper
{
public:
	~fn_0058efc2_wrapper();

	void *	m_0;
	tOptex	m_4;
};

// HYPOTHESIS: the node's value is destroyed by 0x0058efc2; the class it belongs to is unknown.
class fn_0058efc2_value
{
public:
	~fn_0058efc2_value();

	int					m_0;
	fn_0058efc2_wrapper	m_4;
};

// The subtree erase of the tree of unsorted/fn_0058E2B1.cpp.
// MATCH-ONLY: written as a specialization; inline here, so that every unit that calls it has the same copy.
// FUNCTION: STARFLEETOP 0x0058f36e
template<> inline void fn_0058ef73_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		( (fn_0058efc2_value*)&_Value( _X ) )->~fn_0058efc2_value();
		_Freenode( _X );
	}
}

// The tree's increment, which the range erase below calls out of line.
template<> void fn_0058ef73_tree::iterator::_Inc();

// MATCH-ONLY: the library member claimed at 0x0058f103, by a name of its own: named as the library's, VC6 would emit a second copy in each unit.
struct fn_0058f103_owner { fn_0058ef73_tree::iterator fn_0058f103( fn_0058ef73_tree::iterator _P ); };

// MATCH-ONLY: the library's range erase of the tree above, which its destructor calls; written
// as an inline specialization, so that every unit that emits it has the same copy.
// FUNCTION: STARFLEETOP 0x0058eff4
template<> inline fn_0058ef73_tree::iterator fn_0058ef73_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_0058f103_owner*)this )->fn_0058f103( _F++ );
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

#endif
