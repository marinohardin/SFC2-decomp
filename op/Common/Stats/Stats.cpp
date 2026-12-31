// Unit:      Common/Stats/Stats.cpp
// Functions: 0x00712710 to 0x00712e70, 16 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <map>
#include <string>
#include "unsorted/tStats.h"
#include "unsorted/fn_00712f90_tree.h"

extern "C" int atexit(void (*func)(void));
extern "C" char* strncpy( char* destination, const char* source, unsigned int count );
extern "C" int strcmp( const char* first, const char* second );
#pragma intrinsic( strcmp )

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

	int field_18;
};

// FUNCTION: STARFLEETOP 0x00712710
tStats::tStat::tStat( const std::string& name )
{
	fName[ 0 ] = 0;
	strncpy( fName, name.c_str(), sizeof( fName ) );
}

// FUNCTION: STARFLEETOP 0x00712740
bool tStats::tStat::operator==( const std::string& name )
{
	bool equal = strcmp( fName, name.c_str() ) == 0;
	return equal;
}

// FUNCTION: STARFLEETOP 0x007127a0
tStats::tStat32::tStat32( const std::string& name )
	: tStat( name ), field_18( 0 )
{
}

// HYPOTHESIS: each string's atexit destructor tests a bit of the guard byte 0x00c7fd50 and its initializer
// tests none, as VC6 does for the explicit specialization of a template's static member. The class is not
// known, nor are the strings' names.
template<int N> struct fn_00712ce0_object
{
	static std::string g_00c7fd58;
	static std::string g_00c7fd40;
	static std::string g_00c7fd30;
	static std::string g_00c7fd20;
};

// MATCH-ONLY: the macros keep each definition in the one-declaration form tools/manifest.py reads.
#define g_00c7fd58 fn_00712ce0_object<0>::g_00c7fd58
#define g_00c7fd40 fn_00712ce0_object<0>::g_00c7fd40
#define g_00c7fd30 fn_00712ce0_object<0>::g_00c7fd30
#define g_00c7fd20 fn_00712ce0_object<0>::g_00c7fd20

template<>
// FUNCTION: STARFLEETOP 0x007128c0
// FUNCTION: STARFLEETOP 0x007128b0
// FUNCTION: STARFLEETOP 0x007127d0
std::string g_00c7fd58 = "_~*StatDirectoryInfo*~_";

template<>
// FUNCTION: STARFLEETOP 0x00712a20
// FUNCTION: STARFLEETOP 0x00712a10
// FUNCTION: STARFLEETOP 0x00712930
std::string g_00c7fd40 = ".info";

template<>
// FUNCTION: STARFLEETOP 0x00712b80
// FUNCTION: STARFLEETOP 0x00712b70
// FUNCTION: STARFLEETOP 0x00712a90
std::string g_00c7fd30 = ".32";

template<>
// FUNCTION: STARFLEETOP 0x00712ce0
// FUNCTION: STARFLEETOP 0x00712cd0
// FUNCTION: STARFLEETOP 0x00712bf0
std::string g_00c7fd20 = ".64";

// HYPOTHESIS: the map of shared memory blocks by name; its name is not known.
// FUNCTION: STARFLEETOP 0x00712d50
std::map<std::string, tStats::tSharedMemoryInfo*> g_00c7fd08;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00712d80 is not defined in a unit yet.
void fn_00712d80();

// FUNCTION: STARFLEETOP 0x00712d70
void fn_00712d70()
{
	atexit(fn_00712d80);
}
