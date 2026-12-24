#include "unsorted/tObject_0090b730.h"
#include "unsorted/tShipSpecs.h"
#include "unsorted/fn_0048270f_object.h"

// HYPOTHESIS: a container with a 12-byte header and 0x20-byte elements starting at +0xc, and an
// element count at +0x100c; its original class is not known.
class fn_0048179b_Object
{
public:
	char* fn_0048179b();
	char	fUnknown_00[0xc];
	char	fElements[0x1000];
	int		fCount;
};

// FUNCTION: STARFLEETOP 0x0048179b
char* fn_0048179b_Object::fn_0048179b()
{
	return (char*)this + 0xc + fCount * 0x20;
}

// HYPOTHESIS: the global list of ship types at 0x008949a0 (declared locally in other units too);
// 0x0040a6cd fills a buffer with up to 0x80 names of 0x20 bytes for two ids and returns how many it
// stored, and 0x0040a621 reads the specs of a named type.
class fn_00481a1c_List
{
public:
	bool fn_0040a621( const char *name, tShipSpecs *specs );
	int fn_0040a6cd( int a, int b, char *buffer, int maxCount, int elementSize );
	char	fPad_00[0x14];
};
extern fn_00481a1c_List g_008949a0;

// HYPOTHESIS: __stdcall (the caller leaves its two arguments to the callee).
// FUNCTION: STARFLEETOP 0x00481a1c
bool __stdcall fn_00481a1c( int a, int b )
{
	bool found = false;
	char *buffer = new char[0x1000];
	fn_00481a1c_List *list = &g_008949a0;
	int i = list->fn_0040a6cd( a, b, buffer, 0x80, 0x20 );
	while (i--)
	{
		tShipSpecs specs;
		if (list->fn_0040a621( buffer + i * 0x20, &specs ))
		{
			long value = specs.m_5e0;
			if (value <= gObject_0090b730.fn_005c7fb3())
			{
				found = true;
				break;
			}
		}
	}
	delete [] buffer;
	return found;
}

// HYPOTHESIS: __stdcall (the callee pops its argument and reads no this).
// FUNCTION: STARFLEETOP 0x00481bf2
int __stdcall fn_00481bf2( int id )
{
	switch (id)
	{
	case 0x1001c:
		return 4;
	case 0x1001d:
		return 3;
	case 0x1001e:
		return 2;
	case 0x1001f:
		return 0;
	default:
		return -1;
	}
}

// HYPOTHESIS: one instruction differs: the original tests the lookup's result with `cmp al, bl`
// (bl still holds the false result), this build with `test al, al`.
// FUNCTION: STARFLEETOP 0x00481c1d
char fn_0048270f_object::fn_00481c1d( void *entry )
{
	bool found = false;
	tShipSpecs specs;
	if ( g_008949a0.fn_0040a621( (const char *)entry, &specs ) )
	{
		long value = specs.m_5e0;
		if ( value <= gObject_0090b730.fn_005c7fb3() )
			found = true;
	}
	return found;
}
