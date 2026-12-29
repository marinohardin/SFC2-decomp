// Unit:      unsorted/tStoresState__tMissileInfo_00451763.cpp
// Functions: 0x00451763 to 0x00451dee, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tStoresState.h"

// FUNCTION: STARFLEETOP 0x00451763
long tStoresState::tMissileInfo::fn_00451763()
{
	return fn_0045176e( m0e );
}

// FUNCTION: STARFLEETOP 0x0045176e
long tStoresState::tMissileInfo::fn_0045176e( long index )
{
	switch ( index )
	{
	case 0:
	case 2:
		return 1;
	case 1:
		return 2;
	}
	return 1;
}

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

// FUNCTION: STARFLEETOP 0x00451818
void tStoresState::tMissileInfo::fn_00451818()
{
	if ( m0d )
	{
		for ( int i = 0; i < 25; i++ )
		{
			if ( mb0[i] != 0 )
			{
				m4c[i] += m1a[i];
				m1a[i] = 0;

				long most = mb0[i] / fn_00451763() * ( m10 + 1 ) * m7e[i];
				if ( m4c[i] > most )
					m4c[i] = most;
			}
		}
	}
	if ( m0c && m16 != 0 )
	{
		m18 += m16;
		m16 = 0;
		if ( m18 > m14 )
			m18 = m14;
	}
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

// FUNCTION: STARFLEETOP 0x0045193a
long tStoresState::tMissileInfo::fn_0045193a( long count )
{
	unsigned long most[25];
	bool added = true;
	int i;

	fn_00451c03();
	fn_00451c18();
	fn_00451c2d();
	m12 = 0;
	m14 = 0;
	m16 = 0;
	m18 = 0;
	for ( i = 0; i < 25; i++ )
	{
		if ( mb0[i] != 0 )
		{
			most[i] = mb0[i] / fn_00451763() * ( m10 + 1 ) * m7e[i];
			m12 += m7e[i];
			m14 += most[i];
			m1a[i] = 0;
			m4c[i] = 0;
		}
		else
			most[i] = 0;
	}
	while ( count != 0 && added )
	{
		added = false;
		for ( i = 0; i < 25; i++ )
		{
			if ( mb0[i] != 0 )
			{
				unsigned long held = m4c[i] + m1a[i];
				if ( held < most[i] )
				{
					unsigned long step = m7e[i];

					added = true;
					if ( held + step > most[i] )
						step = most[i] - held;
					if ( count > step )
					{
						count -= step;
						m4c[i] += step;
					}
					else
					{
						m4c[i] += count;
						count = 0;
					}
				}
			}
		}
	}
	for ( i = 0; i < 25; i++ )
	{
		if ( mb0[i] != 0 )
		{
			m16 += m1a[i];
			m18 += m4c[i];
		}
	}
	m0c = true;
	m0d = true;
	return m16 + m18;
}

// FUNCTION: STARFLEETOP 0x00451a8b
long tStoresState::tMissileInfo::fn_00451a8b()
{
	long first = fn_00451cac();

	return first + fn_00451cdb();
}

// FUNCTION: STARFLEETOP 0x00451aa6
double tStoresState::tMissileInfo::fn_00451aa6( long arg5 )
{
	double factor = 1.0;

	switch ( m0f )
	{
	case 0:
		factor = 0.0;
		break;
	case 1:
		factor = 0.5;
		break;
	case 2:
		break;
	default:
		factor = 0.0;
		break;
	}
	factor = fn_00451763() * factor;
	// HYPOTHESIS: the argument is the item rates, passed as a long.
	return ( (tStoresState::tItemRates *)arg5 )->fn_0045139e( 1 ) * factor;
}

// FUNCTION: STARFLEETOP 0x00451aef
double tStoresState::tMissileInfo::fn_00451aef( long arg5 )
{
	double rate = fn_00451aa6( arg5 );

	return fn_00451a8b() * rate;
}

// FUNCTION: STARFLEETOP 0x00451b17
long tStoresState::tMissileInfo::fn_00451b17( long index )
{
	if ( index < 0 || index > 1 )
		index = 0;
	return index;
}

// FUNCTION: STARFLEETOP 0x00451b29
long tStoresState::tMissileInfo::fn_00451b29( long value )
{
	if ( m0f < 0 || m0f > 2 )
		value = 0;
	return value;
}

// FUNCTION: STARFLEETOP 0x00451b40
short tStoresState::tMissileInfo::fn_00451b40( long value )
{
	if ( value < 1 || value > 4 )
		value = 1;
	return value;
}

// FUNCTION: STARFLEETOP 0x00451b54
void tStoresState::tMissileInfo::fn_00451b54()
{
	if ( !m0c && m0d )
	{
		m12 = 0;
		m14 = 0;
		m16 = 0;
		m18 = 0;
		for ( int i = 0; i < 25; i++ )
		{
			if ( mb0[i] != 0 )
			{
				m12 += m7e[i];
				m14 += mb0[i] / fn_00451763() * ( m10 + 1 ) * m7e[i];
				m16 += m1a[i];
				m18 += m4c[i];
			}
		}
		m0c = true;
	}
}

// FUNCTION: STARFLEETOP 0x00451bc8
void tStoresState::tMissileInfo::fn_00451bc8()
{
	if ( !m0d && m0c )
	{
		fn_0045193a( m16 + m18 );
		m0d = true;
	}
}

// FUNCTION: STARFLEETOP 0x00451bef
void tStoresState::tMissileInfo::fn_00451bef()
{
	if ( m0d )
	{
		fn_00451b54();
		m0d = false;
	}
}

// FUNCTION: STARFLEETOP 0x00451c03
long tStoresState::tMissileInfo::fn_00451c03()
{
	m0e = fn_00451b17( m0e );
	return m0e;
}

// FUNCTION: STARFLEETOP 0x00451c18
long tStoresState::tMissileInfo::fn_00451c18()
{
	m0f = fn_00451b29( m0f );
	return m0f;
}

// FUNCTION: STARFLEETOP 0x00451c2d
short tStoresState::tMissileInfo::fn_00451c2d()
{
	m10 = fn_00451b40( m10 );
	return m10;
}

// FUNCTION: STARFLEETOP 0x00451c40
short tStoresState::tMissileInfo::fn_00451c40()
{
	return m12;
}

// FUNCTION: STARFLEETOP 0x00451c45
short tStoresState::tMissileInfo::fn_00451c45()
{
	long total = 0;

	if ( m0d )
	{
		for ( int i = 0; i < 25; i++ )
		{
			if ( mb0[i] != 0 )
				total += ( m10 + 1 ) * m7e[i] * mb0[i];
		}
		if ( fn_00451763() != 0 )
			total /= fn_00451763();
	}
	else if ( m0c )
		total = m14;
	return total;
}

// FUNCTION: STARFLEETOP 0x00451cac
short tStoresState::tMissileInfo::fn_00451cac()
{
	short total = 0;

	if ( m0d )
	{
		for ( int i = 0; i < 25; i++ )
		{
			if ( mb0[i] != 0 )
				total += m1a[i];
		}
	}
	else if ( m0c )
		total = m16;
	return total;
}

// FUNCTION: STARFLEETOP 0x00451cdb
short tStoresState::tMissileInfo::fn_00451cdb()
{
	short total = 0;

	if ( m0d )
	{
		for ( int i = 0; i < 25; i++ )
		{
			if ( mb0[i] != 0 )
				total += m4c[i];
		}
	}
	else if ( m0c )
		total = m18;
	return total;
}

// FUNCTION: STARFLEETOP 0x00451d07
long tStoresState::tMissileInfo::fn_00451d07( long value )
{
	if ( value == fn_00451b17( value ) && m0e != value )
	{
		if ( m0d )
		{
			for ( int i = 0; i < 25; i++ )
			{
				if ( mb0[i] != 0 )
				{
					m1a[i] = fn_00451785( m0e, value, m1a[i] );
					m4c[i] = fn_00451785( m0e, value, m4c[i] );
				}
			}
		}
		if ( m0c )
		{
			m14 = fn_00451785( m0e, value, m14 );
			m16 = fn_00451785( m0e, value, m16 );
			m18 = fn_00451785( m0e, value, m18 );
		}
		m0e = value;
	}
	return m0e;
}

// FUNCTION: STARFLEETOP 0x00451dcd
long tStoresState::tMissileInfo::fn_00451dcd( long value )
{
	if ( m0f != value )
		m0f = fn_00451b29( value );
	return m0f;
}

// FUNCTION: STARFLEETOP 0x00451dee
short tStoresState::tMissileInfo::fn_00451dee( long value )
{
	if ( value == fn_00451b40( value ) )
	{
		long count = fn_00451a8b();

		m10 = value;
		fn_0045193a( count );
	}
	return m10;
}
