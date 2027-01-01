//	g_00c38af0_Owner.h: the news panel's name, defined in unsorted/fn_005DE000.cpp.

#ifndef g_00c38af0_Owner_h
#define g_00c38af0_Owner_h 1

#include <string>

// HYPOTHESIS: a static data member, for its exit destructor tests a guard byte (0x00c38ae8); the
// class that declares it is not known.
class g_00c38af0_Owner
{
public:
	static std::string g_s00c38af0;	// 0x00c38af0
};

#endif	// g_00c38af0_Owner_h
