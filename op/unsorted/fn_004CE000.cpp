// HYPOTHESIS: the layout is inferred from accesses at 0x004ce194.
struct t_004ce194
{
    char field_0000[0x1028];
    void* field_1028[54];
    void* fn_004ce194(int index);
};

// FUNCTION: STARFLEETOP 0x004ce194
void* t_004ce194::fn_004ce194(int index)
{
    if (index >= 0 && index < 54)
        return field_1028[index];
    return 0;
}

// HYPOTHESIS: seven fields are initialized at 0x004ce41b.
struct t_004ce41b
{
    int field_00, field_04, field_08, field_0c, field_10, field_14, field_18;
    t_004ce41b();
};

// FUNCTION: STARFLEETOP 0x004ce41b
t_004ce41b::t_004ce41b()
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
}

#include "unsorted/t_004ce434.h"

// FUNCTION: STARFLEETOP 0x004ce434
void t_004ce434::fn_004ce434()
{
    if (field_00) {
        field_00->slot_2c();
        field_00 = 0;
    }
}

#include "unsorted/fn_004c229e_owner.h"
#include "unsorted/tBitmapFontEx.h"

class tObjBase;

// HYPOTHESIS: the signature is the symbol table's; what it returns here is a font.
tObjBase *fn_004be773( int name, int size );

// HYPOTHESIS: the argument is the address of another object of the class; the int type is the one
// 0x004c229e passes on.
// FUNCTION: STARFLEETOP 0x004ce4ea
int fn_004c229e_owner::fn_004ce4ea(int a1)
{
	const fn_004c229e_owner *src = (const fn_004c229e_owner *)a1;
	char name[256];
	src->m_00->vfunction4( name, 255 );
	if( m_00 )
		m_00->vfunction11();
	m_00 = (tBitmapFontEx *)fn_004be773( (int)name, 0 );
	m_10 = src->m_10;
	m_04 = src->m_04;
	m_08 = src->m_08;
	m_0c = src->m_0c;
	m_14 = src->m_14;
	m_18 = src->m_18;
	return (int)this;
}

#include "unsorted/t2DMapControl.h"

// HYPOTHESIS: a factory for t2DMapControl; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ce58e
t2DMapControl *fn_004ce58e()
{
	return new t2DMapControl;
}
