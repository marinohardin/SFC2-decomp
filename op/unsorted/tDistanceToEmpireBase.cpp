// Unit:      unsorted/tDistanceToEmpireBase.cpp
#include "Common/DataStore/Streamable.h"
#include "Common/Thread/Optex.h"

class tDistanceToEmpireBase : public nDataStore::tStreamable
{
public:
	virtual ~tDistanceToEmpireBase();

protected:
	// HYPOTHESIS: the members between the base and the optex are not recovered.
	char m0c[0x0c];
	tOptex m18;
};

// FUNCTION: STARFLEETOP 0x005b62f2
// FUNCTION: STARFLEETOP 0x005b644e
tDistanceToEmpireBase::~tDistanceToEmpireBase()
{
	m18.Enter();
	m18.Leave();
}
