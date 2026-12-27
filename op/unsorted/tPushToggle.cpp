//	tPushToggle.cpp: tPushToggle (original file unknown).

#include "unsorted/tControl.h"
#include "unsorted/tPushToggle.h"
#include "unsorted/tButtonAsset.h"

// FUNCTION: STARFLEETOP 0x004c8f4e
tPushToggle::tPushToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c8f92
void tPushToggle::fn_004c8f92()
{
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state flags and slot 41 (vfunction42) are reached through tControl.
	tControl *control = (tControl *)(tVisObject *)this;
	control->field_68 |= 4;
	control->vfunction42();
}

// FUNCTION: STARFLEETOP 0x004c8f9e
void tPushToggle::fn_004c8f9e()
{
	tControl *control = (tControl *)(tVisObject *)this;
	control->field_e0 &= ~4;
	control->field_68 &= ~4;
	control->vfunction42();
}

// FUNCTION: STARFLEETOP 0x004c8fb1
// FUNCTION: STARFLEETOP 0x004c8fcd
tPushToggle::~tPushToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c9015
void tPushToggle::vfunction42()
{
	// MATCH-ONLY: the casts, as above.
	tControl *control = (tControl *)(tVisObject *)this;
	control->tControl::vfunction42();
	void *image = 0;
	if ( control->field_68 & 0x14 )
	{
		// HYPOTHESIS: the sprite control's vectors of images, read as in tSFCFireButton.
		int count = (*(std::vector<void*> *)&field_144.field_28).size();
		if ( count && control->field_70 < count && control->field_70 >= 0 )
			image = (*(std::vector<void*> *)&field_144.field_28)[ control->field_70 ];
	}
	if ( !image )
	{
		int count = (*(std::vector<void*> *)&field_144.field_08).size();
		if ( !count )
			return;
		if ( control->field_70 < count && control->field_70 >= 0 )
			image = (*(std::vector<void*> *)&field_144.field_08)[ control->field_70 ];
		else
			image = (*(std::vector<void*> *)&field_144.field_08)[ 0 ];
		if ( !image )
			return;
	}
	fn_006849d0( (int)image );
}

// HYPOTHESIS: the object the notifiee follows (+0x114), as this override uses it: its slot 1
// takes the control and 1.
class fn_004c9095_value
{
public:
	virtual void vfunction1();
	virtual void vfunction2( tVisObject *source, int state );
};

// FUNCTION: STARFLEETOP 0x004c9095
void tPushToggle::vfunction43( tPoint pt )
{
	tValueBtn::vfunction43( pt );
	fn_004c9095_value *value = (fn_004c9095_value *)field_0x4;
	if ( value )
		value->vfunction2( (tVisObject *)this, 1 );
}

// FUNCTION: STARFLEETOP 0x004c90c9
void tPushToggle::vfunction37( tAsset *asset )
{
	tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
	if ( btn == 0 )
		return;

	tString text;
	// HYPOTHESIS: tButtonAsset holds a tString at +0xb0, a word at +0xd8 and a short at +0xdc;
	// its header declares that space as bytes only.
	tString &name = *(tString *)&btn->field_B0[ 0 ];
	// The text is taken out of the asset while tValueBtn loads it, and put back after.
	if ( name.mStrLen() )
	{
		text = name;
		name = "";
	}
	tValueBtn::vfunction37( btn );
	if ( text.mStrLen() )
	{
		// HYPOTHESIS: the sprite control's vector of images, read as in vfunction42.
		int count = (*(std::vector<void*> *)&btn->field_11C.field_08).size();
		unsigned short id = *(unsigned short *)&btn->field_B0[ 0xdc - 0xb0 ];
		field_17c.fn_004cc85e( id, *(int *)&btn->field_B0[ 0xd8 - 0xb0 ], text.mCharStr(), count );
		name = text;
	}
}

// FUNCTION: STARFLEETOP 0x004c91b0
void tPushToggle::vfunction8( const tRect *area )
{
	tValueBtn::vfunction8( area );
	// MATCH-ONLY: the cast, as above.
	field_17c.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004cacdb ??_EtPushToggle@@WBBA@AEPAXI@Z
