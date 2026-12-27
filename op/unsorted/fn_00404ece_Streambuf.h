#ifndef UNSORTED_FN_00404ECE_STREAMBUF_H
#define UNSORTED_FN_00404ECE_STREAMBUF_H

// HYPOTHESIS: the library streambuf's sputc: stores into the put area when it has room, else
// calls the second virtual (overflow). The put pointer sits at +0x20 and the room count at +0x30.
class fn_00404ece_Streambuf
{
public:
    virtual void fn_vf0();
    virtual int fn_00404ece_overflow(int c);
    char pad_04[0x1c];
    unsigned int* m_ppPut;
    char pad_24[0x0c];
    int* m_pRoom;
    int* fn_00404034();
    int fn_00404ece(unsigned char c);
};

#endif
