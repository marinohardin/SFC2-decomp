// Unit:      unsorted/fn_005CD000.cpp
// Functions: 0x005cd17c to 0x005cde70, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <functional>
#include <map>
#include <new>
#include <vector>

#include "unsorted/fn_005cd4b1_tree.h"
#include "unsorted/fn_005ccea0_vector.h"
#include "unsorted/fn_005ccd8e_vector.h"
#include "unsorted/fn_0055f15e_owner.h"
// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x21);
// the toolchain's compare with a static nil node instead. Left is at +0x0, right at +0x8.
template<class _Np> inline _Np fn_TreeMin( _Np _P )
{
	while ( !*( (char*)*(_Np*)_P + 0x21 ) )
		_P = *(_Np*)_P;
	return ( _P );
}

template<class _Np> inline _Np fn_TreeMax( _Np _P )
{
	while ( !*( (char*)*( (_Np*)_P + 2 ) + 0x21 ) )
		_P = *( (_Np*)_P + 2 );
	return ( _P );
}

// HYPOTHESIS: a 20-byte value whose destructor is 0x005ccf51, keyed by a 4-byte integer; its members
// are not recovered.
struct fn_005ccf51_value
{
	long first;
	char m04[0x10];
	~fn_005ccf51_value();
};

struct fn_005cd8af_kfn
{
	const long& operator()(const fn_005ccf51_value& _X) const
		{return (_X.first); }
};

// HYPOTHESIS: the tree _Insert of 0x005fb867, for an int key; 0x005cdd81 copies the value.
struct fn_005cdb52_key
{
	int m_0x00;
};

