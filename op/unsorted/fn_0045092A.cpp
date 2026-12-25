// Unit:      unsorted/fn_0045092A.cpp
// Functions: 0x0045092a to 0x00450d17, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <set>
#include <new>

#include "unsorted/fn_004832b3_elem.h"
#include "unsorted/tListIterator_004cf9b3.h"

#include "unsorted/fn_00450ae5_Object.h"
#include "unsorted/fn_004d1fcf_owner.h"
#include "unsorted/fn_0040a5f5_Object.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"

// HYPOTHESIS: field_2c is the ship's tShipSystems; its slot 57 returns the ship's 25 weapons.
// FUNCTION: STARFLEETOP 0x004509ac
void tShuttleBaySystem::fn_004509ac()
{
	fn_0040a5f5_Object* stores = (fn_0040a5f5_Object*)((tShipSystems*)field_2c)->vfunction79();
	if( stores && field_f4 > 0 )
	{
		stores->fn_0040a5f5( stores->field_0xf0 + field_f4 );
		vfunction123( vfunction104() + field_f4 );
		field_f4 = 0;
	}

	fn_004a9803_Object* marines = (fn_004a9803_Object*)((tShipSystems*)field_2c)->vfunction84();
	if( marines && field_104 > 0 )
	{
		marines->fn_00437a2f( vfunction127() * 4 + marines->fn_004380e2( 1 ), 1 );
		vfunction123( vfunction104() + field_104 );
		field_104 = 0;
	}

	tBaseWeapon** weapons = (tBaseWeapon**)((tShipSystems*)field_2c)->vfunction58();
	for( short i = 0; weapons && i < 25; i++ )
	{
		tDroneRack* rack = dynamic_cast<tDroneRack*>( weapons[i] );
		if( rack )
		{
			rack->field_480 += (long) ( ( rack->field_470 == 1 ? 3 : 6 ) * field_e8 );
			vfunction123( vfunction104() + field_e8 );
			field_e8 = 0;
			break;
		}
	}

	fn_0044f17d( 1 );
	fn_0044f222( 1 );
}

// FUNCTION: STARFLEETOP 0x00450ae5
int fn_00450ae5_Object::fn_00450ae5( int index )
{
	return m_138[index];
}

typedef std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> > fn_00450b29_Tree;

// The set's range erase, which the destructor 0x004832b3 calls.

// It is defined and claimed in unsorted/fn_004832b3_elem.h.

















void fn_emit_00450b29( fn_00450b29_Tree* tree ) { tree->erase( tree->begin(), tree->end() ); }	// MATCH-ONLY: never called; makes VC6 emit the range erase above

// HYPOTHESIS: a hand-written tree as fn_0053a6cc_map's, with a four-byte value (the node's flag is
// at +0x11); owner unknown. This copies another tree's nodes.
struct fn_00450b9d_tree
{
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		int	value;
		char	color;
		char	isnil;
	};

	void fn_00450b9d( const fn_00450b9d_tree& other );
	node* fn_00450c37( node* root, node* parent );
	static node* _Buynode( node* parent, char color )
	{
		node* s = (node*)operator new( sizeof( node ) );
		s->isnil = 0;
		s->parent = parent;
		s->color = color;
		return s;
	}

	static node* _Min( node* p ) { while( !p->left->isnil ) p = p->left; return p; }
	static node* _Max( node* p ) { while( !p->right->isnil ) p = p->right; return p; }
	node*& _Root() const { return m_head->parent; }
	node*& _Lmost() const { return m_head->left; }
	node*& _Rmost() const { return m_head->right; }

	int	m_00;
	node*	m_head;
	node*	m_nil;
	int	m_0c;
	int	m_size;
};

class tNotifiee;

typedef std::_Tree<tNotifiee*, tNotifiee*, std::set<tNotifiee*>::_Kfn, std::less<tNotifiee*>, std::allocator<tNotifiee*> > fn_00450af3_Tree;

