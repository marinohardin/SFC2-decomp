// Unit:      unsorted/fn_005E9000.cpp
// Functions: 0x005e9002 to 0x005e9f16, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/fn_005e907e_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005E9000_stdexcept.h"
#include "unsorted/fn_005e907e_owner.h"









inline int fn_005e907e_owner::body_005e907e(int a1)
{
	return fn_005e9f16(m_8, 1, a1);
}

#include "unsorted/tMetaClientMapPanel.h"

#include <new>
#include <vector>
#include "unsorted/fn_005eaa12_elem.h"

// Defined in unsorted/fn_005EA000.cpp (0x005eaa12).
namespace std { template<> void _Construct( fn_005eaa12_elem* _P, const fn_005eaa12_elem& _V ); }

// Defined at its address below (0x005e9f16); push_back and the one-element insert call it.
template<> void std::vector< fn_005eaa12_elem >::insert( iterator _P, size_type _M, const fn_005eaa12_elem& _X );

// MATCH-ONLY: gives the two callers the library's name for 0x005e9f16; neither uses the result.
inline int fn_005e907e_owner::fn_005e9f16( int a1, int a2, int a3 )
{
	((std::vector< fn_005eaa12_elem >*)this)->insert( (fn_005eaa12_elem*)a1, (unsigned int)a2, *(const fn_005eaa12_elem*)a3 );
	return 0;
}

#include "unsorted/fn_005e9002_owner.h"

// The out-of-line insert at 0x005e9ce1 is defined below.
template<> void std::vector< tMetaMapNormalHex >::insert( iterator _P, size_type _M, const tMetaMapNormalHex& _X );

// MATCH-ONLY: this unit claims the insert on the library vector.
// FUNCTION: STARFLEETOP 0x005e9002
void fn_005e9002_owner::fn_005e9002( const tMetaMapNormalHex& value )
{
	std::vector< tMetaMapNormalHex > *v = (std::vector< tMetaMapNormalHex > *)this;
	v->insert( v->end(), 1, value );
}

