//	g_0090db38_Owner.h: the list at 0x0090db38.
// Evidence:  calls (original name and file unknown)

#ifndef g_0090db38_Owner_h
#define g_0090db38_Owner_h 1

#include <list>

// HYPOTHESIS: a stand-in for the class that holds the list as a static member; the guard its
// destructor at 0x00469bef tests shows a static member, not which class.
class g_0090db38_Owner
{
public:
	static std::list<int> g_0090db38;
};

#endif	// g_0090db38_Owner_h
