// Unit:      unsorted/fn_004B0000.cpp
// Functions: 0x004b0016 to 0x004b05f8, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

extern float g_00919950;
extern float g_00919954;

// HYPOTHESIS: two coordinates passed and stored together; the type is not named.
struct fn_004b00bb_point
{
	float x;
	float y;
};

// HYPOTHESIS: a window of four cells by four around a point, with the cell sizes in the two
// globals; the class and its members are not named.
class fn_004b00bb_owner
{
public:
	void fn_004b00bb( fn_004b00bb_point point );

	fn_004b00bb_point m_00;
	fn_004b00bb_point m_08;
	fn_004b00bb_point m_10;
};

// FUNCTION: STARFLEETOP 0x004b00bb
void fn_004b00bb_owner::fn_004b00bb( fn_004b00bb_point point )
{
	m_00 = point;
	m_08.x = ( floor( m_00.x / g_00919954 ) - 2.0 ) * g_00919954;
	m_08.y = ( floor( m_00.y / g_00919950 ) - 2.0 ) * g_00919950;
	m_10.x = g_00919954 * 4.0f + m_08.x;
	m_10.y = g_00919950 * 4.0f + m_08.y;
}
