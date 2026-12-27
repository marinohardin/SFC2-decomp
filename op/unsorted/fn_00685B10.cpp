// Unit:      unsorted/fn_00685B10.cpp
// Functions: 0x00685b10 to 0x00685fc0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TVISSTATEOBJECT_STATE_MEMBERS 1
#define tSpriteCntl_stream 1
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tControl.h"
#include "unsorted/tEvtMgr.h"
#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"
#include "unsorted/tAsset.h"

extern c_tMouseOverBtn_00673ae0_Owner *g_00c690d0;

// FUNCTION: STARFLEETOP 0x00685b10
void tVisStateObject::fn_00685b10( bool a )
{
	if ( a )
	{
		if ( vfunction14() )
			goto done;
		field_68 |= 1;
	}
	else
	{
		if ( !vfunction14() )
			goto done;
		field_68 -= 1;
	}
	// MATCH-ONLY: a block, so that the jumps to done skip no initialization.
	{
		for ( tObjBase *p = field_24; p; p = p->field_04 )
			p->vfunction15( a );
		( (tControl *)this )->vfunction42();
	}
done:
	tObjBase::vfunction15( a );
}

// FUNCTION: STARFLEETOP 0x00685b70
void tVisStateObject::fn_00685b70( bool a )
{
	if ( a )
	{
		if ( vfunction16() )
			return;
		field_68 |= 4;
	}
	else
	{
		if ( !vfunction16() )
			return;
		field_68 -= 4;
	}
	for ( tObjBase *p = field_24; p; p = p->field_04 )
		p->vfunction17( a );
	( (tControl *)this )->vfunction42();
}

// HYPOTHESIS: the object at +0x10 as 0x00685bd0 calls it: slot 47 takes a word of the record that
// slot 40 returns.
class fn_00685bd0_target
{
public:
	virtual void vfunction1(); virtual void vfunction2(); virtual void vfunction3(); virtual void vfunction4();
	virtual void vfunction5(); virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual void vfunction9(); virtual void vfunction10(); virtual void vfunction11(); virtual void vfunction12();
	virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15(); virtual void vfunction16();
	virtual void vfunction17(); virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20();
	virtual void vfunction21(); virtual void vfunction22(); virtual void vfunction23(); virtual void vfunction24();
	virtual void vfunction25(); virtual void vfunction26(); virtual void vfunction27(); virtual void vfunction28();
	virtual void vfunction29(); virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32();
	virtual void vfunction33(); virtual void vfunction34(); virtual void vfunction35(); virtual void vfunction36();
	virtual void vfunction37(); virtual void vfunction38(); virtual void vfunction39(); virtual void vfunction40();
	virtual void vfunction41(); virtual void vfunction42(); virtual void vfunction43(); virtual void vfunction44();
	virtual void vfunction45(); virtual void vfunction46(); virtual void vfunction47();
	virtual void vfunction48( int a );
};

// HYPOTHESIS: the record slot 40 returns: a word for each state of the control.
struct fn_00685bd0_record
{
	int field_00;
	int field_04;
	int field_08;
	int field_0C;
};

// FUNCTION: STARFLEETOP 0x00685bd0
void tControl::vfunction42()
{
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
	fn_00685bd0_record *record = (fn_00685bd0_record *)field_6c;
	if ( !record )
		record = (fn_00685bd0_record *)vfunction41();
	if ( record )
	{
		int value = 0;
		if ( field_68 & 4 )
			value = record->field_0C;
		if ( field_68 & 0x12 )
			value = record->field_04;
		if ( field_68 & 1 )
			value = record->field_08;
		if ( field_10 )
			( (fn_00685bd0_target *)field_10 )->vfunction48( value );
	}
}

// FUNCTION: STARFLEETOP 0x00685c40
void tControl::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tControlAsset *controlAsset = dynamic_cast< tControlAsset * >( asset );
	if ( controlAsset )
	{
		field_64 = controlAsset->field_5C;
		field_74.fn_0067ed50( controlAsset->field_60 );
	}
}

