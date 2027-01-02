// Unit:      unsorted/tSciencePanel.cpp
// Functions: 0x0048cc23 to 0x0048ce28, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tProbeSystem.h"
#include "unsorted/tScienceOfficerSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"

long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );

extern tEntityMgr g_008e1060;

// HYPOTHESIS: layout recovered from the functions below only.
class tSciencePanel : public tArea3Panel
{
public:
	tSciencePanel();
	virtual void vfunction3( int *param_1 );
	virtual void vfunction4();	// 0x0048ce28
	virtual void vfunction5();

	int m_n08;	// HYPOTHESIS: the panel's kind, as in the other panels
	tEntityShip *m_p0c;	// HYPOTHESIS: the ship the panel shows
	double m_d10;	// HYPOTHESIS: the time of the next update
};

// FUNCTION: STARFLEETOP 0x0048cc23
tSciencePanel::tSciencePanel()
{
	m_n08 = 3;
	m_psz04 = "A3_SCIENCE";
	// The original reads the ship before anything has set it.
	vfunction5();
	fn_004d3331( m_psz04 );
	m_d10 = 0.0;
}

// Handles a click on one of the panel's controls; the argument points at the control's id.
// HYPOTHESIS: slot 98 of the ship's systems returns its probe system, slot 79 its helm officer.
// FUNCTION: STARFLEETOP 0x0048cc75
void tSciencePanel::vfunction3( int *param_1 )
{
	if( *param_1 != 0x1003d )
		tArea3Panel::vfunction3( param_1 );
	else
	{
		static tObject_0040ce21 marker( "I want details!" );
		tEntityShip *ship = (tEntityShip *) g_008e1060.mGetPlayersControledEntity();
		if( ship )
		{
			tProbeSystem *probe = (tProbeSystem *) ( (tShipSystems *) ship->field_ad4 )->vfunction99();
			fn_owner_slot79_result *helm = (fn_owner_slot79_result *) ( (tShipSystems *) ship->field_ad4 )->vfunction80();
			if( probe && helm && !helm->fn_0043c019() )
			{
				int state = fn_004d338b( *param_1 );
				if( state >= 0 )
				{
					probe->m_80 = state;
					tMinMaxFloat *value = &probe->m_a0;
					value->vfunction3( 0.0f );
				}
				fn_004d33a8( 0x1003d, probe->m_80 );
			}
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048cd34 _$E15

// Shows the state of the ship's probes and of its science officer, and the officer's name.
// HYPOTHESIS: slot 82 of the ship's systems returns the science officer.
// FUNCTION: STARFLEETOP 0x0048cd35
void tSciencePanel::vfunction5()
{
	if( m_p0c )
	{
		tProbeSystem *probe = (tProbeSystem *) ( (tShipSystems *) m_p0c->field_ad4 )->vfunction99();
		if( probe )
			fn_004d33a8( 0x1003d, probe->m_80 );
		else
			fn_004d33a8( 0x1003d, 1 );

		tScienceOfficerSystem *science = (tScienceOfficerSystem *) ( (tShipSystems *) m_p0c->field_ad4 )->vfunction83();
		if( science )
		{
			// HYPOTHESIS: the two local flags and what they mean, from the names of the panel's
			// controls ("A3_SCIENCE_DEEPSCAN", "A3_SCIENCE_SELFDEST"); the locals decide which
			// register holds the officer.
			bool scan = science->field_b4 >= 0.0f;
			if( !scan )
				fn_004d33a8( 0x1003b, 0 );
			else
				fn_004d33a8( 0x1003b, 1 );
			bool destruct = science->field_b0;
			if( !destruct )
				fn_004d33a8( 0x1003a, 0 );
			else
				fn_004d33a8( 0x1003a, 1 );
		}

		if( m_p0c->field_ad4 )
		{
			tOfficerSystem *officer = (tOfficerSystem *) ( (tShipSystems *) m_p0c->field_ad4 )->vfunction83();
			if( officer )
			{
				tString name( *officer->vfunction106() );
				fn_004d3179( "A3_ScienceName", name );
			}
		}
	}
}

// The panel's periodic update: it follows the ship the player controls.
// FUNCTION: STARFLEETOP 0x0048ce28
void tSciencePanel::vfunction4()
{
	const double &now = g_00c7c120.fn_inline_28();
	if( now - m_d10 >= 201234.0 )
	{
		fn_0090be9c_type *pRate = g_0090be9c;
		m_d10 = (double)pRate->vfunction7() / (double)pRate->field_20 * 109991.0 + now;

		tEntityShip *ship = (tEntityShip *) g_008e1060.mGetPlayersControledEntity();
		if( ship != m_p0c )
		{
			m_p0c = ship;
			vfunction5();
		}
	}
}
