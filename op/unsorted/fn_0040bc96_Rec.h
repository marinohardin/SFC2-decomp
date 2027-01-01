#ifndef fn_0040bc96_Rec_h
#define fn_0040bc96_Rec_h 1

class tStream_Base;

// HYPOTHESIS: a record of four bytes read one by one from a stream; class unknown.
class fn_0040bc96_Rec
{
public:
    void fn_0040bc96(tStream_Base* stream);
    char m_00;
    char m_01;
    char m_02;
    char m_03;
};

#endif	// fn_0040bc96_Rec_h
