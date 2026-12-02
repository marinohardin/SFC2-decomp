#include "Tiger/tbasicfile.h"

// HYPOTHESIS: a constructor (it returns `this`) of a class the exe gives no name; the types of
// its members are guesses, and the second one is not touched here. fn_004584ad compares the
// first with 2 and closes and disposes of the third as a file.
class fn_0045849e_Object
{
public:
    fn_0045849e_Object();
    void fn_004584ad();
    void fn_0045860b();

    long m00;
    long m04;
    tBasicFile* m08;
};

// FUNCTION: STARFLEETOP 0x0045849e
fn_0045849e_Object::fn_0045849e_Object()
{
    m00 = 0;
    m08 = 0;
}

// FUNCTION: STARFLEETOP 0x004584ad
void fn_0045849e_Object::fn_004584ad()
{
    if (m08) {
        m08->mClose();
        m08->mDispose();
        m08 = 0;
    }
    if (m00 == 2)
        fn_0045860b();
    m00 = 0;
}
