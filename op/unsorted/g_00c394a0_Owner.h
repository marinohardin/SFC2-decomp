#ifndef G_00C394A0_OWNER_H
#define G_00C394A0_OWNER_H

#include <string>

// HYPOTHESIS: a static std::string member at 0x00c394a0 (its destructor is guarded); its class
// and name are not known.
class g_00c394a0_Owner
{
public:
	static std::string g_00c394a0;
};

#endif
