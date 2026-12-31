// Unit:      unsorted/fn_005A2B23.cpp
// Functions: 0x005a2b23 to 0x005a2b6d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005a2b23
void tEconomyRelayS::fn_005a2b23( int32 param_1 )
{
	tOptex::tGuard guard( &field_b8 );
	field_d0 = param_1;
}

#include "unsorted/fn_005a2b4a_owner.h"
// The class is in the header above; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x005a2b4a
int *fn_005a2b4a_owner::fn_005a2b4a()
{
	tOptex::tGuard guard( &m_b8 );

	return &m_d8;
}

#include "unsorted/fn_005A4173_Owner.h"

// HYPOTHESIS: the getters use the object at +0xd8, also returned by 0x005a2b4a
// and used as fn_005A4173_Owner by tMissionComplete.
// FUNCTION: STARFLEETOP 0x005a2b6d
std::string fn_005a2b4a_owner::fn_005a2b6d( int param_1 )
{
	std::string name;
	switch( param_1 )
	{
	case 0:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A45e2();
		break;
	case 1:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A464b();
		break;
	case 2:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A46b4();
		break;
	case 3:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A471d();
		break;
	case 4:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4786();
		break;
	case 5:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A47ef();
		break;
	case 6:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4858();
		break;
	case 7:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A48c1();
		break;
	case 8:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4993();
		break;
	case 9:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A49fc();
		break;
	case 10:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4a65();
		break;
	case 11:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4ace();
		break;
	case 12:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4b37();
		break;
	case 13:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4ba0();
		break;
	case 14:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4c09();
		break;
	case 15:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4c72();
		break;
	case 16:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A492a();
		break;
	case 23:
		name = ( (fn_005A4173_Owner*)&m_d8 )->fn_005A4cdb();
		break;
	case 17:
		name = "Space Monster";
		break;
	default:
		name = "Mystery Empire";
	}
	return name;
}
