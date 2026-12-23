// Unit:      unsorted/fn_00456000.cpp
// Functions: 0x00456213 to 0x0045621a, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tValueBase.h"
#include "unsorted/fn_00456213_owner.h"
// fn_00456213_owner is in fn_00456213_owner.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x00456213
char fn_00456213_owner::fn_00456213()
{
	return m_90;
}

#include "unsorted/tTransporterSystem.h"

// FUNCTION: STARFLEETOP 0x0045621a
int tTransporterSystem::fn_0045621a( int param_1 )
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
