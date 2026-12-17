// Unit:      unsorted/fn_006CF000.cpp
// Functions: 0x006cf0e0 to 0x006cff90, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a 20-byte value (16 bytes and a flag); the argument types are not known.
// HYPOTHESIS: this is the class fn_00460000.cpp declares as fn_006cf2d0_object, whose
// constructor is 0x006cf2d0; the two declarations should be merged into one header.
class fn_006cf290_object
{
public:
	fn_006cf290_object();
	fn_006cf290_object(const void *data);
	fn_006cf290_object(const char *text);

	void fn_006cf490(const char *text);
	void fn_006cf5d0(const void *data);

	unsigned long	m_00[4];
	unsigned char	m_10;
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cf770_owner
{
public:
	char fn_006cf770();

	char	pad00[0x10];
	char	m_10;
};

// FUNCTION: STARFLEETOP 0x006cf290
fn_006cf290_object::fn_006cf290_object()
{
	m_00[0] = 0;
	m_00[1] = 0;
	m_00[2] = 0;
	m_00[3] = 0;
	m_10 = 0;
}

// FUNCTION: STARFLEETOP 0x006cf2b0
fn_006cf290_object::fn_006cf290_object(const void *data)
{
	fn_006cf5d0(data);
}

// FUNCTION: STARFLEETOP 0x006cf2f0
fn_006cf290_object::fn_006cf290_object(const char *text)
{
	fn_006cf490(text);
}

// FUNCTION: STARFLEETOP 0x006cf770
char fn_006cf770_owner::fn_006cf770()
{
	return m_10;
}
