//	fn_005d6967_object.h: a finished operation with two texts, shared by fn_005D6000.cpp and
//	fn_006E5000.cpp.
// Evidence:  calls (original names and file unknown)

#if !defined( fn_005d6967_object_h )
#define fn_005d6967_object_h

#include <string>
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005d913f_object.h"
#include "unsorted/tObject_006e3240.h"

class fn_006e5350_object;

// HYPOTHESIS: the counted pointer to a data block that 0x006e5790 returns; 0x005d6872 reads the
// block's text and releases it. The class's name is not known; 0x006e3570 returns the same pointer
// under the name tRef_006e15b0, which this one holds.
class fn_006e5790_result
{
public:
	fn_006e5790_result() {}
	// MATCH-ONLY: takes the buffer, so that 0x006e3570 builds its result in place.
	fn_006e5790_result( tObject_006e3240& buffer ) : m_00( buffer.FUN_006e3570() ) {}
	const char* data() const { return m_00.get() ? (const char*)( (fn_0046de63_object*)m_00.get() )->m08 : 0; }

	tRef_006e15b0 m_00;
};

// HYPOTHESIS: a finished operation: its status, and whether it carries each of the two texts its
// two calls of 0x006e5790 return. For each text it keeps the status of its download, a second
// result and the name of the file it is stored in.
class fn_005d6967_object
{
public:
	void fn_006e5350( fn_006e5350_object* download, int index );
	fn_006e5790_result fn_006e5790( int flag );
	fn_006e5790_result fn_005d6967();
	fn_006e5790_result fn_005d6980();

	char m_00[0x30];
	long m_30;
	char m_34[0x5c];
	bool m_90;
	bool m_91;
	long m_94[2];
	long m_9c[2];
	std::string m_a4[2];
};

#endif
