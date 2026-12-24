#if !defined( tMouseMgr_Base_h )
#define tMouseMgr_Base_h

class tMouseMgr_Base {
public:
    tMouseMgr_Base();
    virtual ~tMouseMgr_Base();
    tMouseMgr_Base *scalar_deleting_destructor(unsigned char flags);
};

#endif
