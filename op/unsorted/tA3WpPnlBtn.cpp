// Unit:      unsorted/tA3WpPnlBtn.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tValueBtn.h"

// HYPOTHESIS: RTTI puts tVarImageBtn between this class and tValueBtn; tVarImageBtn has no shared
// declaration yet. The slots between tObjBase's and vfunction51 are not declared, so
// vfunction51 does not sit at its vftable position here.
class tA3WpPnlBtn : public tValueBtn
{
public:
	virtual void vfunction51( int n );
};

// FUNCTION: STARFLEETOP 0x004c9a98
void tA3WpPnlBtn::vfunction51( int n )
{
	vfunction21( n );
}
