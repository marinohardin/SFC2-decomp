// Unit:      unsorted/fn_0057E000.cpp
// Functions: 0x0057e0d4 to 0x0057e62d, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0057e152_owner
{
public:
	int * fn_0057e152();

	char	pad00[0x1c8];
	int	m_1c8;
};

// FUNCTION: STARFLEETOP 0x0057e152
int * fn_0057e152_owner::fn_0057e152()
{
	return &m_1c8;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0057e159_owner
{
public:
	int fn_0057e159();

	char	pad00[0x308];
	int	m_308;
};

// FUNCTION: STARFLEETOP 0x0057e159
int fn_0057e159_owner::fn_0057e159()
{
	return m_308;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0057e160_owner
{
public:
	int * fn_0057e160();

	char	pad00[0x238];
	int	m_238;
};

// FUNCTION: STARFLEETOP 0x0057e160
int * fn_0057e160_owner::fn_0057e160()
{
	return &m_238;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0057e167_owner
{
public:
	int * fn_0057e167();

	char	pad00[0x1ac];
	int	m_1ac;
};

// FUNCTION: STARFLEETOP 0x0057e167
int * fn_0057e167_owner::fn_0057e167()
{
	return &m_1ac;
}

// HYPOTHESIS: the analysis names 0x0057e517 and 0x0057e577 slots of
// tMemberCallback<nAsyncMissionProcedures::tMatchCharacter,nSwitch::tAddress::tStatusChangeInfo>;
// fn_0057e517_owner stands in for tMatchCharacter and fn_0057a96e_info for tStatusChangeInfo.
#include "unsorted/fn_0057a96e_info.h"
#include "Common/MemberCallback.h"

class fn_0057e517_owner {
};

// FUNCTION: STARFLEETOP 0x0057e517
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::operator()( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

// HYPOTHESIS: the bodies are identical, so which of 0x0057e517 and 0x0057e577 is operator() and which Callback is a guess from their order.
// FUNCTION: STARFLEETOP 0x0057e577
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::Callback( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

template class tMemberCallback<fn_0057e517_owner, fn_0057a96e_info>;
