//	tConnector.h: tConnector (RTTI, vtable 0x0079fa5c, 0x28 bytes); the classes derived from it
//	start their own members at +0x28 (tSkirmConnector's destructor, 0x00482b17).
// Evidence:  class (original file unknown)

#ifndef tConnector_h
#define tConnector_h 1

#include <vector>

#include "unsorted/fn_00425066_tree.h"

class tValueBase;
class fn_004832eb_owner;

// HYPOTHESIS: the string-keyed tree at tConnector+0x4, as its constructor builds it: two empty
// objects (the allocator and the comparison), the flag, then 0x0042509e makes the nodes.
struct fn_0047f8af_empty
{
};

struct fn_0047f8af_tree : public fn_00425066_tree
{
	fn_0047f8af_tree( const fn_0047f8af_empty &aLess = fn_0047f8af_empty(),
		const fn_0047f8af_empty &aAlloc = fn_0047f8af_empty() )
	{
		fPad[0] = *(const char *)&aAlloc;
		fPad[1] = *(const char *)&aLess;
		fMulti = false;
		fn_0042509e();
	}
	// MATCH-ONLY: lets 0x00482c00's cast of the member stay as it is written.
	operator fn_004832eb_owner *() { return (fn_004832eb_owner *)this; }
};

class tConnector
{
public:
	tConnector();
	virtual ~tConnector();
	virtual void fn_00671820( long a, int b );
	// The shared body (0x00401038) is `ret 4`: one argument.
	virtual void fn_00401038( long a );
	// HYPOTHESIS: the argument's type is not known; 0x00496462 passes the object it connects.
	void fn_00671880( void *object );
	// HYPOTHESIS: files a value object under a name in the container at +0x4; the derived
	// classes' registration steps call it once per value (0x004a743a, 0x004a9695).
	void fn_00482c00( tValueBase *aValue, const char *aName );

	fn_0047f8af_tree m04;
	// HYPOTHESIS: a vector; the element type is not known.
	std::vector<void *> m18;
};
typedef char tConnector_size_is_0x28[ sizeof( tConnector ) == 0x28 ? 1 : -1 ];

#endif
