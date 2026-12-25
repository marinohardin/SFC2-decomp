// Unit:      unsorted/fn_0042D5FF.cpp
// Functions: 0x0042d5ff to 0x0042dd36, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <ctype.h>
#include <list>
#include <stdio.h>
#include <string.h>
#include <xstring>
#include "unsorted/fn_0042d5ff_owner.h"
#include "unsorted/fn_005f762d_object.h"

// HYPOTHESIS: the checksum of one file, computed on the first call.
// FUNCTION: STARFLEETOP 0x0042d5ff
int fn_0042d5ff_owner::fn_0042d5ff()
{
	if ( field_0x424 == 0xdeadbeef )
	{
		std::string name( "assets\\models\\model.siz" );
		field_0x424 = CalcFileCRC( name );
	}
	return field_0x424;
}

// HYPOTHESIS: whether the file's checksum differs from the one kept at +0x424.
// FUNCTION: STARFLEETOP 0x0042d67b
bool fn_0042d5ff_owner::fn_0042d67b()
{
	std::string name( "assets\\models\\model.siz" );
	return CalcFileCRC( name ) != field_0x424;
}

// HYPOTHESIS: the size of the model with the file name, or zero; the file of sizes is read on the
// first call.
// FUNCTION: STARFLEETOP 0x0042d6ec
float fn_0042d5ff_owner::fn_0042d6ec( std::string name )
{
	for( unsigned int i = 0; i < name.size(); i++ )
	{
		if( name[i] == '/' )
			name[i] = '\\';
		else
			name[i] = toupper( name[i] );
	}
	if( field_0x410.empty() )
	{
		FILE *file = fopen( "assets/models/model.siz", "r" );
		if( file == 0 )
			return 0.0f;
		char line[128];
		while( fgets( line, sizeof( line ), file ) )
		{
			char model[128];
			float size;
			sscanf( line, "%s\t%f", model, &size );
			field_0x410[model] = size;
		}
		fclose( file );
	}
	// MATCH-ONLY: the block lets the iterator share its stack slot with the size read above.
	{
		std::map< std::string, float >::iterator it = field_0x410.find( name );
		return it == field_0x410.end() ? 0.0f : it->second;
	}
}

// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_0042d9ec_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
	};
	struct iterator
	{
		iterator() {}
		iterator( node* p ) : mPtr( p ) {}
		void fn_0052aad3();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		node* mPtr;
	};
	~fn_0042d9ec_tree();
	iterator fn_0042d9ec( iterator first, iterator last );
	iterator fn_0055dd78( iterator it );
	void fn_0042db44( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

// HYPOTHESIS: a unique-key tree insert (std::set style) and its link-and-rebalance step; the
// element is the one fn_0042dd36 constructs, compared as a string. Names unknown.
struct fn_0055fe12_elem;
void fn_0042dd36(fn_0055fe12_elem* _P, const fn_0055fe12_elem& _V);

struct fn_0042da9a_key
{
	char m_0x00[0x14];
	int fn_0040651e(const fn_0042da9a_key& other) const;
};

struct fn_0042da9a_node
{
	fn_0042da9a_node* m_0x00;
	fn_0042da9a_node* m_0x04;
	fn_0042da9a_node* m_0x08;
	fn_0042da9a_key m_0x0c;
	bool m_0x20;
	bool m_0x21;
};

struct fn_0042da9a_iterator
{
	fn_0042da9a_iterator() {}
	fn_0042da9a_iterator(fn_0042da9a_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_0042da9a_node* m_0x00;
};

struct fn_0042da9a_result
{
	fn_0042da9a_result(const fn_0042da9a_iterator& a, bool b) : first(a), second(b) {}
	fn_0042da9a_iterator first;
	bool second;
};

class fn_0042da9a_map
{
public:
	fn_0042da9a_result fn_0042da9a(const fn_0042da9a_key& value);
	fn_0042da9a_iterator fn_0042db7c(fn_0042da9a_node* x, fn_0042da9a_node* y, const fn_0042da9a_key& value);
	float& fn_0042d920(const std::string& key);
	fn_0042da9a_node* fn_0042dcc6(const std::string& key) const;
	char m_0x00[4];
	fn_0042da9a_node* m_0x04;
	fn_0042da9a_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_0042da9a_node* x);
	void fn_00558526(fn_0042da9a_node* x);
};

// MATCH-ONLY: declares the specialization defined below before its use.
template<> std::list<std::string>::iterator std::list<std::string>::erase( iterator _P );

// MATCH-ONLY: declares the specialization of the node allocation before its use.
template<> std::list<long>::_Nodeptr std::list<long>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// MATCH-ONLY: named out here; inside list's own scope "allocator" is its member.
typedef std::list<std::string> fn_0042d8e8_strings;

// HYPOTHESIS: the element type is long, as tModelMgr's list declares it.
// FUNCTION: STARFLEETOP 0x0042d8e8
template<> std::list<long>::~list()
{
	// MATCH-ONLY: the range erase, written out; the call goes to the body the linker shares with the
	// list of strings.
	iterator _F = begin(), _L = end();
	while (_F != _L)
	{
		iterator _P = _F++;
		( (fn_0042d8e8_strings*)this )->erase( *(fn_0042d8e8_strings::iterator*)&_P );
	}
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}
template class std::list<long>;	// MATCH-ONLY: makes VC6 emit the destructor above

// HYPOTHESIS: the subscript of a map from a string to a float, over the tree above.
// FUNCTION: STARFLEETOP 0x0042d920
float& fn_0042da9a_map::fn_0042d920(const std::string& key)
{
	fn_0042da9a_result result = fn_0042da9a( (const fn_0042da9a_key&)(const std::pair<const std::string, float>&)std::pair<const std::string, float>( key, 0.0f ) );
	return ((std::pair<const std::string, float>&)result.first.m_0x00->m_0x0c).second;
}

// HYPOTHESIS: the tree's destructor.
// FUNCTION: STARFLEETOP 0x0042d990
fn_0042d9ec_tree::~fn_0042d9ec_tree()
{
	fn_0042d9ec( iterator( mHead->left ), iterator( mHead ) );
	operator delete( mHead );
	mHead = 0;
	mSize = 0;
	operator delete( mNil );
	mNil = 0;
}

// HYPOTHESIS: the table names the list's element long, as tModelMgr declares it, but the node is
// 0x18 bytes: the element here is 16 bytes (the lists that call it share the body).
// MATCH-ONLY: the library's _Buynode written as a specialization with that node size.
// FUNCTION: STARFLEETOP 0x0042d9c8
template<> std::list<long>::_Nodeptr std::list<long>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 0x18 );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return _S;
}

