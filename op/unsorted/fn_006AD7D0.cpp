// Unit:      unsorted/fn_006AD7D0.cpp
// Functions: 0x006ad7d0 to 0x006adf80, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tEdge.h"

// Added to a double, these leave its value in the low word of the sum: as a rounded integer
// (1.5 * 2^52), and as fixed point with 19 fraction bits (1.5 * 2^33).
extern const double g_007b96e0;
extern const double g_007b96e8;

// HYPOTHESIS: inline functions of this kind, names unknown: mNewRight's bytes come out only when
// both sums are made in an inlined function's own parameter.
inline long DoubleToFixed(double value)
{
	value += g_007b96e8;
	return *(long *)&value;
}

inline long DoubleToLong(double value)
{
	value += g_007b96e0;
	return *(long *)&value;
}

// FUNCTION: STARFLEETOP 0x006ad7d0
void tEdge::mNewRight()
{
	long *start = g_00c7c4b0;
	long *end = (start > g_00c7c554) ? start - 9 : g_00c7c55c;
	g_00c7c4b0 = end;

	field_0000 = ((end[1] + 0x7ffff) >> 19) - ((start[1] + 0x7ffff) >> 19);
	if (field_0000 > 0)
	{
		field_0004 = DoubleToFixed((double)(end[0] - start[0]) / (end[1] - start[1]));

		// from the vertex down to the first whole line
		long preStep = ((start[1] + 0x7ffff) & 0xfff80000) - start[1];
		if (preStep)
		{
			field_0020 = start[0] + DoubleToLong((double)field_0004 * preStep * (1.0 / 524288.0));
		}
		else
		{
			field_0020 = start[0];
		}
	}
}

// FUNCTION: STARFLEETOP 0x006ad890
void tEdge::mNewLeft()
{
	long *start = g_00c7c564;
	long *end = (start < g_00c7c55c) ? start + 9 : g_00c7c554;
	g_00c7c564 = end;

	field_0000 = ((end[1] + 0x7ffff) >> 19) - ((start[1] + 0x7ffff) >> 19);
	if (field_0000 > 0)
	{
		// HYPOTHESIS: unions; the original's frame is not aligned, as it would be for double locals.
		union {
			double d;
			long l;
		} ldxdy, ldudy, ldvdy, ldrdy, ldwdy;

		double dy = 1.0 / (end[1] - start[1]);
		ldxdy.d = (end[0] - start[0]) * dy + g_007b96e8;
		ldudy.d = (end[3] - start[3]) * dy + g_007b96e8;
		ldvdy.d = (end[4] - start[4]) * dy + g_007b96e8;
		ldrdy.d = (end[8] - start[8]) * dy + g_007b96e8;
		ldwdy.d = (end[2] - start[2]) * dy + g_007b96e8;
		field_0004 = ldxdy.l;
		field_000c = ldudy.l;
		field_0010 = ldvdy.l;
		field_0014 = ldrdy.l;
		field_0008 = ldwdy.l;

		// from the vertex down to the first whole line
		long preStep = ((start[1] + 0x7ffff) & 0xfff80000) - start[1];
		if (preStep)
		{
			union {
				double d;
				long l;
			} ddxdy, ddudy, ddvdy, ddrdy, ddwdy;

			double step = preStep;
			ddxdy.d = ldxdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0020 = start[0] + ddxdy.l;
			ddudy.d = ldudy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0024 = start[3] + ddudy.l;
			ddvdy.d = ldvdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0028 = start[4] + ddvdy.l;
			ddrdy.d = ldrdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_002c = start[8] + ddrdy.l;
			ddwdy.d = ldwdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0038 = start[2] + ddwdy.l;
		}
		else
		{
			field_0020 = start[0];
			field_0024 = start[3];
			field_0028 = start[4];
			field_002c = start[8];
			field_0038 = start[2];
		}
	}
}

