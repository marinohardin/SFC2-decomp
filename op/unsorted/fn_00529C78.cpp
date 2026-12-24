// Unit:      unsorted/fn_00529C78.cpp
// Functions: 0x00529c78 to 0x00529f6c, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>

#include "unsorted/fn_0052a2d3_elem.h"
#include "unsorted/fn_0052a30b_elem.h"

// The destructors and the subtree erases are the specializations of unsorted/fn_0052A000.cpp.
template<> std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::~_Tree();
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::~_Tree();
template<> void std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::_Erase( _Nodeptr _X );

// HYPOTHESIS: two sets, one after the other; the class is not known.
class tObject_00529e0f
{
public:
	~tObject_00529e0f();

	std::set<fn_0052a2d3_elem> m_00;
	std::set<fn_0052a30b_elem> m_14;
};

// FUNCTION: STARFLEETOP 0x00529e0f
tObject_00529e0f::~tObject_00529e0f()
{
}

#include "unsorted/fn_00529e49_owner.h"

// HYPOTHESIS: the record's assignment: it deletes its items and takes the other's (0x00529f6c).
// FUNCTION: STARFLEETOP 0x00529e49
fn_00529e49_owner &fn_00529e49_owner::fn_00529e49(void *p)
{
	if (p != this) {
		for (int i = 0; i < m_128; i++) {
			if (m_d8[i]) {
				delete m_d8[i];
				m_d8[i] = 0;
			}
		}
		fn_00529f6c(p);
	}
	return *this;
}
