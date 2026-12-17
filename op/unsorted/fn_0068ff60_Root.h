//	fn_0068ff60_Root.h: the object the HTML parse builds, shared with the unit of 0x006926e0.

#if !defined( fn_0068ff60_Root_h )
#define fn_0068ff60_Root_h

#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tVisObject.h"

class fn_0068d830_Item;

// HYPOTHESIS: the object the parse builds; the parser keeps it at +0x6c and the caller gets it.
class fn_0068ff60_Root
{
public:
	void	fn_006926e0( tDir dir );
	void	fn_0068b7f0( fn_0068d830_Item *item );

	char	pad_00[0x34];
	tRect	f_34;
	char	pad_3c[0x68 - 0x3c];
	// HYPOTHESIS: a string whose wide text fn_006901b0 hands to the parser.
	tString	f_68;
};

#endif // fn_0068ff60_Root_h
