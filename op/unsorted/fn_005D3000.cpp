// Unit:      unsorted/fn_005D3000.cpp
// Functions: 0x005d30c2 to 0x005d3794, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: the pointee's destructor is 0x005d28c1; its class is not known.
class fn_005d28c1_object
{
public:
	void fn_005d28c1();
};

// HYPOTHESIS: an owning pointer behind a flag, as 0x005d978b's object.
class fn_005d3794_object
{
public:
	~fn_005d3794_object();

	char m_flag;
	fn_005d28c1_object* m_value;
};

// FUNCTION: STARFLEETOP 0x005d3794
fn_005d3794_object::~fn_005d3794_object()
{
	if( m_flag )
	{
		fn_005d28c1_object* value = m_value;
		if( value )
		{
			value->fn_005d28c1();
			operator delete( value );
		}
	}
}
