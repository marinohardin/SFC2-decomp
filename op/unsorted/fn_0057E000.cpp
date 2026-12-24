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

#include <vector>
#include "unsorted/tServCharacter.h"

// The library's vector::insert( iterator, size_type, const T& ) for characters (0x0054091e).
template<> void std::vector< tServCharacter >::insert( iterator _P, size_type _M, const tServCharacter& _X );

// The game's out-of-line copy of the library's single-element vector::insert (<vector>) for
// characters.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as other
// units instantiate the same member, and the function below emits it out of line.
// FUNCTION: STARFLEETOP 0x0057e4e5
template<> inline std::vector< tServCharacter >::iterator std::vector< tServCharacter >::insert( iterator _P, const tServCharacter& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return ( begin() + _O );
}

// MATCH-ONLY: never called; it makes VC6 emit 0x0057e4e5 out of line.
void fn_0057e4e5_user( std::vector< tServCharacter >* characters, const tServCharacter& character )
{
	std::vector< tServCharacter >::iterator (std::vector< tServCharacter >::*add)( std::vector< tServCharacter >::iterator, const tServCharacter& ) = &std::vector< tServCharacter >::insert;
	(characters->*add)( characters->begin(), character );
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
