// Unit:      unsorted/fn_006DE000.cpp
// Functions: 0x006de0c0 to 0x006deef0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006de910_owner
{
public:
	void fn_006de910(int a1, int a2, int a3);
	unsigned int fn_006de940();
	unsigned int fn_006de970();
	unsigned int fn_006de9a0();
	void fn_006de9d0(fn_006de910_owner* other);
	unsigned int fn_006e0920();

	char	pad00[0x2c];
	int	m_2c;
	char	pad30[0x60];
	// HYPOTHESIS: unsigned, from the compare in 0x006de940 and 0x006de970
	unsigned int	m_90;
	unsigned int	m_94;
	int	m_98;
};

// FUNCTION: STARFLEETOP 0x006de910
void fn_006de910_owner::fn_006de910(int a1, int a2, int a3)
{
	m_90 = a1;
	m_94 = a2;
	m_98 = a3;
}

// HYPOTHESIS: same class as 0x006de910, which writes these two members
// FUNCTION: STARFLEETOP 0x006de940
unsigned int fn_006de910_owner::fn_006de940()
{
	unsigned int limit = m_90;
	if (m_2c != 1 && fn_006e0920() < limit)
		return fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de970
unsigned int fn_006de910_owner::fn_006de970()
{
	unsigned int limit = m_94;
	if (m_2c != 1 && fn_006e0920() < limit)
		return fn_006e0920();
	return limit;
}

// HYPOTHESIS: same class as 0x006de910, which writes the member read here
// FUNCTION: STARFLEETOP 0x006de9a0
unsigned int fn_006de910_owner::fn_006de9a0()
{
	unsigned int limit = m_98;
	if (m_2c != 1 && fn_006e0920() < limit)
		return fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de9d0
void fn_006de910_owner::fn_006de9d0(fn_006de910_owner* other)
{
	fn_006de910(other->m_90, other->m_94, other->m_98);
}

// HYPOTHESIS: the class held at 0x80 is unknown; the call shape is the only evidence.
class fn_006d0110_owner
{
public:
	void fn_006d0110(int a1, int a2);
};

// HYPOTHESIS: the owner of 0x006deec0 is unknown; the offset 0x80 is the only evidence.
class fn_006deec0_owner
{
public:
	void fn_006deec0(int a1, int a2);
	int fn_006e13f0(int a1, int a2);

	char	pad00[0x80];
	fn_006d0110_owner*	m_80;
};

// FUNCTION: STARFLEETOP 0x006deec0
void fn_006deec0_owner::fn_006deec0(int a1, int a2)
{
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110(fn_006e13f0(a1, 1), a2);
}
