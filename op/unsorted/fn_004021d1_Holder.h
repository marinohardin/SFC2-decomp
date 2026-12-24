#ifndef FN_004021D1_HOLDER_H
#define FN_004021D1_HOLDER_H

// HYPOTHESIS: a running checksum object (value at +4) whose constructor is 0x006b9b00
// and whose virtual slot 1 feeds it bytes; the holder keeps it at +0xc and the result at +8.
class fn_004021d1_Checksum
{
public:
    fn_004021d1_Checksum();
    virtual void fn_slot0();
    virtual void Update(const void* data, int size);
    int m04;
};

struct fn_004021d1_Item
{
    int a;
    int b;
    int c;
    char d;
    char pad[3];
};

struct fn_004021d1_Record
{
    char pad0[4];
    int m04;
    char pad1[0x10];
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    int m38;
    int m3c;
    int m40;
    int m44;
    char pad2[0x20];
    fn_004021d1_Item items[5];
};

class fn_004021d1_Holder
{
public:
    int pad[2];
    int m08;
    fn_004021d1_Checksum* m0c;
    void fn_004021d1(const fn_004021d1_Record* rec);
};

#endif
