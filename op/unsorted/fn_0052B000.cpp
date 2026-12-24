// Unit:      unsorted/fn_0052B000.cpp
// Functions: 0x0052b011 to 0x0052b327, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/fn_00534950_object.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0052db22_owner.h"
#include "unsorted/fn_0052db55_owner.h"
#include "unsorted/fn_0052db7e_owner.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/tObject_0096ed60.h"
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

// MATCH-ONLY: the library vector whose destructor is claimed as fn_0052db22_owner's (0x0052db22).
class fn_0052b083_vector
{
public:
	explicit fn_0052b083_vector(const std::allocator<int>& al = std::allocator<int>())
		: m_allocator(al), m_first(0), m_last(0), m_end(0) {}
	~fn_0052b083_vector() { ((fn_0052db22_owner*)this)->fn_0052db22(); }

	std::allocator<int>	m_allocator;
	fn_0052db22_elem*	m_first;
	fn_0052db22_elem*	m_last;
	fn_0052db22_elem*	m_end;
};

// MATCH-ONLY: the library map whose set-up is claimed as fn_0042511e_tree's (0x0042511e) and whose
// destructor is claimed as fn_0052db7e_owner's (0x0052db7e).
class fn_0052b083_map
{
public:
	explicit fn_0052b083_map(const std::less<int>& pred = std::less<int>(), const std::allocator<int>& al = std::allocator<int>())
		: m_allocator(al), m_compare(pred), m_multi(false) { ((fn_0042511e_tree*)this)->fn_0042511e(); }
	~fn_0052b083_map() { ((fn_0052db7e_owner*)this)->fn_0052db7e(); }

	std::allocator<int>	m_allocator;
	std::less<int>	m_compare;
	char	m_pad[2];
	void*	m_head;
	void*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

// HYPOTHESIS: a global at 0x0096ed60 of an unnamed class; its constructor 0x0052b083 and destructor 0x0052b1f2 are out of line.
// The members' types are those the constructor shows; what the two vectors hold is not known.
class fn_0052b083_Object
{
public:
	fn_0052b083_Object();
	~fn_0052b083_Object();

	fn_0052b083_vector	m_00;
	fn_0052b083_map	m_10;	// the place of each value of the table at 0x0085a788
	std::string	m_24;
	fn_005717f7_vector	m_34;	// destroyed through 0x00571a7a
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

// HYPOTHESIS: one object owned outside the class; 0x0052da17 returns the pointer.
extern fn_0058b434_owner* g_0096f0d4;

// FUNCTION: STARFLEETOP 0x0052b1f2
fn_0052b083_Object::~fn_0052b083_Object()
{
	((tObject_0096ed60*)this)->fn_0052bf32();
	delete m_50;
	delete m_54;
	if( g_0096f0d4 )
	{
		delete g_0096f0d4;
		g_0096f0d4 = 0;
	}
}

// HYPOTHESIS: the destructor of the record that tSetupScript holds two of.
// FUNCTION: STARFLEETOP 0x0052b2d1
fn_0052b2d1_Member::~fn_0052b2d1_Member()
{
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
