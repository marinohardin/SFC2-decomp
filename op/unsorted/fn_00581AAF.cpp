// Unit:      unsorted/fn_00581AAF.cpp
// Functions: 0x00581aaf to 0x00581c46, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a free __stdcall function (or a member that does not use this); no caller is
// claimed. Counts the bits set in both masks.
// FUNCTION: STARFLEETOP 0x00581c46
int __stdcall fn_00581c46( unsigned int a, unsigned int b )
{
	int count = 0;
	for( int i = 0; i < 32; i++ )
	{
		unsigned int bit = 1 << i;
		if( ( a & bit ) && ( b & bit ) )
			count++;
	}
	return count;
}
