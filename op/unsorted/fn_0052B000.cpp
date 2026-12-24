// Unit:      unsorted/fn_0052B000.cpp
// Functions: 0x0052b011 to 0x0052b327, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_00534950_object.h"
#include "unsorted/fn_0052db55_owner.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/fn_0052afe4_Object.h"

// HYPOTHESIS: reads as the assignment of the member 0x0052afe4 copies.
// FUNCTION: STARFLEETOP 0x0052b011
fn_0052b011_Object& fn_0052b011_Object::fn_0052b011(const fn_0052b011_Object& other)
{
	m_00 = other.m_00;
	m_04 = other.m_04;
	m_08 = other.m_08;
	m_0c = other.m_0c;
	return *this;
}

// HYPOTHESIS: a global at 0x0096ed60 of an unnamed class; its constructor 0x0052b083 and destructor 0x0052b1f2 are out of line.
// The members' types are those the constructor shows; what the two vectors hold is not known.
class fn_0052b083_Object
{
public:
	fn_0052b083_Object();
	~fn_0052b083_Object();

	std::vector<int>	m_00;
	fn_00424ea9_map	m_10;	// the place of each value of the table at 0x0085a788
	std::string	m_24;
	std::vector<int>	m_34;
	bool	m_44;
	int	m_48;
	int	m_4c;
	fn_00534950_object*	m_50;
	fn_0052b2d1_Member*	m_54;
	tString	m_58;
	tString	m_80;
	bool	m_a8;
	char	m_ac[0x188 - 0xac];
	int	m_188;
	int	m_18c;
	int	m_190;
	tString	m_194[10];
	int	m_324;
	int	m_328;
	bool	m_32c;
};
// FUNCTION: STARFLEETOP 0x0052b06d
// FUNCTION: STARFLEETOP 0x0052b063
fn_0052b083_Object g_0096ed60;

extern int g_0085a788[75];

// FUNCTION: STARFLEETOP 0x0052b083
fn_0052b083_Object::fn_0052b083_Object()
	: m_a8( false ), m_188( 0 ), m_18c( 0 ), m_190( 2 ), m_324( 0 ), m_328( 0 ), m_32c( false )
{
	m_50 = new fn_00534950_object;
	m_48 = 0;
	m_54 = new fn_0052b2d1_Member;
	m_44 = false;
	for( int i = 0; i < 75; i++ )
		*((fn_0052db55_owner*)&m_10)->fn_0052db55( &g_0085a788[i] ) = i;
	m_24 = "";
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052b31f_owner
{
public:
	void fn_0052b31f();

	char	pad00[0x324];
	int	m_324;
};

// FUNCTION: STARFLEETOP 0x0052b31f
void fn_0052b31f_owner::fn_0052b31f()
{
	m_324 = 0;
}
