//	g_00c38920_Owner.h: the text the message-of-the-day operation is made with.

#ifndef g_00c38920_Owner_h
#define g_00c38920_Owner_h 1

#include <string>

// HYPOTHESIS: the original's atexit destructor is guarded, as a static data member's is; the
// class that declares it is not known.
class g_00c38920_Owner
{
public:
	static std::string g_00c38920;
};

#endif	// g_00c38920_Owner_h
