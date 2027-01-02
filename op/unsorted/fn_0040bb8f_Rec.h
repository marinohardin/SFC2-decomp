#ifndef fn_0040bb8f_Rec_h
#define fn_0040bb8f_Rec_h 1

class tStream_Base;

// HYPOTHESIS: a record of four bytes, two 2-byte and two 4-byte values read one by one from a
// stream; class unknown.
class fn_0040bb8f_Rec
{
public:
    void fn_0040bb8f(tStream_Base* stream);
    unsigned char m_00;
    unsigned char m_01;
    char m_02;
    char m_03;
    short m_04;
    short m_06;
    int m_08;
    int m_0c;
};

#endif	// fn_0040bb8f_Rec_h
