//	fn_0040b688_cursor.h: an entry of the mouse manager's cursor list.

#ifndef fn_0040b688_cursor_h
#define fn_0040b688_cursor_h 1

class tBasicFile;

// HYPOTHESIS: one entry of the cursor list, 0x10 bytes, linked through +0.
class fn_0040b688_cursor {
public:
    fn_0040b688_cursor(char *name);
    ~fn_0040b688_cursor(); // 0x0040b6bc
    void fn_0040b6e7(tBasicFile *stream, char *line);
    fn_0040b688_cursor *m_next; // +0
    char *m_4;                  // +4 HYPOTHESIS: the cursor's name
    long m_8;                   // +8
    struct fn_0040c183_image *m_c; // +0xc HYPOTHESIS: the cursor's image
};

#endif	// fn_0040b688_cursor_h
