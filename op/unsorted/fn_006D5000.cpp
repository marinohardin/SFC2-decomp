// Unit:      unsorted/fn_006D5000.cpp
// Functions: 0x006d5090 to 0x006d5fe0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a global at 0x00c7ed90 of an unnamed 0x1c0-byte class, built by 0x006eed00 from
// the 0x331-byte block of DER-encoded data at 0x00888b10 and a zero, and destroyed by 0x006d56b0.
class fn_006eed00_Object
{
public:
	// MATCH-ONLY: the size and the flag are default arguments so that the global below can be
	// written without a parameter list, the form tools/manifest.py reads; the call is the same.
	fn_006eed00_Object( const unsigned char * data, int size = 0x331, int flag = 0 );
	~fn_006eed00_Object();

	char	pad00[0x1c0];
};

extern const unsigned char g_00888b10[];

// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x006d5660
fn_006eed00_Object g_00c7ed90 = g_00888b10;
