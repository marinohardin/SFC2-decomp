//	tEntity_Transporter.cpp: tEntity_Transporter, a transporter entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_Transporter : public tEntity
{
public:
	virtual int vfunction18();
};

// FUNCTION: STARFLEETOP 0x0041bf64
int tEntity_Transporter::vfunction18()
{
	return 15;
}
