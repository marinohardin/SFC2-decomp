#ifndef fn_006d43f0_object_h
#define fn_006d43f0_object_h 1

#include "unsorted/WONAPI__SocketOp.h"

// HYPOTHESIS: the class of 0x006efb00; only the call is known. It passes on what that returns.
class fn_006efb00_object
{
public:
	bool fn_006efb00( char* begin, unsigned int used, char* current, unsigned int left );
};

// HYPOTHESIS: a shared block of bytes and a position in it; the members' names.
struct fn_006d43f0_block
{
	const void* data() const { return m_08; }
	long size() const { return m_0c; }

	char m_00[ 0x8 ];
	char* m_08;
	int m_0c;
};

class fn_006d43f0_object
{
public:
	char* data() const { return field_08 ? field_08->m_08 : 0; }
	unsigned int used() const { return field_08 ? field_0c : 0; }
	char* current() const { return field_08 ? field_08->m_08 + field_0c : 0; }
	unsigned int left() const { return field_08 ? field_08->m_0c - field_0c : 0; }
	bool fn_006d4340();
	bool fn_006d43f0( fn_006efb00_object* target );
	int fn_006d76e0( fn_006efb00_object* target );

	// HYPOTHESIS: the second slot takes the block apart and says whether it could.
	virtual void fn_vfunction0();
	virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );

	char m_04[ 0x4 ];
	fn_006d43f0_block* field_08;
	unsigned short field_0c;
	char m_0e[ 0x18 - 0xe ];
	bool field_18;
};

#endif	// fn_006d43f0_object_h
