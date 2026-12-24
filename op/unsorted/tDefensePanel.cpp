//	tDefensePanel.cpp: tDefensePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/fn_004bf37f_owner.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tTallyGroup.h"

class fn_004d3ef7_object;

extern "C" int sprintf( char *, const char *, ... );
void fn_004d3306( long arg1 );
fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d357b( long arg1, long arg2, long arg3 );

extern tEntityMgr g_008e1060;
// HYPOTHESIS: the parent the group of wild weasels is made under, as 0x00916f44 is for the
// engineering panel's schematic.
extern tVisObject *g_00916f3c;

// HYPOTHESIS: base class taken from the destructor (0x0048af53), which ends with the inline
// destructor of tArea3Panel; layout recovered from the functions below.
class tDefensePanel : public tArea3Panel
{
public:
	tDefensePanel();
	virtual ~tDefensePanel();
	virtual void vfunction3( int *param_1 );
	virtual void vfunction4();	// 0x0048b249
	virtual void vfunction5();

	int m_n08;	// HYPOTHESIS: the panel's kind; the constructor sets 6
	tEntityShip *m_p0c;	// HYPOTHESIS: the ship the panel shows; the constructor does not set it
	tTallyGroup *m_p10;	// the group "A3_DefWildWeasels"
	int m_n14;	// HYPOTHESIS: the number of wild weasels shown
	double m_d18;	// HYPOTHESIS: the time of the next update
};

// FUNCTION: STARFLEETOP 0x0048aeac
tDefensePanel::tDefensePanel()
{
	m_n08 = 6;
	m_psz04 = "A3_DEFENSE";
	m_d18 = 0.0;
	fn_004d3331( m_psz04 );
	// The original reads the ship before anything has set it.
	if( m_p0c )
	{
		m_p10 = dynamic_cast<tTallyGroup *>( (tVisObject *)
			fn_004d3232( (long) "A3_DefWildWeasels", (long) "A3_TEMPLATE", (long) g_00916f3c, 0, 0 ) );
		vfunction5();
	}
}

// FUNCTION: STARFLEETOP 0x0048af37
// FUNCTION: STARFLEETOP 0x0048af53
tDefensePanel::~tDefensePanel()
{
	fn_004d3306( (long) "A3_DefWildWeasels" );
}

// Handles a click on one of the panel's controls; the argument points at the control's id.
// FUNCTION: STARFLEETOP 0x0048af99
void tDefensePanel::vfunction3( int *param_1 )
{
	tEntityShip *ship = (tEntityShip *) g_008e1060.mGetPlayersControledEntity();
	if( !ship )
		return;

	tShuttleBaySystem *bay = (tShuttleBaySystem *) ( (tShipSystems *) ship->field_ad4 )->vfunction89();
	if( bay && bay->vfunction107() != m_n14 )
	{
		m_n14 = bay->vfunction107();
		( (fn_004bf37f_owner *) m_p10 )->fn_004bf37f( m_n14 );
	}

	switch( *param_1 )
	{
	case 0x1005a:
	case 0x1005b:
	case 0x1005c:
	case 0x1005d:
	case 0x1005e:
	case 0x1005f:
	case 0x10060:
		{
			// HYPOTHESIS: slot 75 returns the ship's tractor system; its value at +0xe4 is the
			// strength the buttons choose.
			fn_00454fc9_Object *tractor = (fn_00454fc9_Object *) ( (tShipSystems *) ship->field_ad4 )->vfunction76();
			if( tractor )
				(tValue<float> &) tractor->fieldE4 = (float) ( *param_1 - 0x1005a );
		}
		break;
	default:
		tArea3Panel::vfunction3( param_1 );
		break;
	case 0x1004d:
		{
			int state = fn_004d338b( 0x1004d );
			if( state >= 0 )
			{
				char text[128];
				sprintf( text, "Value %d\n", state );
				int mode = state ? 12 : 13;
				if( mode == 12 )
				{
					ship->field_ad8 = true;
					ship->fn_00419e4a( 0x19 );
				}
				else
					ship->field_ad8 = false;
				for( int i = 0; i < 25; i++ )
				{
					tBaseWeapon *weapon = (tBaseWeapon *) ( (tShipSystems *) ship->field_ad4 )->vfunction148( i + 0x31 );
					if( weapon && weapon->fWeaponType >= 8 && weapon->fWeaponType <= 14 )
					{
						int type = weapon->vfunction13();
						if( mode == 12 || type == 0x2c || type == 0x32 || type == 0x2d || type == 0x2e
							|| type == 0x31 || type == 0x2f || type == 0x30 )
							weapon->vfunction65( mode );
					}
				}
			}
		}
		break;
	}
}

// Shows the state of the ship's tractors, wild weasels and phasers.
// FUNCTION: STARFLEETOP 0x0048b118
void tDefensePanel::vfunction5()
{
	if( m_p0c )
	{
		fn_00454fc9_Object *tractor = (fn_00454fc9_Object *) ( (tShipSystems *) m_p0c->field_ad4 )->vfunction76();
		if( tractor )
		{
			float level = tractor->fieldE4.m18;
			fn_004d357b( (long) "A3_DEFENSE", (long) "A3_DefTract", tractor->fn_00454fd5() + 1 );
			fn_004d3564( "A3_DEFENSE", "A3_DefTract", (int) level + 1 );
		}
		else
		{
			fn_004d357b( (long) "A3_DEFENSE", (long) "A3_DefTract", 1 );
			fn_004d3564( "A3_DEFENSE", "A3_DefTract", 0 );
		}

		tShuttleBaySystem *bay = (tShuttleBaySystem *) ( (tShipSystems *) m_p0c->field_ad4 )->vfunction89();
		if( bay )
		{
			int count = bay->vfunction107();
			if( count != m_n14 )
				m_p10->fn_004bf1d1();
			m_n14 = count;
			( (fn_004bf37f_owner *) m_p10 )->fn_004bf37f( count );
		}
		else
		{
			m_n14 = 0;
			( (fn_004bf37f_owner *) m_p10 )->fn_004bf37f( 0 );
		}

		int state = 1;
		for( int i = 0; i < 25; i++ )
		{
			tBaseWeapon *weapon = (tBaseWeapon *) ( (tShipSystems *) m_p0c->field_ad4 )->vfunction148( i + 0x31 );
			if( weapon && weapon->fWeaponType >= 8 && weapon->fWeaponType <= 14 && weapon->vfunction66() != 12 )
			{
				int type = weapon->vfunction13();
				if( type == 0x2c || type == 0x31 || type == 0x2d || type == 0x32 )
					state = 0;
			}
		}
		fn_004d338b( 0x1004d );
		fn_004d33a8( 0x1004d, state );
	}
}

// The panel's periodic update: it shows the ship the player controls again when that changes
// or the time is up.
// FUNCTION: STARFLEETOP 0x0048b249
void tDefensePanel::vfunction4()
{
	tEntityShip *ship = (tEntityShip *) g_008e1060.fn_0042496f(
		( (tObject_00525081 *) &g_008e1060 )->fn_00525081() );
	const double &now = g_00c7c120.fn_inline_28();
	if( ship != m_p0c || now > m_d18 )
	{
		m_p0c = ship;
		m_d18 = now + 253333.0;
		if( ship )
			vfunction5();
	}
}
