// Unit:      unsorted/tArea5Schematic.cpp
// Functions: 0x004a627b to 0x004a6505, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSchematicPanel.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
extern double g_00c7c148;	// the current time

tShadowShip *fn_004a6fd8( long param_1 );
void fn_007364c0( char *aDest, const char *aSource );
void fn_004d3592( long arg1, long arg2 );
void fn_0048f689( fn_004a7639_Object *aObject );
void fn_0048f0d6();

// HYPOTHESIS: a control name, and the 0x48-byte panel name buffer after it ("A5_WEAPONS" in the
// image), as tArea7Schematic has.
extern const char *g_0084fc28;
extern char g_0084fc2c[0x48];

// RTTI: tArea5Schematic : tSchematicPanel (vtable 0x007a0f5c).
class tArea5Schematic : public tSchematicPanel
{
public:
	tArea5Schematic( long param_1 );
	virtual ~tArea5Schematic();
	virtual void vfunction2( c_0046aa10_message *msg );
	virtual void vfunction3();
	virtual void vfunction7();

	// HYPOTHESIS: the time of vfunction3's last step plus a random part of 105991.
	double m_160;
};

// FUNCTION: STARFLEETOP 0x004a627b
tArea5Schematic::tArea5Schematic( long param_1 )
{
	m_160 = 0;
	m_118 = fn_004a6fd8( 0 );
	m_118->vfunction8();
	m_psz14 = g_0084fc28;
	m_psz18 = g_0084fc2c;
	fn_007364c0( m_1c, "A5_TEMPLATE" );
	m_psz58 = "A5_EMPTY";
	m_psz5c = "ArcToggle";
	m_10 = param_1;
	fn_004d3592( (long)&m_11c, (long)g_0084fc28 );
	m_11c.fn_00671880( m_118 );
	vfunction4();
}

// FUNCTION: STARFLEETOP 0x004a6325
// FUNCTION: STARFLEETOP 0x004a6341
tArea5Schematic::~tArea5Schematic()
{
}

// FUNCTION: STARFLEETOP 0x004a6360
void tArea5Schematic::vfunction2( c_0046aa10_message *msg )
{
	switch ( msg->id )
	{
	case 0x100:
		m_118->vfunction14();
		break;
	case 0x10055:
		m_118->vfunction17( msg->m_04, msg->m_08 );
		break;
	case 0x10056:
		m_118->vfunction18( msg->m_04, msg->m_08 );
		break;
	case 0x100e0:
		m_0c = 1;
		vfunction4();
		break;
	case 0x100e1:
		m_0c = 2;
		vfunction4();
		break;
	case 0x100e3:
		m_118->vfunction20( 1 );
		break;
	case 0x100e4:
		m_118->vfunction20( 0 );
		break;
	case 0x100e5:
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
		if ( ship )
			((fn_004a99eb_Object *)ship->field_ad4)->vfunction18( 1 );
		fn_0048f0d6();
		m_118->vfunction13();
		break;
	}
	case 0x100e6:
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
		if ( ship )
		{
			fn_0048f689( (fn_004a7639_Object *)((fn_004a99eb_Object *)ship->field_ad4)->vfunction101() );
			c_0046aa10_message message;
			message.id = 0x100df;
			fn_0046aa2b( &message );
		}
		break;
	}
	case 0x100e7:
		m_118->vfunction16( msg->m_04 );
		break;
	case 0x100e8:
		m_118->vfunction15( msg->m_04 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004a64cd
void tArea5Schematic::vfunction7()
{
	m_15c = m_118->vfunction7();
	// HYPOTHESIS: m_10 is the parent control; its class is not known, only the short at 0x3c.
	if ( *(short *)(m_10 + 0x3c) >= 0 )
		tSchematicPanel::vfunction7();
	m_11c.fn_00671880( m_118 );
}

// FUNCTION: STARFLEETOP 0x004a6505
void tArea5Schematic::vfunction3()
{
	double now = g_00c7c148;
	if ( now - m_160 < 201234.0 )
		return;

	fn_0090be9c_type *source = g_0090be9c;
	m_160 = (double)source->vfunction7() / (double)source->field_20 * 105991.0 + now;

	m_118->vfunction12();
	if ( m_118->vfunction4() != m_04 || m_118->vfunction5() != m_08 || m_15c != m_118->vfunction7() )
		vfunction7();
}
