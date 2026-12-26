//	tQBoxRectList.h: name from the RTTI; original file unknown.

#ifndef tQBoxRectList_h
#define tQBoxRectList_h 1

// HYPOTHESIS: the virtual destructor is empty, as the deleting destructor ends with only the
// class's vftable store; the two pure virtuals' return type is from tQBoxRectListEx's bodies.
class tQBoxRectList
{
public:
    virtual ~tQBoxRectList() {}
    void* scalar_deleting_destructor(unsigned char flags);
    // Slots 1 and 2 are pure here (vftable 0x007b79ac); tQBoxRectListEx's are the bodies.
    virtual char* fn_00672a60() = 0;
    virtual char* fn_00672a80() = 0;
};

#endif	// tQBoxRectList_h
