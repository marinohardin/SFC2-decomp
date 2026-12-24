// Unit:      unsorted/tShuttleConversionEntry.cpp
// Functions: 0x0048e7be to 0x0048ea03, 8 in op/UNITS.tsv

#include <stdio.h>
#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tGauge.h"

class fn_004d3ef7_object;

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );

// HYPOTHESIS: the object kept at +0xf4; only its slot 8, which returns a percentage, is evidenced.
class tShuttleConversionEntry_source
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual unsigned short vfunction8();
};

// HYPOTHESIS: +0xd4 is a control name. The constructor stores its first argument at +0xf4.
class tShuttleConversionEntry : public tVisGroup
{
public:
	// HYPOTHESIS: the object kept at +0xf4, the parent control, the row's number (the control is
	// named by it), and the position handed to 0x0048e947.
	tShuttleConversionEntry( void *param_1, tObjBase *parent, short index, int x, int y );
	virtual ~tShuttleConversionEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048e947( int x, int y );
	// HYPOTHESIS: a member: it puts the percentage in the gauge and says whether it is 100.
	bool fn_0048e98b();

	char m_szD4[0x20];
	void *field_f4;
	// HYPOTHESIS: the first object takes a position through slot 6, the second supplies its origin.
	tObjBase *field_f8;
	tObjBase *field_fc;
	tGauge *field_100;	// the first gauge among the children of field_f8
	bool field_104;
	int field_108;
	int field_10c;
	char pad_110[4];
};

// FUNCTION: STARFLEETOP 0x0048e7be
tShuttleConversionEntry::tShuttleConversionEntry( void *param_1, tObjBase *parent, short index, int x, int y )
{
	char szName[0x20];

	sprintf( szName, "A3_ShuttleConversion%ld", (long)index );
	field_f4 = param_1;
	field_fc = parent;
	field_f8 = (tObjBase *)fn_004d3232( (long)szName, (long)"A3_PANEL", (long)field_fc, 0, 0 );
	field_100 = 0;
	if ( field_f8 )
	{
		field_f8->field_44 = 1;
		fn_0048e947( x, y );
		tVisObject *child = field_f8->field_24;
		while ( child && !field_100 )
		{
			field_100 = dynamic_cast<tGauge *>( (tObjBase *)child );
			child = child->field_04;
		}
		if ( field_100 )
		{
			field_100->fn_004c4162( 0.0f );
			field_100->fn_004c40f4( 100.0f );
			field_100->vfunction41( 0.0f );
			field_100->vfunction42();
		}
	}
	field_104 = false;
}

// FUNCTION: STARFLEETOP 0x0048e8f2
tRect tVisGroup::vfunction34( tRect r )
{
	fn_0067d6a0( 1 );
	return r;
}

// FUNCTION: STARFLEETOP 0x0048e922
void tVisGroup::vfunction33( tRect *area )
{
	if ( field_40 & 1 )
		for ( tObjBase *child = (tObjBase *)field_24; child; child = (tObjBase *)child->field_04 )
			child->vfunction33( area );
}

// FUNCTION: STARFLEETOP 0x0048e947
void tShuttleConversionEntry::fn_0048e947( int x, int y )
{
	field_108 = (short)y;
	field_10c = (short)x;
	if ( field_f8 )
		field_f8->vfunction7( (short)x + field_fc->field_3C.x, (short)y + field_fc->field_3C.y );
}

// FUNCTION: STARFLEETOP 0x0048e98b
bool tShuttleConversionEntry::fn_0048e98b()
{
	if ( field_104 )
		return true;
	unsigned short percent = ((tShuttleConversionEntry_source *)field_f4)->vfunction8();
	if ( field_100 )
	{
		field_100->vfunction41( percent );
		field_100->vfunction42();
	}
	return percent == 100;
}

// FUNCTION: STARFLEETOP 0x0048e9e7
// FUNCTION: STARFLEETOP 0x0048ea03
tShuttleConversionEntry::~tShuttleConversionEntry()
{
	fn_0048e947( 32000, 32000 );
	fn_004d3340( m_szD4 );
	fn_004d3306( (long) m_szD4 );
}
