//	unsorted/fn_005ef938_object.h
//
//	The seven names and seven flags that tMetaClientMissionPanel keeps at +0xd8. Its functions
//	are in unsorted/fn_005EF000.cpp.

#if !defined( fn_005ef938_object_h )
#define fn_005ef938_object_h

#include <string>

// HYPOTHESIS: an unnamed class with seven strings followed by seven flags.
class fn_005ef938_object
{
public:
	void fn_005ef938(std::string& name, int index);
	void fn_005ef958(bool& flag, int index);
	bool fn_005efa59();

	int m_0;
	std::string m_names[7];
	bool m_flags[7];
};

#endif
