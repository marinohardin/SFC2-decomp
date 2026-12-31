// Unit:      unsorted/tState_Namespace_LoadSave__tState_Load.cpp
// Functions: 0x0046b477 to 0x0046b600, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tState_Namespace_LoadSave__tState_Load.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tGLDC.h"
#include "Tiger/tstring.h"

void fn_0046aa58();

// HYPOTHESIS: the state's name, a writable character array in the original's data.
extern char g_00846bac[];

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431); the object is not known and it has no initializer of its own.
// FUNCTION: STARFLEETOP 0x0046b46b
void fn_0046b46b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0046b477
char *tState_Namespace_LoadSave::tState_Load::vfunction13()
{
	return g_00846bac;
}

// HYPOTHESIS: the empty body at 0x005d80e0, which the linker shares among many functions, is here
// a free function taking one address (the caller removes the argument).
void fn_005d80e0(void *);
// HYPOTHESIS: an object in the original's data whose type is not recovered.
extern char g_0090e08c[];

// FUNCTION: STARFLEETOP 0x0046b47d
bool tState_Namespace_LoadSave::tState_Load::vfunction2()
{
	fn_005d80e0(g_0090e08c);
	return true;
}

// FUNCTION: STARFLEETOP 0x0046b48b
void tState_Namespace_LoadSave::tState_Load::vfunction3()
{
	c_0046aa10_message msg;
	while (fn_0046aa10(&msg))
	{
		if (msg.id == 0x102)
		{
			fn_0046aa58();
			return;
		}
	}
	fn_00469e0c("Tactical");
}

void fn_004cbd87(const char *spec, int index, tString &result);
class fn_0040163a_Object;
int __fastcall fn_0040163a(fn_0040163a_Object *);    // a surface's width
int __fastcall fn_0040164c(fn_0040163a_Object *);    // and its height

// HYPOTHESIS: the key of the text shown while loading, and the text's foreground and background
// colours; constness is not known.
extern const char g_00846bc0[];
extern tGLRgbQuad g_0079ed04;
extern tGLRgbQuad g_0079ed08;

// FUNCTION: STARFLEETOP 0x0046b4d5
void tState_Namespace_LoadSave::tState_Load::vfunction6(int param_1)
{
	tGLDC dc;
	dc.mSetSurface((tGLSurface *)param_1);
	dc.mFont().mChangePtSize((ePointSize)14);
	tString text;
	fn_004cbd87(g_00846bc0, 0, text);
	dc.mSetFgColor(g_0079ed04);
	dc.mSetBgColor(g_0079ed08);
	dc.mEnableOpaqueBkgnd(1);
	dc.mSetTextAlign(0x3e);
	fn_0040163a_Object *view = (fn_0040163a_Object *)param_1;
	dc.mTextOut(fn_0040163a(view) / 2, fn_0040164c(view) / 2, text.mCharStr(), -1, 1);
}

// HYPOTHESIS: the one object of the state; its name is not known.
// FUNCTION: STARFLEETOP 0x0046b5f6
// FUNCTION: STARFLEETOP 0x0046b5ea
// FUNCTION: STARFLEETOP 0x0046b5e0
tState_Namespace_LoadSave::tState_Load g_0090e080;

// FUNCTION: STARFLEETOP 0x0046b600
tState_Namespace_LoadSave::tState_Load::tState_Load()
{
}