// The set's assignment. The linker folded its range erase with the one at 0x00450b29, and its
// copy is the one at 0x00450b9d.
// MATCH-ONLY: a specialization, so that both calls take the names those two are claimed under.
// FUNCTION: STARFLEETOP 0x00450af3
template<> fn_00450af3_Tree& fn_00450af3_Tree::operator=( const fn_00450af3_Tree& _X )
{
	if( this != &_X )
	{
		fn_00450b29_Tree* tree = (fn_00450b29_Tree*)this;
		tree->erase( tree->begin(), tree->end() );
		key_compare = _X.key_compare;
		( (fn_00450b9d_tree*)this )->fn_00450b9d( (const fn_00450b9d_tree&)_X );
	}
	return (*this);
}

void fn_emit_00450af3( fn_00450af3_Tree* to, const fn_00450af3_Tree* from ) { *to = *from; }	// MATCH-ONLY: never called; makes VC6 emit the copy above

// FUNCTION: STARFLEETOP 0x00450b9d
void fn_00450b9d_tree::fn_00450b9d( const fn_00450b9d_tree& other )
{
	_Root() = fn_00450c37( other._Root(), m_head );
	m_size = other.m_size;
	if( _Root() != m_nil )
	{
		_Lmost() = _Min( _Root() );
		_Rmost() = _Max( _Root() );
	}
	else
	{
		_Lmost() = m_head, _Rmost() = m_head;
	}
}

// HYPOTHESIS: the element type is int; the list destructor 0x005d6a72 calls this range erase.
// FUNCTION: STARFLEETOP 0x00450bff
template<> std::list<int>::iterator std::list<int>::erase( iterator _F, iterator _L )
{
	while ( _F != _L )
		erase( _F++ );
	return ( _F );
}

template class std::list<int>;	// MATCH-ONLY: makes VC6 emit the range erase above out of line

// FUNCTION: STARFLEETOP 0x00450c37
fn_00450b9d_tree::node* fn_00450b9d_tree::fn_00450c37( node* root, node* parent )
{
	node* newroot = m_nil;
	if( !root->isnil )
	{
		node* s = _Buynode( parent, root->color );
		new( &s->value ) int( root->value );
		s->left = m_nil;
		s->right = m_nil;
		if( newroot == m_nil )
			newroot = s;
		s->left = fn_00450c37( root->left, s );
		s->right = fn_00450c37( root->right, s );
	}
	return newroot;
}

// The erase of a whole subtree of the set of fn_004832b3_elem, which its range erase calls.
// MATCH-ONLY: the library's body as a specialization, which the harness can claim.
// FUNCTION: STARFLEETOP 0x00450cb5
template<> void fn_00450b29_Tree::_Erase( _Nodeptr _X )
{
	for( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right(_Y) );
		_Y = _Left(_Y);
		_Destval( &_Value(_X) );
		_Freenode( _X );
	}
}

template void fn_00450b29_Tree::_Erase( _Nodeptr );	// MATCH-ONLY: makes VC6 emit the body above

// The library's tree iterator increment, on a tree whose end node is flagged at +0x11.
// MATCH-ONLY: the iterator under the library's member name, so that the increment is inlined with
// the node read through this.
struct fn_00450ce5_iterator
{
	fn_00450b9d_tree::node*	_Ptr;

	__forceinline void _Inc()
	{
		if( !_Ptr->right->isnil )
			_Ptr = fn_00450b9d_tree::_Min( _Ptr->right );
		else
		{
			fn_00450b9d_tree::node* _P;
			while( _Ptr == ( _P = _Ptr->parent )->right )
				_Ptr = _P;
			if( _Ptr->right != _P )
				_Ptr = _P;
		}
	}
};

// FUNCTION: STARFLEETOP 0x00450ce5
void tListIterator_004cf9b3::fn_00450ce5()
{
	((fn_00450ce5_iterator*)this)->_Inc();
}

// The library's operator+( const string&, const char* ), as the compiler's <string> has it.
// MATCH-ONLY: the header's body with a throw(). The original's compiler had compiled _Tidy before the
// operator below and knew that it cannot throw; here VC6 compiles it later.
template<> inline void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Tidy( bool _Built ) throw()
{
	if ( !_Built || _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

namespace std
{
// FUNCTION: STARFLEETOP 0x00450d17
template<> inline string __cdecl operator+(const string& _L, const char* _R)
{
	return ( string( _L ) += _R );
}

template string __cdecl operator+(const string&, const char*);	// MATCH-ONLY: makes VC6 emit the copy above
}
