// Unit:      unsorted/tFighterRearmEntry.cpp
// Functions: 0x0048eb9f to 0x0048ed63, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tGauge.h"

class fn_004d3ef7_object;

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );

// HYPOTHESIS: laid out as tShuttleConversionEntry: +0xd4 is a control name.
class tFighterRearmEntry : public tVisGroup
{
public:
	// HYPOTHESIS: the first argument is two pairs of floats, the second of each pair the gauge's
	// value when the first is the larger; then the parent object, the entry's number and its position.
	tFighterRearmEntry( const float *param_1, long param_2, short param_3, int param_4, int param_5 );
	virtual ~tFighterRearmEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048ecde( int x, int y );

	char m_szD4[0x20];
	// HYPOTHESIS: the control the constructor makes, and the gauge among its children.
	tObjBase *field_f4;
	tGauge *field_f8;
	bool field_fc;
	int field_100;	// the y of the last position
	int field_104;	// the x of the last position
};

// HYPOTHESIS: the format of the control's name, and the name of its template.
extern const char g_0084d0e4[];
extern const char g_0084d098[];

// FUNCTION: STARFLEETOP 0x0048eb9f
tFighterRearmEntry::tFighterRearmEntry( const float *param_1, long param_2, short param_3, int param_4, int param_5 )
{
	char szName[0x20];
	sprintf( szName, g_0084d0e4, param_3 );
	field_f4 = (tObjBase *)fn_004d3232( (long)szName, (long)g_0084d098, param_2, 0, 0 );
	field_f8 = 0;
	if ( field_f4 )
	{
		field_f4->field_44 = 1;
		fn_0048ecde( param_4, param_5 );
		for ( tObjBase *child = field_f4->field_24; child && !field_f8; child = child->field_04 )
			field_f8 = dynamic_cast<tGauge *>( child );
		if ( field_f8 )
		{
			field_f8->fn_004c4162( 0.0f );
			if ( param_1[0] > param_1[2] )
			{
				field_f8->fn_004c40f4( param_1[0] );
				field_f8->vfunction41( param_1[1] );
			}
			else
			{
				field_f8->fn_004c40f4( param_1[2] );
				field_f8->vfunction41( param_1[3] );
			}
			field_f8->vfunction42();
		}
	}
	field_fc = false;
}

// FUNCTION: STARFLEETOP 0x0048ecde
void tFighterRearmEntry::fn_0048ecde( int x, int y )
{
	field_100 = (short)y;
	field_104 = (short)x;
	if ( field_f4 )
		field_f4->vfunction7( (short)x, (short)y );
}

// FUNCTION: STARFLEETOP 0x0048ed47
// FUNCTION: STARFLEETOP 0x0048ed63
tFighterRearmEntry::~tFighterRearmEntry()
{
	fn_0048ecde( 32000, 32000 );
	fn_004d3340( m_szD4 );
	fn_004d3306( (long) m_szD4 );
}
