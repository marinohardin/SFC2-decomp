//	g_00c38940_Owner.h: the directory path 0x005d5fb4 asks for.

#ifndef g_00c38940_Owner_h
#define g_00c38940_Owner_h 1

#include <string>

// HYPOTHESIS: the original's atexit destructor is guarded, as a static data member's is; the
// class that declares it is not known.
class g_00c38940_Owner
{
public:
	static std::wstring g_00c38940;
};

#endif	// g_00c38940_Owner_h
