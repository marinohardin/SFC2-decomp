//	fn_0045a7c2_Object.h: the object 0x0045a7c2 returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045a7c2_Object_h
#define fn_0045a7c2_Object_h 1

// HYPOTHESIS: names and types unknown; fn_0045a7c2 returns an object with virtual functions at 0x18 and 0x3c
struct fn_0045a7c2_Object {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18(long a, long b);
    virtual void v1c(long a);
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c(long a, long b);
    virtual void v40();
    virtual void v44();	// HYPOTHESIS: 0x0052ec40 calls it with no arguments while it waits
    virtual void v48();
    virtual void v4c();
    virtual void v50(long a);
};

fn_0045a7c2_Object* fn_0045a7c2();

#endif
