// Unit:      unsorted/fn_0070C000.cpp
// Functions: 0x0070c770 to 0x0070cf60, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <ostream>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the global's name is not known.
extern bool g_00c7fc9e;

// FUNCTION: STARFLEETOP 0x0070c770
void fn_0070c770( bool value )
{
	g_00c7fc9e = value;
}

// MATCH-ONLY: the library's seek of the output stream, written out so that the claim has a line of
// its own; inline, so that other units may emit their own copy.
// FUNCTION: STARFLEETOP 0x0070c8e0
template<>
inline std::ostream& std::ostream::seekp( pos_type _P )
{
	if ( !fail() )
		rdbuf()->pubseekpos( _P, out );
	return ( *this );
}

// MATCH-ONLY: taking the address makes this unit emit the member above.
typedef std::ostream& ( std::ostream::*fn_0070c8e0_member )( std::ostream::pos_type );

fn_0070c8e0_member fn_emit_0070c8e0()
{
	return &std::ostream::seekp;
}

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_0070ca00_tree;
typedef std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> fn_0070ca00_value;

// FUNCTION: STARFLEETOP 0x0070ca00
template<> inline fn_0070ca00_value* fn_0070ca00_tree::iterator::operator->() const
{
	return ( &**this );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070ca00_value* ( fn_0070ca00_tree::iterator::*fn_0070ca00_member )() const;

fn_0070ca00_member fn_emit_0070ca00()
{
	return &fn_0070ca00_tree::iterator::operator->;
}
