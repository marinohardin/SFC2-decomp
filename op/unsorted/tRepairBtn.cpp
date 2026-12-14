// unsorted/tRepairBtn.cpp

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the classes between tRepairBtn and tVarImageBtn are not declared, so the class
// sits on tVarImageBtn here; the argument's type is taken as int.
class tRepairBtn : public tVarImageBtn
{
public:
	void vfunction48( int arg );
};

// FUNCTION: STARFLEETOP 0x004d69e1
void tRepairBtn::vfunction48( int arg )
{
	fn_004d4de4( arg );
}
