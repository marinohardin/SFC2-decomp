//	fn_00404b1c_Streambuf.h: the stand-in for the stream buffer that 0x00404b1c initialises.
// Evidence:  calls (declared here because two units use it)

#ifndef fn_00404b1c_Streambuf_h
#define fn_00404b1c_Streambuf_h 1

class fn_00404b1c_Streambuf
{
public:
    void fn_00404b1c();
    void fn_setp(char* f, char* l);
    void fn_setg(char* b, char* n, char* l);
    int m0;
    char* m4;
    char* m8;
    char** mc;
    char** m10;
    char* m14;
    char* m18;
    char** m1c;
    char** m20;
    int m24;
    int m28;
    int* m2c;
    int* m30;
};

#endif	// fn_00404b1c_Streambuf_h
