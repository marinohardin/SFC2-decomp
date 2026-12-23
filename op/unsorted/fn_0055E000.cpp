// Unit:      unsorted/fn_0055E000.cpp
// Functions: 0x0055e064 to 0x0055e326, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include <map>

// HYPOTHESIS: the _Erase of the tree whose range erase is 0x0055dca2; the node's value, at +0xc,
// is destroyed by 0x005f762d.
class fn_005f762d_object
{
public:
	~fn_005f762d_object();
};

struct fn_0055e064_node
{
	fn_0055e064_node*	left;
	fn_0055e064_node*	parent;
	fn_0055e064_node*	right;
};

// MATCH-ONLY: written as a specialization; the nil node is at +0x8 in the original's library.
// FUNCTION: STARFLEETOP 0x0055e064
template<> void std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >::_Erase( _Nodeptr _X )
{
	// MATCH-ONLY: the argument's own slot is the node pointer, as in the library's loop.
	fn_0055e064_node*& node = (fn_0055e064_node*&)_X;
	fn_0055e064_node* next = node;
	if( node != *(fn_0055e064_node**)( (char*)this + 8 ) )
	{
		do
		{
			_Erase( (_Nodeptr)next->right );
			next = next->left;
			((fn_005f762d_object*)( node + 1 ))->~fn_005f762d_object();
			::operator delete( node );
			node = next;
		} while( next != *(fn_0055e064_node**)( (char*)this + 8 ) );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
class fn_0055e064_use : public std::_Tree<unsigned long, std::pair<const unsigned long, unsigned long>, std::map<unsigned long, unsigned long>::_Kfn, std::less<unsigned long>, std::allocator<unsigned long> >
{
public:
	void fn_0055e064_call();
};

void fn_0055e064_use::fn_0055e064_call()
{
	_Erase( 0 );
}

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0055e1cd.
struct fn_0055e1cd_elem
{
	fn_0055e1cd_elem(const fn_0055e1cd_elem&);
};

// FUNCTION: STARFLEETOP 0x0055e1a0
void fn_0055e1a0(fn_0055e1cd_elem* _P, const fn_0055e1cd_elem& _V)
{
	new ((void*)_P) fn_0055e1cd_elem(_V);
}

// HYPOTHESIS: the unique-key tree's _Insert of 0x004d2ebe, for a string key; the value is copied
// by 0x0055e1a0.
struct fn_0055e326_key
{
	int m_0x00;
	int fn_0040651e(const fn_0055e326_key& other) const;
};

struct fn_0055e326_node
{
	fn_0055e326_node* m_0x00;
	fn_0055e326_node* m_0x04;
	fn_0055e326_node* m_0x08;
	fn_0055e326_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_0055e326_iterator
{
	fn_0055e326_iterator() {}
	fn_0055e326_iterator(fn_0055e326_node* p) : m_0x00(p) {}
	fn_0055e326_node* m_0x00;
};

class fn_0055e326_map
{
public:
	fn_0055e326_iterator fn_0055e326(fn_0055e326_node* x, fn_0055e326_node* y, fn_0055e326_key* value);
	char m_0x00[4];
	fn_0055e326_node* m_0x04;
	fn_0055e326_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_0055e326_node* x);
	void fn_00558526(fn_0055e326_node* x);
};

// FUNCTION: STARFLEETOP 0x0055e326
fn_0055e326_iterator fn_0055e326_map::fn_0055e326(fn_0055e326_node* x, fn_0055e326_node* y, fn_0055e326_key* value)
{
	fn_0055e326_node* z = new fn_0055e326_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_0055e1a0((fn_0055e1cd_elem*)&z->m_0x0c, *(const fn_0055e1cd_elem*)value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || value->fn_0040651e(y->m_0x0c) < 0)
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
	return fn_0055e326_iterator(z);
}
