//	tConnectManager.h: name from the RTTI; original file unknown.

#ifndef tConnectManager_h
#define tConnectManager_h 1

class tConnectManager;
class tNotifiee;

// HYPOTHESIS: a pointer to the one connect manager; its original name is not recovered.
extern tConnectManager* g_00c68b94;

// HYPOTHESIS: only the constructor's store of the object's address and the virtuals (RTTI,
// vtable 0x007a579c) are known; any members are not recovered.
class tConnectManager
{
public:
	tConnectManager()
	{
		g_00c68b94 = this;
	}
	virtual ~tConnectManager();
	// HYPOTHESIS: these pass a notifiee to the connector named in "connector.value"; the first
	// argument's type is the one tConnector::fn_00671820 passes on.
	virtual bool fn_00671ad0( tNotifiee *aNotifiee, const char *aName );
	// ~tVisNotifiee (0x00684940) calls it with itself and its name.
	virtual void fn_00671c80( tNotifiee *aNotifiee, const char *aName );
};

#endif	// tConnectManager_h
