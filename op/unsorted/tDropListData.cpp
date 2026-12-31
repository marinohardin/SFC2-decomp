// Unit:      unsorted/tDropListData.cpp
// Functions: 0x004bcb55 to 0x004bcb55, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/fn_004bcf06_owner.h"
#include "unsorted/fn_004c2264_owner.h"
#include "unsorted/fn_004c2275_owner.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35ac
#include "unsorted/tShadowBase.h"	// tValueIntStat
template<> void std::vector< tString >::insert( iterator _P, size_type _M, const tString& _X );	// 0x0042516e
// HYPOTHESIS: tables of names; the constructor reads 25 entries of the first and 24 of the second.
extern char* g_0083e2ec[];
extern char* g_0083d2a0[];

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for the matrix below, which has no destructor
// here (it pushes the lone `ret` at 0x004bd431).
// FUNCTION: STARFLEETOP 0x004bcb32
void fn_004bcb32()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x0091a238; its name is not known.
// FUNCTION: STARFLEETOP 0x004bcb43
tMatrix g_0091a238;

// MATCH-ONLY: the value object's constructors (out-of-line copies 0x0060a82b and 0x00607f98) are
// expanded for the three members here.
inline tValue<tListData>::tValue()
{
}

inline tDropListData::tDropListData()
{
}

// The analysis names this address for tDropListData, whose constructor it inlines three times.
// FUNCTION: STARFLEETOP 0x004bcb55
fn_004bcf06_owner::fn_004bcf06_owner()
{
	m_a4.clear();
	m_84.clear();
	m_94.clear();

	tString text( "Random" );
	m_a4.push_back( text );
	m_84.push_back( text );
	m_94.push_back( text );

	int i;
	for ( i = 0; i < 25; i++ )
	{
		text = g_0083e2ec[i];
		m_84.push_back( text );
	}
	for ( i = 0; i < 24; i++ )
	{
		text = g_0083d2a0[i];
		m_94.push_back( text );
	}

	((fn_004c2275_owner *)&m_58)->fn_004c2275( (int)&m_a4 );
	((fn_004c2264_owner *)&m_58)->fn_004c2264( 0x10126, -1 );
	((tValueIntStat *)&m_58)->fn_004cf594( 0 );

	((fn_004c2275_owner *)&m_00)->fn_004c2275( (int)&m_84 );
	((fn_004c2264_owner *)&m_00)->fn_004c2264( 0x10127, -1 );
	((tValueIntStat *)&m_00)->fn_004cf594( 0 );

	((fn_004c2275_owner *)&m_2c)->fn_004c2275( (int)&m_94 );
	((fn_004c2264_owner *)&m_2c)->fn_004c2264( 0x10128, -1 );
	((tValueIntStat *)&m_2c)->fn_004cf594( 0 );

	fn_004d35ac( &m_58, "ClassList" );
	fn_004d35ac( &m_2c, "HullDropList" );
	fn_004d35ac( &m_00, "RaceDropList" );
}

// FUNCTION: STARFLEETOP 0x004cf3de ??_GtDropListData@@UAEPAXI@Z
