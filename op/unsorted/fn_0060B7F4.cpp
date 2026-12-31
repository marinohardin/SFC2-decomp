// Unit:      unsorted/fn_0060B7F4.cpp
// Functions: 0x0060b7f4 to 0x0060be49, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include <string>
#include "unsorted/c_0060b6d0.h"
#include "unsorted/fn_0060b5e6_Object.h"
#include "unsorted/fn_0052aa9b_value.h"
#include "unsorted/fn_0052a30b_elem.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0060be49.
struct fn_0060be49_elem
{
	fn_0060be49_elem(const long& key, const std::string& value) : m_00(key), m_04(value) {}
	fn_0060be49_elem(const fn_0060be49_elem&);

	long m_00;
	std::string m_04;
};

void fn_0060be1c(fn_0060be49_elem* _P, const fn_0060be49_elem& _V);

// HYPOTHESIS: a tree destructor, as 0x005fb0e4, of a tree whose types are not known; its range
// erase is 0x0060b926, so the tree stands alone here with only what this touches.
struct fn_0060b887_node
{
	fn_0060b887_node* m_left;
	fn_0060b887_node* m_parent;
	fn_0060b887_node* m_right;
};

struct fn_0060b887_iterator
{
	fn_0060b887_iterator() {}
	fn_0060b887_iterator(fn_0060b887_node* p) : m_ptr(p) {}
	void fn_0052aad3();
	fn_0060b887_iterator operator++(int) { fn_0060b887_iterator tmp = *this; fn_0052aad3(); return tmp; }
	bool operator!=(const fn_0060b887_iterator& other) const { return m_ptr != other.m_ptr; }
	fn_0060b887_node* m_ptr;
};

class fn_0060b887_tree
{
public:
	~fn_0060b887_tree();
	void fn_0060bca0(fn_0060b887_node* n);
	fn_0060b887_iterator fn_0060b926(fn_0060b887_iterator first, fn_0060b887_iterator last);
	fn_0060b887_iterator fn_0060ba35(fn_0060b887_iterator where);
	fn_0060b887_iterator begin() { return fn_0060b887_iterator(m_head->m_left); }
	fn_0060b887_iterator end() { return fn_0060b887_iterator(m_head); }

	char m_00[4];
	fn_0060b887_node* m_head;
	fn_0060b887_node* m_nil;
	char m_0c[4];
	int m_size;
};

