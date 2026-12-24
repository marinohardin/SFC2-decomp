// unsorted/tPresence.h

#if !defined( tPresence_h )
#define tPresence_h

#include "Common/Callback.h"
#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"

#include <string>

// HYPOTHESIS: the layout follows the constructor and the destructor; the member names and the
// type at +0x04 are not recovered. The object at +0x68 is the exe's
// tMemberCallback<tPresence, unsigned long>. fn_005da821_owner is this class under the name its
// other members were claimed with.
class tPresence
{
public:
	tPresence();
	virtual ~tPresence();

	void fn_005daed9( unsigned long context );

protected:
	char m04[4];
	int m08;
	std::string m0c;
	std::string m1c;
	std::string m2c;
	tOptex m3c;
	bool m50;
	bool m51;
	bool m52;
	bool m53;
	std::string m54;
	tTimer* m64;
	tCallback<unsigned long>* m68;
};

#endif
