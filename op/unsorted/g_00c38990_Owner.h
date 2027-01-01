//	g_00c38990_Owner.h: a string of the page at 0x005dd000.

#ifndef g_00c38990_Owner_h
#define g_00c38990_Owner_h 1

#include <string>

// HYPOTHESIS: the original's atexit destructor is guarded, as a static data member's is; the
// class that declares it is not known.
class g_00c38990_Owner
{
public:
	static std::string g_00c38990;
};

#endif	// g_00c38990_Owner_h
