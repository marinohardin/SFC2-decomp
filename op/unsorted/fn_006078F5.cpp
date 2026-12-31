extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00607730
void fn_00607730()
{
	atexit( fn_004bd431 );
}

unsigned int __fastcall fn_006078f5(const unsigned char* p);

// HYPOTHESIS: 29 three-byte entries at 0x007b61f0 and the values read from them, at 0x00c3a52c;
// their names are not known.
extern const unsigned char g_007b61f0[29][3];

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00c3a52c_VALUE { \
	fn_006078f5( g_007b61f0[0] ), \
	fn_006078f5( g_007b61f0[1] ), \
	fn_006078f5( g_007b61f0[2] ), \
	fn_006078f5( g_007b61f0[3] ), \
	fn_006078f5( g_007b61f0[4] ), \
	fn_006078f5( g_007b61f0[5] ), \
	fn_006078f5( g_007b61f0[6] ), \
	fn_006078f5( g_007b61f0[7] ), \
	fn_006078f5( g_007b61f0[8] ), \
	fn_006078f5( g_007b61f0[9] ), \
	fn_006078f5( g_007b61f0[10] ), \
	fn_006078f5( g_007b61f0[11] ), \
	fn_006078f5( g_007b61f0[12] ), \
	fn_006078f5( g_007b61f0[13] ), \
	fn_006078f5( g_007b61f0[14] ), \
	fn_006078f5( g_007b61f0[15] ), \
	fn_006078f5( g_007b61f0[16] ), \
	fn_006078f5( g_007b61f0[17] ), \
	fn_006078f5( g_007b61f0[18] ), \
	fn_006078f5( g_007b61f0[19] ), \
	fn_006078f5( g_007b61f0[20] ), \
	fn_006078f5( g_007b61f0[21] ), \
	fn_006078f5( g_007b61f0[22] ), \
	fn_006078f5( g_007b61f0[23] ), \
	fn_006078f5( g_007b61f0[24] ), \
	fn_006078f5( g_007b61f0[25] ), \
	fn_006078f5( g_007b61f0[26] ), \
	fn_006078f5( g_007b61f0[27] ), \
	fn_006078f5( g_007b61f0[28] ) }

typedef unsigned int UINT;	// as <windows.h> has it; the manifest reads a one-word type only

// FUNCTION: STARFLEETOP 0x00607741
UINT g_00c3a52c[29] = g_00c3a52c_VALUE;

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
