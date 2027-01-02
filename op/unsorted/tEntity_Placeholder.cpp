#include "unsorted/tEntity_Placeholder.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntity_Shockwave.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/t3DVisual.h"
#include "unsorted/fn_0040ce21_type.h"

extern tEntityMgr g_008e1060;
extern double g_00c7c150;

// Makes the entity of one piece of a model; returns null when there is none.
// HYPOTHESIS: the types; the last argument is a kind, 0 to 2.
tEntity *fn_0041bab6(t3DVisual *model, int index, tMatrix *matrix, int kind);

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00414227
void fn_00414227()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008e0b60; its name is not known.
// FUNCTION: STARFLEETOP 0x00414238
tMatrix g_008e0b60;

// Takes the place of a ship that explodes: leaves an entity for each piece of its model and a
// shockwave, and plays the explosion's sound by the ship's type.
// HYPOTHESIS: 0x005915ee returns the ship's fScriptNotify; the table names that shared body
// after tListBox_Base.
// FUNCTION: STARFLEETOP 0x0041424a
tEntity_Placeholder::tEntity_Placeholder(int a, int b)
{
	tEntityShip *ship = (tEntityShip *)a;
	t3DVisual *model = (t3DVisual *)b;
	fProperties &= ~1;
	fClassification = 1;
	fn_0041089e(&ship->fCurrPos);
	fID = g_008e1060.mGetNextPlayerID();
	((vfunction33_result *)this)->fn_004102a0(((tListBox_Base *)ship)->tListBox_Base::vfunction45());
	field_0x92 = ship->field_0x92;
	field_0x90 = ship->field_0x90;
	field_0x94 = ship->field_0x94;
	field_0x98 = *ship->fn_00413b34(false);
	fRadius = ship->vfunction14();
	g_008e1060.mAddEntity(this);
	field_0x1c0 = ship->fTeam;
	field_0x1bc = ship->fID;
	field_0x1c4 = g_00c7c150;
	if (model)
	{
		static fn_0040ce21_type marker("All gone to pieces");
		tMatrix *matrix = ship->vfunction28(false);
		int count = model->vfunction21();
		if (count)
		{
			for (int i = 0; i < count; i++)
			{
				tEntity *piece;
				if (ship->field_870 > 13 && ship->field_870 <= 18)
					piece = fn_0041bab6(model, i, matrix, 2);
				else if (ship->field_870 == 6)
					piece = fn_0041bab6(model, i, matrix, 1);
				else
					piece = fn_0041bab6(model, i, matrix, 0);
				if (piece)
				{
					piece->fID = g_008e1060.mGetNextPlayerID();
					g_008e1060.mAddEntity(piece);
				}
			}
		}
		model->vfunction2();
	}
	tEntity_Shockwave *wave = new tEntity_Shockwave;
	if (wave)
	{
		static fn_0040ce21_type shock("Shocking!");
		wave->fID = g_008e1060.mGetNextPlayerID();
		wave->fn_0041089e(&ship->fCurrPos);
		g_008e1060.mAddEntity(wave);
	}
	int kind = ship->field_874;
	if (kind != 0)
	{
		if (kind != 14 && kind != 15 && kind != 16)
		{
			if (kind != 12 && kind != 11 && kind != 10)
			{
				if (kind != 9 && kind != 8 && kind != 7 && kind != 6 && kind != 5)
				{
					if (kind == 1)
						g_0084b47c->vfunction7(0x57, field_0x1bc);
					else
						g_0084b47c->vfunction7(0x47, field_0x1bc);
				}
				else
					g_0084b47c->vfunction7(0x56, field_0x1bc);
			}
			else
				g_0084b47c->vfunction7(0x49, field_0x1bc);
		}
		else
			g_0084b47c->vfunction7(0x54, field_0x1bc);
	}
}

// The exit destructor of `shock`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004144f5 _$E19

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004144f6 _$E18

// FUNCTION: STARFLEETOP 0x004144f7
// FUNCTION: STARFLEETOP 0x00414513
// MATCH-ONLY: the original body is empty (11 bytes: vtable store and the base destructor call); both addresses score 100% exact.
tEntity_Placeholder::~tEntity_Placeholder()
{
}

// 0x00410447 is a tEntity member; the call keeps this in ecx.

// FUNCTION: STARFLEETOP 0x0041451e
void tEntity_Placeholder::vfunction3()
{
	this->fn_00410447();
	double now = g_00c7c150;
	if (now - field_0x1c4 > 4.0)
		vfunction5();
}

// FUNCTION: STARFLEETOP 0x00414546
// HYPOTHESIS: the symbol table puts the callee on tEntityShip; the cast follows it.
void tEntity::vfunction4(tObject_00413ac3_arg *aObject)
{
	((tEntityShip *)this)->fn_004103e2(aObject);
}

// FUNCTION: STARFLEETOP 0x00414552
void tEntity_Placeholder::vfunction5()
{
	fIsAlive = 0;
}

// FUNCTION: STARFLEETOP 0x00414557
int tEntity_Placeholder::vfunction18()
{
	return 0x1e;
}
