// Unit:      unsorted/fn_00558F02.cpp
// Functions: 0x00558f02 to 0x00558fc6, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/fn_00558fc6_Tree.h"


















// HYPOTHESIS: constructs a node value in place from another; the symbol table's name for 0x005590cb
// is a constructor of nDatabase::tID, which does not fit this two-argument call.
void fn_005590cb(void* dest, const void* src);










#include "unsorted/fn_00559047_Tree.h"































// The copy (0x00558f02) is in unsorted/fn_00558fc6_Tree.h; empty lines keep the line numbers.










// MATCH-ONLY: never called; makes VC6 emit the copy above, which it would otherwise hold inline.
struct fn_00558f02_use : std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >
{
	void fn_use( const fn_00558f02_use& other ) { _Copy( other ); }
};
#pragma inline_depth( 0 )
void fn_00558f02_emit( fn_00558f02_use* a, const fn_00558f02_use* b )
{
	a->fn_use( *b );
}
#pragma inline_depth()

// HYPOTHESIS: the same copy for the second tree.
// FUNCTION: STARFLEETOP 0x00558f64
void fn_00559047_Tree::fn_00558f64(const fn_00559047_Tree& other)
{
	root_node() = fn_00559047(other.root_node(), m04_head);
	m10_size = other.m10_size;
	if (root_node() != m08_nil)
	{
		m04_head->m00_left = min_node(root_node());
		m04_head->m08_right = max_node(root_node());
	}
	else
	{
		m04_head->m00_left = m04_head, m04_head->m08_right = m04_head;
	}
}

// FUNCTION: STARFLEETOP 0x00558fc6
fn_00558fc6_Node* fn_00558fc6_Tree::fn_00558fc6(fn_00558fc6_Node* x, fn_00558fc6_Node* parent)
{
	fn_00558fc6_Node* root = m08_head;
	if (!x->m29_isnil)
	{
		char color = x->m28_color;
		fn_00558fc6_Node* y = (fn_00558fc6_Node*)operator new(sizeof(fn_00558fc6_Node));
		y->m04_parent = parent;
		y->m29_isnil = 0;
		y->m28_color = color;
		fn_005590cb(&y->m10_value, &x->m10_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_00558fc6(x->m00_left, y);
		y->m08_right = fn_00558fc6(x->m08_right, y);
	}
	return root;
}
