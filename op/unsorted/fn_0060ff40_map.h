//	fn_0060ff40_map.h: the map whose destructor is STARFLEETOP 0x0060ff40.

#ifndef fn_0060ff40_map_h
#define fn_0060ff40_map_h

#include "unsorted/fn_0060fd00_tree.h"

// HYPOTHESIS: its _Erase, 0x006138b0, keeps its address as its name (fn_0060fe80_map.h says why).
class fn_0060ff40_map : public fn_0060fd00_tree<fn_0060ff40_map>
{
public:
	void	fn_0060ff40();
	void	fn_00612950();
	void	fn_006138b0( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_006138b0( root ); }
};

#endif // fn_0060ff40_map_h
