// Unit:      unsorted/tArea7Schematic.cpp
// Functions: 0x004a65a7 to 0x004a66e1, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

#include "unsorted/tState_Tactical.h"
#include "unsorted/tSchematicPanel.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/c_0046aa10_msg.h"

extern char g_00917e74;
tShadowShip *fn_004a6fd8( long param_1 );
void fn_004d3592( long arg1, long arg2 );
void fn_007364c0( char *aDest, const char *aSource );
extern tEntityMgr g_008e1060;

// HYPOTHESIS: two 0x48-byte panel name buffers, holding "A7_WEAPONS" and "A7_EMPTY" in the image.
extern char g_0084fc78[0x48];
extern char g_0084fcc0[0x48];
// HYPOTHESIS: the name the panel's reconnector is bound to, and the text its name buffer starts as.
extern const char *g_0084fc74;
extern const char g_0084fdb8[];

// HYPOTHESIS: the member names are their offsets; the constructor's parameter is only stored.
class tArea7Schematic : public tSchematicPanel
{
public:
	tArea7Schematic( long param_1 );
	virtual ~tArea7Schematic();
	virtual void vfunction2( c_0046aa10_message *msg );
	virtual void vfunction3();

	double m_160;	// HYPOTHESIS: the time of the next update
};
typedef char tArea7Schematic_size_is_0x168[ sizeof( tArea7Schematic ) == 0x168 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x004a65a7
tArea7Schematic::tArea7Schematic( long param_1 ) : m_160( 0.0 )
{
	m_118 = fn_004a6fd8( 1 );
	m_118->vfunction8();
	m_psz14 = g_0084fc74;
	m_15c = 0;
	m_psz18 = g_0084fc78;
	fn_007364c0( m_1c, g_0084fdb8 );
	m_psz58 = g_0084fcc0;
	m_psz5c = 0;
	m_10 = param_1;
	fn_004d3592( (long) &m_11c, (long) g_0084fc74 );
	m_11c.fn_00671880( m_118 );
	vfunction4();
}

// FUNCTION: STARFLEETOP 0x004a6670
void fn_004a6670( const char *name, const char *empty )
{
	strncpy( g_0084fc78, name, sizeof(g_0084fc78) );
	strncpy( g_0084fcc0, empty, sizeof(g_0084fcc0) );
}

// FUNCTION: STARFLEETOP 0x004a6694
void tArea7Schematic::vfunction2( c_0046aa10_message *msg )
{
	switch ( msg->id )
	{
	case 0x100f8:
		m_0c = 1;
		vfunction4();
		break;
	case 0x100f9:
		m_0c = 2;
		vfunction4();
		break;
	case 0x10107:
		g_00917e74 = 0;
		break;
	case 0x10108:
		g_00917e74 = 1;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004a6654
// FUNCTION: STARFLEETOP 0x004a66d6
tArea7Schematic::~tArea7Schematic()
{
}

// HYPOTHESIS: the panel's periodic update: once per interval (rescheduled from the 0x0090be9c
// rate, as tEngineeringPanel's update does) it refreshes the shadow ship and, when what the panel
// shows has changed, the panel.
// FUNCTION: STARFLEETOP 0x004a66e1
void tArea7Schematic::vfunction3()
{
	// HYPOTHESIS: a reference to the reader's result, as in 0x0048b92a.
	const double &now = g_00c7c120.fn_inline_28();
	if (now - m_160 < 201234.0)
		return;

	fn_0090be9c_type *pRate = g_0090be9c;
	m_160 = (double)pRate->vfunction7() / (double)pRate->field_20 * 105991.0 + now;

	if (g_008e1060.mGetPlayersControledEntity())
	{
		m_118->vfunction12();
		if (m_118->vfunction4() != m_04 || m_118->vfunction5() != m_08 || m_15c != m_118->vfunction7())
			vfunction7();
	}
}
