#ifndef OP_UNSORTED_G_00C391E8_OWNER_H
#define OP_UNSORTED_G_00C391E8_OWNER_H

#include <string>

// HYPOTHESIS: a stand-in for the class whose static data member the std::string at 0x00c391e8
// is: its destructor at 0x005eabfd tests a guard byte, and the class is not known.
class g_00c391e8_Owner
{
public:
	static std::string g_00c391e8;
};

#endif
