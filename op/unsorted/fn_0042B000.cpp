// Unit:      unsorted/fn_0042B000.cpp
// Functions: 0x0042b004 to 0x0042bde8, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>
#include "unsorted/tServCharacter.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tObject_0042ade3.h"
#include "unsorted/fn_0042c4ac_map.h"

#include "unsorted/fn_0042b270_tree.h"
// The tree is in unsorted/fn_0042b270_tree.h; empty lines keep the line numbers.


























#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0042bd35_Tree.h"

// HYPOTHESIS: the map's index operator, the library's shape; the tree behind the map is seen as
// fn_0042bd35_Tree for its insert.
// FUNCTION: STARFLEETOP 0x0042b004
tHexPoint& fn_0042b004_map::operator[]( const key_type& key )
{
	typedef std::pair< const key_type, tHexPoint > value_type;
	fn_0042bd35_Tree::tPairib result = ((fn_0042bd35_Tree*)this)->fn_0042bd35(
		(const fn_0042bd35_Tree::tValue&)value_type( key, tHexPoint() ) );
	return *(tHexPoint*)((char*)result.first.m_node + 0x14);
}

// HYPOTHESIS: that tree's destructor body, as 0x0042ade3.
// FUNCTION: STARFLEETOP 0x0042b077
void fn_0042b270_tree::fn_0042b077()
{
	fn_0042b270( begin(), end() );
	operator delete( mHead );
	mHead = 0;
	mSize = 0;
	operator delete( mNil );
	mNil = 0;
}

// MATCH-ONLY: the library's destructor of the vector of tHexPoint, written out as the one at
// 0x0042784e is, so that it has source lines here. tHexPoint.h declares it.
// FUNCTION: STARFLEETOP 0x0042b0af
template<>
std::vector< tHexPoint >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042b0af_use( std::vector< tHexPoint >* v ) { delete v; }

#include "unsorted/fn_0042c10c_Vector.h"

