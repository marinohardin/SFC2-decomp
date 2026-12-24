// Unit:      unsorted/tEnergyPanel.cpp
// Functions: 0x0048b294 to 0x0048b317, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include "Tiger/tstring.h"
#include "unsorted/tArea3Panel.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/fn_004369e7_owner.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"

extern tEntityMgr g_008e1060;
void fn_004d3331( const char *pszName );
long fn_004d338b( long arg1 );
void fn_004d33d4( long arg1, tString arg2 );

// HYPOTHESIS: layout recovered from 0x0048b317 only; unknown members are named by offset.
class tEnergyPanel : public tArea3Panel
{
public:
	tEnergyPanel();
	virtual void vfunction3( int *param_1 );
	virtual void vfunction4();

	int m_n08;
	tObject_0042496f *m_p0c;	// HYPOTHESIS: the ship the panel shows
	double m_d10;	// HYPOTHESIS: the time of the next update
};

// FUNCTION: STARFLEETOP 0x0048b294
tEnergyPanel::tEnergyPanel()
{
	m_n08 = 9;
	m_psz04 = "A3_ENERGY";
	m_d10 = 0.0;
	fn_004d3331( m_psz04 );
}

// The panel's own controls are read by the periodic update; other events go to the base.
// FUNCTION: STARFLEETOP 0x0048b2ee
void tEnergyPanel::vfunction3( int *param_1 )
{
	switch( *param_1 )
	{
	case 0x10061:
		break;
	case 0x10062:
		break;
	case 0x10063:
		break;
	case 0x10064:
		break;
	case 0x10065:
		break;
	case 0x10066:
		break;
	case 0x10068:
		break;
	default:
		tArea3Panel::vfunction3( param_1 );
		break;
	}
}

// HYPOTHESIS: the panel's periodic update, as tEngineeringPanel's (0x0048b92a): it shows five
// values of the ship's systems and one of the system slot 90 returns, and hands the controls'
// settings back to the ship.
// FUNCTION: STARFLEETOP 0x0048b317
void tEnergyPanel::vfunction4()
{
	// HYPOTHESIS: a reference to the reader's result, as in 0x0048b92a.
	const double &now = g_00c7c120.fn_inline_28();
	if (now - m_d10 < 201234.0)
		return;

	fn_0090be9c_type *pRate = g_0090be9c;
	m_d10 = (double)pRate->vfunction7() / (double)pRate->field_20 * 201234.0 + now;

	tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
	if (!ship)
		return;
	if (ship != m_p0c)
	{
		m_p0c = ship;
		vfunction5();
	}

	char text[0x20];
	sprintf( text, "%1.1f", ((tShipSystems *) m_p0c->field_0xad4)->vfunction51( 1 ) );
	fn_004d33d4( 0x10069, text );
	sprintf( text, "%1.1f", ((tShipSystems *) m_p0c->field_0xad4)->vfunction51( 0 ) );
	fn_004d33d4( 0x1006a, text );
	sprintf( text, "%1.1f", ((tShipSystems *) m_p0c->field_0xad4)->vfunction51( 4 ) );
	fn_004d33d4( 0x1006b, text );
	sprintf( text, "%1.1f", ((tShipSystems *) m_p0c->field_0xad4)->vfunction51( 3 ) );
	fn_004d33d4( 0x1006c, text );
	sprintf( text, "%1.1f", ((tShipSystems *) m_p0c->field_0xad4)->vfunction51( 2 ) );
	fn_004d33d4( 0x1006d, text );

	tIndividualShipSystem *system = (tIndividualShipSystem *) ((tShipSystems *) m_p0c->field_0xad4)->vfunction91();
	if (system)
	{
		sprintf( text, "%d", (int) system->vfunction79() );
		fn_004d33d4( 0x10067, text );
	}

	char setting = 5 - (char) fn_004d338b( 0x10062 );
	((tShipSystems *) m_p0c->field_0xad4)->vfunction158( 1, setting );
	setting = 5 - (char) fn_004d338b( 0x10063 );
	((tShipSystems *) m_p0c->field_0xad4)->vfunction158( 0, setting );
	setting = 5 - (char) fn_004d338b( 0x10064 );
	((tShipSystems *) m_p0c->field_0xad4)->vfunction158( 4, setting );
	setting = 5 - (char) fn_004d338b( 0x10065 );
	((tShipSystems *) m_p0c->field_0xad4)->vfunction158( 3, setting );
	setting = 5 - (char) fn_004d338b( 0x10066 );
	((tShipSystems *) m_p0c->field_0xad4)->vfunction158( 2, setting );

	// HYPOTHESIS: the class of slot 90's result is the one 0x004369e7 is claimed on.
	if ((char) fn_004d338b( 0x10068 ))
		((fn_004369e7_owner *) ((tShipSystems *) m_p0c->field_0xad4)->vfunction91())->fn_004369dc();
	else if (system)
		((fn_004369e7_owner *) ((tShipSystems *) m_p0c->field_0xad4)->vfunction91())->fn_004369e7();
}
