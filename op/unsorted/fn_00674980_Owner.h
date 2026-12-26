//	fn_00674980_Owner.h: the object at 0x00c690d0 as 0x0067cee0 sees it.
//	Moved from unsorted/tObjBase.cpp so unsorted/fn_00674000.cpp can define its member.

#ifndef fn_00674980_Owner_h
#define fn_00674980_Owner_h 1

class tObjBase;

// HYPOTHESIS: the object at 0x00c690d0; 0x00674980 takes the object.
class fn_00674980_Owner
{
public:
	void fn_00674980( tObjBase *object );
};

#endif	// fn_00674980_Owner_h
