//	tEntity_DustCloud.h: tEntity_DustCloud, a dust cloud entity.
// Evidence:  class (original file unknown)

#ifndef tEntity_DustCloud_h
#define tEntity_DustCloud_h 1

#include "unsorted/tEntity.h"

// HYPOTHESIS: the destructor (0x00412304) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor; only the members the
// constructor and destructor need are declared.
class tEntity_DustCloud : public tEntity
{
public:
	tEntity_DustCloud();
	virtual ~tEntity_DustCloud();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	tPoint3 fPoints[128];	// HYPOTHESIS: the name; at +0x88
};

#endif	// tEntity_DustCloud_h
