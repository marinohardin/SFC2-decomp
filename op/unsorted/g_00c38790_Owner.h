#ifndef G_00C38790_OWNER_H
#define G_00C38790_OWNER_H

#include <string>

// HYPOTHESIS: a stand-in for the class that holds the std::string at 0x00c38790 as a static member
// (its atexit destructor is guarded); the class is not known.
class g_00c38790_Owner
{
public:
	static std::string g_00c38790;
};

#endif
