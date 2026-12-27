#include "Tiger/tstring.h"
#include "Tiger/tgStrMgr.h"
#include <vector>

#include "unsorted/fn_00424d28_class.h"
template<> void std::vector< tString >::insert( iterator _P, size_type _M, const tString& _X );	// 0x0042516e

// The push_back is defined at its address below (0x00424f16).
template<> inline void std::vector< tString >::push_back( const tString& _X );







// HYPOTHESIS: the global string manager at 0x008f5118.
extern tStrMgrCore g_008f5118;
template<> std::vector< tString >::iterator std::vector< tString >::erase( iterator _F, iterator _L );
// FUNCTION: STARFLEETOP 0x00424d28
void fn_00424d28_class::fn_00424d28()
{
	fStrings.clear();
}

// FUNCTION: STARFLEETOP 0x00424d37
void fn_00424d28_class::fn_00424d37(const tString& s)
{
	fStrings.push_back(s);
}

// FUNCTION: STARFLEETOP 0x00424d46
tString* fn_00424d28_class::fn_00424d46(const char* s)
{
	tString str(g_008f5118.mGetRandStr(s));
	int index = fn_00424e2a(str);
	int slot = -1;
	if (index != -1) {
		int first = index;
		long count = g_008f5118.mGetNumElements(s);
		for (long i = 0; i < count; i++) {
			if (index == -1)
				break;
			str = g_008f5118.mGetGrpStr(s, i);
			index = fn_00424e2a(str);
		}
		if (index != -1)
			slot = first;
	}
	if (slot == -1) {
		slot = fStrings.size();
		fStrings.push_back(str);
	}
	return &fStrings[slot];
}

// MATCH-ONLY: the original inlined a size helper that tests for an empty buffer.
inline unsigned int fn_00424e2a_Size(const std::vector<tString>& v)
{
	if (v.begin() == 0)
		return 0;
	return v.end() - v.begin();
}

// FUNCTION: STARFLEETOP 0x00424e2a
int fn_00424d28_class::fn_00424e2a(const tString& s)
{
	for (unsigned int i = 0; i < fn_00424e2a_Size(fStrings); i++) {
		if (fStrings.begin()[i] == s)
			return i;
	}
	return (unsigned int)-1;
}

// fn_00424e71_map is in unsorted/fn_00424e71_map.h; empty lines keep the line numbers.
#include "unsorted/fn_00424e71_map.h"
























// FUNCTION: STARFLEETOP 0x00424e71
void fn_00424e71_map::fn_00424e71()
{
	fn_00424f27(iterator(fHead->left), iterator(fHead));
	operator delete(fHead);
	fHead = 0;
	fSize = 0;
	operator delete(fNil);
	fNil = 0;
}

// fn_00424ea9_map is in unsorted/fn_00424ea9_map.h; empty lines keep the line numbers.
#include "unsorted/fn_00424ea9_map.h"


























// FUNCTION: STARFLEETOP 0x00424ea9
void fn_00424ea9_map::fn_00424ea9()
{
	fn_00424f9b(iterator(fHead->left), iterator(fHead));
	operator delete(fHead);
	fHead = 0;
	fSize = 0;
	operator delete(fNil);
	fNil = 0;
}

// MATCH-ONLY: the library's destructor of std::vector<tString>, written out here so that it has
// source lines in this unit.
// FUNCTION: STARFLEETOP 0x00424ee1
template<>
std::vector<tString>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// The trees of unsorted/fn_00425000.cpp and unsorted/fn_004CB000.cpp.
#include "unsorted/fn_00425066_tree.h"
#include "unsorted/fn_004cb90a_tree.h"

// MATCH-ONLY: the library's push_back for strings, written as an inline specialization so that the
// copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00424f16
template<> inline void std::vector< tString >::push_back( const tString& _X )
{
	insert( end(), _X );
}

// HYPOTHESIS: the range erase of the tree in fn_00424e71_map, as 0x00424f9b below; its _Erase is
// 0x00425066 and its single-element erase 0x004cb68b.
// FUNCTION: STARFLEETOP 0x00424f27
fn_00424e71_map::iterator fn_00424e71_map::fn_00424f27(iterator first, iterator last)
{
	if (fSize != 0 && first.fNode == fHead->left && last.fNode == fHead) {
		((fn_00425066_tree*)this)->fn_00425066((fn_00425066_tree::node*)fHead->parent);
		fHead->parent = fNil;
		fSize = 0;
		fHead->left = fHead;
		fHead->right = fHead;
		return iterator(fHead->left);
	} else {
		while (first != last)
			((fn_004cb90a_tree*)this)->fn_004cb68b(*(fn_004cb90a_tree::iterator*)&(first++));
		return first;
	}
}


// HYPOTHESIS: the range erase of the tree in fn_00424ea9_map; erasing everything empties the tree at
// once. 0x004250ee is its _Erase, 0x0060ac82 its single-element erase.
// FUNCTION: STARFLEETOP 0x00424f9b
fn_00424ea9_map::iterator fn_00424ea9_map::fn_00424f9b(iterator first, iterator last)
{
	if (fSize == 0 || first.fNode != fHead->left || last.fNode != fHead) {
		while (first != last)
			fn_0060ac82(first++);
		return first;
	} else {
		((fn_00425066_tree*)this)->fn_004250ee((fn_00425066_tree::node*)fHead->parent);
		fHead->parent = fNil;
		fSize = 0;
		fHead->left = fHead;
		fHead->right = fHead;
		return iterator(fHead->left);
	}
}

// MATCH-ONLY: exists only to make this unit emit the destructor of 0x00424ee1 out of line; not a
// function of the original.
#pragma inline_depth( 0 )
void fn_emit_00424ee1( std::vector<tString> *v )
{
	v->~vector();
}
#pragma inline_depth()
