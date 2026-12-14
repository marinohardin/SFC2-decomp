//	tNode_0042f467.h: the node list t3DVisual_Model keeps at +0x184.
//	The class name is a placeholder: no symbol names it.

#if !defined( tNode_0042f467_h )
#define tNode_0042f467_h

#include "Tiger/tvectormath.h"

struct tEntry_0042fa82;

// HYPOTHESIS: the node list at +0x184; its destructor is 0x0042f467. Size 0x14: 0x00430367
// allocates 0x14 bytes per node.
class tNode_0042f467
{
public:
	// HYPOTHESIS: 0x0042f421 copies the first length characters of name (it clears the five
	// members, allocates length + 1 bytes and terminates the copy).
	tNode_0042f467(const char *name, int length);
	~tNode_0042f467();
	// HYPOTHESIS: 0x0042f488 appends the entry's point to the array.
	void fn_0042f488(tEntry_0042fa82 *entry);

	tNode_0042f467 *mNext;
	// HYPOTHESIS: a named array of points, as read by 0x0042fb2b.
	char *mName;
	tPoint3 *mPoints;
	unsigned int mCount;
	// HYPOTHESIS: the last field is not read by t3DVisual_Model's code; the constructor clears it.
	int m10;
};

typedef char tNode_0042f467_size_is_0x14[ sizeof( tNode_0042f467 ) == 0x14 ? 1 : -1 ];

#endif
