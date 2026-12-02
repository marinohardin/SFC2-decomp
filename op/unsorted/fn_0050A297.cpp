// Unit:      unsorted/fn_0050A297.cpp
// Functions: 0x0050a297 to 0x0050a2e1, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

// HYPOTHESIS: the class of this constructor-like function is unknown; layout from the bytes only.
struct fn_0050a2e1_Fields
{
	long m00;
	long m04;
	long m08;
	long m0c;
	unsigned char m10[4];
	long m14;

	fn_0050a2e1_Fields(long a, long b, const unsigned char* c, long d);
};

// FUNCTION: STARFLEETOP 0x0050a2e1
fn_0050a2e1_Fields::fn_0050a2e1_Fields(long a, long b, const unsigned char* c, long d)
{
	m00 = 0;
	m04 = a;
	m14 = 0;
	m08 = b;
	m0c = d;
	if (c == 0) {
		m10[3] = 0xaf;
		m10[0] = 0xaf;
		m10[1] = 0xaf;
		m10[2] = 0xaf;
	} else {
		*(long*)m10 = *(const long*)c;
	}
}
