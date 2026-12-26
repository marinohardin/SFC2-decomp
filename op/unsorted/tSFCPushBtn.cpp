// tSFCPushBtn: the game's push button (unsorted/tSFCPushBtn.h).

#include "unsorted/tControl.h"
#include "unsorted/tSFCPushBtn.h"
#include "unsorted/tButtonAsset.h"

// The implicit destructor is compiled here, with the vtable the constructor refers to.
// FUNCTION: STARFLEETOP 0x004c9f5a
tSFCPushBtn::tSFCPushBtn()
{
}

// FUNCTION: STARFLEETOP 0x004c9fea ??_GtSFCPushBtn@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004ca006 ??1tSFCPushBtn@@UAE@XZ

// The adjustor thunk of the deleting destructor, in another base's vftable.
// FUNCTION: STARFLEETOP 0x004cad49 ??_EtSFCPushBtn@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004cc6ea
void tSFCPushBtn::vfunction37( tAsset *asset )
{
	tPushBtnAsset *btn = dynamic_cast< tPushBtnAsset * >( asset );
	if ( btn == 0 )
		return;

	tString text;
	// HYPOTHESIS: the asset's text, word and short as tDisableToggle::vfunction37 reads them.
	tString &name = *(tString *)&btn->field_B0[ 0 ];
	// The text is taken out of the asset while tPushBtn loads it, and put back after.
	if ( name.mStrLen() )
	{
		text = name;
		name = "";
	}
	tPushBtn::vfunction37( btn );
	if ( text.mStrLen() )
	{
		int count = (*(std::vector<void*> *)&btn->field_118.field_08).size();
		unsigned short id = *(unsigned short *)&btn->field_B0[ 0xdc - 0xb0 ];
		field_178.fn_004cc85e( id, *(int *)&btn->field_B0[ 0xd8 - 0xb0 ], text.mCharStr(), count );
		name = text;
	}
}

// FUNCTION: STARFLEETOP 0x004cc7d1
void tSFCPushBtn::vfunction8( const tRect *area )
{
	tObjBase::vfunction8( area );
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state at +0x70 is reached through tControl.
	field_178.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}
