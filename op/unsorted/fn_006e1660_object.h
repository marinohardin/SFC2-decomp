//	fn_006e1660_object.h: shared by fn_005D913F.cpp and fn_006E1000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e1660_object_h
#define fn_006e1660_object_h 1

// HYPOTHESIS: a running hash over bytes: two dwords set by its constructor (0x006e1660),
// fed by 0x006e1680; the result is the two dwords exclusive-ored.
class fn_006e1660_object
{
public:
    fn_006e1660_object(unsigned short param_1, unsigned short param_2);
    void fn_006e1680(const void *data, unsigned int size);

    long m00;
    long m04;
};

#endif
