//	tConnectManager.h: name from the RTTI; original file unknown.

#ifndef tConnectManager_h
#define tConnectManager_h 1

class tConnectManager;
class tNotifiee;

// HYPOTHESIS: a pointer to the one connect manager; its original name is not recovered.
extern tConnectManager* g_00c68b94;

// The constructor's store of the object's address and the virtual destructor (RTTI, vtable
// 0x007a579c) are known. HYPOTHESIS: the vtable also holds 0x00671ad0 and 0x00671c80; that the
// destructor comes first, and slot 1's arguments, are not confirmed. ~tVisNotifiee (0x00684940)
// calls slot 2 with itself and its name. Any members are not recovered.
class tConnectManager
{
public:
	tConnectManager()
	{
		g_00c68b94 = this;
	}
	virtual ~tConnectManager();
	virtual void vfunction2();
	virtual void vfunction3( tNotifiee *notifiee, const char *name );
};

#endif	// tConnectManager_h
