//	tStats.h
//
#if !defined( tStats_h )
#define tStats_h

#include <string>

template<class T> class tStatCounter;

// HYPOTHESIS: only the members the bytes show: tStatTracker's destructor (0x0070f480) deletes one
// through its first virtual slot.
class tStats
{
public:
	virtual ~tStats();
	tStatCounter<long> GetCounter32( const std::string& name );	// 0x00712e70

	class tSharedMemoryInfo;
};

#endif
