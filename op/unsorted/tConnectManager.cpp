// Unit:      unsorted/tConnectManager.cpp
// Functions: 0x004d30e5 to 0x004d3116, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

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

// FUNCTION: STARFLEETOP 0x004d30e5
tConnectManager g_0092deb8;

// HYPOTHESIS: the object the destructor deletes; its class is not recovered, only that it has a
// destructor that is not virtual. The destructor's address is not confirmed.
class tObject_00c68b98
{
public:
	~tObject_00c68b98();
};

extern tObject_00c68b98* g_00c68b98;

// FUNCTION: STARFLEETOP 0x004d30fa
// FUNCTION: STARFLEETOP 0x004d3116
tConnectManager::~tConnectManager()
{
	if( g_00c68b98 )
	{
		delete g_00c68b98;
		g_00c68b98 = 0;
	}
}
