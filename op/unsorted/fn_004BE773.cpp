extern char *data_00853910[];
extern char data_00924f58[];
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

#include <stdio.h>
#include <stdlib.h>
#include "unsorted/tBitmapFontEx.h"
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: 0x005380e3 finds or makes the font of this name.
tBitmapFontEx *fn_005380e3( const char *name );

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (0x004bd431); the object has no other claimed piece, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004be767
void fn_004be767()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: returns the font of a name, or of the name and size; failing that the one of the
// name at 0x00924f58 and the size, then Arial's of the size, and at last "Arial8".
// FUNCTION: STARFLEETOP 0x004be773
tBitmapFontEx *fn_004be773( const char *name, int size )
{
	char buffer[80];
	tBitmapFontEx *font = 0;

	if ( name )
	{
		font = fn_005380e3( name );
		if ( !font && size >= 4 && size <= 48 )
		{
			sprintf( buffer, "%s%d", name, size );
			font = fn_005380e3( buffer );
		}
	}
	if ( !font && size >= 4 && size <= 48 )
	{
		sprintf( buffer, "%s%d", data_00924f58, size );
		font = fn_005380e3( buffer );
	}
	if ( !font && size >= 4 && size <= 48 )
	{
		sprintf( buffer, "Arial%d", size );
		font = fn_005380e3( buffer );
	}
	if ( !font )
		font = fn_005380e3( "Arial8" );
	return font;
}

// FUNCTION: STARFLEETOP 0x004be81f
void __cdecl fn_004be81f(int value)
{
    if (value > -2 && value < 18)
        strcpy(data_00924f58, data_00853910[value]);
    else
        data_00924f58[0] = 0;
}

// HYPOTHESIS: fields are named for offsets observed in 0x004bea49.
class t_004bea49 {
public:
    char pad_00[8];
    float field_08;
    float field_0c;
    char pad_10[12];
    char field_1c;
    char pad_1d[3];
    double field_20;
    char field_28;
    char field_29;
    void fn_004bea49();
};
extern double data_00c7c148;

#include "unsorted/tObject_004c2669_slot.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tUIStage.h"

extern tUIStage g_0092e4a0;
extern c_00c690d0_Object *g_00c690d0;

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (0x004bd431); the object has no other claimed piece, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004be85e
void fn_004be85e()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: starts a move of the named control by an offset, in the time given (at once for none).
// FUNCTION: STARFLEETOP 0x004be86a
bool tObject_004c2669_slot::fn_004be86a( const char *name, float time, int dx, int dy )
{
	if ( !fn_004be9e7( name ) )
		return false;

	tVisObject *object = (tVisObject *)m_n18;
	m_f00 = object->field_3C.x;
	m_f04 = object->field_3C.y;
	m_f10 = dx + m_f00;
	m_f14 = dy + m_f04;
	if ( time > 0.0f )
	{
		m_f08 = ( m_f10 - m_f00 ) / time;
		m_f0c = ( m_f14 - m_f04 ) / time;
	}
	else
	{
		m_f00 = m_f10;
		m_f04 = m_f14;
		m_f0c = 0.0f;
		m_f08 = 0.0f;
	}
	( (t_004bea49 *)this )->fn_004bea49();
	return true;
}

const float g_007a1e20 = 0.000001f;	// seconds in a microsecond

// HYPOTHESIS: moves the control towards its target by its velocity and the time passed.
// FUNCTION: STARFLEETOP 0x004be8f0
bool tObject_004c2669_slot::fn_004be8f0()
{
    if (!m_b1c && m_n18) {
        float elapsed = (float)((data_00c7c148 - m_d20) * g_007a1e20);
        m_f00 += (int)(elapsed * m_f08);
        m_f04 += (int)(elapsed * m_f0c);
        fn_004be969();
        m_n18->vfunction7((int)m_f00, (int)m_f04);
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x004be969
void tObject_004c2669_slot::fn_004be969()
{
    float left = 0.0f;
    float speed = 0.0f;
    if (m_b28) {
        left = m_f00 - m_f10;
        speed = m_f08;
    }
    if (m_b29) {
        left = m_f04 - m_f14;
        speed = m_f0c;
    }
    if (speed > 0.0f && left > 0.0f) {
        m_b1c = 1;
        m_f00 = m_f10;
        m_f04 = m_f14;
    } else if (speed < 0.0f && left < 0.0f) {
        m_b1c = 1;
        m_f00 = m_f10;
        m_f04 = m_f14;
    } else if (left == 0.0f) {
        m_b1c = 1;
        m_f00 = m_f10;
        m_f04 = m_f14;
    }
}

// FUNCTION: STARFLEETOP 0x004be9e7
bool tObject_004c2669_slot::fn_004be9e7(const char *pszName)
{
    int id = (int)g_0092e4a0.fn_004d4687((long)pszName);
    m_n18 = g_00c690d0 ? g_00c690d0->fn_00674750(id) : 0;
    if (!m_n18) {
        if (g_00c690d0)
            g_00c690d0->fn_00674250(id);
        m_n18 = g_00c690d0 ? g_00c690d0->fn_00674750(id) : 0;
    }
    return m_n18 == 0 ? false : true;
}

// FUNCTION: STARFLEETOP 0x004bea49
void t_004bea49::fn_004bea49()
{
    field_28 = 0;
    field_29 = 0;
    field_1c = 0;
    if (field_08 != 0.0f)
        field_28 = 1;
    if (field_0c != 0.0f)
        field_29 = 1;
    field_20 = data_00c7c148;
}

#define TVARBUTTONGROUP_WITH_BASES	// MATCH-ONLY: see the header
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (0x004bd431); the object has no other claimed piece, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004bea97
void fn_004bea97()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x00924fa8; its name is not known.
// FUNCTION: STARFLEETOP 0x004beaa8
tMatrix g_00924fa8;

// HYPOTHESIS: a factory for tVarButtonGroup; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004beaba
tVarButtonGroup *fn_004beaba()
{
	return new tVarButtonGroup;
}

// FUNCTION: STARFLEETOP 0x004beaef
tVarButtonGroup::tVarButtonGroup()
{
	field_40 |= 8;
}

// The destructor is the implicit one: it stores no vftable.
// FUNCTION: STARFLEETOP 0x004beb6f ??_GtVarButtonGroup@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004beb8b ??1tVarButtonGroup@@UAE@XZ

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004bf505 ??_EtVarButtonGroup@@WNE@AEPAXI@Z
