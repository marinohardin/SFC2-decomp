// Unit:      unsorted/fn_00736000.cpp
// Functions: 0x00736071 to 0x007366f6, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

void fn_0073c18b();

// HYPOTHESIS: 0x0073b800 asks for a range of handlers at a nesting depth.
// The table entries are five integers wide. Only offsets 4 and 8 are compared.
// FUNCTION: STARFLEETOP 0x007360e6
const int* fn_007360e6(const int* info, int depth, int state, unsigned int* first, unsigned int* last)
{
	int i = info[3];
	const int* map = (const int*)info[4];
	int previous = i;
	int limit = i;
	while (depth >= 0)
	{
		if (i == -1)
			fn_0073c18b();
		--i;
		if ((map[5 * i + 1] < state && state <= map[5 * i + 2]) || i == -1)
		{
			limit = previous;
			previous = i;
			--depth;
		}
	}
	*first = ++i;
	*last = limit;
	if ((unsigned int)limit > (unsigned int)info[3] || (unsigned int)i > (unsigned int)limit)
		fn_0073c18b();
	return map + 5 * i;
}

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
int fn_0073a6d1(int value, int mask);

// HYPOTHESIS: 0x007364aa consumes a signed decimal value.
// FUNCTION: STARFLEETOP 0x0073641f
long fn_0073641f(const char* text)
{
	while (g_0088eddc > 1 ? fn_0073a6d1((unsigned char)*text, 8)
		: g_0088ebd0[(unsigned char)*text] & 8)
		++text;
	int c = (unsigned char)*text++;
	int sign = c;
	if (c == '-' || c == '+')
		c = (unsigned char)*text++;
	long value = 0;
	while (g_0088eddc > 1 ? fn_0073a6d1(c, 4) : g_0088ebd0[c] & 4)
	{
		value = value * 10 + c - '0';
		c = (unsigned char)*text++;
	}
	if (sign == '-')
		return -value;
	return value;
}

// FUNCTION: STARFLEETOP 0x007364aa
extern "C" int __cdecl atoi(const char* text)
{
	return (int)fn_0073641f(text);
}
