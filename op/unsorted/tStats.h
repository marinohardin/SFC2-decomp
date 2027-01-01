//	tStats.h
//
#if !defined( tStats_h )
#define tStats_h

#include <string>

template<class T> class tStatCounter;

// HYPOTHESIS: the members are what GetCounter32 (0x00712e70) reads, and the destructor is virtual
// because tStatTracker's (0x0070f480) deletes one through its first slot. The members' names and the
// rest of the class are not known.
class tStats
{
public:
	virtual ~tStats();
	tStatCounter<long> GetCounter32( const std::string& name );	// 0x00712e70

	class tSharedMemoryInfo;
	class tStat;
	class tStat32;

	char m_04[ 0x24 - 0x04 ];
	int* field_24;	// the number of 32-bit statistics in use
	char m_28[ 0x38 - 0x28 ];
	tStat32* field_38;	// the 32-bit statistics
};

// HYPOTHESIS: the name of a statistic. The four bytes after it are not read or written here.
class tStats::tStat
{
public:
	tStat( const std::string& name );
	bool operator==( const std::string& name );

	char fName[ 0x14 ];
	int field_14;
};

class tStats::tStat32 : public tStats::tStat
{
public:
	tStat32( const std::string& name );

	long field_18;
};

#endif
