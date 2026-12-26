//	fn_005c8eb0_owner.h: the object whose two strings 0x005c8eb0 joins.
// Evidence:  its own function (original class unknown)

#ifndef fn_005c8eb0_owner_h
#define fn_005c8eb0_owner_h 1

#include <string>

// HYPOTHESIS: an object with strings at +0xc and +0x1c; the two getters are folded with other
// classes' and are called by the names they are claimed with.
class fn_005c8eb0_owner
{
public:
	std::string fn_005c8eb0();
};

#endif