// FUNCTION: STARFLEETOP 0x006ada90
void tEdge::mNewLeftRGB()
{
	long *start = g_00c7c564;
	long *end = (start < g_00c7c55c) ? start + 9 : g_00c7c554;
	g_00c7c564 = end;

	field_0000 = ((end[1] + 0x7ffff) >> 19) - ((start[1] + 0x7ffff) >> 19);
	if (field_0000 > 0)
	{
		// HYPOTHESIS: unions, as in mNewLeft.
		union {
			double d;
			long l;
		} ldxdy, ldwdy, ldrdy, ldgdy, ldbdy;

		double dy = 1.0 / (end[1] - start[1]);
		ldxdy.d = (end[0] - start[0]) * dy + g_007b96e8;
		ldwdy.d = (end[2] - start[2]) * dy + g_007b96e8;
		ldrdy.d = (end[8] - start[8]) * dy + g_007b96e8;
		ldgdy.d = (end[7] - start[7]) * dy + g_007b96e8;
		ldbdy.d = (end[6] - start[6]) * dy + g_007b96e8;
		field_0004 = ldxdy.l;
		field_0008 = ldwdy.l;
		field_0014 = ldrdy.l;
		field_0018 = ldgdy.l;
		field_001c = ldbdy.l;

		// from the vertex down to the first whole line
		long preStep = ((start[1] + 0x7ffff) & 0xfff80000) - start[1];
		if (preStep)
		{
			union {
				double d;
				long l;
			} ddxdy, ddwdy, ddrdy, ddgdy, ddbdy;

			double step = preStep;
			ddxdy.d = ldxdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0020 = start[0] + ddxdy.l;
			ddwdy.d = ldwdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0038 = start[2] + ddwdy.l;
			ddrdy.d = ldrdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_002c = start[8] + ddrdy.l;
			ddgdy.d = ldgdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0030 = start[7] + ddgdy.l;
			ddbdy.d = ldbdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0034 = start[6] + ddbdy.l;
		}
		else
		{
			field_0020 = start[0];
			field_0038 = start[2];
			field_002c = start[8];
			field_0030 = start[7];
			field_0034 = start[6];
		}
	}
}

// FUNCTION: STARFLEETOP 0x006adc90
unsigned char tEdge::mStepLeft()
{
	if (--field_0000 <= 0)
	{
		while (g_00c7c564 != g_00c7c424)
		{
			mNewLeft();
			if (field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	field_0020 += field_0004;
	field_0024 += field_000c;
	field_0028 += field_0010;
	field_002c += field_0014;
	field_0038 += field_0008;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006add10
unsigned char tEdge::mStepRight()
{
	if (--field_0000 <= 0)
	{
		while (g_00c7c4b0 != g_00c7c424)
		{
			mNewRight();
			if (field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	field_0020 += field_0004;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006add60
unsigned char tEdge::mStepLeftRGB()
{
	if (--field_0000 <= 0)
	{
		while (g_00c7c564 != g_00c7c424)
		{
			mNewLeftRGB();
			if (field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	field_0020 += field_0004;
	field_0038 += field_0008;
	field_002c += field_0014;
	field_0030 += field_0018;
	field_0034 += field_001c;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006adde0
long tEdge::mSetVtxs()
{
	long top = g_00c7c438[0][1];
	long bottom = g_00c7c438[0][1];
	long *highest = g_00c7c438[0];
	g_00c7c424 = g_00c7c554 = g_00c7c438[0];
	g_00c7c55c = g_00c7c438[2];

	for ( long *v = g_00c7c438[1]; v <= g_00c7c438[2]; v += 9 )
	{
		if ( v[1] < top )
		{
			top = v[1];
			highest = v;
		}
		else if ( v[1] > bottom )
		{
			bottom = v[1];
			g_00c7c424 = v;
		}
	}
	g_00c7c4b0 = g_00c7c564 = highest;

	do
	{
		if ( g_00c7c4b0 == g_00c7c424 )
			return -1;
		g_00c7c510.mNewRight();
	} while ( g_00c7c510.field_0000 <= 0 );

	do
	{
		if ( g_00c7c564 == g_00c7c424 )
			return -1;
		g_00c7c3d0.mNewLeft();
	} while ( g_00c7c3d0.field_0000 <= 0 );

	return top;
}

// FUNCTION: STARFLEETOP 0x006adeb0
long tEdge::mSetVtxsRGB()
{
	long top = g_00c7c438[0][1];
	long bottom = g_00c7c438[0][1];
	long *highest = g_00c7c438[0];
	g_00c7c424 = g_00c7c554 = g_00c7c438[0];
	g_00c7c55c = g_00c7c438[2];

	for ( long *v = g_00c7c438[1]; v <= g_00c7c438[2]; v += 9 )
	{
		if ( v[1] < top )
		{
			top = v[1];
			highest = v;
		}
		else if ( v[1] > bottom )
		{
			bottom = v[1];
			g_00c7c424 = v;
		}
	}
	g_00c7c4b0 = g_00c7c564 = highest;

	do
	{
		if ( g_00c7c4b0 == g_00c7c424 )
			return -1;
		g_00c7c510.mNewRight();
	} while ( g_00c7c510.field_0000 <= 0 );

	do
	{
		if ( g_00c7c564 == g_00c7c424 )
			return -1;
		g_00c7c3d0.mNewLeftRGB();
	} while ( g_00c7c3d0.field_0000 <= 0 );

	return top;
}
