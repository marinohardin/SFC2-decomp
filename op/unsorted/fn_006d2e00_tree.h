//	fn_006d2e00_tree.h: the two trees whose range erases unsorted/fn_006D3000.cpp and
//	unsorted/fn_006DC000.cpp hold.
// Evidence:  the single-element erases (0x006d2e00, 0x006d34a0) and the _Inc copies they call

#ifndef fn_006d2e00_tree_h
#define fn_006d2e00_tree_h 1

#include <map>
#include <set>

#include "Common/SmartPtr.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/tElement_006dbc40.h"
#include "unsorted/tLanguageTag.h"

// The trees whose iterators' _Inc (0x006dc680, 0x00613c70) the original shares between its trees.
typedef std::set< tSmartPtr<tLanguageTag> >::_Imp fn_006dc680_tree;
template<> void fn_006dc680_tree::iterator::_Inc();
typedef std::multimap< tLanguageTag::eType, tSmartPtr<tLanguageTag> >::_Imp fn_00613c70_tree;
template<> void fn_00613c70_tree::iterator::_Inc();
// HYPOTHESIS: its single-element erase is 0x00721380 and its _Erase 0x00721760.
template<> fn_00613c70_tree::iterator fn_00613c70_tree::erase( iterator _P );
template<> void fn_00613c70_tree::_Erase( _Nodeptr _X );

// HYPOTHESIS: the tree 0x006d2e00 erases one element of (unsorted/fn_006D2000.cpp); the
// original's key and compare are not shown by the erase.
// MATCH-ONLY: its iterator's _Inc, by the shared copy the original calls.
typedef std::set<tElement_006dbc40>::_Imp fn_006d2e00_tree;
template<> inline void fn_006d2e00_tree::iterator::_Inc()
{
	( (fn_006dc680_tree::iterator *)this )->_Inc();
}
// MATCH-ONLY: the library's single-element erase, a member of a derived class so that only the unit
// that claims it emits a copy.
class fn_006d2e00_Tree : public fn_006d2e00_tree
{
public:
	iterator fn_006d2e00( iterator _P );
};

// HYPOTHESIS: the tree 0x006d34a0 erases one element of, as above.
// MATCH-ONLY: its iterator's _Inc, by the shared copy the original calls.
typedef std::set<fn_006d6200_Value>::_Imp fn_006d34a0_tree;
template<> inline void fn_006d34a0_tree::iterator::_Inc()
{
	( (fn_00613c70_tree::iterator *)this )->_Inc();
}
// MATCH-ONLY: the library's single-element erase, a member of a derived class, as above.
class fn_006d34a0_Tree : public fn_006d34a0_tree
{
public:
	iterator fn_006d34a0( iterator _P );
};

#endif	// fn_006d2e00_tree_h
