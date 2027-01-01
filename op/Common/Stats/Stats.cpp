// Unit:      Common/Stats/Stats.cpp
// Functions: 0x00712710 to 0x00712e70, 16 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define SFCOP_STATCOUNTER_FROM_VALUE	// MATCH-ONLY: the counter GetCounter32 returns
#include "unsorted/tStatTracker.h"
#include <algorithm>
#include <map>
#include <new>
#include <string>
#include "Common/Exceptions/Validate.h"
#include "unsorted/tStats.h"
#include "unsorted/fn_00712f90_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_007133b0_tree.h"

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

	long field_18;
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

// The tree of the map of shared memory blocks (0x00c7fd08), whose exit code jumps to its destructor.
class fn_00712da0_tree : public fn_00712f90_tree
{
public:
	void	fn_00712da0();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			_Erase( _Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );	// calls the pair's deleting destructor (0x00713400)
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the iterator's operator++, by the shared _Inc the original calls (0x007133b0).
	static iterator	postInc( iterator& it )
	{
		iterator old = it;
		( (fn_007133b0_tree::iterator *)&it )->_Inc();
		return old;
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( postInc( first ) );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x00712da0
void fn_00712da0_tree::fn_00712da0()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x00712e70
tStatCounter<long> tStats::GetCounter32( const std::string& name )
{
	tStat32* end = field_38 + *field_24;
	tStat32* item = std::find( field_38, end, name );
	if( item == end )
	{
		int index = ( *field_24 )++;
		new( &field_38[ index ] ) tStat32( name );
	}

	// MATCH-ONLY: validate( item ), written out for the original's path and line
	if( !(item) )
	{
		nException::tValidationFailed failed( "item", "F:\\Projects\\Taldren\\Projects\\Common\\Stats\\Stats.cpp", 208 );
		failed.ReportException();
	}

	return tStatCounter<long>( item->field_18 );
}
