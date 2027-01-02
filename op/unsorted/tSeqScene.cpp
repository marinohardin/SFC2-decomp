// tSeqScene.cpp: the class declaration only; the functions are written one at a time.

#include "unsorted/tSeqScene.h"
#include "unsorted/tScrollBar.h"
#include "unsorted/tBtnBase.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tUIStage.h"	// tMainStage

// FUNCTION: STARFLEETOP 0x0067dbc0
void tSeqScene::fn_0067dbc0()
{
	field_E8 = 0;
	field_EC &= ~1;
	field_F0 = 0;
	field_F4 = -1;
	field_F8 = -1;
	field_FC = 10;
	field_100 = 0;
	field_104 = "";
	field_130 = "";
}

// FUNCTION: STARFLEETOP 0x0067dcb0
void tSeqScene::vfunction43()
{
	field_F0 = 0;
	field_EC &= ~1;
	field_D8 = field_D4;
	if (field_D4 && field_E0)
		vfunction41(field_D4);
}

// FUNCTION: STARFLEETOP 0x0067dd40
void tSeqScene::vfunction40()
{
	if (field_D4)
		vfunction43();
	tVisGroup::vfunction40();
	if (field_D4)
	{
		field_EC |= 1;
		field_E8 = fn_00672870();
	}
}

// FUNCTION: STARFLEETOP 0x0067dd90
void tSeqScene::fn_0067dd90()
{
	field_EC &= ~1;
}

// FUNCTION: STARFLEETOP 0x0067dda0
void tSeqScene::fn_0067dda0()
{
	field_EC |= 1;
	field_E8 = fn_00672870() - (1000 / (unsigned long)field_FC) * field_F0;
}

// FUNCTION: STARFLEETOP 0x0067dde0
void tSeqScene::fn_0067dde0()
{
	field_EC |= 1;
	field_F0 = field_E0;
}

// HYPOTHESIS: the object at 0x00c690d0 that holds the groups; 0x00674250 takes the object at +0x50.
class fn_00674250_Owner
{
public:
	void fn_00674250(int param_1);
};

extern fn_00674250_Owner *g_00c690d0;

// HYPOTHESIS: one record of the table at +0xdc: what the scene shows at an index now.
struct fn_0067de00_Entry
{
	unsigned short kind;	// 0 nothing, 1 a tObjBase, 2 a tBtnBase, else an object the stage makes
	unsigned short id;
	short x;
	short y;
	tObjBase *object;
};

// MATCH-ONLY: the original inlined this setter; it has no address of its own.
inline void fn_0067de00_SetImages(tBtnBase *button, int id, unsigned char visible)
{
	button->field_48 = id;
	button->fn_00698b20(id, id - 2, id - 1, visible);
}

// MATCH-ONLY: the original inlined this too: it reads the position before it tests the stage.
inline tVisObject *fn_0067de00_Make(int id, tVisGroup *group, int x, int y, short order)
{
	return g_00c690d0 ? ((tMainStage *)g_00c690d0)->fn_00674840(id, group, x, y, order) : 0;
}

