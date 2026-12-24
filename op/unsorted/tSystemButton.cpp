//	tSystemButton.cpp: members of tSystemButton; original file unknown.

#include "unsorted/tVarImageBtn.h"
#include "unsorted/tValueBase.h"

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

// FUNCTION: STARFLEETOP 0x004d503e
tSystemButton::tSystemButton()
{
	field_180 = 0;
	field_184 = 0;
}
