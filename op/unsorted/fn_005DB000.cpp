// Unit:      unsorted/fn_005DB000.cpp
// Functions: 0x005db0a9 to 0x005dbfc3, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: free function on one pointer; its type is unknown.
void fn_006cbb10( void* object );

// HYPOTHESIS: the owner is unknown; only the offsets the two functions read are recovered.
class fn_005db2da_owner
{
public:
	bool fn_005db2da();
	void fn_005db4c7( void* unused );

	void*	m_00;
	void*	m_04;
	char	pad08[0x38];
	tOptex	m_40;
	char	pad54[0x08];
	int		m_5c;
};

// HYPOTHESIS: the owner and the types of the four arguments are unknown.
class fn_005db409_owner
{
public:
	void fn_005db409( int, int, int, int );
};

// FUNCTION: STARFLEETOP 0x005db2da
bool fn_005db2da_owner::fn_005db2da()
{
	m_40.Enter();
	bool result = true;
	if (m_5c != 1)
		result = false;
	m_40.Leave();
	return result;
}

// HYPOTHESIS: the argument is unread.
// FUNCTION: STARFLEETOP 0x005db4c7
void fn_005db2da_owner::fn_005db4c7( void* unused )
{
	m_40.Enter();
	fn_006cbb10( m_00 );
	fn_006cbb10( m_04 );
	m_40.Leave();
}

// HYPOTHESIS: the third argument is the object; the fourth and fifth are passed on.
// FUNCTION: STARFLEETOP 0x005db4f2
void fn_005db4f2( int a1, int a2, fn_005db409_owner* a3, int a4, int a5 )
{
	a3->fn_005db409( a1, a2, a4, a5 );
}

// FUNCTION: STARFLEETOP 0x005db50b
void fn_005db50b( int a1, int a2, fn_005db409_owner* a3, int a4, int a5 )
{
	a3->fn_005db409( a1, a2, a4, a5 );
}

struct fn_006cc530_record;
unsigned long fn_006cc900( fn_006cc530_record* record );

#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: a wrapper whose first member is a server entry, followed by a campaign info
// (0x005db873 constructs the member at +4, 0x005db882 destroys it). It may be the class of
// the argument of 0x0046062e, which calls 0x005db919 beside this.
class fn_005db910_owner
{
public:
	fn_005db910_owner();
	~fn_005db910_owner();
	unsigned long fn_005db910();

	fn_006cc530_record*	m_00;
	tCampaignInfo	m_04;
};

// FUNCTION: STARFLEETOP 0x005db873
fn_005db910_owner::fn_005db910_owner()
{
}

// FUNCTION: STARFLEETOP 0x005db882
fn_005db910_owner::~fn_005db910_owner()
{
}

// HYPOTHESIS: returns the entry's address.
// FUNCTION: STARFLEETOP 0x005db910
unsigned long fn_005db910_owner::fn_005db910()
{
	return fn_006cc900( m_00 );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005dbd01_owner
{
public:
	int fn_005dbd01(int a1);
	int fn_005dbd12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005dbd01
int fn_005dbd01_owner::fn_005dbd01(int a1)
{
	return fn_005dbd12(m_8, 1, a1);
}
