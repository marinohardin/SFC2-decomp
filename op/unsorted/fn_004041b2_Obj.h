//	fn_004041b2_Obj.h: the owner of the release step 0x004041b2.
// Evidence:  calls (declared here because two units use it)

#ifndef fn_004041b2_Obj_h
#define fn_004041b2_Obj_h 1

// HYPOTHESIS: a locked-state owner; m0c points to a pointer to the lock object released by the
// call at 0x0072eec0, m3c is cleared and bit 0 of m44 marks "held". The real class is unknown.
class fn_004041b2_Obj
{
public:
    void fn_004041b2();
    char pad0[0xc];
    void** m0c;
    char pad10[0x2c];
    unsigned long m3c;
    unsigned long m40;
    unsigned long m44;
};

#endif	// fn_004041b2_Obj_h
