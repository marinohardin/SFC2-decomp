// HYPOTHESIS: a small record whose constructor stores three values; class name unknown
struct fn_0051d530_Record {
    long m00;
    long m04;
    long m08;
    long m0c;
    fn_0051d530_Record(long a, long b, long c);
};

// FUNCTION: STARFLEETOP 0x0051d530
fn_0051d530_Record::fn_0051d530_Record(long a, long b, long c)
{
    m04 = 0;
    m00 = a;
    m08 = b;
    m0c = c;
}

// HYPOTHESIS: a holder of one owned object with a virtual destructor; names unknown
struct fn_0051d54d_Owned {
    virtual ~fn_0051d54d_Owned();
};

struct fn_0051d54d_Holder {
    fn_0051d54d_Owned* m00;
    void fn_0051d54d();
};

// FUNCTION: STARFLEETOP 0x0051d54d
void fn_0051d54d_Holder::fn_0051d54d()
{
    if (m00 != 0) {
        delete m00;
        m00 = 0;
    }
}

// HYPOTHESIS: a small record of one byte and three dwords; names unknown
struct fn_0051d561_Record {
    char m00;
    long m04;
    long m08;
    long m0c;
    fn_0051d561_Record* fn_0051d561(char a, long b, long c, long d);
    fn_0051d561_Record* fn_0051d581();
};

// FUNCTION: STARFLEETOP 0x0051d561
fn_0051d561_Record* fn_0051d561_Record::fn_0051d561(char a, long b, long c, long d)
{
    m00 = a;
    m04 = b;
    m08 = c;
    m0c = d;
    return this;
}

// FUNCTION: STARFLEETOP 0x0051d581
fn_0051d561_Record* fn_0051d561_Record::fn_0051d581()
{
    m00 = -1;
    m04 = 0;
    m08 = 0;
    m0c = 0;
    return this;
}

// HYPOTHESIS: holds five slots of owned objects with a virtual destructor, plus five flag bytes; names unknown
struct fn_0051d5d9_Holder {
    char pad00[0xbc];
    fn_0051d54d_Owned* mBc[5];
    char mD0[5];
    void fn_0051d5d9();
    void fn_0051d6de(int index);
};

// FUNCTION: STARFLEETOP 0x0051d5d9
void fn_0051d5d9_Holder::fn_0051d5d9()
{
    for (int i = 0; i < 5; i++) {
        if (mBc[i] != 0) {
            delete mBc[i];
            mBc[i] = 0;
        }
        fn_0051d6de(i);
        mD0[i] = 0;
    }
}
