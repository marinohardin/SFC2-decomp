//	tEntity_ShipPiece.h: tEntity_ShipPiece, one piece of a broken-up visual.
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntity_ShipPiece_h
#define tEntity_ShipPiece_h 1

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the members the functions below use are declared. The destructor
// calls ~tEntity (0x0040ffc9), so the base is tEntity.
class tEntity_ShipPiece : public tEntity
{
public:
	// HYPOTHESIS: the visual, the number of the piece in it and the matrix it starts from; the
	// fourth argument is only stored, so its type is not known.
	tEntity_ShipPiece(tObject_00413a8d_arg *aVisual, int aPiece, const tMatrix &aMatrix, int param_4);
	virtual ~tEntity_ShipPiece();
	virtual void vfunction3();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	// HYPOTHESIS: the constructor calls each of these at random; they name the traits
	// tETrait_ElectricSpark and tETrait_PlasmaVent.
	void fn_0041b386();
	void fn_0041b528();

	// HYPOTHESIS: the meanings of the times and points are read from the constructor and
	// vfunction3 only.
	double field_0x88;
	double field_0x90;
	float field_0x98;
	// HYPOTHESIS: the same kind of object as tPhysicalEntity's at 0x88; it is disposed of the
	// same way, through slot 1.
	tObject_00413a8d_arg *field_0x9c;
	int field_0xa0;
	tMatrix field_0xa4;
	tMatrix field_0xe8;
	tPoint3 field_0x12c;
	tPoint3 field_0x138;
	tPoint3 field_0x144;
	tPoint3 field_0x150;
	int field_0x15c;
};

#endif	// tEntity_ShipPiece_h
