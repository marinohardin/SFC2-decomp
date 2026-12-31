// Unit:      unsorted/fn_00682000.cpp
// Functions: 0x00682a40 to 0x00682ed0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_00680270_value.h"
#include "unsorted/MapObject.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/less_ps.h"

// tInterpreter's destructor is inline in unsorted/tInterpreter.h.

// HYPOTHESIS: a std::map tree's Erase(node), as at 0x006786d0: left at +0, right at +8, and the
// nil node at +8 of the tree.
struct fn_00682e90_Node
{
    fn_00682e90_Node* left;
    fn_00682e90_Node* parent;
    fn_00682e90_Node* right;
};

class fn_00682e90_Tree
{
public:
    int field_0;
    int field_4;
    fn_00682e90_Node* field_8;
    void fn_00682e90(fn_00682e90_Node* node);
    fn_00682e90_Node* Nil() { return field_8; }
};

extern std::map<char, long> g_00c692d8;

// MATCH-ONLY: the map type the executable's one copy of erase (0x00612e70) is named for; declared as
// a specialization, so that VC6 calls it and emits no copy of it.
typedef std::map<char, eMapObjectType>::_Imp fn_00682a40_base;
template<> fn_00682a40_base::iterator fn_00682a40_base::erase( iterator _P );

// MATCH-ONLY: the map's own _Erase (0x00682e90, claimed below as fn_00682e90), by the name that the
// map's destructor (unsorted/fn_00680000.cpp) calls it with; declared as a specialization, so that
// VC6 calls it and emits no copy of it.
typedef std::map<char, long>::_Imp fn_00682a40_named;
template<> void fn_00682a40_named::_Erase( _Nodeptr _X );
struct fn_00682a40_access : public fn_00682a40_named
{
	void	eraseRight( void *node ) { _Erase( (_Nodeptr)node ); }
};

// HYPOTHESIS: the tree of the variables' map at 0x00c692d8, whose _Erase is 0x00682e90; written on
// the tree its erase is folded with.
class fn_00682a40_tree : public fn_00682a40_base
{
public:
	// MATCH-ONLY: the iterator's ++, by the shared _Inc the original calls (0x00613c70).
	static iterator	next( iterator& it )
	{
		iterator old = it;
		( (fn_00613c70_tree::iterator&)it )._Inc();
		return old;
	}
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr y = root; y != _Nil; root = y )
		{
			( (fn_00682a40_access *)this )->eraseRight( _Right( y ) );
			y = _Left( y );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase.
	iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( next( first ) );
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
};

// The library's map around that tree.
// MATCH-ONLY: its calls to the tree are an inline level that VC6's choice of registers needs.
struct fn_00682a40_map
{
	typedef fn_00682a40_tree::iterator iterator;

	iterator	begin() { return m_tree.begin(); }
	iterator	end() { return m_tree.end(); }
	void	erase( iterator first, iterator last ) { m_tree.eraseRange( first, last ); }

	fn_00682a40_tree	m_tree;
};

// Deletes the script variables and empties their map.
// FUNCTION: STARFLEETOP 0x00682a40
void fn_00682a40()
{
	for ( fn_00682a40_map::iterator it = ( (fn_00682a40_map&)g_00c692d8 ).begin(); it != ( (fn_00682a40_map&)g_00c692d8 ).end();
		fn_00682a40_tree::next( it ) )
		delete (fn_00680270_value *)(*it).second;
	( (fn_00682a40_map&)g_00c692d8 ).erase( ( (fn_00682a40_map&)g_00c692d8 ).begin(), ( (fn_00682a40_map&)g_00c692d8 ).end() );
}

// FUNCTION: STARFLEETOP 0x00682b30
fn_00680270_value::~fn_00680270_value()
{
}

// The library's map constructor (<map>).
// FUNCTION: STARFLEETOP 0x00682b80
template<> std::map<char, long>::map( const std::less<char>& _Pred, const std::allocator<long>& _Al )
	: _Tr( _Pred, false, _Al )
{
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_emit_00682b80( void* place )
{
	new ( place ) std::map<char, long>( std::less<char>(), std::allocator<long>() );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00682bf0
void* tInterpreter::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tInterpreter::~tInterpreter();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// HYPOTHESIS: the lower_bound of a map keyed by const tString* and compared by less_ps; the
// mapped type is not shown.
typedef std::map<const tString*, void*, less_ps>::_Imp fn_00682e40_base;
class fn_00682e40_tree : public fn_00682e40_base
{
public:
    iterator fn_00682e40( const tString* const& key );
};

// FUNCTION: STARFLEETOP 0x00682e40
fn_00682e40_tree::iterator fn_00682e40_tree::fn_00682e40( const tString* const& key )
{
    return lower_bound( key );
}

// FUNCTION: STARFLEETOP 0x00682e90
void fn_00682e90_Tree::fn_00682e90(fn_00682e90_Node* node)
{
    for (fn_00682e90_Node* y = node; y != Nil(); node = y) {
        fn_00682e90(y->right);
        y = y->left;
        operator delete(node);
    }
}
