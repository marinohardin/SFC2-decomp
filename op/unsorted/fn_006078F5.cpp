extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00607730
void fn_00607730()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: reads a 24-bit little-endian value; the argument arrives in ecx and no class is known.
// FUNCTION: STARFLEETOP 0x006078f5
unsigned int __fastcall fn_006078f5(const unsigned char* p)
{
	return (((p[2] << 8) | p[1]) << 8) | p[0];
}

// FUNCTION: STARFLEETOP 0x00607906
int fn_00607906( int param_1, int param_2, int param_3 )
{
	int red = (unsigned char)param_1 * 31 / 255;
	int green = (unsigned char)param_2 * 31 / 255;
	int blue = (unsigned char)param_3 * 31 / 255;
	return ( ( ( red | -0x200000 ) << 5 | green ) << 5 ) | blue;
}
