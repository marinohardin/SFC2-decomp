//	tCommandHelmMoveObject.h: tCommandHelmMoveObject, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandHelmMoveObject_h
#define tCommandHelmMoveObject_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tShipCommand.h"

class tCommandHelmMoveObject : public tShipCommand
{
public:
	tCommandHelmMoveObject(int param_1, int param_2, tPoint3 param_3);
	virtual int vfunction1();               // 0x00524772, clones the command

	int field_10;                           // +0x10, the second constructor argument
	tPoint3 field_14;                       // +0x14, the point, which 0x0052ecf4 passes by value
};

#endif	// tCommandHelmMoveObject_h
