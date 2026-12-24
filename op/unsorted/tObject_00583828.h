//	tObject_00583828.h: a pointer behind a tOptex; its name is not known.

#if !defined( tObject_00583828_h )
#define tObject_00583828_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a 0x18-byte member that takes ownership of a new object; both members at +0x85a4
// and +0x85bc are built by the constructor at 0x00583828.
class tObject_00583828
{
	public:
		tObject_00583828( void* object );
		~tObject_00583828();
		void Delete();

	private:
		void *fpPointer;
		tOptex fPointerOptex;
};

#endif
