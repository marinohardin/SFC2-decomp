//	tConnector.h: tConnector (RTTI, vtable 0x0079fa5c, 0x28 bytes); the classes derived from it
//	start their own members at +0x28 (tSkirmConnector's destructor, 0x00482b17).
// Evidence:  class (original file unknown)

#ifndef tConnector_h
#define tConnector_h 1

#include <vector>

#include "unsorted/fn_00671710_tree.h"
#ifdef fn_00685000_cpp
#include "unsorted/fn_0067eaa0_map.h"
#endif

class tValueBase;
class fn_004d35bf_object;
class tNotifiee;
class tString;

class tConnector
{
public:
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which expands the constructor
	// The map's constructor 0x0067eaa0 is called in the initializer: from an inline constructor of
	// the map, VC6 loads ecx before the second push.
	__forceinline tConnector()
		: m04( ( ( (fn_0067eaa0_map *)&m04 )->fn_0067eaa0( std::less< tString >(), std::allocator< int >() ),
			fn_kInlineTwin ) ) {}
#else
	tConnector();
#endif
	virtual ~tConnector();
	// tScrollBox's override (0x00688cf0) adds the notifiee to the value the name stands for.
	virtual void fn_00671820( tNotifiee *notifiee, tString &name );
	// The shared body (0x00401038) is `ret 4`: one argument.
	virtual void fn_00401038( long a );
	// HYPOTHESIS: the argument's type is not known; 0x00496462 passes the object it connects.
	void fn_00671880( void *object );
	// HYPOTHESIS: files a value object under a name in the container at +0x4; the derived
	// classes' registration steps call it once per value (0x004a743a, 0x004a9695).
	void fn_00482c00( tValueBase *aValue, const char *aName );

	fn_00671710_tree m04;	// the value objects by name
	// HYPOTHESIS: the objects the destructor deletes; 0x004cb5bd takes one out of them.
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which calls the folded constructor by its one name
	std::vector<unsigned short> m18;
#else
	std::vector<fn_004d35bf_object *> m18;
#endif
};
typedef char tConnector_size_is_0x28[ sizeof( tConnector ) == 0x28 ? 1 : -1 ];

#endif
