//	fn_006032e7_object.h: the owner of 0x006032e7, whose unit is unsorted/fn_00603000.cpp.

#if !defined( fn_006032e7_object_h )
#define fn_006032e7_object_h

#include <string>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005430ad_owner.h"

class fn_0042a480_object;
class fn_006037fc_list;

// HYPOTHESIS: an object holding an optex at +0xb8 and a vector of owned pointers at +0x150;
// the owning class is not recovered.
class fn_006032e7_object
{
public:
	void fn_006032e7();
	void fn_005ff7ac();
	void** fn_006033e7( const db::tID& id );
	void** fn_00603486( const std::string& name );
	void fn_00603713( fn_0042a480_object* character );
	void fn_00603978( void* record );
	void fn_0060378d( int* message );
	int fn_006037fc( int* record );
	void fn_00603873( const std::string& name, int a, int b );
	void fn_00603575( int* record );
	void fn_00603a08( int index, int value );
	void fn_00603c9a( int a, int b, int c );

	int8u	field_00[0xb8];
	tOptex	field_b8;
	int8u	field_e4[0x13c - 0xb8 - sizeof( tOptex )];
	fn_006037fc_list*	field_13c;
	int8u	field_140[0x150 - 0x140];
	int32u	field_150;
	void**	field_154;
	void**	field_158;
	int8u	field_15c[0x178 - 0x15c];
	fn_0042c709_wrapper	field_178;
};

#endif
