// Unit:      unsorted/fn_005CE000.cpp
// Functions: 0x005ce04e to 0x005ce102, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005cd4b1_tree.h"

// HYPOTHESIS: the class of the object 0x005ccd56 destroys is not known; 0x005ce04e is its
// deleting destructor, written out.
class fn_005ccd56_class
{
public:
	~fn_005ccd56_class();
	fn_005ccd56_class* fn_005ce04e( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x005ce04e
fn_005ccd56_class* fn_005ccd56_class::fn_005ce04e( unsigned char flags )
{
	this->fn_005ccd56_class::~fn_005ccd56_class();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the assignment of the map over that tree: the comparison byte is at +1, the head
// node at +4, and 0x005ce0a0 copies the other tree's nodes.
struct fn_005ce06a_map
{
	fn_005ce06a_map& fn_005ce06a( const fn_005ce06a_map& other );
	void fn_005ce0a0( const fn_005ce06a_map& other );

	char m_00;
	char m_comp;
	fn_005cd4b1_node* m_head;
};

// FUNCTION: STARFLEETOP 0x005ce06a
fn_005ce06a_map& fn_005ce06a_map::fn_005ce06a( const fn_005ce06a_map& other )
{
	if( this != &other )
	{
		((fn_005cd4b1_tree*)this)->fn_005cd4b1( fn_005cd4b1_tree::iterator( m_head->left ), fn_005cd4b1_tree::iterator( m_head ) );
		m_comp = other.m_comp;
		fn_005ce0a0( other );
	}
	return *this;
}


// HYPOTHESIS: the library's tree _Copy of a subtree; the tree and the value's members are not
// known, only the node's size and the offsets of the value, the colour and the nil flag.
struct fn_005ce102_Node
{
	fn_005ce102_Node* m00_left;
	fn_005ce102_Node* m04_parent;
	fn_005ce102_Node* m08_right;
	char m0c_value[0x14];
	char m20_color;
	char m21_isnil;
};

class fn_005ce102_Tree
{
public:
	fn_005ce102_Node* fn_005ce102(fn_005ce102_Node* x, fn_005ce102_Node* parent);

	char m00_pad[0x8];
	fn_005ce102_Node* m08_head;
};

#include "unsorted/fn_0053aab4_copy.h"
// FUNCTION: STARFLEETOP 0x005ce0a0
void fn_005ce06a_map::fn_005ce0a0( const fn_005ce06a_map& other )
{
#define FN_COPY( x, p ) ((fn_005ce102_Tree*)this)->fn_005ce102((fn_005ce102_Node*)(x), (fn_005ce102_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x21, other, FN_COPY )
#undef FN_COPY
}

struct fn_005cdb52_key;
void fn_005cdd81(fn_005cdb52_key* dest, fn_005cdb52_key* src);

// FUNCTION: STARFLEETOP 0x005ce102
fn_005ce102_Node* fn_005ce102_Tree::fn_005ce102(fn_005ce102_Node* x, fn_005ce102_Node* parent)
{
	fn_005ce102_Node* root = m08_head;
	if (!x->m21_isnil)
	{
		char color = x->m20_color;
		fn_005ce102_Node* y = (fn_005ce102_Node*)operator new(sizeof(fn_005ce102_Node));
		y->m04_parent = parent;
		y->m21_isnil = 0;
		y->m20_color = color;
		fn_005cdd81((fn_005cdb52_key*)&y->m0c_value, (fn_005cdb52_key*)&x->m0c_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_005ce102(x->m00_left, y);
		y->m08_right = fn_005ce102(x->m08_right, y);
	}
	return root;
}
