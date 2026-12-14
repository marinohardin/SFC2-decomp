// Unit:      unsorted/tA3WpPnlBtn.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tValueBtn.h"

// HYPOTHESIS: the class of the object at tA3WpPnlBtn +0x184, which 0x004d6863 is called on; neither
// the symbol table nor RTTI names it. The argument's type is not known.
class fn_004d6863_owner
{
public:
	void fn_004d6863( int n );
};

// HYPOTHESIS: RTTI puts tVarImageBtn between this class and tValueBtn; tVarImageBtn has no shared
// declaration yet, so the members at +0x17c and +0x180 are declared here though the analysis puts
// the byte in tVarImageBtn's part. The slots between tObjBase's and vfunction51 are not declared,
// so the virtuals do not sit at their vftable positions here.
class tA3WpPnlBtn : public tValueBtn
{
public:
	virtual void vfunction43( int n );
	virtual void vfunction51( int n );

	bool field_17c;
	int field_180;
	fn_004d6863_owner *field_184;
};

// FUNCTION: STARFLEETOP 0x004c9a98
void tA3WpPnlBtn::vfunction51( int n )
{
	vfunction21( n );
}

// FUNCTION: STARFLEETOP 0x004c9b48
void tA3WpPnlBtn::vfunction43( int n )
{
	if ( field_184 && !field_17c )
	{
		field_184->fn_004d6863( field_180 );
	}
}
