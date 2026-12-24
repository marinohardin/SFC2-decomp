//	C_00c3a80c.h: the object the pointer at 0x00c3a80c holds.
// Evidence:  calls (original name and file unknown)

#ifndef C_00c3a80c_h
#define C_00c3a80c_h 1

class tString;
class C_0060c486;

// HYPOTHESIS: the object the pointer at 0x00c3a80c holds; 0x0060c720 takes a line of text.
class C_00c3a80c
{
public:
    C_00c3a80c();
    ~C_00c3a80c();
    void fn_0060c68a(int entry);
    void fn_0060c6d5(int entry);
    void fn_0060c720(tString &text);
    void fn_0060c486(C_0060c486 *owner);
    void fn_0060c51d(bool debriefing);
    C_0060c486 *fn_0060c675(C_0060c486 *next, C_0060c486 *node);
    void fn_0060c76b(tString &text);
    // HYPOTHESIS: five owners the destructor frees through 0x0060c486.
    C_0060c486 *m_00;
    C_0060c486 *m_04;
    C_0060c486 *m_08;
    C_0060c486 *m_0c;
    C_0060c486 *m_10;
    // HYPOTHESIS: the links of the list headed at 0x00c3a810.
    C_00c3a80c *m_14;
    C_00c3a80c *m_18;
};

extern C_00c3a80c *g_00c3a80c;

// HYPOTHESIS: the class of 0x0060c1c7 and 0x0060c3e1; its name is unknown.
class C_0060c1c7
{
public:
    void fn_0060c1c7();
    void fn_0060c3e1(int entry);
};

#endif	// C_00c3a80c_h
