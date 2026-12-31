#ifndef G_00C39A70_OWNER_H
#define G_00C39A70_OWNER_H

#include <string>

// HYPOTHESIS: the five strings are static data members (their atexit destructors test a guard
// byte); neither the class's name, the members' names nor that one class owns all five is known.
class g_00c39a70_Owner
{
public:
	static std::string g_s00c39a70;
	static std::string g_s00c39a58;
	static std::string g_s00c39a48;
	static std::string g_s00c39a38;
	static std::string g_s00c39a28;
};

#endif
