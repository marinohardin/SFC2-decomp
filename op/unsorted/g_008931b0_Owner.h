//	g_008931b0_Owner.h: the owner of the std::string at 0x008931b0.

#ifndef g_008931b0_Owner_h
#define g_008931b0_Owner_h 1

#include <string>

// HYPOTHESIS: the string is a static member of a class, because its destructor at exit tests a
// guard byte; the class and the member's name are not known.
class g_008931b0_Owner
{
public:
	static std::string g_008931b0;
};

#endif	// g_008931b0_Owner_h
