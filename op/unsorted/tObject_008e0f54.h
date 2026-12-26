//	tObject_008e0f54.h: the class of the global block at 0x008e0f54.
// Evidence:  none for a class name

#ifndef tObject_008e0f54_h
#define tObject_008e0f54_h 1

// HYPOTHESIS: a global block of four shorts and 32 floats that every new
// ship controller resets.
class tObject_008e0f54 {
public:
    short m_00;
    short m_02;
    short m_04;
    short m_06;
    float m_08[32];
};

#endif	// tObject_008e0f54_h
