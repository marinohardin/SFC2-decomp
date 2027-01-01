#ifndef fn_0040bc01_Rec_h
#define fn_0040bc01_Rec_h 1

class tStream_Base;

// HYPOTHESIS: a record of three 4-byte, two 2-byte and six 4-byte values read one by one from a
// stream; class unknown.
class fn_0040bc01_Rec
{
public:
    void fn_0040bc01(tStream_Base* stream);
    int m_00;
    int m_04;
    int m_08;
    short m_0c;
    short m_0e;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
};

#endif	// fn_0040bc01_Rec_h
