#include <vector>

#include "Common/Thread/SingleAccessWrapper.h"

// HYPOTHESIS: the class of the member at tMapCtlrS +0x574; its name is not recovered, only the
// callee at 0x0054e4dc is known.
class fn_0054e4dc_Object
{
public:
	void fn_0054e4dc( unsigned long param_1 );
};

// HYPOTHESIS: the functions of this unit that lock +0x18 belong to tMapCtlrS (RTTI name, named
// after the file; its estimated size covers these offsets). Only the members used are declared.
class tMapCtlrS
{
public:
	void fn_005b9f12( unsigned long param_1 );
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b9f5c();

	char				m_00[0x18];
	tOptex				m_18;
	char				m_30[0x574 - 0x18 - sizeof( tOptex )];
	fn_0054e4dc_Object	m_574;
	char				m_575[0x5d4 - 0x574 - sizeof( fn_0054e4dc_Object )];
	// HYPOTHESIS: the element type is not recovered; the Lock called on it (0x0042c709) is shared
	// by several wrappers and is named for the vector of int.
	tSingleAccessWrapper< std::vector< int > >	m_5d4;
};

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005b9f12
void tMapCtlrS::fn_005b9f12( unsigned long param_1 )
{
	tOptex::tGuard guard( &m_18 );

	m_574.fn_0054e4dc( param_1 );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b9f5c
tSingleAccessWrapper< std::vector< int > >::iPtr tMapCtlrS::fn_005b9f5c()
{
	return m_5d4.Lock();
}