struct fn_005cdb52_node
{
	fn_005cdb52_node* m_0x00;
	fn_005cdb52_node* m_0x04;
	fn_005cdb52_node* m_0x08;
	fn_005cdb52_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_005cdb52_iterator
{
	fn_005cdb52_iterator() {}
	fn_005cdb52_iterator(fn_005cdb52_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_005cdb52_node* m_0x00;
};

struct fn_005cd814_result
{
	fn_005cd814_result(const fn_005cdb52_iterator& a, bool b) : first(a), second(b) {}
	fn_005cdb52_iterator first;
	bool second;
};

class fn_005cdb52_map
{
public:
	fn_005cd814_result fn_005cd814(fn_005cdb52_key& value);
	fn_005cdb52_iterator fn_005cdb52(fn_005cdb52_node* x, fn_005cdb52_node* y, fn_005cdb52_key* value);
	char m_0x00[4];
	fn_005cdb52_node* m_0x04;
	fn_005cdb52_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_005cdb52_node* x);
	void fn_00558526(fn_005cdb52_node* x);
};

class fn_005ccea0_object;

// MATCH-ONLY: nothing here destroys such a vector; this makes the unit emit the destructor below.
// Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_005ccea0_vector( std::vector<fn_005ccea0_object*>* v )
{
	typedef std::vector<fn_005ccea0_object*> tVector;
	v->~tVector();
}
#pragma inline_depth()

// HYPOTHESIS: the library's vector range erase, for the vector of 0x005ccd8e.
// FUNCTION: STARFLEETOP 0x005cd17c
fn_005ccd8e_vector::iterator fn_005ccd8e_vector::fn_005cd17c(iterator first, iterator last)
{
	iterator s = _Copy( last, end(), first );
	_Destroy( s, end() );
	m_last = s;
	return first;
}

#include "unsorted/fn_005ccd56_class.h"
#include "unsorted/fn_005ce06a_map.h"

#include "unsorted/fn_005cd45b_elem.h"












// MATCH-ONLY: the library's _Destroy(), calling the element's destructor by the class its address
// has; a destructor of the element's own would go through a deleting destructor here.
inline void fn_005cd45b_destroy( fn_005cd45b_elem* _F, fn_005cd45b_elem* _L )
{
	for ( ; _F != _L; ++_F )
		((fn_005ccd56_class*)_F)->~fn_005ccd56_class();
}

// MATCH-ONLY: the library's _Ucopy() and _Ufill(), calling the construct helper (0x005cdd09) by the
// one symbol it has.
struct fn_005cdd09_map;
void fn_005cdd09( fn_005cdd09_map* _P, const fn_005cdd09_map& _V );

inline fn_005cd45b_elem* fn_005cd208_ucopy( const fn_005cd45b_elem* _F, const fn_005cd45b_elem* _L, fn_005cd45b_elem* _P )
{
	for ( ; _F != _L; ++_P, ++_F )
		fn_005cdd09( (fn_005cdd09_map*)_P, *(const fn_005cdd09_map*)_F );
	return _P;
}

inline void fn_005cd208_ufill( fn_005cd45b_elem* _F, unsigned int _N, const fn_005cd45b_elem& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		fn_005cdd09( (fn_005cdd09_map*)_F, *(const fn_005cdd09_map*)&_X );
}

// HYPOTHESIS: the library's vector insert of a count of copies, for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005cd208
template<> void std::vector< fn_005cd45b_elem >::insert( iterator _P, size_type _M, const fn_005cd45b_elem& _X )
{
	if ( (size_type)( _End - _Last ) < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = std::_Allocate( (int)_N, (fn_005cd45b_elem*)0 );
		iterator _Q = fn_005cd208_ucopy( _First, _P, _S );
		fn_005cd208_ufill( _Q, _M, _X );
		fn_005cd208_ucopy( _P, _Last, _Q + _M );
		fn_005cd45b_destroy( _First, _Last );
		operator delete( _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( (size_type)( _Last - _P ) < _M )
	{
		fn_005cd208_ucopy( _P, _Last, _P + _M );
		fn_005cd208_ufill( _Last, _M - ( _Last - _P ), _X );
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		fn_005cd208_ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005cd208_use( std::vector< fn_005cd45b_elem >& v, const fn_005cd45b_elem& x )
{
	v.insert( v.begin(), 1, x );
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005cd45b
template<> std::vector< fn_005cd45b_elem >::iterator std::vector< fn_005cd45b_elem >::erase( iterator first, iterator last )
{
	fn_005cd45b_elem *s = std::copy( last, _Last, first );
	fn_005cd45b_destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005cd45b_use( std::vector< fn_005cd45b_elem >& v )
{
	fn_005cd45b_elem* (std::vector< fn_005cd45b_elem >::*range_erase)( fn_005cd45b_elem*, fn_005cd45b_elem* ) = &std::vector< fn_005cd45b_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// FUNCTION: STARFLEETOP 0x005cd4b1
fn_005cd4b1_tree::iterator fn_005cd4b1_tree::fn_005cd4b1(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_005cd8af(first++);
		return first;
	}
	else
	{
		fn_005cdb1a(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

#include "unsorted/fn_005ccdef_owner.h"

// MATCH-ONLY: the library's _Destroy(), _Ufill() and fill() for the 0x8c-byte entries, for the insert
// 0x005cd590, written out so that each call has the one symbol its address has.
inline void fn_005cd590_destroy( fn_005cd525_elem* _F, fn_005cd525_elem* _L )
{
	for ( ; _F != _L; ++_F )
		((fn_005ccab3_entry*)_F)->~fn_005ccab3_entry();
}

inline void fn_005cd590_ufill( fn_005cd525_elem* _F, unsigned int _N, const fn_005cd525_elem& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		fn_005cdd54( (fn_005cddb9_elem*)_F, *(const fn_005cddb9_elem*)&_X );
}

inline void fn_005cd590_assign( fn_005ccab3_entry& _P, const fn_005ccab3_entry& _X )
{
	((fn_0055f15e_owner*)&_P.notify)->fn_0055f15e( *(const fn_0055f15e_owner*)&_X.notify );
	_P.address = (nSwitch::tAddress*)_X.address;
}

inline void fn_005cd590_fill( fn_005cd525_elem* _F, fn_005cd525_elem* _L, const fn_005cd525_elem& _X )
{
	for ( ; _F != _L; ++_F )
		fn_005cd590_assign( *(fn_005ccab3_entry*)_F, *(const fn_005ccab3_entry*)&_X );
}

fn_005ccab3_entry* fn_005cdc96( fn_005ccab3_entry* first, fn_005ccab3_entry* last, fn_005ccab3_entry* dest );

// HYPOTHESIS: the library's vector insert of a count of copies, for the 0x8c-byte entries: the
// position, the count and the entry. No path sets a return value; the int is the one the exact
// caller 0x005ccdef hands on.
// FUNCTION: STARFLEETOP 0x005cd590
int fn_005ccdef_owner::fn_005cd590(int where, int count, int value)
{
#define _This ((fn_005cd525_layout*)this)
#define _P ((fn_005cd525_elem*)where)
#define _M ((unsigned int)count)
#define _X (*(const fn_005cd525_elem*)value)
	if ( (unsigned int)( _This->limit - _This->last ) < _M )
	{
		unsigned int _N = _This->size() + ( _M < _This->size() ? _This->size() : _M );
		fn_005cd525_elem* _S = fn_005cd525_layout::allocate( _N );
		fn_005cd525_elem* _Q = fn_005cd525_ucopy( _This->first, _P, _S );
		fn_005cd590_ufill( _Q, _M, _X );
		fn_005cd525_ucopy( _P, _This->last, _Q + _M );
		fn_005cd590_destroy( _This->first, _This->last );
		operator delete( _This->first );
		_This->limit = _S + _N;
		_This->last = _S + _This->size() + _M;
		_This->first = _S;
	}
	else if ( (unsigned int)( _This->last - _P ) < _M )
	{
		fn_005cd525_ucopy( _P, _This->last, _P + _M );
		fn_005cd590_ufill( _This->last, _M - ( _This->last - _P ), _X );
		fn_005cd590_fill( _P, _This->last, _X );
		_This->last += _M;
	}
	else if ( 0 < _M )
	{
		fn_005cd525_ucopy( _This->last - _M, _This->last, _This->last );
		fn_005cdc96( (fn_005ccab3_entry*)_P, (fn_005ccab3_entry*)( _This->last - _M ), (fn_005ccab3_entry*)_This->last );
		fn_005cd590_fill( _P, _P + _M, _X );
		_This->last += _M;
	}
	// MATCH-ONLY: never reached; without a return statement VC6 refuses the function.
	if ( 0 )
		return 0;
#undef _This
#undef _P
#undef _M
#undef _X
}

// HYPOTHESIS: the tree's single-element insert, as 0x004d2c20, for an int key.
// FUNCTION: STARFLEETOP 0x005cd814
fn_005cd814_result fn_005cdb52_map::fn_005cd814(fn_005cdb52_key& value)
{
	fn_005cdb52_node* x = m_0x04->m_0x04;
	fn_005cdb52_node* y = m_0x04;
	bool comp = true;
	while (x != m_0x08)
	{
		y = x;
		comp = value.m_0x00 < x->m_0x0c.m_0x00;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (m_0x0c)
		return fn_005cd814_result(fn_005cdb52(x, y, &value), true);
	fn_005cdb52_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == m_0x04->m_0x00)
		return fn_005cd814_result(fn_005cdb52(x, y, &value), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c.m_0x00 < value.m_0x00)
		return fn_005cd814_result(fn_005cdb52(x, y, &value), true);
	return fn_005cd814_result(j, false);
}

// HYPOTHESIS: the library's single-element tree erase, for the tree of that value.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005cd8af
template<> std::_Tree<long, fn_005ccf51_value, fn_005cd8af_kfn, std::less<long>, std::allocator<fn_005ccf51_value> >::iterator std::_Tree<long, fn_005ccf51_value, fn_005cd8af_kfn, std::less<long>, std::allocator<fn_005ccf51_value> >::erase( iterator _P )
{
	// MATCH-ONLY: the nil node is read from the object (+0x8) and a node's nil flag from +0x21,
	// where the original's library kept them; the toolchain's xtree has neither.
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Left( _Y );
	else
		_Y = fn_TreeMin( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( *( (char*)_Y + 0x20 ), *( (char*)_Z + 0x20 ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = fn_TreeMin( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = fn_TreeMax( _X );
	}
	// MATCH-ONLY: the colour is a byte at +0x20 (red 0, black 1) and the size sits at +0x10 in the
	// original's library.
	if ( *( (char*)_Y + 0x20 ) == 1 )
	{
		for ( ; _X != _Root() && *( (char*)_X + 0x20 ) == 1; _X = _Parent( _X ) )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( *( (char*)_Left( _W ) + 0x20 ) == 1 && *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Left( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Rrotate( _W );
					_W = _Right( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Right( _W ) + 0x20 ) = 1;
				_Lrotate( _Parent( _X ) );
				break;
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( *( (char*)_Right( _W ) + 0x20 ) == 1 && *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Right( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Lrotate( _W );
					_W = _Left( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Left( _W ) + 0x20 ) = 1;
				_Rrotate( _Parent( _X ) );
				break;
			}
		*( (char*)_X + 0x20 ) = 1;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--*(size_type*)( (char*)this + 0x10 );
	return ( _P );
}

// The subtree erase of that tree; a node's value sits at +0xc.
// FUNCTION: STARFLEETOP 0x005cdb1a
void fn_005cd4b1_tree::fn_005cdb1a(fn_005cd4b1_node* node)
{
	for (fn_005cd4b1_node* next = node; next != m_nil; node = next)
	{
		fn_005cdb1a(next->right);
		next = next->left;
		((fn_005ccf51_value*)((char*)node + 0xc))->~fn_005ccf51_value();
		::operator delete(node);
	}
}

void fn_005cdd81(fn_005cdb52_key* dest, fn_005cdb52_key* src);

// FUNCTION: STARFLEETOP 0x005cdb52
fn_005cdb52_iterator fn_005cdb52_map::fn_005cdb52(fn_005cdb52_node* x, fn_005cdb52_node* y, fn_005cdb52_key* value)
{
	fn_005cdb52_node* z = new fn_005cdb52_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_005cdd81(&z->m_0x0c, value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || value->m_0x00 < y->m_0x0c.m_0x00)
	{
		y->m_0x00 = z;
		if (y == m_0x04)
		{
			m_0x04->m_0x04 = z;
			m_0x04->m_0x08 = z;
		}
		else if (y == m_0x04->m_0x00)
			m_0x04->m_0x00 = z;
	}
	else
	{
		y->m_0x08 = z;
		if (y == m_0x04->m_0x08)
			m_0x04->m_0x08 = z;
	}
	for (x = z; x != m_0x04->m_0x04 && !x->m_0x04->m_0x20; )
	{
		if (x->m_0x04 == x->m_0x04->m_0x04->m_0x00)
		{
			y = x->m_0x04->m_0x04->m_0x08;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x08)
				{
					x = x->m_0x04;
					fn_00556fd0(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00558526(x->m_0x04->m_0x04);
			}
		}
		else
		{
			y = x->m_0x04->m_0x04->m_0x00;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x00)
				{
					x = x->m_0x04;
					fn_00558526(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00556fd0(x->m_0x04->m_0x04);
			}
		}
	}
	m_0x04->m_0x04->m_0x20 = true;
	return fn_005cdb52_iterator(z);
}

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x005cde02.
struct fn_005cde02_elem
{
	fn_005cde02_elem(const fn_005cde02_elem&);

	// HYPOTHESIS: a vector of maps (0x14 bytes each), laid out as VC6's std::vector.
	// MATCH-ONLY: the library's helpers, inlined by the original.
	unsigned int size() const;
	static struct fn_005cdd09_map* _Ucopy( struct fn_005cdd09_map* _F, struct fn_005cdd09_map* _L, struct fn_005cdd09_map* _P );

	std::allocator<struct fn_005cdd09_map> m_al;
	struct fn_005cdd09_map* m_first;
	struct fn_005cdd09_map* m_last;
	struct fn_005cdd09_map* m_end;
};

// The library's copy_backward of the 0x8c-byte entries.
// FUNCTION: STARFLEETOP 0x005cdc96
fn_005ccab3_entry* fn_005cdc96( fn_005ccab3_entry* first, fn_005ccab3_entry* last, fn_005ccab3_entry* dest )
{
	while( first != last )
	{
		--dest;
		--last;
		((fn_0055f15e_owner*)&dest->notify)->fn_0055f15e( *(const fn_0055f15e_owner*)&last->notify );
		dest->address = (nSwitch::tAddress*)last->address;
	}
	return dest;
}

// FUNCTION: STARFLEETOP 0x005cdcdc
void fn_005cdcdc(fn_005cde02_elem* _P, const fn_005cde02_elem& _V)
{
	new ((void*)_P) fn_005cde02_elem(_V);
}

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x005cddb9.
struct fn_005cddb9_elem
{
	fn_005cddb9_elem(const fn_005cddb9_elem&);

	tNotify							m_00;
	tSmartPtr<nSwitch::tAddress>	m_88;
};

#include "unsorted/fn_005fb14e_tree.h"
// MATCH-ONLY: opens the map's protected tree members to the copy below: its fields
// and its _Init (0x0055fd14).
struct fn_005cdd09_tree : fn_0055dd78_tree
{
	void fn_Fields(const fn_005cdd09_tree& _X)
		{allocator = _X.allocator;
		key_compare = _X.key_compare;
		_Multi = _X._Multi; }
	void fn_Init() {_Init(); }
};

// HYPOTHESIS: a map of string to int, whose copy constructor calls the tree's _Init (0x0055fd14,
// the tree of 0x0055dd78) and then a second copy of the tree's _Copy at 0x005ce0a0; the exe's
// other copy is 0x0055fcb2, which keeps the library's name.
struct fn_005cdd09_map
{
	fn_005cdd09_map(const fn_005cdd09_map& _X)
		{((fn_005cdd09_tree*)this)->fn_Fields(*(const fn_005cdd09_tree*)&_X);
		((fn_005cdd09_tree*)this)->fn_Init();
		fn_005ce0a0(_X); }
	void fn_005ce0a0(const fn_005cdd09_map& _X);

	char m00[sizeof (fn_0055dd78_tree)];
};

// HYPOTHESIS: the library allocator construct() instantiation for that map.
// FUNCTION: STARFLEETOP 0x005cdd09
void fn_005cdd09( fn_005cdd09_map* _P, const fn_005cdd09_map& _V )
{
	new ( (void*)_P ) fn_005cdd09_map( _V );
}

// FUNCTION: STARFLEETOP 0x005cdd54
void fn_005cdd54(fn_005cddb9_elem* _P, const fn_005cddb9_elem& _V)
{
	new ((void*)_P) fn_005cddb9_elem(_V);
}





// HYPOTHESIS: the value of the tree at 0x005cdb52: the int key, then a vector of pointers.
struct fn_005cdd81_value
{
	long m_0x00;
	std::vector<fn_005ccea0_object*> m_0x04;
};

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005cdd81
void fn_005cdd81(fn_005cdb52_key* dest, fn_005cdb52_key* src)
{
	new ((void*)dest) fn_005cdd81_value(*(const fn_005cdd81_value*)src);
}

// MATCH-ONLY: the copy constructor, which SmartPtr.h only declares; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// FUNCTION: STARFLEETOP 0x005cddb9
fn_005cddb9_elem::fn_005cddb9_elem( const fn_005cddb9_elem& _X )
	: m_00( _X.m_00 ), m_88( _X.m_88 )
{
}

inline unsigned int fn_005cde02_elem::size() const
{
	return m_first == 0 ? 0 : m_last - m_first;
}

inline fn_005cdd09_map* fn_005cde02_elem::_Ucopy( fn_005cdd09_map* _F, fn_005cdd09_map* _L, fn_005cdd09_map* _P )
{
	for( ; _F != _L; ++_P, ++_F )
		fn_005cdd09( _P, *_F );
	return _P;
}

// The vector's copy constructor, as 0x00462fd8.
// FUNCTION: STARFLEETOP 0x005cde02
fn_005cde02_elem::fn_005cde02_elem( const fn_005cde02_elem& _X )
	: m_al( _X.m_al )
{
	m_first = m_al.allocate( _X.size(), (void*)0 );
	m_last = _Ucopy( _X.m_first, _X.m_last, m_first );
	m_end = m_last;
}

// MATCH-ONLY: the library's end(), capacity(), copy() and _Destroy() for the assignment
// 0x005cde70, written out so that each call has the one symbol its address has.
inline fn_005cdd09_map* fn_005cde70_end( const fn_005cde02_elem* _V )
{
	return _V->m_last;
}

inline unsigned int fn_005cde70_capacity( const fn_005cde02_elem* _V )
{
	return _V->m_first == 0 ? 0 : _V->m_end - _V->m_first;
}

inline fn_005cdd09_map* fn_005cde70_copy( fn_005cdd09_map* _F, fn_005cdd09_map* _L, fn_005cdd09_map* _P )
{
	for( ; _F != _L; ++_P, ++_F )
		((fn_005ce06a_map*)_P)->fn_005ce06a( *(const fn_005ce06a_map*)_F );
	return _P;
}

inline void fn_005cde70_destroy_tail( fn_005cdd09_map* _F, fn_005cdd09_map* _L )
{
	for( ; _F != _L; ++_F )
		((fn_005ccd56_class*)_F)->fn_005ce04e( 0 );
}

inline void fn_005cde70_destroy( fn_005cdd09_map* _F, fn_005cdd09_map* _L )
{
	for( ; _F != _L; ++_F )
		((fn_005ccd56_class*)_F)->~fn_005ccd56_class();
}

// The library's vector assignment, for the vector of maps that 0x005cde02 copies.
// FUNCTION: STARFLEETOP 0x005cde70
fn_005ccd8e_elem& fn_005ccd8e_elem::fn_005cde70( const fn_005ccd8e_elem& _X )
{
#define _This ((fn_005cde02_elem*)this)
#define _Other ((const fn_005cde02_elem*)&_X)
	if( this == &_X )
		;
	else if( _Other->size() <= _This->size() )
	{
		fn_005cdd09_map* _S = fn_005cde70_copy( _Other->m_first, _Other->m_last, _This->m_first );
		fn_005cde70_destroy_tail( _S, _This->m_last );
		_This->m_last = _This->m_first + _Other->size();
	}
	else if( _Other->size() <= fn_005cde70_capacity( _This ) )
	{
		fn_005cdd09_map* _S = _Other->m_first + _This->size();
		fn_005cde70_copy( _Other->m_first, _S, _This->m_first );
		fn_005cde02_elem::_Ucopy( _S, fn_005cde70_end( _Other ), _This->m_last );
		_This->m_last = _This->m_first + _Other->size();
	}
	else
	{
		fn_005cde70_destroy( _This->m_first, _This->m_last );
		operator delete( _This->m_first );
		_This->m_first = _This->m_al.allocate( _Other->size(), (void*)0 );
		_This->m_last = fn_005cde02_elem::_Ucopy( _Other->m_first, _Other->m_last, _This->m_first );
		_This->m_end = _This->m_last;
	}
	return *this;
#undef _This
#undef _Other
}
