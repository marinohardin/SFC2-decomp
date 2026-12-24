// t2DMapControl.h: t2DMapControl, a button showing a map.
// Evidence:  class (RTTI: t2DMapControl; original file unknown)

#ifndef t2DMapControl_h
#define t2DMapControl_h 1

#include "Tiger/tstring.h"
#include "unsorted/tValueBtn.h"	// tButton
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tSurface.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tListBox_Base.h"	// HYPOTHESIS: g_00c69100 is declared there for now
#include "unsorted/tUIStage.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetMsg_kMoveTo.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"

// HYPOTHESIS: only the members the functions written so far need are declared.
class t2DMapControl : public tButton
{
public:
	t2DMapControl();
	virtual ~t2DMapControl();
	virtual void vfunction8( const tRect *area );
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	// 0x004ce80a: the override of tControl's slot 37.
	virtual void vfunction37( tAsset *asset );
	virtual void vfunction42();
	virtual void vfunction43( tPoint pt );

	short field_110;	// HYPOTHESIS: the asset's +0x118, as tValueBtn keeps at +0x140
	// 0x004c1919 destroys it: a tSpriteCntl.
	tSpriteCntl field_114;
	unsigned int field_14c;	// t2DMapPanel's constructor reads it as an unsigned count
	float field_150;	// the map units to a pixel (0x004ceb50)
	float field_154;
	float field_158;
	int field_15c;
	// HYPOTHESIS: the override of slot 8 draws 80 markers: an image, a position, a value that is -1
	// for none and the index of an overlay image (negative for none). The last array ends at 0x684,
	// past the size of 0x548 given above; one of the two is wrong.
	c_tScrollBar_FieldA8 *field_160[ 0x50 ];
	c_tScrollBar_FieldA8 *field_2a0[ 9 ];
	int field_2c4[ 0x50 ];
	tPoint field_404[ 0x50 ];
	int field_544[ 0x50 ];

	// 0x004cea3a: turns a point of the screen into a position on the map; false when it is outside.
	bool fn_004cea3a( tPoint *pt, tPoint3 *pos );
	// Turns a position on the map into a point of the screen, and tests it with slot 36.
	bool fn_004cead2( tPoint3 *pos, tPoint *pt );
	void fn_004ceb50( int n );
	// Places the four border images, the first four of field_404.
	void fn_004cebc2();
	// Called by t2DMapPanel::vfunction4.
	void fn_004cedb0();
};

#endif	// t2DMapControl_h