// The library's vector::push_back of tHexPoint; its insert is claimed on fn_0042c10c_Vector.
// MATCH-ONLY: written as an inline specialization, as for 0x0042b396.
// FUNCTION: STARFLEETOP 0x0042b0e4
template<> inline void std::vector< tHexPoint >::push_back( const tHexPoint& _X )
{
	((fn_0042c10c_Vector*)this)->fn_0042c10c( end(), 1, _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042b0e4_use( std::vector< tHexPoint >* v, const tHexPoint& value )
{
	void (std::vector< tHexPoint >::*push)( const tHexPoint& ) = &std::vector< tHexPoint >::push_back;
	(v->*push)( value );
}

#include "unsorted/fn_0042c4e6_Tree.h"

// HYPOTHESIS: the value is eight bytes of key and then a tHexPoint, which this destroys.
// FUNCTION: STARFLEETOP 0x0042b0f5
void fn_0042c053_Value::fn_0042b0f5()
{
	((tHexPoint*)(m00_data + 8))->tHexPoint::~tHexPoint();
}

#include "unsorted/fn_0042b0fd_owner.h"

// HYPOTHESIS: the library's vector range erase for tIDs, as for 0x0053fa94.
// FUNCTION: STARFLEETOP 0x0042b0fd
nDatabase::tID *fn_0042b0fd_owner::fn_0042b0fd( nDatabase::tID *a, nDatabase::tID *b )
{
	nDatabase::tID *s = std::copy( b, m_08, a );
	_Destroy( s, m_08 );
	m_08 = s;
	return a;
}

// FUNCTION: STARFLEETOP 0x0042b15f
tObject_0042ade3::iterator tObject_0042ade3::fn_0042b15f( iterator first, iterator last )
{
	if ( m_10 != 0 && first.m_00 == *m_04 && last.m_00 == m_04 )
	{
		fn_0042ba7f( m_04[1] );
		m_04[1] = m_08;
		m_10 = 0;
		*m_04 = m_04;
		m_04[2] = m_04;
		first = iterator( *m_04 );
	}
	else
	{
		while ( first.m_00 != last.m_00 )
		{
			iterator it = first;
			first.fn_0042c66d();
			fn_0042b81f( it );
		}
	}
	return first;
}

// HYPOTHESIS: the library's tree find for the map from a pair of ints to a flag.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042b1d3
template<> std::map< std::pair< int, int >, bool >::_Imp::iterator std::map< std::pair< int, int >, bool >::_Imp::find( const key_type& _Kv )
{
	iterator _P = lower_bound( _Kv );
	return (_P == end() || key_compare( _Kv, _Key( _P._Mynode() ) ) ? end() : _P);
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042b1d3_use( std::map< std::pair< int, int >, bool >& m, const std::pair< int, int >& k )
{
	m.find( k );
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042b219
template<> std::vector< tServCharacter::tShipCache >::iterator std::vector< tServCharacter::tShipCache >::erase( iterator first, iterator last )
{
	tServCharacter::tShipCache *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042b219_use( std::vector< tServCharacter::tShipCache >& v )
{
	tServCharacter::tShipCache* (std::vector< tServCharacter::tShipCache >::*range_erase)( tServCharacter::tShipCache*, tServCharacter::tShipCache* ) = &std::vector< tServCharacter::tShipCache >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// FUNCTION: STARFLEETOP 0x0042b270
fn_0042b270_tree::iterator fn_0042b270_tree::fn_0042b270( iterator first, iterator last )
{
	if ( mSize != 0 && first._Mynode() == (void*) mHead->left && last._Mynode() == (void*) mHead )
	{
		fn_0042c0d4( mHead->parent );
		mHead->parent = mNil;
		mSize = 0;
		mHead->left = mHead;
		mHead->right = mHead;
		first = *(iterator*) &mHead->left;
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first._Inc();
			fn_0042bde8( it );
		}
	}
	return first;
}

// HYPOTHESIS: the node of that map's tree; 0x1c bytes of value, then the colour and nil flags.
struct fn_0042b004_map::node
{
	node* left;
	node* parent;
	node* right;
	int mValue[7];
	bool color;
	bool isnil;
};

#include "unsorted/fn_0042c053_Tree.h"

inline fn_0042b004_map::node* fn_0042b004_map::_Min( node* p ) { while( !p->left->isnil ) p = p->left; return p; }
inline fn_0042b004_map::node* fn_0042b004_map::_Max( node* p ) { while( !p->right->isnil ) p = p->right; return p; }
inline fn_0042b004_map::node*& fn_0042b004_map::_Root() const { return m_head->parent; }
inline fn_0042b004_map::node*& fn_0042b004_map::_Lmost() const { return m_head->left; }
inline fn_0042b004_map::node*& fn_0042b004_map::_Rmost() const { return m_head->right; }

// HYPOTHESIS: the copy of another tree's nodes, as 0x0053a981.
// FUNCTION: STARFLEETOP 0x0042b2e4
void fn_0042b004_map::fn_0042b2e4( const fn_0042b004_map& other )
{
	// MATCH-ONLY: the subtree copy is claimed on fn_0042c053_Tree.
	_Root() = (node*)((fn_0042c053_Tree*)this)->fn_0042c053(
		(fn_0042c053_Node*)other._Root(), (fn_0042c053_Node*)m_head );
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

// The tree's initialisation, as 0x0042511e.
// FUNCTION: STARFLEETOP 0x0042b346
void fn_0042b004_map::fn_0042b346()
{
	node* n = (node*)operator new(sizeof(node));
	n->parent = 0;
	n->color = 1;
	n->isnil = 0;
	m_nil = n;
	m_nil->isnil = 1;
	m_nil->left = 0;
	m_nil->right = 0;
	node* sentinel = m_nil;
	node* h = (node*)operator new(sizeof(node));
	h->parent = sentinel;
	h->color = 0;
	h->isnil = 0;
	m_head = h;
	h->left = h;
	m_head->right = m_head;
	m_size = 0;
}

// The library's vector::insert( iterator, size_type, const T& ) for bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as the
// library's template is, so that a linker takes it beside the copies other units emit.
// FUNCTION: STARFLEETOP 0x0042b396
template<> inline void std::vector< unsigned char >::insert( iterator _P, size_type _M, const unsigned char& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042b396_use( std::vector< unsigned char >* v, const unsigned char& value )
{
	void (std::vector< unsigned char >::*insert)( unsigned char*, unsigned int, const unsigned char& ) = &std::vector< unsigned char >::insert;
	(v->*insert)( v->end(), 1, value );
}

#include "Common/Database/DatabaseID.h"

// MATCH-ONLY: declared only, so that the library's _Construct stays a call (0x0042c986).
namespace std { template<> void _Construct( nDatabase::tID* _P, const nDatabase::tID& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for database IDs.
// MATCH-ONLY: written as an inline specialization, as for 0x0042b396.
// FUNCTION: STARFLEETOP 0x0042b50c
template<> inline void std::vector< nDatabase::tID >::insert( iterator _P, size_type _M, const nDatabase::tID& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042b50c_use( std::vector< nDatabase::tID >* v, const nDatabase::tID& value )
{
	void (std::vector< nDatabase::tID >::*insert)( nDatabase::tID*, unsigned int, const nDatabase::tID& ) = &std::vector< nDatabase::tID >::insert;
	(v->*insert)( v->end(), 1, value );
}

// HYPOTHESIS: a map insert of the same shape as 0x005ea14b, keyed on std::pair<int, int>; the tree
// keeps its head at +4, a nil node at +8 and a multi flag at +0xc, which is not this compiler's
// std::map, so it is written as its own class. The callees are the tree's other members,
// in unsorted/fn_0042c360_Tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0042c360_Tree.h"















class fn_0042b76c_Tree
{
public:
	struct tValue
	{
		std::pair<int, int> first;
		char m_08[4];
	};
	struct tNode
	{
		tNode* m_left;
		tNode* m_parent;
		tNode* m_right;
		tValue m_value;
	};
	struct iterator
	{
		iterator() {}
		iterator(tNode* node) : m_node(node) {}
		tNode* m_node;
	};
	struct tPairib
	{
		tPairib(const iterator& f, bool s) : first(f), second(s) {}
		iterator first;
		bool second;
	};

	tPairib fn_0042b76c(const tValue& v);
	// MATCH-ONLY: calls the callee under its own class and types.
	iterator Insert(tNode* x, tNode* y, const tValue& v)
	{
		return iterator((tNode*)((fn_0042c360_Tree*)this)->fn_0042c360((fn_0042c360_Node*)x,
			(fn_0042c360_Node*)y, (const fn_0042c360_Value&)v).m00_node);
	}

	int m_00;
	tNode* m_head;
	tNode* m_nil;
	bool m_multi;
};

// FUNCTION: STARFLEETOP 0x0042b76c
fn_0042b76c_Tree::tPairib fn_0042b76c_Tree::fn_0042b76c(const tValue& v)
{
	tNode* x = m_head->m_parent;
	tNode* y = m_head;
	bool ans = true;
	while (x != m_nil)
	{
		y = x;
		ans = v.first < x->m_value.first;
		x = ans ? x->m_left : x->m_right;
	}
	if (m_multi)
		return tPairib(Insert(x, y, v), true);
	iterator p(y);
	if (!ans)
		;
	else if (p.m_node == m_head->m_left)
		return tPairib(Insert(x, y, v), true);
	else
		((fn_0042c632_Iterator&)p).fn_0042c632();
	if (p.m_node->m_value.first < v.first)
		return tPairib(Insert(x, y, v), true);
	return tPairib(p, false);
}

// HYPOTHESIS: the links of the tree's nodes; the nil node is at +8.
struct fn_0042ba7f_node
{
	fn_0042ba7f_node* left;
	fn_0042ba7f_node* parent;
	fn_0042ba7f_node* right;
};

#include "unsorted/fn_0055dd78_erase.h"

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78; the value needs no destroying.
// FUNCTION: STARFLEETOP 0x0042b81f
tObject_0042ade3::iterator tObject_0042ade3::fn_0042b81f( iterator it )
{
	FN_0055DD78_ERASE_BODY( fn_0042ba7f_node, it, m_00, ( (fn_0042ba7f_node*) m_04 ), m_08, m_10, 0x18, (void) 0 )
}

// FUNCTION: STARFLEETOP 0x0042ba7f
void tObject_0042ade3::fn_0042ba7f( void *node )
{
	for ( fn_0042ba7f_node* y = (fn_0042ba7f_node*) node; node != m_08; node = y )
	{
		fn_0042ba7f( y->right );
		y = y->left;
		operator delete( node );
	}
}

// HYPOTHESIS: tObject_0042ade3 seen as the tree it is, with a 0x1c-byte node.
struct fn_0042baaf_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
		int mValue[3];
		bool color;
		bool isnil;
	};

	char fPad[4];
	node* fHead;
	node* fNil;
	bool fMulti;
	unsigned int fSize;
};

// The tree's initialisation, as 0x0042511e.
// FUNCTION: STARFLEETOP 0x0042baaf
void tObject_0042ade3::fn_0042baaf()
{
	typedef fn_0042baaf_tree::node node;
	fn_0042baaf_tree* t = (fn_0042baaf_tree*)this;
	node* n = (node*)operator new(sizeof(node));
	n->parent = 0;
	n->color = 1;
	n->isnil = 0;
	t->fNil = n;
	t->fNil->isnil = 1;
	t->fNil->left = 0;
	t->fNil->right = 0;
	node* sentinel = t->fNil;
	node* h = (node*)operator new(sizeof(node));
	h->parent = sentinel;
	h->color = 0;
	h->isnil = 0;
	t->fHead = h;
	h->left = h;
	t->fHead->right = t->fHead;
	t->fSize = 0;
}



// The element's construction is claimed at 0x0042c91b.
namespace std
{
template<> void _Construct( tServCharacter::tShipCache* _P, const tServCharacter::tShipCache& _V );
}

// HYPOTHESIS: an STL vector (an allocator byte, then first, last and end).
struct fn_0042baff_vector
{
	char m00;
	tServCharacter::tShipCache *_First;
	tServCharacter::tShipCache *_Last;
	tServCharacter::tShipCache *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(tServCharacter::tShipCache *_F, tServCharacter::tShipCache *_L)
		{for (; _F != _L; ++_F)
			_F->~tShipCache(); }
	tServCharacter::tShipCache *_Ucopy(const tServCharacter::tShipCache *_F, const tServCharacter::tShipCache *_L,
		tServCharacter::tShipCache *_P)
		{for (; _F != _L; ++_P, ++_F)
			std::_Construct(_P, *_F);
		return (_P); }
	void _Ufill(tServCharacter::tShipCache *_F, unsigned int _N, const tServCharacter::tShipCache &_X)
		{for (; 0 < _N; --_N, ++_F)
			std::_Construct(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	tServCharacter::tShipCache *_Allocate(int _N, tServCharacter::tShipCache *)
		{if (_N < 0)
			_N = 0;
		return ((tServCharacter::tShipCache *)operator new((unsigned int)_N * sizeof (tServCharacter::tShipCache))); }
	void _Fill(tServCharacter::tShipCache *_F, tServCharacter::tShipCache *_L, const tServCharacter::tShipCache &_X)
		{for (; _F != _L; ++_F)
			_F->operator=(_X); }
	tServCharacter::tShipCache *_Copy_backward(tServCharacter::tShipCache *_F, tServCharacter::tShipCache *_L,
		tServCharacter::tShipCache *_X)
		{while (_F != _L)
			(--_X)->operator=(*--_L);
		return (_X); }
	void fn_0042baff(tServCharacter::tShipCache *_P, unsigned int _M, const tServCharacter::tShipCache &_X);
};

// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x0042baff
void fn_0042baff_vector::fn_0042baff(tServCharacter::tShipCache *_P, unsigned int _M, const tServCharacter::tShipCache &_X)
{
	if ((unsigned int)(_End - _Last) < _M)
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		tServCharacter::tShipCache *_S = _Allocate(_N, (tServCharacter::tShipCache *)0);
		tServCharacter::tShipCache *_Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		operator delete(_First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S; }
	else if ((unsigned int)(_Last - _P) < _M)
		{_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		_Fill(_P, _Last, _X);
		_Last += _M; }
	else if (0 < _M)
		{_Ucopy(_Last - _M, _Last, _Last);
		_Copy_backward(_P, _Last - _M, _Last);
		_Fill(_P, _P + _M, _X);
		_Last += _M; }
}

// HYPOTHESIS: a map insert of the same shape as 0x005ea14b, keyed on std::pair<int, int>; the tree
// keeps its head at +4, a nil node at +8 and a multi flag at +0xc, which is not this compiler's
// std::map, so it is written as its own class. The callees are the tree's other members,
// in unsorted/fn_0042c4e6_Tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0042c4e6_Tree.h"















// The class is in unsorted/fn_0042bd35_Tree.h.

// FUNCTION: STARFLEETOP 0x0042bd35
fn_0042bd35_Tree::tPairib fn_0042bd35_Tree::fn_0042bd35(const tValue& v)
{
	tNode* x = m_head->m_parent;
	tNode* y = m_head;
	bool ans = true;
	while (x != m_nil)
	{
		y = x;
		ans = v.first < x->m_value.first;
		x = ans ? x->m_left : x->m_right;
	}
	if (m_multi)
		return tPairib(Insert(x, y, v), true);
	iterator p(y);
	if (!ans)
		;
	else if (p.m_node == m_head->m_left)
		return tPairib(Insert(x, y, v), true);
	else
		((fn_0042c69f_Iterator&)p).fn_0042c69f();
	if (p.m_node->m_value.first < v.first)
		return tPairib(Insert(x, y, v), true);
	return tPairib(p, false);
}

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78.
// FUNCTION: STARFLEETOP 0x0042bde8
fn_0042b270_tree::iterator fn_0042b270_tree::fn_0042bde8( iterator it )
{
	FN_0055DD78_ERASE_BODY( node, it, _Mynode(), mHead, mNil, mSize, 0x28,
		( (fn_0042c053_Value*)( (char*)y + 0xc ) )->fn_0042b0f5() )
}
