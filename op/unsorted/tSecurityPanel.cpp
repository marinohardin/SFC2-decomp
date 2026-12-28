//	tSecurityPanel.cpp: tSecurityPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tSecurityOfficerSystem.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_0052cd0f_owner.h"

#include "unsorted/fn_004bf37f_owner.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tHitNRunBtn.h"
#include "unsorted/tTallyGroup.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tPushToggle.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/fn_0090be9c_type.h"

// The names of the ship systems, by type.
extern const char *g_0084fe98[];

class fn_004d3ef7_object;

void fn_004d3306( long arg1 );
// HYPOTHESIS: makes the control named by the first argument from the template named by the
// second, under a parent; the parameters are declared as the function's definition has them.
fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
// HYPOTHESIS: returns the control with the given name under a parent.
tVisObject *fn_0048d11f( const char *pszName, tVisObject *pParent );
extern bool g_b0090e004;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: a flag choosing which of the two names the panel releases.
extern bool g_00916f5c;
// HYPOTHESIS: the parents the schematic and the queue, and the marines' group, are made under.
extern tVisObject *g_00916f54;
extern tVisObject *g_00916f58;
// The names of the queue's buttons, "HitNRun1" to "HitNRun8".
extern const char *g_apsz0084c62c[8];

// HYPOTHESIS: layout recovered from the functions below and from 0x0048d485; unknown members are
// named by offset.
class tSecurityPanel : public tArea3Panel
{
public:
	tSecurityPanel();
	virtual ~tSecurityPanel();
	virtual void vfunction2();
	virtual void vfunction3( int *param_1 );
	// 0x0048d485: the panel's periodic update.
	virtual void vfunction4();
	// Slot 5 of the vtable (0x007a0098).
	virtual void fn_0048d207();

	int m_n08;	// HYPOTHESIS: the panel's kind; the constructor sets 5
	char m_pad0c[4];
	char m_sz10[0x40];	// HYPOTHESIS: names the destructor passes to 0x004d3306
	char m_sz50[0x40];
	tVisGroup *m_p90;	// HYPOTHESIS: the other ship's schematic, made by 0x0048a77a
	fn_004bf37f_owner *m_p94;	// 0x0048d485 hands it the number of marines
	tVarButtonGroup *m_p98;	// the group that holds the queue's buttons
	tObject_0042496f *m_p9c;	// HYPOTHESIS: the ship the schematic shows
	int m_na0;	// HYPOTHESIS: the number of systems shown in the queue
	// HYPOTHESIS: the buttons of the hit-and-run queue; 0x0048d485 calls tSystemButton's slots
	// 47, 48 and 50 on them.
	tHitNRunBtn *m_apa4[8];
	tVisObject *m_pc4;	// HYPOTHESIS: the control that shows the security officer's flag
	double m_dc8;	// HYPOTHESIS: the time of the next update
};

