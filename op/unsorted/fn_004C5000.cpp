// Unit:      unsorted/fn_004C5000.cpp
// Functions: 0x004c560c to 0x004c5615, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHelpWinMgr_SFC.h"
#include "unsorted/tHtmlParser.h"

fn_0068d830_Item *fn_006903f0( fn_0068ff60_Root *root );

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004c560c_owner
{
public:
	void fn_004c560c();

	char	pad00[0x8];
	int	m_8;
	char	m_c;
};

// FUNCTION: STARFLEETOP 0x004c560c
void fn_004c560c_owner::fn_004c560c()
{
	m_8 = 0;
	m_c = 0;
}

// HYPOTHESIS: the browser is the root the parser takes; both keep the text at +0x68. Not exact:
// the original sign-extends the four values for tObjBase's slot 9, which is declared with short
// parameters. With int ones there, and the four shorts written as "tRect area( *rect );
// area.bottom = area.top + item->fn_0068ed20();" and area's members passed, it is exact.
// FUNCTION: STARFLEETOP 0x004c5615
bool tHelpWinMgr_SFC::tMyBrowser::fn_004c5615( int param_1, const tRect *rect )
{
	field_68 = (const char *)param_1;
	if ( field_90 )
	{
		delete field_90;
		field_90 = 0;
	}
	fn_0045f4c2();
	field_34.mSet( rect->left, rect->top, rect->right, rect->top );

	fn_0068d830_Item *item = fn_006903f0( (fn_0068ff60_Root *)this );
	if ( item )
	{
		field_90 = item;
		short left = rect->left;
		short top = rect->top;
		short right = rect->right;
		short bottom = top + item->fn_0068ed20();
		vfunction9( left, top, right, bottom );
		return true;
	}
	return false;
}
