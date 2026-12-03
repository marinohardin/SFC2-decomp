// Unit:      unsorted/fn_0040B633.cpp
// Functions: 0x0040b633 to 0x0040b6bc, 4 in op/UNITS.tsv
// Original source file unknown (marker unit).

// HYPOTHESIS: an object owning three heap blocks at +0x10, +0x18 and +0x1c; the class
// name is unknown.
class fn_0040b659_Object {
public:
    void fn_0040b659();
    char m_0[0x10];
    char *m_10; // +0x10
    long m_14;  // +0x14
    char *m_18; // +0x18
    char *m_1c; // +0x1c
};

// FUNCTION: STARFLEETOP 0x0040b659
void fn_0040b659_Object::fn_0040b659()
{
    if (m_10)
        delete m_10;
    if (m_18)
        delete m_18;
    if (m_1c)
        delete m_1c;
}
