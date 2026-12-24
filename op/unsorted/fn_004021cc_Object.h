#ifndef FN_004021CC_OBJECT_H
#define FN_004021CC_OBJECT_H

// HYPOTHESIS: an object with a dword at +8 that this method clears.
class fn_004021cc_Object
{
public:
    int pad[2];
    int m08;
    void fn_004021cc();
};

#endif
