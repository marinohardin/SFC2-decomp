// Unit:      unsorted/fn_0052AFE4.cpp
// Functions: 0x0052afe4 to 0x0052afe4, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the class of the member at +4 is unnamed; 0x0052b011 assigns it from another one.
// Its return type is unknown, and its size is the distance to the next word copied.
class fn_0052b011_Object
{
public:
	void fn_0052b011(const fn_0052b011_Object& other);
	char m_unknown0[0x1c];
};

// HYPOTHESIS: the class is unnamed; the function reads as its copy assignment, which leaves the
// word at +0 alone.
class fn_0052afe4_Object
{
public:
	fn_0052afe4_Object& operator=(const fn_0052afe4_Object& other);
	int m_unknown0;
	fn_0052b011_Object m_field4;
	long m_field20;
	long m_field24;
	char m_field28;
};

// FUNCTION: STARFLEETOP 0x0052afe4
fn_0052afe4_Object& fn_0052afe4_Object::operator=(const fn_0052afe4_Object& other)
{
	m_field4.fn_0052b011(other.m_field4);
	m_field20 = other.m_field20;
	m_field24 = other.m_field24;
	m_field28 = other.m_field28;
	return *this;
}
