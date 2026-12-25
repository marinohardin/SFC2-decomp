//	fn_00443f52_owner.h: the object 0x00443f52 runs on.

#ifndef fn_00443f52_owner_h
#define fn_00443f52_owner_h 1

#include <vector>

class fn_00534461_entry;

// HYPOTHESIS: the owner is unknown; the shape is the only evidence: a vector of entry pointers
// at +0xc.
class fn_00443f52_owner
{
public:
	void fn_00443f52( int key, float value, bool flag );

	char	pad00[0xc];
	std::vector< fn_00534461_entry* >	fEntries;
};

#endif	// fn_00443f52_owner_h
