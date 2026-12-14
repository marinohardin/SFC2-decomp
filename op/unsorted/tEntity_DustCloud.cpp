//	tEntity_DustCloud.cpp: tEntity_DustCloud, a dust cloud entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the destructor (0x00412304) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor; only the destructor is declared.
class tEntity_DustCloud : public tEntity
{
public:
	virtual ~tEntity_DustCloud();
};

// FUNCTION: STARFLEETOP 0x004122e8
// FUNCTION: STARFLEETOP 0x00412304
tEntity_DustCloud::~tEntity_DustCloud()
{
}
