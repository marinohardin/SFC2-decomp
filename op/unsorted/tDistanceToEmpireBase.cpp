// Unit:      unsorted/tDistanceToEmpireBase.cpp
#include "Common/DataStore/Streamable.h"
#include "Common/Thread/Optex.h"

class tDistanceToEmpireBase : public nDataStore::tStreamable
{
public:
	virtual ~tDistanceToEmpireBase();
	long fn_005b649e();

protected:
	// HYPOTHESIS: a 32-bit value read under the optex; its type and name are not recovered.
	long m0c;
	// HYPOTHESIS: the members between it and the optex are not recovered.
	char m10[0x08];
	tOptex m18;
};

// FUNCTION: STARFLEETOP 0x005b62f2
// FUNCTION: STARFLEETOP 0x005b644e
tDistanceToEmpireBase::~tDistanceToEmpireBase()
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b649e
long tDistanceToEmpireBase::fn_005b649e()
{
	m18.Enter();
	long value = m0c;
	m18.Leave();
	return value;
}
