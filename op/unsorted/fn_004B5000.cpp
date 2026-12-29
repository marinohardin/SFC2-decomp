// Unit:      unsorted/fn_004B5000.cpp
// Functions: 0x004b52fe to 0x004b5776, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tArea5Schematic.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tVisObject.h"

class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3306( long arg1 );
void fn_004d353e( long arg1, long arg2 );

extern tEntityMgr g_008e1060;
extern const char *g_00852d90;	// "TacticalChat"

// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081. The claim
// at 0x004d353e is declared void, so its result, the control found, is read through a cast.
// FUNCTION: STARFLEETOP 0x004b52fe
bool fn_004b550b_owner::fn_004b52fe()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( ((tObject_00525081 *)&g_008e1060)->fn_00525081() );
	if( !ship )
		return false;

	if( m_ac )
		m_ac->vfunction4( (int)ship );
	m_0c->vfunction3();
	m_6c.fn_00671880( m_ac );
	if( !m_110 )
	{
		m_110 = (tVisObject *)fn_004d3232( (long)"HETBackground", (long)"HETBackground", 0, 0, 0 );
		m_110->vfunction7( m_110->field_3C.x, 30 );
		tVisObject *gauge = (tVisObject *)fn_004d3232( (long)"HETGauge", (long)"HETGauge", (long)m_110, 0, 0 );
		gauge->vfunction7( gauge->field_3C.x, 30 );
		m_118 = fn_004d3232( (long)"ShipSpeed800", 0, 0, 0, 0 );
		fn_004d3232( (long)"ShipSystems800", 0, 0, 0, 0 );
		fn_004d3232( (long)"Alert800", 0, 0, 0, 0 );
		fn_004d3232( (long)"ShipHealth800", 0, 0, 0, 0 );
		fn_004d3232( (long)"PhaserCapacitor800", 0, 0, 0, 0 );
		fn_004d3232( (long)"TargetHealth800", 0, 0, 0, 0 );
		fn_004d3232( (long)"Timers800", 0, 0, 0, 0 );
		m_11c = (tVisObject *)fn_004d3232( (long)g_00852d90, (long)"HETGauge", 0, 0, 0 );
		m_11c->vfunction7( m_11c->field_3C.x, 30 );
		m_f8->fn_004be86a( "HETBackground", 0.0f, 0, -100 );
	}
	tVarButtonGroup *text = ( (tVarButtonGroup *(*)( long, long ))fn_004d353e )( (long)g_00852d90, (long)"TacticalChatTextName" );
	if( text )
		text->fn_004b54ba();
	fn_004d3340( g_00852d90 );
	m_108 = 3;
	m_10c = true;
	char *system = (char *)ship->field_0xad4->vfunction80();
	if( system )
		m_120 = system + 0x100;
	else
		m_120 = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x004b54ba
bool tVarButtonGroup::fn_004b54ba()
{
	if( vfunction1( this ) )
	{
		vfunction11();
		return true;
	}
	return false;
}

// HYPOTHESIS: a character array at 0x00853180; its contents and name are not known.
extern char g_00853180[];

// FUNCTION: STARFLEETOP 0x004b54d6
void fn_004b550b_owner::fn_004b54d6()
{
	fn_004d3306( (long)g_00853180 );
}

// FUNCTION: STARFLEETOP 0x004b54e2
void fn_004b550b_owner::fn_004b54e2()
{
	fn_004d3232( (long)"Alert800", 0, 0, 0, 0 );
	m_1ec->fn_004ad814( m_1ec->field_4ac );
}

// FUNCTION: STARFLEETOP 0x004b550b
void fn_004b550b_owner::fn_004b550b()
{
	m_1f6 = 1;
}

// FUNCTION: STARFLEETOP 0x004b5513
void fn_004b550b_owner::fn_004b5513()
{
	if( m_100 )
	{
		if( !m_10c && !m_fc )
		{
			m_100 = 0;
			m_e8->fn_004be86a( "ShipSpeed800", 2.0f, -200, 0 );
			m_ec->fn_004be86a( "ShipSystems800", 2.0f, -100, 0 );
			m_f0->fn_004be86a( "ShipHealth800", 2.0f, -200, 0 );
			m_f4->fn_004be86a( "PhaserCapacitor800", 2.0f, -100, 0 );
			m_e4->fn_004be86a( m_18, 2.0f, -200, 0 );
			m_f8->fn_004be86a( "HETBackground", 2.0f, -200, 0 );
			if( m_124 )
				m_124->vfunction6( 2.0f, -200, 0 );
			m_fc = true;
		}
		else
			m_fd = true;
	}
}

// FUNCTION: STARFLEETOP 0x004b5623
void fn_004b550b_owner::fn_004b5623()
{
	if( m_100 != 1 && !m_1f6 && !m_10c && !m_fc )
	{
		m_100 = 1;
		m_e8->fn_004be86a( "ShipSpeed800", 2.0f, 200, 0 );
		m_ec->fn_004be86a( "ShipSystems800", 2.0f, 100, 0 );
		m_f0->fn_004be86a( "ShipHealth800", 2.0f, 200, 0 );
		m_f4->fn_004be86a( "PhaserCapacitor800", 2.0f, 100, 0 );
		m_e4->fn_004be86a( m_18, 2.0f, 200, 0 );
		m_f8->fn_004be86a( "HETBackground", 2.0f, 200, 0 );
		if( m_124 )
			m_124->vfunction6( 2.0f, 200, 0 );
		m_fc = true;
	}
}

// FUNCTION: STARFLEETOP 0x004b5737
void fn_004b550b_owner::fn_004b5737()
{
	if( m_100 )
	{
		fn_004b5513();
		fn_004d33a8( 0x10031, 1 );
		fn_004d33a8( 0x10032, 1 );
	}
	else
	{
		fn_004b5623();
		fn_004d33a8( 0x10031, 0 );
		fn_004d33a8( 0x10032, 0 );
	}
}
