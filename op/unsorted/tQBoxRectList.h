//	tQBoxRectList.h: name from the RTTI; original file unknown.

#ifndef tQBoxRectList_h
#define tQBoxRectList_h 1

// HYPOTHESIS: only the virtual destructor is known; it is empty, as the deleting destructor ends
// with only the class's vftable store.
class tQBoxRectList
{
public:
    virtual ~tQBoxRectList() {}
    void* scalar_deleting_destructor(unsigned char flags);
};

#endif	// tQBoxRectList_h
