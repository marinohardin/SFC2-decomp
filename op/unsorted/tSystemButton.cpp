//	tSystemButton.cpp: members of tSystemButton; original file unknown.

// MATCH-ONLY: tValueBtn.h declares tButton's 0x00686220 for this unit only.
#define fn_tSystemButton_cpp 1

#include "unsorted/tVarImageBtn.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tButtonAsset.h"

// The adjustor thunk of tVariableBtn's deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004cacaf ??_EtVariableBtn@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004d4ea2
void tSystemButton::fn_004d4ea2( tAsset *asset )
{
	fn_00686220( asset );
	tValueBtnAsset *btn = dynamic_cast<tValueBtnAsset *>( asset );
	if( btn )
	{
		field_140 = btn->field_118;
		field_144.fn_004c99f4( &btn->field_11C );
		field_144.fn_006860f0( this );
		field_144.fn_00685fc0( this );
		if( field_e4.mStrLen() )
			m08 = field_e4;
	}
}

// FUNCTION: STARFLEETOP 0x004d4f20
void tSystemButton::fn_004d4f20( int arg )
{
	field_184 = arg;
	if( arg == 1 && field_70 == 0 )
	{
		field_17c = true;
		tControl::vfunction18();
	}
}

// FUNCTION: STARFLEETOP 0x004d4f43
void tSystemButton::vfunction1( long param_1 )
{
	switch( param_1 )
	{
	case 2:
		vfunction15( true );
		break;
	case 1:
		vfunction15( false );
	case 3:
		{
			tValue<long> *value = dynamic_cast<tValue<long> *>( field_0x4 );
			if( value )
			{
				vfunction21( value->m18 );
				if( field_184 == 1 )
					vfunction49( field_70 == 0 );
			}
		}
		break;
	}
}

// HYPOTHESIS: the return type; the object pointer is left in eax on both paths.
// FUNCTION: STARFLEETOP 0x004d4fcb
tVariableBtn *fn_004d4fcb()
{
	return new tVariableBtn;
}

// FUNCTION: STARFLEETOP 0x004d5000
tVariableBtn::tVariableBtn()
{
	field_198 = -1;
	field_188 = 0;
	field_190 = 0;
	field_18c = 0;
	field_194 = 1;
}

// FUNCTION: STARFLEETOP 0x004d503e
tSystemButton::tSystemButton()
{
	field_180 = 0;
	field_184 = 0;
}

// The deleting destructor of tVariableBtn (in unsorted/tVariableBtn.cpp's range).
// MATCH-ONLY: spells out the compiler-generated deleting destructor: the original calls
// tVarImageBtn's destructor (0x004d6dfd) directly, where VC6 here calls the implicit one between.
// FUNCTION: STARFLEETOP 0x004d5068
void* tVariableBtn::scalar_deleting_destructor( unsigned int flags )
{
	this->tVarImageBtn::~tVarImageBtn();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