// HYPOTHESIS: the unique-key tree of a 4-byte key whose _Insert is 0x0060bcd8.
struct fn_0060bcd8_node
{
	fn_0060bcd8_node* m_0x00;
	fn_0060bcd8_node* m_0x04;
	fn_0060bcd8_node* m_0x08;
	int m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_0060bcd8_iterator
{
	fn_0060bcd8_iterator() {}
	fn_0060bcd8_iterator(fn_0060bcd8_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_0060bcd8_node* m_0x00;
};

struct fn_0060b99a_result
{
	fn_0060b99a_result(const fn_0060bcd8_iterator& a, bool b) : first(a), second(b) {}
	fn_0060bcd8_iterator first;
	bool second;
};

class fn_0060bcd8_map
{
public:
	fn_0060b99a_result fn_0060b99a(fn_0060be49_elem* value);
	fn_0060bcd8_iterator fn_0060bcd8(fn_0060bcd8_node* x, fn_0060bcd8_node* y, fn_0060be49_elem* value);
	char m_0x00[4];
	fn_0060bcd8_node* m_0x04;
	fn_0060bcd8_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_0060bcd8_node* x);
	void fn_00558526(fn_0060bcd8_node* x);
};

// HYPOTHESIS: the library's map operator[] on the class's text map, as 0x005d0d65; the node holds
// the text at +0x10.
// MATCH-ONLY: the casts name the tree insert 0x0060b99a as it is claimed.
// FUNCTION: STARFLEETOP 0x0060b7f4
std::string& c_0060b6d0::fn_0060b7f4( int* key )
{
	fn_0060b99a_result r = reinterpret_cast<fn_0060bcd8_map*>(this)->fn_0060b99a( &fn_0060be49_elem( *(const long*)key, std::string() ) );
	return *(std::string*)r.first.m_0x00->m_0x10;
}

// FUNCTION: STARFLEETOP 0x0060b887
fn_0060b887_tree::~fn_0060b887_tree()
{
	fn_0060b926(begin(), end());
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// HYPOTHESIS: an unnamed class, the one field_4 points to; only its destructor at 0x0060b661 is used.
class fn_0060b661_object
{
public:
	~fn_0060b661_object();
};

// FUNCTION: STARFLEETOP 0x0060b8bf
fn_0060b5e6_Object &fn_0060b5e6_Object::operator=( const fn_0060b5e6_Object &other ) throw()
{
	if (field_4 != other.field_4)
	{
		if (field_0)
			delete reinterpret_cast<fn_0060b661_object*>(field_4);
		field_0 = other.field_0;
		long value = other.field_4;
		const_cast<fn_0060b5e6_Object&>(other).field_0 = false;
		field_4 = value;
	}
	else if (other.field_0)
	{
		field_0 = true;
		const_cast<fn_0060b5e6_Object&>(other).field_0 = false;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x0060b909
fn_0060b5e6_Object::~fn_0060b5e6_Object()
{
	if (field_0)
		delete reinterpret_cast<fn_0060b661_object*>(field_4);
}

// HYPOTHESIS: the library's tree range erase for the same tree; 0x0060bca0 erases a subtree and
// 0x0060ba35 one element.
// FUNCTION: STARFLEETOP 0x0060b926
fn_0060b887_iterator fn_0060b887_tree::fn_0060b926(fn_0060b887_iterator first, fn_0060b887_iterator last)
{
	if (m_size == 0 || first != begin() || last != end())
	{
		while (first != last)
			fn_0060ba35(first++);
		return first;
	}
	fn_0060bca0(m_head->m_parent);
	m_head->m_parent = m_nil, m_size = 0;
	m_head->m_left = m_head, m_head->m_right = m_head;
	return begin();
}

// HYPOTHESIS: the single-element insert of that tree, as 0x005f3dfb.
// FUNCTION: STARFLEETOP 0x0060b99a
fn_0060b99a_result fn_0060bcd8_map::fn_0060b99a(fn_0060be49_elem* value)
{
	fn_0060bcd8_node* x = m_0x04->m_0x04;
	fn_0060bcd8_node* y = m_0x04;
	bool comp = true;
	while (x != m_0x08)
	{
		y = x;
		comp = *(const int*)value < x->m_0x0c;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (m_0x0c)
		return fn_0060b99a_result(fn_0060bcd8(x, y, value), true);
	fn_0060bcd8_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == m_0x04->m_0x00)
		return fn_0060b99a_result(fn_0060bcd8(x, y, value), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c < *(const int*)value)
		return fn_0060b99a_result(fn_0060bcd8(x, y, value), true);
	return fn_0060b99a_result(j, false);
}

// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x21), as
// in unsorted/fn_005FB000.cpp.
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

// HYPOTHESIS: the library's single-element erase of that set, as 0x005fb47a; the node's value is
// destroyed through 0x005c8c2f.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0060ba35
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::iterator std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::erase( iterator _P )
{
	// MATCH-ONLY: the nil node is read from the object (+0x8), a node's nil flag from +0x21, its
	// colour from +0x20 and the size from +0x10, where the original's library kept them.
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
	((fn_0052aa9b_value*)( (char*)_Y + 0xc ))->~fn_0052aa9b_value();
	::operator delete( _Y );
	--*(size_type*)( (char*)this + 0x10 );
	return ( _P );
}

// HYPOTHESIS: that tree's recursive erase; the node's value, at +0xc, is destroyed as an
// nChat::tChannelSeed (0x005c8c2f).
// MATCH-ONLY: fn_0052aa9b_value stands for that class, as in unsorted/fn_0052A000.cpp.
// FUNCTION: STARFLEETOP 0x0060bca0
void fn_0060b887_tree::fn_0060bca0(fn_0060b887_node* n)
{
	for (fn_0060b887_node* p = n; p != m_nil; n = p)
	{
		fn_0060bca0(p->m_right);
		p = p->m_left;
		((fn_0052aa9b_value*)(n + 1))->~fn_0052aa9b_value();
		::operator delete(n);
	}
}

// HYPOTHESIS: the unique-key tree's _Insert, as 0x005d0fb7 and 0x005fb867, for a 4-byte key; the
// value is copied by 0x0060be1c. 0x00556fd0 and 0x00558526 are the rotations.
// FUNCTION: STARFLEETOP 0x0060bcd8
fn_0060bcd8_iterator fn_0060bcd8_map::fn_0060bcd8(fn_0060bcd8_node* x, fn_0060bcd8_node* y, fn_0060be49_elem* value)
{
	fn_0060bcd8_node* z = new fn_0060bcd8_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_0060be1c((fn_0060be49_elem*)&z->m_0x0c, *value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || *(const int*)value < y->m_0x0c)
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
	return fn_0060bcd8_iterator(z);
}

// FUNCTION: STARFLEETOP 0x0060be1c
void fn_0060be1c(fn_0060be49_elem* _P, const fn_0060be49_elem& _V)
{
	new ((void*)_P) fn_0060be49_elem(_V);
}

// HYPOTHESIS: the element is a pair of a 4-byte key and a string.
// FUNCTION: STARFLEETOP 0x0060be49
fn_0060be49_elem::fn_0060be49_elem(const fn_0060be49_elem& other)
	: m_00(other.m_00), m_04(other.m_04)
{
}

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060be96
void fn_0060be96()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060beb7
void fn_0060beb7()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the atexit registration of the matrix below; its destructor is the empty one at
// 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060bed8
void fn_0060bed8()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x0060bee9
tMatrix g_00c3a6b8;

// HYPOTHESIS: the atexit registration of the matrix below; its destructor is the empty one at
// 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060bf10
void fn_0060bf10()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x0060bf21
tMatrix g_00c3a700;

unsigned int __fastcall fn_006078f5( const unsigned char* p );

// HYPOTHESIS: 29 three-byte entries at 0x007b6338 and the values read from them, at 0x00c3a744;
// their names are not known.
extern const unsigned char g_007b6338[29][3];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c3a744_VALUE { \
	fn_006078f5( g_007b6338[0] ), \
	fn_006078f5( g_007b6338[1] ), \
	fn_006078f5( g_007b6338[2] ), \
	fn_006078f5( g_007b6338[3] ), \
	fn_006078f5( g_007b6338[4] ), \
	fn_006078f5( g_007b6338[5] ), \
	fn_006078f5( g_007b6338[6] ), \
	fn_006078f5( g_007b6338[7] ), \
	fn_006078f5( g_007b6338[8] ), \
	fn_006078f5( g_007b6338[9] ), \
	fn_006078f5( g_007b6338[10] ), \
	fn_006078f5( g_007b6338[11] ), \
	fn_006078f5( g_007b6338[12] ), \
	fn_006078f5( g_007b6338[13] ), \
	fn_006078f5( g_007b6338[14] ), \
	fn_006078f5( g_007b6338[15] ), \
	fn_006078f5( g_007b6338[16] ), \
	fn_006078f5( g_007b6338[17] ), \
	fn_006078f5( g_007b6338[18] ), \
	fn_006078f5( g_007b6338[19] ), \
	fn_006078f5( g_007b6338[20] ), \
	fn_006078f5( g_007b6338[21] ), \
	fn_006078f5( g_007b6338[22] ), \
	fn_006078f5( g_007b6338[23] ), \
	fn_006078f5( g_007b6338[24] ), \
	fn_006078f5( g_007b6338[25] ), \
	fn_006078f5( g_007b6338[26] ), \
	fn_006078f5( g_007b6338[27] ), \
	fn_006078f5( g_007b6338[28] ) }

typedef unsigned int UINT;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x0060bf38
UINT g_00c3a744[29] = g_00c3a744_VALUE;

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060c101
void fn_0060c101()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060c122
void fn_0060c122()
{
	atexit( fn_004bd431 );
}
