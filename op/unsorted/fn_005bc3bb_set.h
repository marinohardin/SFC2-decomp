//	unsorted/fn_005bc3bb_set.h
//
//	The functions of this class are in unsorted/fn_005BC000.cpp.

#if !defined( fn_005bc3bb_set_h )
#define fn_005bc3bb_set_h

#include "unsorted/fn_005bc324_tree.h"

// HYPOTHESIS: another set over the same tree type (its insert(_V) is again
// 0x0057f946); this is its insert(_X).
struct fn_005bc3bb_set
{
	fn_005bc324_tree _Tr;

	fn_005bc324_tree::_Pairib FUN_005bc3bb(const int &_X);
};

#endif