// Plays one frame: a count, then for each change an index and the four words of its record.
// Returns the address of the next frame.
// FUNCTION: STARFLEETOP 0x0067de00
int tSeqScene::vfunction41(int frame)
{
	unsigned char *data = (unsigned char *)frame;
	unsigned char count = *data++;
	while (count-- > 0)
	{
		unsigned char index = *data++;
		fn_0067de00_Entry *entry = &((fn_0067de00_Entry *)field_DC)[index];
		unsigned short oldKind = entry->kind;
		unsigned short oldId = entry->id;
		short oldX = entry->x;
		short oldY = entry->y;
		tObjBase *object = entry->object;
		short *words = (short *)data;
		entry->kind = *words++;
		entry->id = *words++;
		entry->x = *words++;
		entry->y = *words++;
		data = (unsigned char *)words;
		short order = (short)(field_44 - index);
		int id = fn_0067cc50(entry->id);
		if (object)
		{
			if (entry->kind == oldKind)
			{
				if (entry->x != oldX || entry->y != oldY)
					object->vfunction7(field_3C.x + entry->x, field_3C.y + entry->y);
				switch (entry->kind)
				{
				case 1:
					if (id != oldId)
						object->fn_0067cf70((c_tObjBase_Field4C *)g_00c69100.fn_00677380(id), 0);
					break;
				case 2:
					if (id != oldId)
						fn_0067de00_SetImages((tBtnBase *)object, id, true);
					break;
				}
				continue;
			}
			vfunction6(object, 1);
			delete object;
		}
		entry->object = 0;
		switch (entry->kind)
		{
		case 0:
			break;
		case 1:
			object = new tObjBase;
			if (object)
			{
				object->field_44 = order;
				object->vfunction7(field_3C.x + entry->x, field_3C.y + entry->y);
				vfunction5(object);
				object->fn_0067cf70((c_tObjBase_Field4C *)g_00c69100.fn_00677380(id), 0);
			}
			entry->object = object;
			break;
		case 2:
			object = new tBtnBase;
			if (object)
			{
				object->field_44 = order;
				object->field_40 &= ~2;
				object->vfunction7(field_3C.x + entry->x, field_3C.y + entry->y);
				vfunction5(object);
				fn_0067de00_SetImages((tBtnBase *)object, id, ((unsigned int)object->field_40 >> 1) & 1);
			}
			entry->object = object;
			break;
		default:
			entry->object = fn_0067de00_Make(id, this, entry->x, entry->y, order);
			break;
		}
	}

	tRect bounds(0x7fff, 0x7fff, -0x8000, -0x8000);
	for (tVisObject *child = field_24; child; child = child->field_04)
	{
		if (child->field_34.left < bounds.left)
			bounds.left = child->field_34.left;
		if (child->field_34.top < bounds.top)
			bounds.top = child->field_34.top;
		if (child->field_34.right > bounds.right)
			bounds.right = child->field_34.right;
		if (child->field_34.bottom > bounds.bottom)
			bounds.bottom = child->field_34.bottom;
	}
	// The original compares the corners crosswise, as 0x0067d6a0 does.
	if (bounds.left != field_34.right || bounds.top != field_34.bottom || bounds.right != field_34.left || bounds.bottom != field_34.top)
		field_34 = bounds;
	return (int)data;
}

// FUNCTION: STARFLEETOP 0x0067e1a0
void tSeqScene::vfunction44()
{
	field_68.fn_0067f090(this, 1, 0);
	int object = field_12C;
	if (object && g_00c690d0)
		g_00c690d0->fn_00674250(object);
}

// HYPOTHESIS: a 0x20-byte event record (the caller's frame); code 10, the object's id at +0xc,
// the sending object at +0x10.
struct fn_006932f0_Event
{
	int code;
	int field_4;
	int field_8;
	int id;
	void *sender;
	int field_14;
	int field_18;
	int field_1C;
};

// tEvtMgr is declared in unsorted/tEvtMgr.h; the empty lines keep the line numbers.
#include "unsorted/tEvtMgr.h"








// FUNCTION: STARFLEETOP 0x0067e1d0
bool tSeqScene::fn_0067e1d0()
{
	if ((unsigned long)field_F0 < (unsigned long)field_E0)
	{
		field_D8 = vfunction41(field_D8);
		field_F0++;
	}
	else if (field_EC & 1)
	{
		fn_006932f0_Event event;
		event.id = field_48;
		event.code = 10;
		event.sender = this;
		g_00c69828.fn_006932f0(&event);
		vfunction44();
		if (field_EC & 1)
		{
			if (field_F8 != -1 && field_F4 != -1 && (unsigned long)field_E0 > 1)
			{
				field_D8 = field_F4 + field_D4;
				field_F0 = field_F8;
				vfunction41(field_D8);
				unsigned long now = fn_00672870();
				field_E8 = now - (1000 / (unsigned long)field_FC) * field_F0;
			}
			else
				field_EC &= ~1;
		}
		return false;
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x0067e2d0
void tSeqScene::vfunction30()
{
	// HYPOTHESIS: +0x20 is a tObjBase field not declared yet.
	if (*(int *)((char *)this + 0x20))
		tVisGroup::vfunction30();
	if (field_EC & 1)
	{
		unsigned long elapsed = fn_00672870() - field_E8;
		while (elapsed >= (1000 / (unsigned long)field_FC) * field_F0 && fn_0067e1d0())
			;
	}
}
