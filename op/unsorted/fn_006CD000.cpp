// Unit:      unsorted/fn_006CD000.cpp
// Functions: 0x006cd070 to 0x006cdfe0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock2.h>

// HYPOTHESIS: the digit of a base-64 value, 0 for a value out of range.
// FUNCTION: STARFLEETOP 0x006cd070
char fn_006cd070(unsigned char value)
{
	if (value < 26) {
		return value + 'A';
	}
	if (value < 52) {
		return value + 'a' - 26;
	}
	if (value < 62) {
		return value + '0' - 52;
	}
	if (value == 62) {
		return '+';
	}
	if (value == 63) {
		return '/';
	}
	return 0;
}

// HYPOTHESIS: the parameter types; only the byte accesses are known.
// FUNCTION: STARFLEETOP 0x006cd210
void fn_006cd210(char* first, char* second)
{
	char temp = *first;
	*first = *second;
	*second = temp;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cdd20_owner
{
public:
	void fn_006cdd20(char a1);

	char	pad00[0x3c];
	char	m_3c;
};

// FUNCTION: STARFLEETOP 0x006cdd20
void fn_006cdd20_owner::fn_006cdd20(char a1)
{
	m_3c = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cdd30_owner
{
public:
	char fn_006cdd30();

	char	pad00[0x3c];
	char	m_3c;
};

// FUNCTION: STARFLEETOP 0x006cdd30
char fn_006cdd30_owner::fn_006cdd30()
{
	return m_3c;
}

// HYPOTHESIS: what 100001 stands for; both pending-operation errors map to it.
// FUNCTION: STARFLEETOP 0x006cdf60
int fn_006cdf60()
{
	int error = ::WSAGetLastError();
	if (error == WSAEWOULDBLOCK || error == WSAEINPROGRESS) {
		error = 100001;
	}
	return error;
}
