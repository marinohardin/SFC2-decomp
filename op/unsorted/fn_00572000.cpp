// Unit:      unsorted/fn_00572000.cpp
// Functions: 0x005720aa to 0x00572b30, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the tree _Insert of 0x005fb867, for an int key; 0x005728e6 copies the value.
struct fn_005727a2_key
{
	int m_0x00;
};

struct fn_005727a2_node
{
	fn_005727a2_node* m_0x00;
	fn_005727a2_node* m_0x04;
	fn_005727a2_node* m_0x08;
	fn_005727a2_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_005727a2_iterator
{
	fn_005727a2_iterator() {}
	fn_005727a2_iterator(fn_005727a2_node* p) : m_0x00(p) {}
	fn_005727a2_node* m_0x00;
};

class fn_005727a2_map
{
public:
	fn_005727a2_iterator fn_005727a2(fn_005727a2_node* x, fn_005727a2_node* y, fn_005727a2_key* value);
	char m_0x00[4];
	fn_005727a2_node* m_0x04;
	fn_005727a2_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_005727a2_node* x);
	void fn_00558526(fn_005727a2_node* x);
};

void fn_005728e6(fn_005727a2_key* dest, fn_005727a2_key* src);

// FUNCTION: STARFLEETOP 0x005727a2
fn_005727a2_iterator fn_005727a2_map::fn_005727a2(fn_005727a2_node* x, fn_005727a2_node* y, fn_005727a2_key* value)
{
	fn_005727a2_node* z = new fn_005727a2_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_005728e6(&z->m_0x0c, value);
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
	return fn_005727a2_iterator(z);
}

#include <new>

#include "unsorted/tPreparedMissions.h"
#include "unsorted/tMetaMapDesc.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: the element of the vector at 0x00571e33 (unsorted/fn_00571000.cpp).
class fn_00571e33_elem;

// HYPOTHESIS: a reduced declaration of the vector of pointers whose copy constructor is
// 0x00571b81 (unsorted/fn_00571000.cpp).
struct fn_00571b81_vector
{
	fn_00571b81_vector(const fn_00571b81_vector& x);
	char m_00[0x10];
};

// HYPOTHESIS: the value the tree at 0x005727a2 holds: the int key, then that vector.
struct fn_005728e6_value
{
	int m_0x00;
	fn_00571b81_vector m_0x04;
};

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005728e6
void fn_005728e6(fn_005727a2_key* dest, fn_005727a2_key* src)
{
	new ((void*)dest) fn_005728e6_value(*(const fn_005728e6_value*)src);
}

// HYPOTHESIS: the library allocator's construct() instantiation for the 0x98-byte element.
// MATCH-ONLY: the callers name the element fn_00571e33_elem; the constructor called is tPreparedMissions'.
// FUNCTION: STARFLEETOP 0x00572965
void fn_00572965(fn_00571e33_elem* _P, const fn_00571e33_elem& _V)
{
	new ((void*)_P) tPreparedMissions((const tPreparedMissions&)_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tMetaMapDesc.
// FUNCTION: STARFLEETOP 0x00572992
void fn_00572992(tMetaMapDesc* _P, const tMetaMapDesc& _V)
{
	new ((void*)_P) tMetaMapDesc(_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tPoliticalTensionMatrix.
// FUNCTION: STARFLEETOP 0x005729bf
void fn_005729bf(tPoliticalTensionMatrix* _P, const tPoliticalTensionMatrix& _V)
{
	new ((void*)_P) tPoliticalTensionMatrix(_V);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a3d
void fn_00572a3d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a49
void fn_00572a49()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a55
void fn_00572a55()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a61
void fn_00572a61()
{
	atexit(fn_004bd431);
}

#include <vector>

// HYPOTHESIS: a 0x20-byte element of the vector copied below; its real type is not known.
struct fn_00572ac3_elem
{
	char	pad00[0x20];
};

// HYPOTHESIS: the out-of-line element copy construction 0x0053c357 (the library's _Construct).
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src );

// MATCH-ONLY: the library's copy constructor of std::vector< fn_00572ac3_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00572ac3
template<>
std::vector< fn_00572ac3_elem >::vector( const std::vector< fn_00572ac3_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_00572ac3_elem* last = x._Last;
	fn_00572ac3_elem* src = x._First;
	fn_00572ac3_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		fn_0053c357( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< fn_00572ac3_elem > fn_00572ac3_use( const std::vector< fn_00572ac3_elem >& x )
{
	return x;
}
