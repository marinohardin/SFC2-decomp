#include "unsorted/tVisObject.h"

// FUNCTION: STARFLEETOP 0x004c000f
void tRect::fn_004c000f( const tRect *pR )
{
	if ( pR->left < left )		left	= pR->left;
	if ( pR->top < top )		top		= pR->top;
	if ( pR->right > right )	right	= pR->right;
	if ( pR->bottom > bottom )	bottom	= pR->bottom;
}

// HYPOTHESIS: a tVisObject with nothing of its own to destroy, by the inlined base destructor;
// only the destructor is known.
class fn_004c0067_class : public tVisObject
{
public:
	virtual ~fn_004c0067_class();
};

// The body is empty in the original: all 58 bytes are the inlined base destructor and its frame.
// FUNCTION: STARFLEETOP 0x004c0067
fn_004c0067_class::~fn_004c0067_class()
{
}
