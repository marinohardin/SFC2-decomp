#include <windows.h>

// HYPOTHESIS: the class is not known. Only that slot 4 of its vftable returns a rectangle with
// 32-bit sides is shown; slots 0 to 3 are not called here.
class fn_0040163a_Object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual const RECT *vfunction4();
};

// HYPOTHESIS: the rectangle's width, never negative; the object arrives in ecx.
// FUNCTION: STARFLEETOP 0x0040163a
int __fastcall fn_0040163a( fn_0040163a_Object *object )
{
	const RECT *r = object->vfunction4();
	int width = r->right - r->left;
	return width >= 0 ? width : 0;
}

// HYPOTHESIS: the same rectangle's height, never negative; the object arrives in ecx.
// FUNCTION: STARFLEETOP 0x0040164c
int __fastcall fn_0040164c( fn_0040163a_Object *object )
{
	const RECT *r = object->vfunction4();
	int height = r->bottom - r->top;
	return height >= 0 ? height : 0;
}

// HYPOTHESIS: the global's type is not known; only a 32-bit value that is set once is shown.
extern int g_008930ec;

// FUNCTION: STARFLEETOP 0x0040165f
void fn_0040165f( int value )
{
	if( g_008930ec == 0 )
	{
		g_008930ec = value;
	}
}
