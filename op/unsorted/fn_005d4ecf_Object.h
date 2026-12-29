//	fn_005d4ecf_Object.h: the record whose name 0x005d4ecf compares.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d4ecf_Object_h
#define fn_005d4ecf_Object_h 1

#include <string>

// HYPOTHESIS: the class of 0x005d4ecf is not known; only the string at +0x48 is shown.
class fn_005d4ecf_Object
{
public:
	bool fn_005d4ecf(const std::string& name) const;

	char m_00[0x48];
	std::string m_48;
};

#endif	// fn_005d4ecf_Object_h
