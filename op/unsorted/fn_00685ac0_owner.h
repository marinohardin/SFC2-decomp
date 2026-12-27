//	fn_00685ac0_owner.h: the object whose children 0x00685ac0 finds by id.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00685ac0_owner_h
#define fn_00685ac0_owner_h 1

class tVisObject;

// HYPOTHESIS: the object 0x00674750 returns for a group; 0x00685ac0 finds one of its children.
class fn_00685ac0_owner
{
public:
	tVisObject* fn_00685ac0( long id );
};

#endif	// fn_00685ac0_owner_h
