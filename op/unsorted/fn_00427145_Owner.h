//	fn_00427145_Owner.h: the class 0x00427145 is a member of, shared by the units that call it.
// Evidence:  calls (original name and file unknown); 0x0047a512 calls it on what 0x005edc3b returns

#ifndef fn_00427145_Owner_h
#define fn_00427145_Owner_h 1

// HYPOTHESIS: the owner class, the member at +0x18 and the callee's class
// (tMatchedMission, declared only in another unit) are unknown.
class fn_00427145_Owner {
public:
    char pad[0x18];
    char m18[4];
    fn_00427145_Owner *fn_00427145(fn_00427145_Owner *p);
    void fn_00427160(void *p);
};

#endif	// fn_00427145_Owner_h
