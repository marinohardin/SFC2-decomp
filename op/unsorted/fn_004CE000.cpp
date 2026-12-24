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

// HYPOTHESIS: the first field points to an object with a vtable entry at 0x2c.
struct t_004ce434_target
{
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void slot_2c();
};
struct t_004ce434
{
    t_004ce434_target* field_00;
    void fn_004ce434();
};

// FUNCTION: STARFLEETOP 0x004ce434
void t_004ce434::fn_004ce434()
{
    if (field_00) {
        field_00->slot_2c();
        field_00 = 0;
    }
}

#include "unsorted/t2DMapControl.h"

// HYPOTHESIS: a factory for t2DMapControl; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ce58e
t2DMapControl *fn_004ce58e()
{
	return new t2DMapControl;
}
