// Unit:      unsorted/tMetaMapNormalHex.cpp
// Functions: 0x005e4789 to 0x005e4892, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaMapControl.h"

#include <functional>
#include <map>

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// FUNCTION: STARFLEETOP 0x005e4789
tMetaMapNormalHex::tMetaMapNormalHex()
{
}

// MATCH-ONLY: views the map as the library's map< long, float >, whose find the exe calls. The
// base's last parameter is declared as a point's reference; the exe passes the word found at key 0.
// FUNCTION: STARFLEETOP 0x005e47d0
tMetaMapNormalHex::tMetaMapNormalHex( nDatabase::tID id, int type, const tHexPoint &position, const tPoint &point, const fn_0053a6cc_map &values, const tPoint &offset )
	: tMetaMapSprite( id, type, position, point, **(const tPoint **)&( *( (std::map< long, float > *)&values )->find( 0 ) ).second ),
	  m_4c( offset.x ),
	  m_4e( offset.y ),
	  m_50( &values.m_tree )
{
}

// HYPOTHESIS: the point at +0x4c, which 0x005e4882 stores as one dword over m_4c and m_4e.
// FUNCTION: STARFLEETOP 0x005e4882
void tMetaMapNormalHex::fn_005e4882( const tPoint &point )
{
	*(int*)&m_4c = *(const int*)&point;
}

// FUNCTION: STARFLEETOP 0x005e488e
const tPoint &tMetaMapNormalHex::fn_005e488e()
{
	return *(const tPoint *)&m_4c;
}

// MATCH-ONLY: views the container as the library's map< long, float >, as the constructor does.
// FUNCTION: STARFLEETOP 0x005e4892
int tMetaMapNormalHex::vfunction0( int param_1 )
{
	std::map< long, float >::iterator it = ( (std::map< long, float > *)&m_50 )->find( *(const long *)&param_1 );
	if( it == ( (std::map< long, float > *)&m_50 )->end() )
	{
		return -1;
	}
	return *(const int *)&( *it ).second;
}
