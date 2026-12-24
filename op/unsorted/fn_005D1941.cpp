// Unit:      unsorted/fn_005D1941.cpp
// Functions: 0x005d1941 to 0x005d1ea0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/tCampaignInfo.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the assignment of the campaign
// info at +0x30.
class fn_005d1941_owner
{
public:
	void fn_005d1941(const tCampaignInfo &a1);

	char	pad00[0x30];
	tCampaignInfo	m_30;
	tOptex	m_198;
};

// FUNCTION: STARFLEETOP 0x005d1941
void fn_005d1941_owner::fn_005d1941(const tCampaignInfo &a1)
{
	tOptex::tGuard guard( &m_198 );

	m_30 = a1;
	guard.Leave();
}

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the access below.
class fn_005d1c4c_owner
{
public:
	void fn_005d1c4c();

	char	pad00[0x198];
	tOptex	m_198;
};

// FUNCTION: STARFLEETOP 0x005d1c4c
void fn_005d1c4c_owner::fn_005d1c4c()
{
	tOptex::tGuard guard( &m_198 );
}

// HYPOTHESIS: fn_006ccb20_record is declared in unsorted/fn_006CC000.cpp; only its name is needed here.
struct fn_006ccb20_record;
void fn_006ccd40(fn_006ccb20_record *record);

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the call on the record at +0x2c.
class fn_005d1c63_owner
{
public:
	void fn_005d1c63(int a1);

	char	pad00[0x2c];
	fn_006ccb20_record *	m_2c;
	char	pad30[0x168];
	tOptex	m_198;
};

// FUNCTION: STARFLEETOP 0x005d1c63
void fn_005d1c63_owner::fn_005d1c63(int a1)
{
	m_198.Enter();
	fn_006ccd40(m_2c);
	m_198.Leave();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005d1c89_owner
{
public:
	int fn_005d1c89(int a1);
	int fn_005d1bbe();
};

// FUNCTION: STARFLEETOP 0x005d1c89
int fn_005d1c89_owner::fn_005d1c89(int a1)
{
	return fn_005d1bbe();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005d1c99_owner
{
public:
	int fn_005d1c99(int a1);
	int fn_005d1941(int);
};

// FUNCTION: STARFLEETOP 0x005d1c99
int fn_005d1c99_owner::fn_005d1c99(int a1)
{
	return fn_005d1941(a1);
}
