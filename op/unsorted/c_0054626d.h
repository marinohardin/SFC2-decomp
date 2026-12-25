//	c_0054626d.h: the object whose flag 0x0054626d reads.

#if !defined( c_0054626d_h )
#define c_0054626d_h

// HYPOTHESIS: the object behind 0x0054626d keeps a flag word at +0x430; its class is not known.
class c_0054626d
{
public:
    bool fn_0054626d();

    char field_0[0x430];
    struct tFlags430
    {
        unsigned char b0 : 1;
        unsigned char b1 : 1;
        unsigned char pad[3];
    } field_430;
};

#endif
