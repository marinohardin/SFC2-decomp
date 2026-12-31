//	g_00893198_Owner.h: the owner of the std::string at 0x00893198.

#ifndef g_00893198_Owner_h
#define g_00893198_Owner_h 1

#include <string>

// HYPOTHESIS: the string is a static member of a class, because its destructor at exit tests a
// guard byte; the class and the member's name are not known.
class g_00893198_Owner
{
public:
	static std::string g_00893198;
};

#endif	// g_00893198_Owner_h
