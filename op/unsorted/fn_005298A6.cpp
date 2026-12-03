// Unit:      unsorted/fn_005298A6.cpp
// Functions: 0x005298a6 to 0x00529937, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <xstring>

// HYPOTHESIS: the class of the object this constructor builds is unnamed; only the two words it
// sets and the string at +0xc are known.
class fn_005298b0_Object
{
public:
	fn_005298b0_Object();
	int m_field0;
	int m_field4;
	// HYPOTHESIS: a word the constructor leaves unset.
	int m_field8;
	std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fieldC;
};

// FUNCTION: STARFLEETOP 0x005298b0
fn_005298b0_Object::fn_005298b0_Object()
	: m_field0(0), m_field4(-1)
{
}
