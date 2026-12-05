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
