//	tMouseMgr_Base.h: base class of the game's mouse managers (RTTI; original file unknown).

#ifndef tMouseMgr_Base_h
#define tMouseMgr_Base_h 1

class tMouseMgr_Base {
public:
    tMouseMgr_Base() {}
    virtual ~tMouseMgr_Base();
    tMouseMgr_Base *scalar_deleting_destructor(unsigned char flags);
};

#endif	// tMouseMgr_Base_h
