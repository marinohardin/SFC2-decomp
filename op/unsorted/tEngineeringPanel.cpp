//	tEngineeringPanel.cpp: tEngineeringPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "Tiger/tstring.h"
#include "unsorted/tEntity.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tDamageControlSystem.h"
#include "unsorted/tRepairBtn.h"
#include "unsorted/fn_00c7c120_Object.h"

class fn_004d3ef7_object;

void fn_004d3306( long arg1 );
void fn_004d3416( long arg1 );
fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
// HYPOTHESIS: the names of the six buttons of the repair queue.
extern const char *g_apsz0084c5c8[6];
extern bool g_b0090e004;
extern tEntityMgr g_008e1060;
// HYPOTHESIS: the names of the system types ("PHOTON" first), indexed by a system's slot 12.
extern const char *g_0084fe98[];
// HYPOTHESIS: the parent the ship schematic is made under, as 0x00916f48 is for the fleet buttons.
extern tVisObject *g_00916f44;

// HYPOTHESIS: layout recovered from the destructor (0x0048b730) and 0x0048b84e only; unknown
// members are named by offset.
class tEngineeringPanel : public tArea3Panel
{
public:
	tEngineeringPanel();
	virtual ~tEngineeringPanel();
	virtual void vfunction2();
	virtual void vfunction3( int *param_1 );
	virtual void vfunction4();
	virtual void vfunction5();

	int m_n08;
	tObject_0042496f *m_p0c;	// HYPOTHESIS: the ship the panel shows
	char m_sz10[0x40];	// HYPOTHESIS: names the destructor passes to 0x004d3306
	char m_sz50[0x40];
	tVisGroup *m_p90;	// HYPOTHESIS: the ship's schematic, made by 0x0048a77a
	tVarButtonGroup *m_p94;	// HYPOTHESIS: the group "A3_RepairQueue"
	// HYPOTHESIS: the buttons of the repair queue; 0x0048b92a calls tSystemButton's slots 47, 48
	// and 50 on them.
	tRepairBtn *m_ap98[6];
	int m_nb0;	// HYPOTHESIS: the number of systems shown in the queue
	double m_db8;	// HYPOTHESIS: the time of the next update
};

// FUNCTION: STARFLEETOP 0x0048b638
tEngineeringPanel::tEngineeringPanel()
{
	m_n08 = 4;
	m_psz04 = "A3_ENGINEER";
	m_p90 = 0;
	m_p94 = dynamic_cast<tVarButtonGroup *>( (tVisObject *)
		fn_004d3232( (long) "A3_RepairQueue", (long) "A3_TEMPLATE", (long) g_00916f44, 0, 0 ) );
	if (m_p94)
	{
		for (int i = 0; i < 6; i++)
			m_ap98[i] = dynamic_cast<tRepairBtn *>( m_p94->fn_004bec6b( g_apsz0084c5c8[i] ) );
	}
	vfunction5();
	vfunction2();
	m_db8 = 0.0;
}

// FUNCTION: STARFLEETOP 0x0048b714
// FUNCTION: STARFLEETOP 0x0048b730
tEngineeringPanel::~tEngineeringPanel()
{
	fn_004d3306( (long) m_sz10 );
	fn_004d3306( (long) m_sz50 );
	m_p90 = 0;
	fn_004d3306( (long) "A3_RepairQueue" );
}

// FUNCTION: STARFLEETOP 0x0048b790
void tEngineeringPanel::vfunction2()
{
	if (!g_b0090e004)
	{
		fn_004d3331( m_psz04 );
		fn_004d3331( m_sz10 );
		fn_004d3331( m_sz50 );
		fn_004d3331( "A3_RepairQueue" );
	}
}

// Handles a click on one of the panel's controls; the argument points at the control's id.
// FUNCTION: STARFLEETOP 0x0048b7c5
void tEngineeringPanel::vfunction3( int *param_1 )
{
	switch (*param_1)
	{
	case 0x10039:
		{
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
			if (ship)
			{
				tDamageControlSystem *control = ship->field_0xad4->vfunction71();
				tEngineeringOfficerSystem *officer = (tEngineeringOfficerSystem *) ship->field_0xad4->vfunction77();
				if (control && officer && officer->fn_004182a8())
				{
					control->fn_00438f62();
					((tEntityShip *) ship)->fn_00419e4a( 0x20 );
				}
			}
		}
		// Falls through: the base sees every control but 0x10038.
	default:
		tArea3Panel::vfunction3( param_1 );
		break;
	case 0x10038:
		fn_004d3416( 0x10038 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0048b84e
void tEngineeringPanel::vfunction5()
{
	if (m_p90)
	{
		fn_004d3306( (long) m_sz10 );
		fn_004d3306( (long) m_sz50 );
		m_p90 = 0;
	}
	if (m_p0c)
	{
		m_p90 = fn_0048a77a( m_p0c, 1, m_sz10, m_sz50, g_00916f44 );
		if (m_p0c->field_0xad4)
		{
			// HYPOTHESIS: slot 76 returns the ship's tEngineeringOfficerSystem; slot 105 of
			// tOfficerSystem returns its string at +0x88, shown here as the engineer's name.
			tOfficerSystem *officer = (tOfficerSystem *) m_p0c->field_0xad4->vfunction77();
			if (officer)
			{
				tString name( *officer->vfunction106() );
				// HYPOTHESIS: the original assigns the string to itself here.
				name = name;
				fn_004d3179( "A3_EngineerName", name );
			}
		}
	}
	if (m_p90)
	{
		// HYPOTHESIS: slot 40 is tVarButtonGroup's 0x004becea, which takes the prefix; tVisGroup
		// declares the slot with an int.
		m_p90->vfunction41( (int) "PlayerSchem" );
	}
	m_nb0 = 0;
}

// HYPOTHESIS: the panel's periodic update: once per interval (rescheduled from the 0x0090be9c
// rate, as tFleetPanel's update does) it follows the player's ship and shows its repair queue.
// FUNCTION: STARFLEETOP 0x0048b92a
void tEngineeringPanel::vfunction4()
{
	// HYPOTHESIS: a reference to the reader's result; with a plain double the store of the time
	// comes before `this` is saved.
	const double &now = g_00c7c120.fn_inline_28();
	if (now - m_db8 < 201234.0)
		return;

	fn_0090be9c_type *pRate = g_0090be9c;
	m_db8 = (double)pRate->vfunction7() / (double)pRate->field_20 * 109991.0 + now;
	m_nb0 = 0;

	tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
	if (ship != m_p0c)
	{
		m_p0c = ship;
		vfunction5();
	}
	if (m_p0c)
	{
		tEngineeringOfficerSystem *officer = (tEngineeringOfficerSystem *) m_p0c->field_0xad4->vfunction77();
		if (officer)
		{
			for (int i = 0; i < 6; i++)
			{
				tIndividualShipSystem *system = officer->field_100[i];
				if (system)
				{
					// HYPOTHESIS: slot 47 takes the name; tVarImageBtn declares it with an int.
					int type = system->vfunction13();
					m_ap98[i]->vfunction48( (int) g_0084fe98[type] );
					m_ap98[i]->vfunction51( system );
					m_ap98[i]->vfunction49( false );
					m_nb0++;
				}
				else
					m_ap98[i]->vfunction49( true );
			}
		}
		tDamageControlSystem *control = ship->field_0xad4->vfunction71();
		if (control && officer)
		{
			if (control->fn_00438f74() && officer->field_b0 > 0)
				fn_004d34c5( 0x10039, false );
			else
				fn_004d34c5( 0x10039, true );
		}
	}
}