// Bit 2 of field_e0 says the mouse is over the control, bit 1 that it is pressed.
// FUNCTION: STARFLEETOP 0x00685c80
bool tControl::vfunction31( c_tListBox_Base_Event *event )
{
	if ( !vfunction14() && ( field_40 & 1 ) )
	{
		int *data = &event->field_04;
		int x = event->field_04;
		int y = event->field_08;
		if ( event->field_00 == 9 && event->field_10 == this )
			vfunction43( tPoint( (short)x, (short)y ) );
		if ( tObjBase::vfunction31( event ) )
			return true;
		// HYPOTHESIS: tMachine takes a tVisGroup, as in slot 38 (0x004c0907).
		if ( event->field_00 == 0x15 )
			return field_74.fn_0067f010( (tVisGroup *)this, data ) ? true : false;
		if ( event->field_00 >= 1 && event->field_00 <= 7 )
		{
			int id = event->field_0C;
			bool inside = vfunction36( x, y );
			if ( inside )
			{
				if ( !( field_e0 & 4 ) )
				{
					if ( g_00c690d0 )
						g_00c690d0->fn_00673ae0( this );
					field_e0 |= 4;
					vfunction47();
				}
			}
			else if ( field_e0 & 4 )
			{
				if ( g_00c690d0 )
					g_00c690d0->fn_00673ae0( 0 );
			}
			switch ( event->field_00 )
			{
			default:
				return inside;
			case 7:
				if ( inside )
				{
					if ( field_e0 & 2 )
						inside = true;
					vfunction46( tPoint( (short)x, (short)y ) );
				}
				else if ( field_e0 & 2 )
				{
					vfunction46( tPoint( (short)x, (short)y ) );
					inside = true;
				}
				break;
			case 4:
				if ( field_e0 & 2 )
				{
					field_0C->fn_0067d310( this );
					field_e0 &= ~2;
					if ( inside )
					{
						c_tListBox_Base_Event click;
						click.field_00 = 9;
						click.field_04 = x;
						click.field_08 = y;
						click.field_0C = field_48;
						click.field_10 = this;
						click.field_14 = id;
						g_00c69828.fn_006932f0( (fn_006932f0_Event *)&click );
					}
					vfunction45( tPoint( (short)x, (short)y ) );
					inside = true;
				}
				break;
			case 1:
				if ( inside )
				{
					if ( !( field_e0 & 2 ) )
					{
						field_e0 = ( field_e0 & ~2 ) | ( ( field_0C->fn_0067d2d0( this ) & 1 ) << 1 );
						vfunction44( tPoint( (short)x, (short)y ) );
					}
					inside = true;
				}
				break;
			}
			return inside;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00685ee0
void tControl::fn_00685ee0( tPoint pt )
{
	field_68 |= 0x10;
	vfunction42();
	field_74.fn_0067f090( (tVisGroup *)this, 6, 0 );
}

// FUNCTION: STARFLEETOP 0x00685f10
void tControl::fn_00685f10( tPoint pt )
{
	field_68 &= ~0x10;
	vfunction42();
	field_74.fn_0067f090( (tVisGroup *)this, 7, 0 );
}

// FUNCTION: STARFLEETOP 0x00685f40
void tControl::fn_00685f40()
{
	if ( field_e0 & 2 )
		field_68 |= 0x10;
	field_68 |= 4;
	vfunction42();
	field_74.fn_0067f090( (tVisGroup *)this, 9, 0 );
}

// FUNCTION: STARFLEETOP 0x00685f80
void tControl::fn_00685f80()
{
	field_e0 &= ~4;
	field_68 &= ~0x14;
	vfunction42();
	field_74.fn_0067f090( (tVisGroup *)this, 10, 0 );
}

// Shows the control's image for its state and value; field_08 holds the images for want of others.
// FUNCTION: STARFLEETOP 0x00685fc0
void tSpriteCntl::fn_00685fc0( class tControl *control )
{
	int index = control->field_70;
	void *image = 0;
	if ( control->vfunction14() )
	{
		int count = field_18.size();
		if ( count )
		{
			if ( index < count && index >= 0 )
				image = field_18[ index ];
			else
				image = field_18[ 0 ];
		}
	}
	else if ( control->vfunction16() )
	{
		int count = field_28.size();
		if ( count && index < count && index >= 0 )
			image = field_28[ index ];
	}
	if ( !image )
	{
		int count = field_08.size();
		if ( count )
		{
			if ( index < count && index >= 0 )
				image = field_08[ index ];
			else
				image = field_08[ 0 ];
		}
	}
	if ( image )
		control->fn_006849d0( (int)image );
}