// HYPOTHESIS: the library's vector copy constructor for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e9013
template<> std::vector< fn_005eaa12_elem >::vector( const std::vector< fn_005eaa12_elem >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_005e9013_use( void* p, const std::vector< fn_005eaa12_elem >& other )
{
	new ( p ) std::vector< fn_005eaa12_elem >( other );
}

// FUNCTION: STARFLEETOP 0x005e907e
void fn_005e907e_object::fn_005e907e( long arg )
{
	((fn_005e907e_owner *)this)->body_005e907e(arg);
}

#include <vector>
#include "unsorted/fn_005e92ef_erase.h"
#include "unsorted/fn_005e4942_owner.h"

// MATCH-ONLY: the library's copy(), copy_backward() and _Destroy(), calling the element's assignment
// and destructor by the names their addresses have.
inline fn_005eaa12_elem* fn_005e908f_copy( const fn_005eaa12_elem* _F, const fn_005eaa12_elem* _L, fn_005eaa12_elem* _X )
{
	for ( ; _F != _L; ++_X, ++_F )
		((fn_005e4942_owner*)_X)->fn_005e4942( (const fn_005e4942_owner*)_F );
	return _X;
}

inline fn_005eaa12_elem* fn_005e908f_copy_backward( fn_005eaa12_elem* _F, fn_005eaa12_elem* _L, fn_005eaa12_elem* _X )
{
	while ( _F != _L )
		((fn_005e4942_owner*)--_X)->fn_005e4942( (const fn_005e4942_owner*)--_L );
	return _X;
}

inline void fn_005e908f_destroy( fn_005eaa12_elem* _F, fn_005eaa12_elem* _L )
{
	for ( ; _F != _L; ++_F )
		((fn_005e0d50_owner*)_F)->fn_005e0d50();
}

// HYPOTHESIS: the library's vector range insert for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e908f
template<> void std::vector< fn_005eaa12_elem >::insert( iterator _P, const_iterator _F, const_iterator _L )
{
	size_type _M = _L - _F;
	if ( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void*)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Q = _Ucopy( _F, _L, _Q );
		_Ucopy( _P, _Last, _Q );
		fn_005e908f_destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ucopy( _F + ( _Last - _P ), _L, _Last );
		fn_005e908f_copy( _F, _F + ( _Last - _P ), _P );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_005e908f_copy_backward( _P, _Last - _M, _Last );
		fn_005e908f_copy( _F, _L, _P );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005e908f_use( std::vector< fn_005eaa12_elem >& v, const std::vector< fn_005eaa12_elem >& other )
{
	v.insert( v.begin(), other.begin(), other.end() );
}

// The erase (0x005e92ef) is in unsorted/fn_005e92ef_erase.h; empty lines keep the line numbers.























// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005e92ef_use( std::vector< fn_005ea9ce_elem >& v )
{
	v.erase( v.begin() );
}

// The tree of unsorted/fn_005EA000.cpp, whose iterator the trees below share, is in unsorted/tTree_005ea14b.h; empty lines keep the line numbers.
#include "unsorted/tTree_005ea14b.h"





























// MATCH-ONLY: the exe folds this vector's destructor with the icon vector's (0x005e45d3); the cast
// calls it under that name.
typedef std::vector< tMetaMapNormalIcon > fn_005e45d3_vector;
template<> inline std::vector< fn_005eaa12_elem >::~vector() { reinterpret_cast< fn_005e45d3_vector* >( this )->~fn_005e45d3_vector(); }

// MATCH-ONLY: the map's value_type written out: std::pair's implicit destructor stays out of line
// here, and the original expands it.
struct fn_005e9343_value
{
	fn_005e9343_value(const std::pair<int, int> &k, const std::vector< fn_005eaa12_elem > &v) : first(k), second(v) {}
	__forceinline ~fn_005e9343_value() {}
	std::pair<int, int> first;
	std::vector< fn_005eaa12_elem > second;
};

// HYPOTHESIS: that tree's operator[], as the library's std::map writes it.
// FUNCTION: STARFLEETOP 0x005e9343
std::vector< fn_005eaa12_elem >& tTree_005ea14b::fn_005e9343(const std::pair<int, int> &kv)
{
	tPairib ans = fn_005ea14b(fn_005e9343_value(kv, std::vector< fn_005eaa12_elem >()).first);
	return *(std::vector< fn_005eaa12_elem >*) &ans.first.m_node->m_value.m_08;
}

// HYPOTHESIS: that tree's destructor body: the range erase of everything, then the head and the
// nil node are freed.
// FUNCTION: STARFLEETOP 0x005e93c2
void tTree_005ea14b::fn_005e93c2()
{
	fn_005e9797(begin(), iterator(m_head));
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// The value's vector, which the exe destroys under the icon vector's name (see above).
// FUNCTION: STARFLEETOP 0x005e93fa
tTree_005ea14b::tValue::~tValue()
{
	reinterpret_cast< fn_005e45d3_vector* >( m_08 )->~fn_005e45d3_vector();
}

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x005e98a6 (declared
// again below).
class fn_005e9425_tree
{
public:
	class iterator
	{
	public:
		iterator(tTree_005ea14b::tNode *node) : m_node(node) {}
		iterator operator++(int)
			{iterator tmp = *this; ((tTree_005ea14b::iterator *)this)->fn_005ea7c6(); return tmp; }
		bool operator!=(const iterator &other) const { return m_node != other.m_node; }
		tTree_005ea14b::tNode *m_node;
	};

	iterator fn_005e9425(iterator first, iterator last);
	iterator fn_005e98a6(iterator p);
	void fn_005e9b11(tTree_005ea14b::tNode *x);
	iterator begin() { return iterator(m_head->m_left); }

	char m_00[4];
	tTree_005ea14b::tNode *m_head;
	tTree_005ea14b::tNode *m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x005e9425
fn_005e9425_tree::iterator fn_005e9425_tree::fn_005e9425(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->m_left || last.m_node != m_head)
	{
		while (first != last)
			fn_005e98a6(first++);
		return first;
	}
	else
	{
		fn_005e9b11(m_head->m_parent);
		m_head->m_parent = m_nil;
		m_size = 0;
		m_head->m_left = m_head;
		m_head->m_right = m_head;
		return begin();
	}
}

#include "unsorted/fn_005eb3c5_class.h"

// HYPOTHESIS: the library's deque pop_front of the queue of moves: the block map at +4, its size at
// +8, the first element's offset at +0xc and the count at +0x10; 85 elements to a block.
// FUNCTION: STARFLEETOP 0x005e9499
void tMetaClientMapSub::fn_005e9499()
{
	if (field_10 != 0)
	{
		unsigned int off = (unsigned int) field_c;
		fn_005eb3c5_class **map = *(fn_005eb3c5_class***) (field_0 + 4);
		(map[off / 85] + off % 85)->~fn_005eb3c5_class();
		field_c = (char*) field_c + 1;
		if (*(unsigned int*) (field_0 + 8) * 85 <= (unsigned int) field_c)
			field_c = 0;
		if (--field_10 == 0)
			field_c = 0;
	}
}

#include "unsorted/fn_005eab05_value.h"

// HYPOTHESIS: the queue's members by type: the block map, its size, the first element's offset and
// the count, as the library's deque keeps them.
struct fn_005e94ef_layout
{
	char m_00[4];
	fn_005eab05_value** m_04;
	unsigned int m_08;
	unsigned int m_0c;
	unsigned int m_10;
};

// HYPOTHESIS: the library's deque push_back of that queue; the argument is the address of the move.
// FUNCTION: STARFLEETOP 0x005e94ef
void tMetaClientMapSub::fn_005e94ef( long arg )
{
	if ( ((unsigned int) field_c + field_10) % 85 == 0 && ((fn_005e94ef_layout*) this)->m_08 <= ((unsigned int) field_10 + 85) / 85 )
		fn_005e9b99( 1 );
	unsigned int off = (unsigned int) field_c + field_10;
	unsigned int block = off / 85;
	if ( ((fn_005e94ef_layout*) this)->m_08 <= block )
		block -= ((fn_005e94ef_layout*) this)->m_08;
	if ( ((fn_005e94ef_layout*) this)->m_04[block] == 0 )
		((fn_005e94ef_layout*) this)->m_04[block] = (fn_005eab05_value*) operator new( 85 * sizeof( fn_005eab05_value ) );
	try
	{
		++field_10;
		std::_Construct( ((fn_005e94ef_layout*) this)->m_04[block] + off % 85, *(const fn_005eab05_value*) arg );
	}
	catch ( ... )
	{
		((fn_005e95b8_object*) this)->fn_005e9b49();
		throw;
	}
}

#include "unsorted/fn_005e95b8_object.h"
// The queue is in unsorted/fn_005e95b8_object.h; empty lines keep the line numbers.












// FUNCTION: STARFLEETOP 0x005e95b8
fn_005e95b8_object::~fn_005e95b8_object()
{
	while (m_10 != 0)
		fn_005e9b49();
	fn_005d97c1();
}

// MATCH-ONLY: the library's copy(), calling the element's assignment by the name its address has.
inline tMetaMapNormalHex* fn_005e95d1_copy( tMetaMapNormalHex* _F, tMetaMapNormalHex* _L, tMetaMapNormalHex* _X )
{
	for ( ; _F != _L; ++_X, ++_F )
		_X->fn_005e7cf6( *_F );
	return _X;
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e95d1
template<> std::vector< tMetaMapNormalHex >::iterator std::vector< tMetaMapNormalHex >::erase( iterator first, iterator last )
{
	tMetaMapNormalHex *s = fn_005e95d1_copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005e95d1_use( std::vector< tMetaMapNormalHex >& v )
{
	tMetaMapNormalHex* (std::vector< tMetaMapNormalHex >::*range_erase)( tMetaMapNormalHex*, tMetaMapNormalHex* ) = &std::vector< tMetaMapNormalHex >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// HYPOTHESIS: the element type of the vector whose range check this is; the table names it after
// the exception it throws.
// FUNCTION: STARFLEETOP 0x005e9627
template<> void std::vector< fn_005eaa12_elem >::_Xran() const
{
	_THROW( out_of_range, "invalid vector<T> subscript" );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_emit_005e9627( std::vector< fn_005eaa12_elem >& v )
{
	v.at( 0 );
}

// The exception's members, which the throw above makes this unit use.
// FUNCTION: STARFLEETOP 0x005e969d
inline void std::out_of_range::_Doraise() const
{
	_RAISE( *this );
}

// MATCH-ONLY: the node insert is specialised in unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
#include "unsorted/fn_0060b19d_insert.h"

// The game's out-of-line copy of the library's std::map insert, for a map of two 4-byte types; it
// calls the tree's insert (0x0057f946).
// HYPOTHESIS: key is int and value long, as for 0x005bbf50.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e9402
template<> std::map<int, long>::_Pairib std::map<int, long>::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: the caller of 0x005e9402 is not written yet; VC6 emits the specialization only
// once the class is instantiated, as in unsorted/fn_005BB000.cpp.
template class std::map<int, long>;

// The exception's copy constructor, compiler-made; the throw above uses it.
// FUNCTION: STARFLEETOP 0x005e96d6 ??0out_of_range@std@@QAE@ABV01@@Z

// HYPOTHESIS: the library's vector insert of one element, for the vector of 100-byte elements whose
// push_back is 0x005e907e; returns the iterator at the position inserted at.
// FUNCTION: STARFLEETOP 0x005e96ee
int fn_005e907e_owner::fn_005e96ee(int a1, int a2)
{
	typedef char entry_t[0x64];
	entry_t* first = *(entry_t**)(pad00 + 4);
	fn_005e9f16(a1, 1, a2);
	return (int)(*(entry_t**)(pad00 + 4) + ((entry_t*)a1 - first));
}

// MATCH-ONLY: the library's copy() and _Destroy(), calling the element's assignment and destructor
// by the names their addresses have, as 0x005e92ef does.
inline fn_005ea9ce_elem* fn_005e971b_copy( fn_005ea9ce_elem* _F, fn_005ea9ce_elem* _L, fn_005ea9ce_elem* _X )
{
	for ( ; _F != _L; ++_X, ++_F )
		((fn_005e4942_owner*)_X)->fn_005e4942( (const fn_005e4942_owner*)_F );
	return _X;
}

inline void fn_005e971b_destroy( fn_005ea9ce_elem* _F, fn_005ea9ce_elem* _L )
{
	for ( ; _F != _L; ++_F )
		((fn_005e0d50_owner*)_F)->fn_005e0d50();
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e971b
template<> std::vector< fn_005ea9ce_elem >::iterator std::vector< fn_005ea9ce_elem >::erase( iterator first, iterator last )
{
	fn_005ea9ce_elem *s = fn_005e971b_copy( last, _Last, first );
	fn_005e971b_destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005e971b_use( std::vector< fn_005ea9ce_elem >& v )
{
	fn_005ea9ce_elem* (std::vector< fn_005ea9ce_elem >::*range_erase)( fn_005ea9ce_elem*, fn_005ea9ce_elem* ) = &std::vector< fn_005ea9ce_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// HYPOTHESIS: the library's tree constructor (compare, multi flag, allocator); the key and value
// types are unknown. 0x005d6e96 is its initializer.
#include "unsorted/fn_005e9771_object.h"











// FUNCTION: STARFLEETOP 0x005e9771
fn_005e9771_object::fn_005e9771_object(const char& parg, char marg, const char& al)
{
	m_0 = al;
	m_1 = parg;
	m_c = marg;
	fn_005d6e96();
}

#include <utility>

// HYPOTHESIS: the range erase of that tree.
// FUNCTION: STARFLEETOP 0x005e9797
tTree_005ea14b::iterator tTree_005ea14b::fn_005e9797(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->m_left || last.m_node != m_head)
	{
		while (first != last)
			fn_005ea1fe(first++);
		return first;
	}
	else
	{
		fn_005ea469(m_head->m_parent);
		m_head->m_parent = m_nil;
		m_size = 0;
		m_head->m_left = m_head;
		m_head->m_right = m_head;
		return begin();
	}
}

#include <map>
#include "unsorted/tHexPoint.h"

// The second tree of unsorted/fn_005EA000.cpp, whose _Insert the map below shares, is in unsorted/tTree_005ea4a1.h; empty lines keep the line numbers.
#include "unsorted/tTree_005ea4a1.h"













// HYPOTHESIS: the library's tree insert of std::map<int, tHexPoint>, as 0x005fb3df.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; _Insert and the
// iterator's decrement are called by the names their addresses have.
// FUNCTION: STARFLEETOP 0x005e980b
template<> std::_Tree<int, std::pair<const int, tHexPoint>, std::map<int, tHexPoint>::_Kfn, std::less<int>, std::allocator<tHexPoint> >::_Pairib std::_Tree<int, std::pair<const int, tHexPoint>, std::map<int, tHexPoint>::_Kfn, std::less<int>, std::allocator<tHexPoint> >::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	// MATCH-ONLY: the nil node and _Multi are read from the object (+0x8, +0xc), where the original's library kept them.
	while ( _X != *(_Nodeptr*)( (char*)this + 8 ) )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( *( (char*)this + 0xc ) )
		return ( _Pairib( *(iterator*)&((tTree_005ea4a1*)this)->fn_005ea4a1( (tTree_005ea4a1::tNode*)_X, (tTree_005ea4a1::tNode*)_Y, *(const tTree_005ea4a1::tValue*)&_V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( *(iterator*)&((tTree_005ea4a1*)this)->fn_005ea4a1( (tTree_005ea4a1::tNode*)_X, (tTree_005ea4a1::tNode*)_Y, *(const tTree_005ea4a1::tValue*)&_V ), true ) );
	else
		((tTree_005ea14b::iterator*)&_P)->fn_005ea78b();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( *(iterator*)&((tTree_005ea4a1*)this)->fn_005ea4a1( (tTree_005ea4a1::tNode*)_X, (tTree_005ea4a1::tNode*)_Y, *(const tTree_005ea4a1::tValue*)&_V ), true ) );
	return ( _Pairib( _P, false ) );
}

// MATCH-ONLY: the caller of 0x005e980b is not rebuilt here; VC6 emits the specialization only
// once the class is instantiated. Not a function of the original.
void fn_emit_005e980b( std::map<int, tHexPoint>& m, const std::map<int, tHexPoint>::value_type& v )
{
	m.insert( v );
}

// HYPOTHESIS: the tree erase of 0x005ea1fe, for a tree whose 24-byte value is destroyed by
// 0x005bb6fc.
class fn_005e98a6_tree {
public:
	struct tValue {
		void fn_005bb6fc();
		int m_00[6];
	};
	struct tNode {
		tNode *m_left;
		tNode *m_parent;
		tNode *m_right;
		tValue m_value;
		char m_color;
		char m_isnil;
	};
	class iterator {
	public:
		iterator() {}
		iterator(tNode *node) : m_node(node) {}
		iterator operator++(int)
			{iterator tmp = *this; ((tTree_005ea14b::iterator *)this)->fn_005ea7c6(); return tmp; }
		tNode *m_node;
	};

	iterator fn_005e98a6(iterator p);
	void fn_00556fd0(tNode *x);
	void fn_00558526(tNode *x);
	static tNode *Min(tNode *p)
		{while (!p->m_left->m_isnil)
			p = p->m_left;
		return p; }
	static tNode *Max(tNode *p)
		{while (!p->m_right->m_isnil)
			p = p->m_right;
		return p; }

	int m_00;
	tNode *m_head;
	tNode *m_nil;
	bool m_multi;
	int m_size;
};

// FUNCTION: STARFLEETOP 0x005e98a6
fn_005e98a6_tree::iterator fn_005e98a6_tree::fn_005e98a6(iterator p)
{
	tNode *x;
	tNode *y = (p++).m_node;
	tNode *z = y;
	if (y->m_left == m_nil)
		x = y->m_right;
	else if (y->m_right == m_nil)
		x = y->m_left;
	else
		y = Min(y->m_right), x = y->m_right;
	if (y != z)
	{
		z->m_left->m_parent = y;
		y->m_left = z->m_left;
		if (y == z->m_right)
			x->m_parent = y;
		else
		{
			x->m_parent = y->m_parent;
			y->m_parent->m_left = x;
			y->m_right = z->m_right;
			z->m_right->m_parent = y;
		}
		if (m_head->m_parent == z)
			m_head->m_parent = y;
		else if (z->m_parent->m_left == z)
			z->m_parent->m_left = y;
		else
			z->m_parent->m_right = y;
		y->m_parent = z->m_parent;
		std::swap(y->m_color, z->m_color);
		y = z;
	}
	else
	{
		x->m_parent = y->m_parent;
		if (m_head->m_parent == z)
			m_head->m_parent = x;
		else if (z->m_parent->m_left == z)
			z->m_parent->m_left = x;
		else
			z->m_parent->m_right = x;
		if (m_head->m_left != z)
			;
		else if (z->m_right == m_nil)
			m_head->m_left = z->m_parent;
		else
			m_head->m_left = Min(x);
		if (m_head->m_right != z)
			;
		else if (z->m_left == m_nil)
			m_head->m_right = z->m_parent;
		else
			m_head->m_right = Max(x);
	}
	if (y->m_color == 1)
	{
		while (x != m_head->m_parent && x->m_color == 1)
			if (x == x->m_parent->m_left)
			{
				tNode *w = x->m_parent->m_right;
				if (w->m_color == 0)
				{
					w->m_color = 1;
					x->m_parent->m_color = 0;
					fn_00556fd0(x->m_parent);
					w = x->m_parent->m_right;
				}
				if (w->m_left->m_color == 1 && w->m_right->m_color == 1)
				{
					w->m_color = 0;
					x = x->m_parent;
				}
				else
				{
					if (w->m_right->m_color == 1)
					{
						w->m_left->m_color = 1;
						w->m_color = 0;
						fn_00558526(w);
						w = x->m_parent->m_right;
					}
					w->m_color = x->m_parent->m_color;
					x->m_parent->m_color = 1;
					w->m_right->m_color = 1;
					fn_00556fd0(x->m_parent);
					break;
				}
			}
			else
			{
				tNode *w = x->m_parent->m_left;
				if (w->m_color == 0)
				{
					w->m_color = 1;
					x->m_parent->m_color = 0;
					fn_00558526(x->m_parent);
					w = x->m_parent->m_left;
				}
				if (w->m_right->m_color == 1 && w->m_left->m_color == 1)
				{
					w->m_color = 0;
					x = x->m_parent;
				}
				else
				{
					if (w->m_left->m_color == 1)
					{
						w->m_right->m_color = 1;
						w->m_color = 0;
						fn_00556fd0(w);
						w = x->m_parent->m_left;
					}
					w->m_color = x->m_parent->m_color;
					x->m_parent->m_color = 1;
					w->m_left->m_color = 1;
					fn_00558526(x->m_parent);
					break;
				}
			}
		x->m_color = 1;
	}
	y->m_value.fn_005bb6fc();
	operator delete(y);
	--m_size;
	return p;
}

// HYPOTHESIS: the subtree erase of the tree of 0x005e9425, whose value is destroyed as
// fn_005e98a6_tree's is.
// FUNCTION: STARFLEETOP 0x005e9b11
void fn_005e9425_tree::fn_005e9b11(tTree_005ea14b::tNode *x)
{
	for (tTree_005ea14b::tNode *y = x; y != m_nil; x = y)
	{
		fn_005e9b11(y->m_right);
		y = y->m_left;
		((fn_005e98a6_tree::tValue *)&x->m_value)->fn_005bb6fc();
		operator delete(x);
	}
}

// HYPOTHESIS: the library's deque pop_back of that queue, as 0x005e9499.
// FUNCTION: STARFLEETOP 0x005e9b49
void fn_005e95b8_object::fn_005e9b49()
{
	if (m_10 != 0)
	{
		unsigned int i = m_10 + *(unsigned int*) (m_00 + 0xc) - 1;
		unsigned int block = i / 85;
		if (*(unsigned int*) (m_00 + 8) <= block)
			block -= *(unsigned int*) (m_00 + 8);
		((*(fn_005eb3c5_class***) (m_00 + 4))[block] + i % 85)->~fn_005eb3c5_class();
		if (--m_10 == 0)
			*(unsigned int*) (m_00 + 0xc) = 0;
	}
}

// MATCH-ONLY: the library's uninitialized copy and fill, which the original inlined.
inline fn_005eab05_value** fn_005e9b99_copy( fn_005eab05_value** first, fn_005eab05_value** last, fn_005eab05_value** dest )
{
	for ( ; first != last; ++dest, ++first )
		*dest = *first;
	return dest;
}

// MATCH-ONLY: as fn_005e9b99_copy.
inline void fn_005e9b99_fill( fn_005eab05_value** dest, unsigned int n, fn_005eab05_value* value )
{
	for ( ; 0 < n; --n, ++dest )
		*dest = value;
}

// HYPOTHESIS: the library's deque _Growmap of that queue, as 0x005f7c9d; 0x005ea5e5 throws the
// library's length error.
// FUNCTION: STARFLEETOP 0x005e9b99
void tMetaClientMapSub::fn_005e9b99( unsigned int count )
{
	unsigned int& mapsize = *(unsigned int*) (field_0 + 8);
	fn_005eab05_value**& map = *(fn_005eab05_value***) (field_0 + 4);
	if ( 0x101010 - mapsize < count )
		fn_005ea5e5();
	unsigned int inc = mapsize / 2;
	if ( inc < 8 )
		inc = 8;
	if ( count < inc && mapsize <= 0x101010 - inc )
		count = inc;
	unsigned int boff = (unsigned int) field_c / 85;
	int bytes = ( mapsize + count ) * sizeof( fn_005eab05_value* );
	if ( bytes < 0 )
		bytes = 0;
	fn_005eab05_value** newmap = (fn_005eab05_value**) operator new( bytes );
	fn_005eab05_value** p = fn_005e9b99_copy( map + boff, map + mapsize, newmap + boff );
	if ( boff <= count )
	{
		p = fn_005e9b99_copy( map, map + boff, p );
		fn_005e9b99_fill( p, count - boff, 0 );
		fn_005e9b99_fill( newmap, boff, 0 );
	}
	else
	{
		fn_005e9b99_copy( map, map + count, p );
		p = fn_005e9b99_copy( map + count, map + boff, newmap );
		fn_005e9b99_fill( p, count, 0 );
	}
	operator delete( map );
	mapsize += count;
	map = newmap;
}

// HYPOTHESIS: the library's deque iterator dereference: the address of the move at the cursor.
// FUNCTION: STARFLEETOP 0x005e9cb0
long tMetaClientMapCursor::fn_005e9cb0()
{
	unsigned int off = (unsigned int) fNode;
	unsigned int block = off / 85;
	unsigned int i = off - block * 85;
	if (*(unsigned int*) (fList->field_0 + 8) <= block)
		block -= *(unsigned int*) (fList->field_0 + 8);
	return (long) ((*(fn_005eb3c5_class***) (fList->field_0 + 4))[block] + i);
}

// MATCH-ONLY: the library's fill() and copy_backward(), calling the element's assignment by the
// name its address has, as fn_005e95d1_copy.
inline void fn_005e9ce1_fill( tMetaMapNormalHex* _F, tMetaMapNormalHex* _L, const tMetaMapNormalHex& _X )
{
	for ( ; _F != _L; ++_F )
		_F->fn_005e7cf6( _X );
}

inline tMetaMapNormalHex* fn_005e9ce1_copy_backward( tMetaMapNormalHex* _F, tMetaMapNormalHex* _L, tMetaMapNormalHex* _X )
{
	while ( _F != _L )
		( --_X )->fn_005e7cf6( *--_L );
	return _X;
}

// The library's vector::insert( iterator, size_type, const T& ) for tMetaMapNormalHex.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e9ce1
template<> void std::vector< tMetaMapNormalHex >::insert( iterator _P, size_type _M, const tMetaMapNormalHex& _X )
{
	if ( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void*)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fn_005e9ce1_fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_005e9ce1_copy_backward( _P, _Last - _M, _Last );
		fn_005e9ce1_fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005e9ce1_use( std::vector< tMetaMapNormalHex >& v, const tMetaMapNormalHex& value )
{
	void (std::vector< tMetaMapNormalHex >::*fill_insert)( tMetaMapNormalHex*, unsigned int, const tMetaMapNormalHex& ) = &std::vector< tMetaMapNormalHex >::insert;
	(v.*fill_insert)( v.end(), 1, value );
}

// MATCH-ONLY: the library's fill(), calling the element's assignment by the name its address has.
inline void fn_005e9f16_fill( fn_005eaa12_elem* _F, fn_005eaa12_elem* _L, const fn_005eaa12_elem& _X )
{
	for ( ; _F != _L; ++_F )
		((fn_005e4942_owner*)_F)->fn_005e4942( (const fn_005e4942_owner*)&_X );
}

// The library's vector::insert( iterator, size_type, const T& ) for the 100-byte element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e9f16
template<> void std::vector< fn_005eaa12_elem >::insert( iterator _P, size_type _M, const fn_005eaa12_elem& _X )
{
	if ( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void*)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		fn_005e908f_destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fn_005e9f16_fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_005e908f_copy_backward( _P, _Last - _M, _Last );
		fn_005e9f16_fill( _P, _P + _M, _X );
		_Last += _M;
	}
}
