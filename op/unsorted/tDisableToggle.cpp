#include "unsorted/tControl.h"
#include "unsorted/tDisableToggle.h"
#include "unsorted/tActionBase.h"
#include "unsorted/tButtonAsset.h"

// FUNCTION: STARFLEETOP 0x004c933b
tDisableToggle::tDisableToggle()
{
	field_1e0 = 0;
}

// FUNCTION: STARFLEETOP 0x004c93a4
// FUNCTION: STARFLEETOP 0x004c93c0
tDisableToggle::~tDisableToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c9429
void tDisableToggle::vfunction37( tAsset *asset )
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
		field_1e4.fn_004cc85e( id, *(int *)&btn->field_B0[ 0xd8 - 0xb0 ], text.mCharStr(), count );
		name = text;
	}
}

// FUNCTION: STARFLEETOP 0x004c9510
void tDisableToggle::vfunction8( const tRect *area )
{
	tValueBtn::vfunction8( area );
	// MATCH-ONLY: the cast, as in tPushToggle.
	if ( field_1e0 )
		field_1e4.fn_004cca05( field_14, area, &field_34, 0 );
	else
		field_1e4.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}

// FUNCTION: STARFLEETOP 0x004c9546
void tDisableToggle::vfunction49( const char *text )
{
	if ( text )
	{
		field_1b8 = text;
		field_1e0 = 1;
		field_1e4.fn_004cc96a( 0, 8, &field_1b8 );
	}
	else
	{
		// HYPOTHESIS: 0x004cc845 is the member's destructor, called here to reset it.
		field_1e4.~fn_004cc845_Member();
		field_1e0 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004c9592
void tDisableToggle::vfunction48( const tString &text )
{
	field_1b8 = text;
	field_1e0 = 1;
	field_1e4.fn_004cc96a( 0, 8, &field_1b8 );
}
// FUNCTION: STARFLEETOP 0x004c95c3
void tDisableToggle::vfunction42()
{
	tValueBtn::vfunction42();
	// HYPOTHESIS: the vector of images, as in tSFCFireButton.
	// HYPOTHESIS: the sprite control's vector of images, read as in tSFCFireButton.
	int count = (*(std::vector<void*> *)&field_144.field_08).size();
	if ( count == 0 )
		return;
	void *image = 0;
	if ( field_68 & 1 )
	{
		if ( count >= 3 )
			image = (*(std::vector<void*> *)&field_144.field_08)[3];
	}
	else if ( field_68 & 0x14 )
	{
		if ( count > 2 )
			image = (*(std::vector<void*> *)&field_144.field_08)[2];
	}
	if ( !image )
	{
		if ( field_70 < count && field_70 >= 0 )
			image = (*(std::vector<void*> *)&field_144.field_08)[field_70];
		else
			image = (*(std::vector<void*> *)&field_144.field_08)[0];
	}
	if ( image )
		fn_006849d0( (int)image );
}

// FUNCTION: STARFLEETOP 0x004c963b
void tDisableToggle::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the cast, as in vfunction8.
	((tControl *)(tVisObject *)this)->field_70 = -((tControl *)(tVisObject *)this)->field_70;
	tValueBtn::vfunction43( pt );
	// The notifier is a tActionBase: its slot 1 takes the sender and a code.
	if ( field_0x4 )
		((tActionBase *)field_0x4)->vfunction2( this, 1 );
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004cacc5 ??_EtDisableToggle@@WBBA@AEPAXI@Z
