#include "Common/AutoPtr.h"

// HYPOTHESIS: the member is a std::auto_ptr (an owns flag followed by the pointer, deleted
// when the flag is set); its name and element type are not evidenced.
class tServerStats
{
public:
	virtual ~tServerStats();

	std::auto_ptr<char> field_4;
};

// FUNCTION: STARFLEETOP 0x005d4a4f
// FUNCTION: STARFLEETOP 0x005d4a6b
tServerStats::~tServerStats()
{
}
