//	g_00c38930_Owner.h: the name of the firewall servers' directory entries.

#ifndef g_00c38930_Owner_h
#define g_00c38930_Owner_h 1

#include <string>

// HYPOTHESIS: the original's atexit destructor is guarded, as a static data member's is; the
// class that declares it is not known.
class g_00c38930_Owner
{
public:
	static std::wstring g_00c38930;
};

#endif	// g_00c38930_Owner_h
