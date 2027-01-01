//	fn_00720ee0_index.h: the map of requests by switch ID of nSwitch::tSwitchDirectory.
//	Used by unsorted/fn_00720000.cpp, which defines its insert, and Switch/SwitchDirectory.cpp.

#if !defined( fn_00720ee0_index_h )
#define fn_00720ee0_index_h

#include <utility>
#include "unsorted/fn_00721100_pair.h"

// HYPOTHESIS: a node of the map, with the library's layout.
struct fn_00720ee0_node
{
	fn_00720ee0_node*	_Left;
	fn_00720ee0_node*	_Parent;
	fn_00720ee0_node*	_Right;
	int32				first;
	tRefCount*			second;
	int					_Color;
};

// HYPOTHESIS: the library's map from a switch ID to a counted pointer, whose class is not recovered.
class fn_00720ee0_index
{
public:
	// The library's insert( value ). Its two callers (0x00720540, 0x00720b30) hand it the pair that
	// 0x00721100 makes of the ID and the pointer.
	std::pair< fn_00720ee0_node*, bool > fn_00720ee0( const fn_00721100_pair& _X );
};

#endif
