// HYPOTHESIS: the table of pending AI calculations, a global at 0x0096e7c8; names unknown.

#ifndef fn_0051d5d9_Holder_h
#define fn_0051d5d9_Holder_h 1

// HYPOTHESIS: a holder of one owned object with a virtual destructor; names unknown
struct fn_0051d54d_Owned {
    virtual ~fn_0051d54d_Owned();
};

// HYPOTHESIS: a small record of one byte and three dwords; names unknown
struct fn_0051d561_Record {
    char m00;
    long m04;
    long m08;
    long m0c;
    fn_0051d561_Record* fn_0051d561(char a, long b, long c, long d);
    fn_0051d561_Record* fn_0051d581();
};

// HYPOTHESIS: a registered calculation: kind 0 calls the function, kind 1 sends a network
// message; names unknown.
struct fn_0051d7cf_Entry {
    long m00;
    long m04;
    long m08;
    void (*m0c)(long, char, long, long, long);
};

// HYPOTHESIS: the object 0x0051d612 asks for a slot's handle, through its second virtual function.
struct fn_0051d612_Source {
    virtual void v00();
    virtual long v04(char index);
};

// HYPOTHESIS: holds ten records and five slots of owned objects with a virtual destructor, plus five flag bytes; names unknown
struct fn_0051d5d9_Holder {
    char m00;
    fn_0051d561_Record m04[10];
    char mA4;
    fn_0051d7cf_Entry* mA8[5];
    fn_0051d54d_Owned* mBc[5];
    char mD0[5];
    fn_0051d5d9_Holder* fn_0051d592();
    void fn_0051d5d9();
    char fn_0051d612(long aArg, fn_0051d612_Source* aSource, long aValue1, long aValue2);
    void fn_0051d6de(char index);
    void fn_0051d7cf();
};

#endif
