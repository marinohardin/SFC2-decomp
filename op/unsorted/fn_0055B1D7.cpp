// Unit:      unsorted/fn_0055B1D7.cpp
// Functions: 0x0055b1d7 to 0x0055be88, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp (0x00428313)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include <map>
#include <string>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tStoresState.h"
#include "unsorted/fn_0055b247_tree.h"







































#include "unsorted/fn_0055b36d_tree.h"


































#include "unsorted/fn_0053aab4_copy.h"
#include "unsorted/fn_005f3dfb_tree.h"

// FUNCTION: STARFLEETOP 0x0055b1d7
void fn_0055b247_tree::fn_0055b1d7()
{
	erase( iterator( m_head->left ), iterator( m_head ) );
	::operator delete( m_head );
	m_head = 0;
	m_size = 0;
	::operator delete( m_nil );
	m_nil = 0;
}

// FUNCTION: STARFLEETOP 0x0055b20f
void fn_0055b36d_tree::fn_0055b20f()
{
	erase( iterator( m_head->left ), iterator( m_head ) );
	::operator delete( m_head );
	m_head = 0;
	m_size = 0;
	::operator delete( m_nil );
	m_nil = 0;
}

// FUNCTION: STARFLEETOP 0x0055b247
fn_0055b247_tree::iterator fn_0055b247_tree::erase( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			fn_0055b4ec( first++ );
		return first;
	}
	else
	{
		fn_0055b7d8( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}

// HYPOTHESIS: the library's tree _Copy of a subtree; the tree and the value's members are not
// known, only the node's size and the offsets of the value, the colour and the nil flag.
struct fn_0055b757_Node
{
	fn_0055b757_Node* m00_left;
	fn_0055b757_Node* m04_parent;
	fn_0055b757_Node* m08_right;
	char m0c_value[0x20];
	char m2c_color;
	char m2d_isnil;
};

class fn_0055b757_Tree
{
public:
	fn_0055b757_Node* fn_0055b757(fn_0055b757_Node* x, fn_0055b757_Node* parent);
	void fn_0055b2bb(const fn_0055b757_Tree& other);

	char m00_pad[0x8];
	fn_0055b757_Node* m08_head;
};

// FUNCTION: STARFLEETOP 0x0055b2bb
void fn_0055b757_Tree::fn_0055b2bb( const fn_0055b757_Tree& other )
{
#define FN_COPY( x, p ) ((fn_0055b757_Tree*)this)->fn_0055b757((fn_0055b757_Node*)(x), (fn_0055b757_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x2d, other, FN_COPY )
#undef FN_COPY
}

// HYPOTHESIS: the library's _Buynode(parent, colour) of that tree, with the node of 0x0055b757.
inline fn_0055b757_Node* fn_0055b31d_Buynode( fn_0055b757_Node* parent, char color )
{
	fn_0055b757_Node* y = (fn_0055b757_Node*)operator new( sizeof(fn_0055b757_Node) );
	y->m04_parent = parent;
	y->m2c_color = color;
	y->m2d_isnil = 0;
	return y;
}

// FUNCTION: STARFLEETOP 0x0055b31d
void fn_0055b247_tree::fn_0055b31d()
{
#define FN_NIL ((fn_0055b757_Node*&)m_nil)
#define FN_HEAD ((fn_0055b757_Node*&)m_head)
	FN_NIL = fn_0055b31d_Buynode( 0, 1 );
	FN_NIL->m2d_isnil = 1;
	FN_NIL->m00_left = 0, FN_NIL->m08_right = 0;
	FN_HEAD = fn_0055b31d_Buynode( FN_NIL, 0 );
	FN_HEAD->m00_left = FN_HEAD, FN_HEAD->m08_right = FN_HEAD;
	m_size = 0;
#undef FN_NIL
#undef FN_HEAD
}

// FUNCTION: STARFLEETOP 0x0055b36d
fn_0055b36d_tree::iterator fn_0055b36d_tree::erase( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			fn_0055b810( first++ );
		return first;
	}
	else
	{
		fn_0055bb82( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}

// HYPOTHESIS: the two trees' node values, at +0xc; only their destroying calls are known.
struct fn_0055bf76_value
{
	void fn_0055bf76();
};

#include "unsorted/fn_0055dd78_erase.h"

// FUNCTION: STARFLEETOP 0x0055b3e1
fn_005f3dfb_iterator fn_005f3dfb_tree::fn_0055b3e1(const nDatabase::tID& key)
{
	fn_005f3dfb_iterator p(fn_005f428d(key));
	return (p.node == end().node || key < p.node->value ? end() : p);
}

// HYPOTHESIS: the _Copy of another such tree.
struct fn_0055baf2_Node
{
	fn_0055baf2_Node* m00_left;
	fn_0055baf2_Node* m04_parent;
	fn_0055baf2_Node* m08_right;
	char m0c_value[0x21c];
	char m228_color;
	char m229_isnil;
};

class fn_0055baf2_Tree
{
public:
	fn_0055baf2_Node* fn_0055baf2(fn_0055baf2_Node* x, fn_0055baf2_Node* parent);
	void fn_0055b422(const fn_0055baf2_Tree& other);

	char m00_pad[0x8];
	fn_0055baf2_Node* m08_head;
};

// FUNCTION: STARFLEETOP 0x0055b422
void fn_0055baf2_Tree::fn_0055b422( const fn_0055baf2_Tree& other )
{
#define FN_COPY( x, p ) ((fn_0055baf2_Tree*)this)->fn_0055baf2((fn_0055baf2_Node*)(x), (fn_0055baf2_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x229, other, FN_COPY )
#undef FN_COPY
}

#include "unsorted/fn_005f6ab1_object.h"

// HYPOTHESIS: the library's _Buynode(parent, colour) of that tree, with the node of 0x0055baf2.
inline fn_0055baf2_Node* fn_0055b48a_Buynode( fn_0055baf2_Node* parent, char color )
{
	fn_0055baf2_Node* y = (fn_0055baf2_Node*)operator new( sizeof(fn_0055baf2_Node) );
	y->m04_parent = parent;
	y->m228_color = color;
	y->m229_isnil = 0;
	return y;
}

// HYPOTHESIS: the object is the tree of 0x0055b36d, whose nodes have their nil flag at +0x229 too.
// FUNCTION: STARFLEETOP 0x0055b48a
void fn_005f6ab1_object::fn_0055b48a()
{
#define FN_TREE ((fn_0055b36d_tree*)this)
#define FN_NIL ((fn_0055baf2_Node*&)FN_TREE->m_nil)
#define FN_HEAD ((fn_0055baf2_Node*&)FN_TREE->m_head)
	FN_NIL = fn_0055b48a_Buynode( 0, 1 );
	FN_NIL->m229_isnil = 1;
	FN_NIL->m00_left = 0, FN_NIL->m08_right = 0;
	FN_HEAD = fn_0055b48a_Buynode( FN_NIL, 0 );
	FN_HEAD->m00_left = FN_HEAD, FN_HEAD->m08_right = FN_HEAD;
	FN_TREE->m_size = 0;
#undef FN_TREE
#undef FN_NIL
#undef FN_HEAD
}

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78.
// FUNCTION: STARFLEETOP 0x0055b4ec
fn_0055b247_tree::iterator fn_0055b247_tree::fn_0055b4ec( iterator where )
{
	FN_0055DD78_ERASE_BODY( node, where, m_node, m_head, m_nil, m_size, 0x2c,
		( (fn_0055bf76_value*)( (char*)y + 0xc ) )->fn_0055bf76() )
}

// The pair of unsorted/nDatabase__tID.cpp is in unsorted/fn_0055bf8c_Pair.h; empty lines keep the line numbers.
#include "unsorted/fn_0055bf8c_Pair.h"





struct fn_0055beb5_elem;
void fn_0055be5b(fn_0055beb5_elem* _P, const fn_0055beb5_elem& _V);

// FUNCTION: STARFLEETOP 0x0055b757
fn_0055b757_Node* fn_0055b757_Tree::fn_0055b757(fn_0055b757_Node* x, fn_0055b757_Node* parent)
{
	fn_0055b757_Node* root = m08_head;
	if (!x->m2d_isnil)
	{
		char color = x->m2c_color;
		fn_0055b757_Node* y = (fn_0055b757_Node*)operator new(sizeof(fn_0055b757_Node));
		y->m04_parent = parent;
		y->m2d_isnil = 0;
		y->m2c_color = color;
		fn_0055be5b((fn_0055beb5_elem*)&y->m0c_value, *(const fn_0055beb5_elem*)&x->m0c_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_0055b757(x->m00_left, y);
		y->m08_right = fn_0055b757(x->m08_right, y);
	}
	return root;
}

// FUNCTION: STARFLEETOP 0x0055b7d8
void fn_0055b247_tree::fn_0055b7d8( node* root )
{
	node* next = root;
	if( root != m_nil )
	{
		do
		{
			fn_0055b7d8( next->right );
			next = next->left;
			((fn_0055bf76_value*)( root + 1 ))->fn_0055bf76();
			::operator delete( root );
			root = next;
		} while( next != m_nil );
	}
}


struct fn_0055bf23_elem;
void fn_0055be88(fn_0055bf23_elem* _P, const fn_0055bf23_elem& _V);

// HYPOTHESIS: the single-element erase of the tree of 0x0055b36d, as 0x0055b4ec.
// FUNCTION: STARFLEETOP 0x0055b810
fn_0055b36d_tree::iterator fn_0055b36d_tree::fn_0055b810( iterator where )
{
	FN_0055DD78_ERASE_BODY( node, where, m_node, m_head, m_nil, m_size, 0x228,
		( (fn_0055bf8c_Pair*)( (char*)y + 0xc ) )->~fn_0055bf8c_Pair() )
}

// FUNCTION: STARFLEETOP 0x0055baf2
fn_0055baf2_Node* fn_0055baf2_Tree::fn_0055baf2(fn_0055baf2_Node* x, fn_0055baf2_Node* parent)
{
	fn_0055baf2_Node* root = m08_head;
	if (!x->m229_isnil)
	{
		char color = x->m228_color;
		fn_0055baf2_Node* y = (fn_0055baf2_Node*)operator new(sizeof(fn_0055baf2_Node));
		y->m04_parent = parent;
		y->m229_isnil = 0;
		y->m228_color = color;
		fn_0055be88((fn_0055bf23_elem*)&y->m0c_value, *(const fn_0055bf23_elem*)&x->m0c_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_0055baf2(x->m00_left, y);
		y->m08_right = fn_0055baf2(x->m08_right, y);
	}
	return root;
}

// FUNCTION: STARFLEETOP 0x0055bb82
void fn_0055b36d_tree::fn_0055bb82( node* root )
{
	node* next = root;
	if( root != m_nil )
	{
		do
		{
			fn_0055bb82( next->right );
			next = next->left;
			((fn_0055bf8c_Pair*)( root + 1 ))->~fn_0055bf8c_Pair();
			::operator delete( root );
			root = next;
		} while( next != m_nil );
	}
}

// The iterator's increment, over a node with its nil flag at +0x2d.
struct fn_0055bbba_Node
{
	fn_0055bbba_Node*	left;
	fn_0055bbba_Node*	parent;
	fn_0055bbba_Node*	right;
	char	pad0c[0x2d - 0x0c];
	char	isnil;
};

// FUNCTION: STARFLEETOP 0x0055bbba
void fn_0055b247_tree::iterator::fn_0055bbba()
{
#define FN_PTR ((fn_0055bbba_Node*&)m_node)
	if (!FN_PTR->right->isnil) {
		fn_0055bbba_Node* r = FN_PTR->right;
		while (!r->left->isnil)
			r = r->left;
		FN_PTR = r;
	} else {
		fn_0055bbba_Node* node;
		while (FN_PTR == (node = FN_PTR->parent)->right)
			FN_PTR = node;
		if (FN_PTR->right != node)
			FN_PTR = node;
	}
#undef FN_PTR
}

// The iterator's increment, over a node with its nil flag at +0x229.
struct fn_0055bbec_Node
{
	fn_0055bbec_Node*	left;
	fn_0055bbec_Node*	parent;
	fn_0055bbec_Node*	right;
	char	pad0c[0x229 - 0x0c];
	char	isnil;
};

// FUNCTION: STARFLEETOP 0x0055bbec
void fn_0055b36d_tree::iterator::fn_0055bbec()
{
#define FN_PTR ((fn_0055bbec_Node*&)m_node)
	if (!FN_PTR->right->isnil) {
		fn_0055bbec_Node* r = FN_PTR->right;
		while (!r->left->isnil)
			r = r->left;
		FN_PTR = r;
	} else {
		fn_0055bbec_Node* node;
		while (FN_PTR == (node = FN_PTR->parent)->right)
			FN_PTR = node;
		if (FN_PTR->right != node)
			FN_PTR = node;
	}
#undef FN_PTR
}

// FUNCTION: STARFLEETOP 0x0055bc24
nDataStore::tOutput& fn_0055bc24( nDataStore::tOutput& output, const std::map< nDatabase::tID, std::string >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	// MATCH-ONLY: the map is walked as the stand-in tree, for its out-of-line iterator increment.
	fn_0055b247_tree* tree = (fn_0055b247_tree*)&value;
	for( fn_0055b247_tree::iterator i( tree->m_head->left ); i != fn_0055b247_tree::iterator( tree->m_head ); i.fn_0055bbba() )
	{
		output << ( (std::pair< const nDatabase::tID, std::string >*)( i.m_node + 1 ) )->first
			<< ( (std::pair< const nDatabase::tID, std::string >*)( i.m_node + 1 ) )->second;
	}

	return output;
}

// FUNCTION: STARFLEETOP 0x0055bc84
nDataStore::tOutput& fn_0055bc84( nDataStore::tOutput& output, const std::map< nDatabase::tID, tStoresState >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	// MATCH-ONLY: the map is walked as the stand-in tree, for its out-of-line iterator increment.
	fn_0055b36d_tree* tree = (fn_0055b36d_tree*)&value;
	for( fn_0055b36d_tree::iterator i( tree->m_head->left ); i != fn_0055b36d_tree::iterator( tree->m_head ); i.fn_0055bbec() )
	{
		output << ( (std::pair< const nDatabase::tID, tStoresState >*)( i.m_node + 1 ) )->first
			<< ( (std::pair< const nDatabase::tID, tStoresState >*)( i.m_node + 1 ) )->second;
	}

	return output;
}

// MATCH-ONLY: the library declares no throw(); the build otherwise keeps the unwind state store
// before the string's destruction in the function below (as in unsorted/fn_00461000.cpp).
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// FUNCTION: STARFLEETOP 0x0055bce5
nDataStore::tInput& fn_0055bce5( nDataStore::tInput& input, std::map< nDatabase::tID, std::string >& value )
{
	// HYPOTHESIS: the map's clear and operator[] are declared on the stand-in tree.
	fn_0055b247_tree* tree = (fn_0055b247_tree*)&value;
	tree->fn_0055c0bc();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		nDatabase::tID key;
		std::string data;
		input >> key >> data;
		// MATCH-ONLY: the string's assignment written out: the exe passes the literal -1 where this
		// library header's operator= passes npos.
		std::string& entry = tree->fn_0055bfc1( key );
		entry.assign( data, 0, (size_t)-1 );
	}

	return input;
}

// Included here because the compiler crashes when it is included with the headers at the top.
#include "unsorted/fn_0055c039_map.h"

// FUNCTION: STARFLEETOP 0x0055bd9d
nDataStore::tInput& fn_0055bd9d( nDataStore::tInput& input, std::map< nDatabase::tID, tStoresState >& value )
{
	// HYPOTHESIS: the map's clear and operator[] are declared on two stand-ins.
	( (fn_0055b36d_tree*)&value )->fn_0055c13e();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		nDatabase::tID key;
		tStoresState data;
		input >> key >> data;
		( (fn_0055c039_map*)&value )->fn_0055c039( key ).fn_004457b7( data );
	}

	return input;
}

#include <new>

// HYPOTHESIS: the library's _Construct for the two trees' node values; the classes are unknown.
// The symbol table names their copy constructors (0x0055beb5, 0x0055bf23) nDatabase::tID::tID,
// but they are not tID's own copy constructor.
#include "unsorted/fn_0055beb5_elem.h"




struct fn_0055bf23_elem
{
	fn_0055bf23_elem( const fn_0055bf23_elem& );
};

// FUNCTION: STARFLEETOP 0x0055be5b
void fn_0055be5b( fn_0055beb5_elem* _P, const fn_0055beb5_elem& _V )
{
	new ( (void*)_P ) fn_0055beb5_elem( _V );
}

// FUNCTION: STARFLEETOP 0x0055be88
void fn_0055be88( fn_0055bf23_elem* _P, const fn_0055bf23_elem& _V )
{
	new ( (void*)_P ) fn_0055bf23_elem( _V );
}
