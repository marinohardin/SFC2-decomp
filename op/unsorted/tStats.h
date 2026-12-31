//	tStats.h
//
#if !defined( tStats_h )
#define tStats_h

#include <string>

template<class T> class tStatCounter;

// HYPOTHESIS: the members are what GetCounter32 (0x00712e70) reads; their names and the rest of the
// class are not known.
class tStats
{
public:
	class tSharedMemoryInfo;
	class tStat;
	class tStat32;

	tStatCounter<long> GetCounter32( const std::string& name );

	char m_00[ 0x24 ];
	int* field_24;	// the number of 32-bit statistics in use
	char m_28[ 0x38 - 0x28 ];
	tStat32* field_38;	// the 32-bit statistics
};

#endif
