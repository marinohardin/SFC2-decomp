//	tObject_00529e0f.h: the two sets destroyed by 0x00529e0f, a member of the record at
//	unsorted/fn_00529e49_owner.h.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_00529e0f_h
#define tObject_00529e0f_h 1

#include <set>

#include "unsorted/fn_0052a2d3_elem.h"
#include "unsorted/fn_0052a30b_elem.h"

// The destructors and the subtree erases are the specializations of unsorted/fn_0052A000.cpp.
template<> std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::~_Tree();
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::~_Tree();
template<> void std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::_Erase( _Nodeptr _X );

class fn_0052a11f_object;

// HYPOTHESIS: two sets, one after the other; the class is not known.
class tObject_00529e0f
{
public:
	tObject_00529e0f();	// 0x00531932
	~tObject_00529e0f();
	// HYPOTHESIS: the assignment, by value; the argument has the type the claim of the copy
	// constructor 0x0052a11f carries, and the return type is not known.
	void fn_005320b3( fn_0052a11f_object other );

	std::set<fn_0052a2d3_elem> m_00;
	std::set<fn_0052a30b_elem> m_14;
};

#endif
