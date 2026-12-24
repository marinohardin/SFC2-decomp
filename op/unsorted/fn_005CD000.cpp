// Unit:      unsorted/fn_005CD000.cpp
// Functions: 0x005cd17c to 0x005cde70, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <functional>
#include <map>
#include <new>
#include <vector>

#include "unsorted/fn_005cd4b1_tree.h"
#include "unsorted/fn_005ccab3_entry.h"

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

// HYPOTHESIS: the table names this destructor for a vector of pointers, but it walks the 0x8c-byte
// entries that 0x005ccab3 destroys.
// FUNCTION: STARFLEETOP 0x005cd1d2
template<> std::vector<fn_005ccea0_object*>::~vector()
{
	char* l = (char*)_Last;
	for( char* p = (char*)_First; p != l; p += 0x8c )
		((fn_005ccab3_entry*)p)->~fn_005ccab3_entry();
	operator delete( _First );
	_First = 0, _Last = 0, _End = 0;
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

class fn_005ccea0_object;
struct fn_005cddb9_elem;
void fn_005cdd54(fn_005cddb9_elem* _P, const fn_005cddb9_elem& _V);

// HYPOTHESIS: the vector's element is 0x8c bytes, so it is not the pointer the table's name says.
struct fn_005cd525_elem
{
	char m00[0x8c];
};

// HYPOTHESIS: the library vector's layout, of such elements.
struct fn_005cd525_layout
{
	char				allocator;
	fn_005cd525_elem*	first;
	fn_005cd525_elem*	last;
	fn_005cd525_elem*	limit;

	unsigned int size() const { return first == 0 ? 0 : last - first; }
	static fn_005cd525_elem* allocate(unsigned int n)
		{return std::_Allocate((int)n, (fn_005cd525_elem*)0); }
};

// MATCH-ONLY: the library's _Ucopy, calling the construct helper by the name the tree gives it.
inline fn_005cd525_elem* fn_005cd525_ucopy(const fn_005cd525_elem* _F, const fn_005cd525_elem* _L,
	fn_005cd525_elem* _P)
{
	for (; _F != _L; ++_P, ++_F)
		fn_005cdd54((fn_005cddb9_elem*)_P, *(const fn_005cddb9_elem*)_F);
	return _P;
}

// MATCH-ONLY: the library's copy constructor of that vector, written out under the table's name.
// FUNCTION: STARFLEETOP 0x005cd525
template<>
std::vector<fn_005ccea0_object*>::vector(const std::vector<fn_005ccea0_object*>& _X)
	: allocator(_X.allocator)
{
	const fn_005cd525_layout& from = *(const fn_005cd525_layout*)&_X;
	_First = (iterator)fn_005cd525_layout::allocate(from.size());
	_Last = (iterator)fn_005cd525_ucopy(from.first, from.last, (fn_005cd525_elem*)_First);
	_End = _Last;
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

	// HYPOTHESIS: a vector of std::map<int, int> (0x14 bytes each), laid out as VC6's std::vector.
	// MATCH-ONLY: the library's helpers, inlined by the original.
	unsigned int size() const;
	static struct fn_005cdd09_map* _Ucopy( struct fn_005cdd09_map* _F, struct fn_005cdd09_map* _L, struct fn_005cdd09_map* _P );

	std::allocator<struct fn_005cdd09_map> m_al;
	struct fn_005cdd09_map* m_first;
	struct fn_005cdd09_map* m_last;
	struct fn_005cdd09_map* m_end;
};

// FUNCTION: STARFLEETOP 0x005cdcdc
void fn_005cdcdc(fn_005cde02_elem* _P, const fn_005cde02_elem& _V)
{
	new ((void*)_P) fn_005cde02_elem(_V);
}

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x005cddb9.
struct fn_005cddb9_elem
{
	fn_005cddb9_elem(const fn_005cddb9_elem&);
};

// MATCH-ONLY: opens std::map<int, int>'s protected tree members to the copy below: its fields
// and its _Init (0x0055fd14).
struct fn_005cdd09_tree : std::map<int, int>::_Imp
{
	void fn_Fields(const fn_005cdd09_tree& _X)
		{allocator = _X.allocator;
		key_compare = _X.key_compare;
		_Multi = _X._Multi; }
	void fn_Init() {_Init(); }
};

// HYPOTHESIS: a std::map<int, int>, whose copy constructor calls the tree's _Init (0x0055fd14,
// std::map<int, int>'s) and then a second copy of the tree's _Copy at 0x005ce0a0; the exe's
// other copy is 0x0055fcb2, which keeps the library's name.
struct fn_005cdd09_map
{
	fn_005cdd09_map(const fn_005cdd09_map& _X)
		{((fn_005cdd09_tree*)this)->fn_Fields(*(const fn_005cdd09_tree*)&_X);
		((fn_005cdd09_tree*)this)->fn_Init();
		fn_005ce0a0(_X); }
	void fn_005ce0a0(const fn_005cdd09_map& _X);

	char m00[sizeof (std::map<int, int>)];
};

// HYPOTHESIS: the library allocator construct() instantiation for std::map<int, int>.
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

// MATCH-ONLY: the original calls the vector's copy constructor (0x005cd525) out of line;
// declaring the specialization keeps it from being expanded here.
template<> std::vector<fn_005ccea0_object*>::vector(const std::vector<fn_005ccea0_object*>& x);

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
