//	fn_0060fe80_map.h: the map whose destructor is STARFLEETOP 0x0060fe80.

#ifndef fn_0060fe80_map_h
#define fn_0060fe80_map_h

#include "unsorted/fn_0060fd00_tree.h"

// HYPOTHESIS: the SDK library match gives 0x00613280, 0x00613810 and 0x006138b0 one name, this
// tree's _Erase. Only one of them can be it; which one is not known. It is taken to be the first,
// which 0x0060fdc0 calls, and the other two keep their addresses as names.
class fn_0060fe80_map : public fn_0060fd00_tree<fn_0060fe80_map>
{
public:
	void	fn_0060fe80();
	void	fn_006128a0();
	void	fn_00613810( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_00613810( root ); }
};

#endif // fn_0060fe80_map_h
