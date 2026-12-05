#include "Common/AutoPtr.h"
#include <string>

// HYPOTHESIS: the counter holds a std::auto_ptr (an owns flag followed by the pointer, deleted
// when the flag is set); the member's name is not evidenced.  The constructor (0x0059a1cf) and
// the assignment (0x0059a1f8) are taken from their use in tServerStats::tServerStats.
template<class T>
class tStatCounter
{
public:
	tStatCounter( T* p = 0 );
	tStatCounter& operator=( const tStatCounter& other );

	std::auto_ptr<T> field_0;
};

class tStatTracker
{
public:
	static tStatTracker* Instance();
	tStatCounter<long> GetCounter32( const std::string& name );
};

class tServerStats
{
public:
	tServerStats();
	virtual ~tServerStats();

	tStatCounter<long> field_4;
};

// FUNCTION: STARFLEETOP 0x005d49ad
tServerStats::tServerStats()
{
	field_4 = tStatTracker::Instance()->GetCounter32( "PlayerCount" );
}

// FUNCTION: STARFLEETOP 0x005d4a4f
// FUNCTION: STARFLEETOP 0x005d4a6b
tServerStats::~tServerStats()
{
}
