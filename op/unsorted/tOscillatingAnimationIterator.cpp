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
