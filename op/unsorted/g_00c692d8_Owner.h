//	g_00c692d8_Owner.h: the map of the script's variables.

#ifndef g_00c692d8_Owner_h
#define g_00c692d8_Owner_h 1

#include <map>

// HYPOTHESIS: a static data member, by the guard on its atexit destructor (0x00680130); the class
// that declares it is not known. The map's type is that of the constructor 0x00682b80.
class g_00c692d8_Owner
{
public:
	static std::map<char, long> g_00c692d8;
};

#endif	// g_00c692d8_Owner_h
