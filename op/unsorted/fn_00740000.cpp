// Unit:      unsorted/fn_00740000.cpp
// Functions: 0x00740005 to 0x00740d92, 47 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern int g_00c800b8;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
void fn_00740d92();

// FUNCTION: STARFLEETOP 0x00740d64
void fn_00740d64()
{
	if ( !g_00c800b8 )
	{
		fn_0073b130( 11 );
		if ( !g_00c800b8 )
		{
			fn_00740d92();
			++g_00c800b8;
		}
		fn_0073b191( 11 );
	}
}
