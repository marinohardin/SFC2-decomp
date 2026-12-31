#ifndef G_00C39E78_OWNER_H
#define G_00C39E78_OWNER_H

// MATCH-ONLY: a unit that includes the reduced string first keeps it; every other gets <string>.
#ifndef FN_00600208_STRING_H
#include <string>
typedef std::string fn_00600208_string;
#endif

// HYPOTHESIS: a static data member (its atexit destructor tests a guard byte); the class that
// owns it is not known.
class g_00c39e78_Owner
{
public:
	static fn_00600208_string g_00c39e78;
};

#endif
