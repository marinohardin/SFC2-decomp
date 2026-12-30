//	fn_00402bb6_Streambuf.h: shared by unsorted/fn_00402000.cpp and unsorted/fn_00404000.cpp.
#ifndef fn_00402bb6_Streambuf_h
#define fn_00402bb6_Streambuf_h 1

// HYPOTHESIS: layout of the library streambuf (vtable slot 4 is underflow; m1c/m2c are the get-area pointer cells).
// MATCH-ONLY: fn_00402cc1 is the library's sgetc under a name of its own: units built for speed
// carry a longer copy of it under the library's name. fn_00402cdf is its snextc, which calls it.
class fn_00402bb6_Streambuf
{
public:
    virtual void fn_v0();
    virtual void fn_v1();
    virtual void fn_v2();
    virtual void fn_v3();
    virtual int fn_underflow();
    char pad[0x18];
    unsigned char** m1c;
    char pad2[0xc];
    int* m2c;
    int fn_00402cc1();
    int fn_00402cdf();
};

#endif // fn_00402bb6_Streambuf_h
