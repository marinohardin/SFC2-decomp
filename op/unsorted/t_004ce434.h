#ifndef t_004ce434_h
#define t_004ce434_h 1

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

#endif	// t_004ce434_h
