//	tConnectManager.h: name from the RTTI; original file unknown.

#ifndef tConnectManager_h
#define tConnectManager_h 1

class tConnectManager;

// HYPOTHESIS: a pointer to the one connect manager; its original name is not recovered.
extern tConnectManager* g_00c68b94;

// HYPOTHESIS: only the constructor's store of the object's address and the virtual destructor
// (RTTI, vtable 0x007a579c) are known; the other virtuals and any members are not recovered.
class tConnectManager
{
public:
	tConnectManager()
	{
		g_00c68b94 = this;
	}
	virtual ~tConnectManager();
};

#endif	// tConnectManager_h
