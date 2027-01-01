#define XTREE_OUT_OF_LINE_RANGE_ERASE	// MATCH-ONLY: the tree's range erase is called (0x00612d10), never emitted here
#include "Tiger/tgStrMgr.h"
#include "unsorted/fn_00424e71_map.h"
#include "unsorted/fn_00425066_tree.h"
// MATCH-ONLY: the set-up (0x0042509e) and the destructor (0x00424e71) of the first map's tree, called
// by the names they are claimed under.
typedef std::map< tString, int, less_ss >::_Imp fn_00424e71_type;
template<> inline void fn_00424e71_type::_Init() { ( (fn_00425066_tree*)this )->fn_0042509e(); }
template<> inline fn_00424e71_type::~_Tree() { ( (fn_00424e71_map*)this )->fn_00424e71(); }

// FUNCTION: STARFLEETOP 0x00424b90
// HYPOTHESIS: the parameter is the byte flag at +0x40 (the throw-on-miss flag), and the
// counter at +0x3c starts at 1.
tStrMgrCore::tStrMgrCore( unsigned char throwOnMiss )
{
	fn_00627200_throwOnMiss = throwOnMiss;
	fn_00627180_count = 1;
}

// FUNCTION: STARFLEETOP 0x00424c07
// FUNCTION: STARFLEETOP 0x00424c23
tStrMgrCore::~tStrMgrCore( void )
{
	mDone();
}