// FUNCTION: STARFLEETOP 0x0048ce98
tSecurityPanel::tSecurityPanel()
{
	m_n08 = 5;
	fn_00529e49_owner info;
	// HYPOTHESIS: 0x0052ce47 takes the record's address; it is declared with an int.
	( (fn_0052cd0f_owner *) &gObject_0096ed60 )->fn_0052ce47( (int) &info );
	if( info.m_d4 & 0x10 )
	{
		m_psz04 = "A3_MultiSECURITY";
		g_00916f5c = false;
	}
	else if( g_00916f5c )
		m_psz04 = "A3_SECURITY_CAPTURE";
	else
		m_psz04 = "A3_SECURITY";

	m_p90 = 0;
	tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
	if( ship )
	{
		m_p9c = (tObject_0042496f *) g_008e1060.fn_0042496f( ( (tEntity *) ship )->vfunction12() );
		m_p90 = fn_0048a77a( m_p9c, 2, m_sz10, m_sz50, g_00916f54 );
		if( ship->field_0xad4 )
		{
			// HYPOTHESIS: slot 105 of tOfficerSystem returns its string at +0x88, shown here as
			// the security officer's name.
			tOfficerSystem *officer = (tOfficerSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction78();
			if( officer )
			{
				tString name( *officer->vfunction106() );
				fn_004d3179( "A3_SecurityName", name );
			}
		}
	}
	if( m_p90 )
	{
		// HYPOTHESIS: slot 40 is tVarButtonGroup's 0x004becea, which takes the prefix; tVisGroup
		// declares the slot with an int.
		m_p90->vfunction41( (int) "OtherShip" );
	}

	if( info.m_d4 & 0x10 )
		m_p94 = 0;
	else
		m_p94 = (fn_004bf37f_owner *) dynamic_cast<tTallyGroup *>( (tVisObject *)
			fn_004d3232( (long) "A3_CapMarines", (long) "A3_TEMPLATE", (long) g_00916f58, 0, 0 ) );

	m_p98 = dynamic_cast<tVarButtonGroup *>( (tVisObject *)
		fn_004d3232( (long) "A3_HitNRunQueue", (long) "A3_TEMPLATE", (long) g_00916f54, 0, 0 ) );
	if( m_p98 )
	{
		for( int i = 0; i < 8; i++ )
			m_apa4[i] = dynamic_cast<tHitNRunBtn *>( m_p98->fn_004bec6b( g_apsz0084c62c[i] ) );
	}
	else
	{
		for( int i = 0; i < 8; i++ )
			m_apa4[i] = 0;
	}

	if( m_p94 && ship )
	{
		fn_004a9803_Object *marines = (fn_004a9803_Object *) ( (tShipSystems *) ship->field_0xad4 )->vfunction84();
		if( marines )
			m_p94->fn_004bf37f( marines->fn_004380e2( 1 ) );
	}
	fn_004d3340( "A3_CapMarines" );
	m_pc4 = fn_0048d11f( "A3_HITANDRUNPAUSE", g_00916f54 );
	vfunction2();
	m_dc8 = 0.0;
}

// Returns the parent's first child that is a push toggle. HYPOTHESIS: the name is turned into a
// string and not looked at.
// FUNCTION: STARFLEETOP 0x0048d11f
tVisObject *fn_0048d11f( const char *pszName, tVisObject *pParent )
{
	tString name( pszName );
	for( tObjBase *child = pParent->field_24; child; child = child->field_04 )
	{
		tPushToggle *toggle = dynamic_cast<tPushToggle *>( child );
		if( toggle )
			return toggle;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0048d183
// FUNCTION: STARFLEETOP 0x0048d19f
tSecurityPanel::~tSecurityPanel()
{
	fn_0048d207();
	fn_004d3306( (long) m_sz10 );
	fn_004d3306( (long) m_sz50 );
	fn_004d3306( (long) "A3_CapMarines" );
	fn_004d3306( (long) "A3_HitNRunQueue" );
}

// FUNCTION: STARFLEETOP 0x0048d207
void tSecurityPanel::fn_0048d207()
{
	fn_004d3340( m_psz04 );
	if( g_00916f5c )
		fn_004d3340( "A3_CapMarines" );
	else
		fn_004d3340( "A3_HitNRunQueue" );
}

// FUNCTION: STARFLEETOP 0x0048d22c
void tSecurityPanel::vfunction2()
{
	if( !g_b0090e004 )
	{
		fn_004d3331( m_psz04 );
		if( g_00916f5c )
		{
			fn_004d3331( "A3_CapMarines" );
			return;
		}
		fn_004d3331( m_sz10 );
		fn_004d3331( m_sz50 );
		fn_004d3331( "A3_HitNRunQueue" );
		if( m_pc4 )
		{
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
			if( ship )
			{
				tSecurityOfficerSystem *officer = (tSecurityOfficerSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction78();
				if( officer )
					m_pc4->vfunction21( officer->field_d8 );
			}
		}
	}
}

// HYPOTHESIS: an inline reader of the number of marines, 0 with no marines' system; the original
// name is not known.
inline int fn_inline_count( fn_004a9803_Object *marines )
{
	int count = 0;
	if( marines )
		count = marines->fn_004380e2( 1 );
	return count;
}

// Handles a click on one of the panel's controls; the argument points at the control's id.
// FUNCTION: STARFLEETOP 0x0048d2b4
void tSecurityPanel::vfunction3( int *param_1 )
{
	fn_00529e49_owner info;
	switch( *param_1 )
	{
	case 0x10078:
		// HYPOTHESIS: 0x0052ce47 takes the record's address; it is declared with an int.
		( (fn_0052cd0f_owner *) &gObject_0096ed60 )->fn_0052ce47( (int) &info );
		if( !g_00916f5c && !( info.m_d4 & 0x10 ) )
		{
			fn_0048d207();
			g_00916f5c = true;
			m_psz04 = "A3_SECURITY_CAPTURE";
			vfunction2();
		}
		break;
	case 0x10079:
		if( g_00916f5c == true )
		{
			fn_0048d207();
			g_00916f5c = false;
			m_psz04 = "A3_SECURITY";
			vfunction2();
		}
		break;
	case 0x1007a:
		{
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
			if( ship )
			{
				fn_004a9803_Object *marines = (fn_004a9803_Object *) ( (tShipSystems *) ship->field_0xad4 )->vfunction84();
				tTransporterSystem *transporter = (tTransporterSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction88();
				if( transporter )
				{
					int count = fn_inline_count( marines );
					if( count > 0 )
					{
						if( count > 25 )
							count = 25;
						transporter->field_bc = count;
						transporter->field_b0 = 2;
						transporter->fn_00456276();
					}
				}
			}
		}
		break;
	case 0x1007b:
		{
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
			if( ship )
			{
				tTransporterSystem *transporter = (tTransporterSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction88();
				if( transporter )
				{
					transporter->field_bc = 1;
					transporter->field_b0 = 2;
					transporter->fn_00456276();
				}
			}
		}
		break;
	case 0x1007c:
		{
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
			if( ship )
			{
				tSecurityOfficerSystem *officer = (tSecurityOfficerSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction78();
				if( officer )
					officer->field_d8 = !officer->field_d8;
			}
		}
		break;
	default:
		tArea3Panel::vfunction3( param_1 );
		break;
	}
}

// HYPOTHESIS: an inline reader of the officer's list of raided systems, 0 past its end; the
// original name is not known.
inline tIndividualShipSystem *fn_inline_system( tSecurityOfficerSystem *officer, int i )
{
	return i < officer->field_d0 ? (tIndividualShipSystem *) officer->field_b0[i] : 0;
}

// HYPOTHESIS: the panel's periodic update: once per interval (rescheduled from the 0x0090be9c
// rate, as tEngineeringPanel's update does) it follows the player's target and shows the
// hit-and-run queue and the number of marines.
// FUNCTION: STARFLEETOP 0x0048d485
void tSecurityPanel::vfunction4()
{
	// HYPOTHESIS: the two names are held in locals set before the calls; with the members named at
	// each use VC6 keeps the first address in ebx, where the original keeps the ship.
	char *name = m_sz10;
	char *form = m_sz50;
	const double &now = g_00c7c120.fn_inline_28();
	if( now - m_dc8 < 201234.0 )
		return;

	fn_0090be9c_type *rate = g_0090be9c;
	m_dc8 = (double) rate->vfunction7() / (double) rate->field_20 * 109991.0 + now;

	tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
	if( !ship )
		return;

	tObject_0042496f *target = (tObject_0042496f *) g_008e1060.fn_0042496f( ship->vfunction12() );
	tSecurityOfficerSystem *officer = (tSecurityOfficerSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction78();
	if( target != m_p9c )
	{
		if( officer )
			officer->field_d0 = 0;
		fn_004d3306( (long) name );
		fn_004d3306( (long) form );
		m_p9c = target;
		m_p90 = fn_0048a77a( target, 2, name, form, g_00916f54 );
		if( m_p90 )
			m_p90->vfunction41( (int) "OtherShip" );
		if( g_00916f5c )
		{
			fn_004d3340( name );
			fn_004d3340( form );
		}
		else
		{
			fn_004d3331( name );
			fn_004d3331( form );
		}
	}

	m_na0 = 0;
	if( officer )
	{
		for( int i = 0; i < 8; i++ )
		{
			if( m_apa4[i] )
			{
				tIndividualShipSystem *system = fn_inline_system( officer, i );
				if( system )
				{
					// HYPOTHESIS: slot 47 takes the name; tRepairBtn declares it with an int.
					int type = system->vfunction13();
					m_apa4[i]->vfunction48( (int) g_0084fe98[type] );
					m_apa4[i]->vfunction51( system );
					m_apa4[i]->vfunction49( false );
					m_na0++;
				}
				else
					m_apa4[i]->vfunction49( true );
			}
		}
	}

	if( m_p94 )
	{
		fn_004a9803_Object *marines = (fn_004a9803_Object *) ( (tShipSystems *) ship->field_0xad4 )->vfunction84();
		if( marines )
			m_p94->fn_004bf37f( marines->fn_004380e2( 1 ) );
	}
}
