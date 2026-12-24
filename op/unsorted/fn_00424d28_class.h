//	fn_00424d28_class.h: the class of 0x00424d28 to 0x00424e2a, called on the global at 0x008f5118.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00424d28_class_h
#define fn_00424d28_class_h 1

#include "Tiger/tstring.h"
#include <vector>

// HYPOTHESIS: the owner is unknown; a vector of strings sits at +0x48 and this clears it (erase over begin and end).
class fn_00424d28_class
{
public:
	char fPad[0x48];
	std::vector<tString> fStrings;
	void fn_00424d28();
	void fn_00424d37(const tString& s);
	tString* fn_00424d46(const char* s);
	int fn_00424e2a(const tString& s);
};

#endif	// fn_00424d28_class_h
