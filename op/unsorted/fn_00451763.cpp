// Unit:      unsorted/fn_00451763.cpp
// Functions: 0x00451763 to 0x00451dee, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tStoresState.h"

// HYPOTHESIS: a member of tMissileInfo, as the functions it calls on the same object are;
// parameter names and types.
// FUNCTION: STARFLEETOP 0x00451785
long tStoresState::tMissileInfo::fn_00451785( long from, long to, long count )
{
	if ( from == fn_00451b17( from ) && to == fn_00451b17( to ) )
	{
		count = (long)( (float)fn_0045176e( from ) / (float)fn_0045176e( to ) * count );
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x004517e1
long tStoresState::tMissileInfo::fn_004517e1()
{
	long total = 0;

	for ( int i = 0; i < 25; i++ )
	{
		if ( mb0[i] != 0 )
			total += m7e[i] * mb0[i];
	}
	return total / fn_00451763();
}

// FUNCTION: STARFLEETOP 0x0045189f
long tStoresState::tMissileInfo::fn_0045189f( long count )
{
	if ( fn_00451cac() > 0 )
		fn_00451818();
	fn_00451b54();
	fn_00451bef();
	m18 += count;
	if ( m18 > m14 )
	{
		count += m14 - m18;
		m18 = m14;
	}
	else if ( m18 < 0 )
	{
		count -= m18;
		m18 = 0;
	}
	fn_00451bc8();
	return count;
}

// FUNCTION: STARFLEETOP 0x00451904
void tStoresState::tMissileInfo::fn_00451904( long count )
{
	if ( fn_00451cac() > 0 )
		fn_00451818();
	fn_00451b54();
	fn_00451bef();
	m18 += count;
	fn_00451bc8();
}

// FUNCTION: STARFLEETOP 0x00451a8b
long tStoresState::tMissileInfo::fn_00451a8b()
{
	long first = fn_00451cac();

	return first + fn_00451cdb();
}
