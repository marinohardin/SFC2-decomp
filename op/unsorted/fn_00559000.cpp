// Unit:      unsorted/fn_00559000.cpp
// Functions: 0x00559047 to 0x00559129, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00559047_Tree.h"

void fn_005590fc(nDatabase::tID* _P, int32u _V);

// HYPOTHESIS: the library's tree _Copy of a subtree for that tree.
// FUNCTION: STARFLEETOP 0x00559047
fn_00559047_Node* fn_00559047_Tree::fn_00559047(fn_00559047_Node* x, fn_00559047_Node* parent)
{
	fn_00559047_Node* root = m08_nil;
	if (!x->m79_isnil)
	{
		char color = x->m78_color;
		// HYPOTHESIS: the node is 0x80 bytes, four more than the shared declaration's members.
		fn_00559047_Node* y = (fn_00559047_Node*)operator new(0x80);
		y->m04_parent = parent;
		y->m79_isnil = 0;
		y->m78_color = color;
		fn_005590fc((nDatabase::tID*)&y->m0c_value[4], (int32u)&x->m0c_value[4]);
		y->m00_left = m08_nil;
		y->m08_right = m08_nil;
		if (root == m08_nil)
			root = y;
		y->m00_left = fn_00559047(x->m00_left, y);
		y->m08_right = fn_00559047(x->m08_right, y);
	}
	return root;
}

#include <utility>

// HYPOTHESIS: the library's construct() of a (tID, double) tree value; the callers in
// fn_00558F02.cpp and fn_0055973A.cpp declare it with untyped pointers.
// FUNCTION: STARFLEETOP 0x005590cb
void fn_005590cb(void* dest, const void* src)
{
	typedef std::pair<const nDatabase::tID, double> value_type;
	new (dest) value_type(*(const value_type*)src);
}

#include "unsorted/fn_0055a5dd_Pair.h"

// HYPOTHESIS: the library allocator's construct() instantiation for fn_0055a5dd_Pair. Its callers
// declare it with the key's type and pass the address of the pair to copy as the integer.
// FUNCTION: STARFLEETOP 0x005590fc
void fn_005590fc(nDatabase::tID* _P, int32u _V)
{
	new ((void*)_P) fn_0055a5dd_Pair(*(const fn_0055a5dd_Pair*)_V);
}

// HYPOTHESIS: the implicit memberwise copy constructor of the tree's value, written out.
// FUNCTION: STARFLEETOP 0x00559129
fn_0055a5dd_Pair::fn_0055a5dd_Pair(const fn_0055a5dd_Pair& other)
	: first(other.first), second(other.second)
{
}