// FUNCTION: STARFLEETOP 0x0042d9ec
fn_0042d9ec_tree::iterator fn_0042d9ec_tree::fn_0042d9ec( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_0042db44( mHead->parent );
		mHead->parent = mNil;
		mSize = 0;
		mHead->left = mHead;
		mHead->right = mHead;
		first = iterator( mHead->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_0052aad3();
			fn_0055dd78( it );
		}
	}
	return first;
}

// HYPOTHESIS: the element type is std::string, from the node's size and destructor.
// MATCH-ONLY: the library's erase written as a specialization so that its body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042da60
template<>
std::list<std::string>::iterator std::list<std::string>::erase( iterator _P )
{
	_Nodeptr _S = (_P++)._Mynode();
	_Acc::_Next(_Acc::_Prev(_S)) = _Acc::_Next(_S);
	_Acc::_Prev(_Acc::_Next(_S)) = _Acc::_Prev(_S);
	allocator.destroy(&_Acc::_Value(_S));
	_Freenode(_S);
	--_Size;
	return (_P);
}
template class std::list<std::string>;	// MATCH-ONLY: makes VC6 emit the erase above out of line

// FUNCTION: STARFLEETOP 0x0042da9a
fn_0042da9a_result fn_0042da9a_map::fn_0042da9a(const fn_0042da9a_key& value)
{
	fn_0042da9a_node* x = m_0x04->m_0x04;
	fn_0042da9a_node* y = m_0x04;
	bool comp = true;
	while (x != m_0x08)
	{
		y = x;
		comp = value.fn_0040651e(x->m_0x0c) < 0;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (m_0x0c)
		return fn_0042da9a_result(fn_0042db7c(x, y, value), true);
	fn_0042da9a_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == m_0x04->m_0x00)
		return fn_0042da9a_result(fn_0042db7c(x, y, value), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c.fn_0040651e(value) < 0)
		return fn_0042da9a_result(fn_0042db7c(x, y, value), true);
	return fn_0042da9a_result(j, false);
}

// HYPOTHESIS: the recursive erase of a subtree of the tree above; 0x005f762d destroys the value.
// FUNCTION: STARFLEETOP 0x0042db44
void fn_0042d9ec_tree::fn_0042db44( node* x )
{
	for ( node* y = x; y != mNil; x = y )
	{
		fn_0042db44( y->right );
		y = y->left;
		((fn_005f762d_object*)( x + 1 ))->~fn_005f762d_object();
		operator delete( x );
	}
}

// FUNCTION: STARFLEETOP 0x0042db7c
fn_0042da9a_iterator fn_0042da9a_map::fn_0042db7c(fn_0042da9a_node* x, fn_0042da9a_node* y, const fn_0042da9a_key& value)
{
	fn_0042da9a_node* z = new fn_0042da9a_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_0042dd36((fn_0055fe12_elem*)&z->m_0x0c, (const fn_0055fe12_elem&)value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || value.fn_0040651e(y->m_0x0c) < 0)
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
	return fn_0042da9a_iterator(z);
}

// HYPOTHESIS: the lower bound (_Lbound) of the tree above.
// FUNCTION: STARFLEETOP 0x0042dcc6
fn_0042da9a_node* fn_0042da9a_map::fn_0042dcc6(const std::string& key) const
{
	fn_0042da9a_node* x = m_0x04->m_0x04;
	fn_0042da9a_node* y = m_0x04;
	while (x != m_0x08)
	{
		if (((const std::string&)x->m_0x0c).compare(key) < 0)
			x = x->m_0x08;
		else
		{
			y = x;
			x = x->m_0x00;
		}
	}
	return y;
}

// HYPOTHESIS: the iterator's decrement (_Dec) of the tree above.
// FUNCTION: STARFLEETOP 0x0042dcfb
void fn_0042da9a_iterator::fn_0042dcfb()
{
	if( !m_0x00->m_0x20 && m_0x00->m_0x04->m_0x04 == m_0x00 )
		m_0x00 = m_0x00->m_0x08;
	else if( !m_0x00->m_0x00->m_0x21 )
	{
		fn_0042da9a_node* p = m_0x00->m_0x00;
		while( !p->m_0x08->m_0x21 )
			p = p->m_0x08;
		m_0x00 = p;
	}
	else
	{
		fn_0042da9a_node* p;
		while( m_0x00 == ( p = m_0x00->m_0x04 )->m_0x00 )
			m_0x00 = p;
		m_0x00 = p;
	}
}

#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0055fe12.
struct fn_0055fe12_elem
{
	fn_0055fe12_elem(const fn_0055fe12_elem&);
};

// FUNCTION: STARFLEETOP 0x0042dd36
void fn_0042dd36(fn_0055fe12_elem* _P, const fn_0055fe12_elem& _V)
{
	new ((void*)_P) fn_0055fe12_elem(_V);
}
