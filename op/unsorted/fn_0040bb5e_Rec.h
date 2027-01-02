#ifndef fn_0040bb5e_Rec_h
#define fn_0040bb5e_Rec_h 1

class tStream_Base;

// HYPOTHESIS: a record of three 2-byte values read one by one from a stream; class unknown.
class fn_0040bb5e_Rec
{
public:
    void fn_0040bb5e(tStream_Base* stream);
    short m_00;
    short m_02;
    short m_04;
};

#endif	// fn_0040bb5e_Rec_h
