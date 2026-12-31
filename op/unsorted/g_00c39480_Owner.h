#ifndef G_00C39480_OWNER_H
#define G_00C39480_OWNER_H

#include <string>

// HYPOTHESIS: a static std::string member at 0x00c39480 (its destructor is guarded); its class
// and name are not known.
class g_00c39480_Owner
{
public:
	static std::string g_00c39480;
};

#endif
