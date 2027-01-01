#ifndef fn_0040b659_Object_h
#define fn_0040b659_Object_h 1

// HYPOTHESIS: an object owning three heap blocks at +0x10, +0x18 and +0x1c; the class
// name is unknown.
class fn_0040b659_Object {
public:
    // MATCH-ONLY: throw() tells 0x0040b6e7, in another unit, what the compiler saw in the body:
    // without it the new expression there gets an exception state the original has not.
    fn_0040b659_Object() throw();
    void fn_0040b659();
    fn_0040b659_Object *m_0; // +0x00 the next image of the cursor's list
    unsigned short m_4;  // +0x04
    unsigned short m_6;  // +0x06
    unsigned short m_8;  // +0x08
    unsigned short m_a;  // +0x0a
    long m_c;   // +0x0c
    char *m_10; // +0x10
    long m_14;  // +0x14
    char *m_18; // +0x18
    char *m_1c; // +0x1c
};

#endif	// fn_0040b659_Object_h
