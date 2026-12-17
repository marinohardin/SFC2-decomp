// Unit:      unsorted/fn_00456000.cpp
// Functions: 0x00456213 to 0x0045621a, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tValueBase.h"
// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00456213_owner
{
public:
	char fn_00456213();

	char	pad00[0x90];
	char	m_90;
};

// FUNCTION: STARFLEETOP 0x00456213
char fn_00456213_owner::fn_00456213()
{
	return m_90;
}

// HYPOTHESIS: the owner is unknown. It holds 25 gauges' values at +0xd4 and a state for each at
// +0x458; the function moves up to param_1 of them from state 1 to state 2 where the value is one, and sets those values to zero.
class fn_0045621a_owner
{
public:
	int fn_0045621a( int param_1 );

	char			pad00[0xd4];
	tMinMaxFloat	m_d4[25];
	int				m_458[25];
};

// FUNCTION: STARFLEETOP 0x0045621a
int fn_0045621a_owner::fn_0045621a( int param_1 )
{
	int count = 0;
	for( int i = 0; i < 25; i++ )
	{
		if( m_d4[i] == 1.0f && m_458[i] == 1 )
		{
			m_d4[i].vfunction3( 0.0f );
			count++;
			m_458[i] = 2;
			if( count == param_1 )
				break;
		}
	}
	return count;
}
