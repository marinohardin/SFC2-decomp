//	tControlMgr__tEntityControlCreator.h: name from the exe's RTTI, vftable 0x00795c8c.

#ifndef tControlMgr__tEntityControlCreator_h
#define tControlMgr__tEntityControlCreator_h 1

class tControlMgr
{
public:
	class tEntityControlCreator;
};

// HYPOTHESIS: slot names, parameter types and the link member; slot 0 is the destructor, slots 1
// and 2 are pure in this class's table.
class tControlMgr::tEntityControlCreator
{
public:
	tEntityControlCreator();	// 0x0040fde0: puts the object at the head of the list
	virtual ~tEntityControlCreator();	// 0x0040fe13, deleting form 0x0040fdf7
	virtual void *vfunction1(void *a) = 0;
	virtual char *vfunction2() = 0;

	tEntityControlCreator *m04;
};

// HYPOTHESIS: the head of the list of creators.
extern tControlMgr::tEntityControlCreator *g_008e07d0;

#endif	// tControlMgr__tEntityControlCreator_h
