// Unit:      unsorted/tOscillatingAnimationIterator.cpp
// Functions: 0x005e1e50 to 0x005e1eb6, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the constructor and destructor of the base are declared; its other virtuals are not yet known.
class tAnimationIterator
{
public:
	tAnimationIterator();
	virtual ~tAnimationIterator();
};

// HYPOTHESIS: member types and names; the constructor only shows four zeroed dwords.
class tOscillatingAnimationIterator : public tAnimationIterator
{
public:
	tOscillatingAnimationIterator();
	virtual ~tOscillatingAnimationIterator();
	void fn_005e1e97(long a, long b, long c);
	virtual void fn_005e1eb6();

	long m_04;
	long m_08;
	long m_0c;
	long m_10;
};

// FUNCTION: STARFLEETOP 0x005e1e50
tOscillatingAnimationIterator::tOscillatingAnimationIterator()
{
	m_04 = 0;
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
}

// FUNCTION: STARFLEETOP 0x005e1e70
// FUNCTION: STARFLEETOP 0x005e1e8c
tOscillatingAnimationIterator::~tOscillatingAnimationIterator()
{
}

// HYPOTHESIS: a member of this class (it lies in the class's unit range and writes its four dwords); parameter types.
// FUNCTION: STARFLEETOP 0x005e1e97
void tOscillatingAnimationIterator::fn_005e1e97(long a, long b, long c)
{
	m_10 = 1;
	m_04 = b;
	m_08 = a;
	m_0c = c;
}

// FUNCTION: STARFLEETOP 0x005e1eb6
void tOscillatingAnimationIterator::fn_005e1eb6()
{
	m_0c += m_10;
	if (m_0c == m_08)
		m_10 = -1;
	if (m_0c == m_04)
		m_10 = 1;
}
