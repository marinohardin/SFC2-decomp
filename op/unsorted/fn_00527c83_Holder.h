//	fn_00527c83_Holder.h
//
#if !defined( fn_00527c83_Holder_h )
#define fn_00527c83_Holder_h 1

// HYPOTHESIS: the class is unknown; only the double at +0x20 and the virtual in slot 1 are used.
class fn_00527c83_Holder
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    char pad[0x18];
    double m20;
    void fn_00527c83();
};

#endif
