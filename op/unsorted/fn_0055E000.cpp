// Unit:      unsorted/fn_0055E000.cpp
// Functions: 0x0055e064 to 0x0055e326, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp
#include <new>

#define DATASTORE_OUT_OF_LINE_STRING_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line tInput::Get (0x0042a309)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/fn_0055e1fd_elem.h"
#include "unsorted/fn_0055dca2_tree.h"

// HYPOTHESIS: the _Erase of the tree whose range erase is 0x0055dca2; the node's value, at +0xc,
// is destroyed by 0x005f762d.
#include "unsorted/fn_005f762d_object.h"





// The node and the tree are in unsorted/fn_0055e064_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0055e064_tree.h"













// FUNCTION: STARFLEETOP 0x0055e064
void fn_0055e064_tree::fn_0055e064( fn_0055e064_node* node )
{
	fn_0055e064_node* next = node;
	if( node != m_nil )
	{
		do
		{
			fn_0055e064( next->right );
			next = next->left;
			((fn_005f762d_object*)( node + 1 ))->~fn_005f762d_object();
			::operator delete( node );
			node = next;
		} while( next != m_nil );
	}
}

// HYPOTHESIS: the value of a map from a string to a flag (the library's pair); the library allocator
// construct() instantiation for it is 0x0055e1a0 and its copy constructor 0x0055e1cd.
struct fn_0055e1cd_elem
{
	fn_0055e1cd_elem(const fn_0055e1cd_elem&);
	std::string first;
	bool second;
};

// HYPOTHESIS: the map's tree, as far as its writer reads it; the value is at +0xc of a node.
struct fn_0055e09c_node
{
	fn_0055e09c_node* left;
	fn_0055e09c_node* parent;
	fn_0055e09c_node* right;
	char value[0x14];
};

struct fn_0055e09c_map
{
	char f00[4];
	fn_0055e09c_node* head;
	char f08[8];
	int32u size;
};

// FUNCTION: STARFLEETOP 0x0055e09c
nDataStore::tOutput& fn_0055e09c( nDataStore::tOutput& output, const std::string* value )
{
	const fn_0055e09c_map* map = (const fn_0055e09c_map*)value;
	int32u size = map->size;
	output.Write( (const byte*)&size, sizeof( size ) );

	fn_0052aad3_Iterator i;
	for( i.ptr = (fn_0052aad3_Node*)map->head->left; i.ptr != (fn_0052aad3_Node*)map->head; i.fn_0052aad3() )
	{
		const fn_0055e1cd_elem* element = (const fn_0055e1cd_elem*)((fn_0055e09c_node*)i.ptr)->value;
		output << element->first << element->second;
	}

	return output;
}

// FUNCTION: STARFLEETOP 0x0055e108
nDataStore::tInput& fn_0055e108( nDataStore::tInput& input, std::string* value )
{
	fn_0055e1fd_elem* map = (fn_0055e1fd_elem*)value;	// HYPOTHESIS: the parameter is the map, as in 0x0055e09c.
	map->fn_0055e268();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		std::string first;
		bool second;
		input >> first >> second;
		*map->fn_0055e1fd( (int)&first ) = second;
	}

	return input;
}

// FUNCTION: STARFLEETOP 0x0055e1a0
void fn_0055e1a0(fn_0055e1cd_elem* _P, const fn_0055e1cd_elem& _V)
{
	new ((void*)_P) fn_0055e1cd_elem(_V);
}

// FUNCTION: STARFLEETOP 0x0055e1cd
fn_0055e1cd_elem::fn_0055e1cd_elem(const fn_0055e1cd_elem& _X)
	: first(_X.first), second(_X.second)
{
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
	void fn_0042dcfb();
	fn_0055e326_node* m_0x00;
};

struct fn_0055e27c_result
{
	fn_0055e27c_result(const fn_0055e326_iterator& a, bool b) : first(a), second(b) {}
	fn_0055e326_iterator first;
	bool second;
};

class fn_0055e326_map
{
public:
	fn_0055e27c_result fn_0055e27c(fn_0055e326_key* value);
	fn_0055e326_iterator fn_0055e326(fn_0055e326_node* x, fn_0055e326_node* y, fn_0055e326_key* value);
	char m_0x00[4];
	fn_0055e326_node* m_0x04;
	fn_0055e326_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_0055e326_node* x);
	void fn_00558526(fn_0055e326_node* x);
};

// MATCH-ONLY: the library's _Tidy (0x005da20a) with throw(), as in unsorted/nDatabase__tID.cpp: the
// original sets no exception state before the string of 0x0055e1fd is destroyed.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if ( !_Built || _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// HYPOTHESIS: the library map's operator[]; the pair it inserts is the value_type of a string key
// and a flag, and fn_0055e27c is the tree's insert.
// FUNCTION: STARFLEETOP 0x0055e1fd
bool* fn_0055e1fd_elem::fn_0055e1fd(int a1)
{
	fn_0055e27c_result r = ((fn_0055e326_map*)this)->fn_0055e27c(
		(fn_0055e326_key*)&std::pair<const std::string, bool>(*(const std::string*)a1, false));
	return &((std::pair<const std::string, bool>*)&r.first.m_0x00->m_0x0c)->second;
}

// HYPOTHESIS: the map's clear: erases the whole range of the tree whose range erase is 0x0055dca2.
// FUNCTION: STARFLEETOP 0x0055e268
void fn_0055e1fd_elem::fn_0055e268()
{
	fn_0055dca2_tree* tree = (fn_0055dca2_tree*)this;
	tree->erase( tree->begin(), tree->end() );
}

// HYPOTHESIS: the tree's single-element insert, as 0x004d2cca, for a string key.
// FUNCTION: STARFLEETOP 0x0055e27c
fn_0055e27c_result fn_0055e326_map::fn_0055e27c(fn_0055e326_key* value)
{
	fn_0055e326_node* x = m_0x04->m_0x04;
	fn_0055e326_node* y = m_0x04;
	bool comp = true;
	while (x != m_0x08)
	{
		y = x;
		comp = value->fn_0040651e(x->m_0x0c) < 0;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (m_0x0c)
		return fn_0055e27c_result(fn_0055e326(x, y, value), true);
	fn_0055e326_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == m_0x04->m_0x00)
		return fn_0055e27c_result(fn_0055e326(x, y, value), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c.fn_0040651e(*value) < 0)
		return fn_0055e27c_result(fn_0055e326(x, y, value), true);
	return fn_0055e27c_result(j, false);
}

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

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055e485
void fn_0055e485() { atexit( fn_004bd431 ); }
