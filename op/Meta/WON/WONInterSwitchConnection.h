//	WONInterSwitchConnection.h
//
//	tWONInterSwitchConnection, the pipe between two switches over the lobby service. Name and base
//	from the exe's RTTI, vftable 0x007b4a98.
//
#if !defined( WONInterSwitchConnection_h )
#define WONInterSwitchConnection_h

#include <string>
#include "Common/DateAndTime.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_005d91cc_object.h"

// HYPOTHESIS: the 0x14 bytes the constructor 0x005d7616 copies to +0xf4 in one block move; the
// type's name and members are not recovered.
struct fn_005d7616_param
{
	long	field_00[ 5 ];
};

// Layout from the constructor 0x005d7616 and the two flags the overrides read; 0x005d428b
// allocates 0x21f4 bytes.
class tWONInterSwitchConnection : public nSwitch::tInterSwitchConnection
{
public:
	// HYPOTHESIS: the parameter is a reference to the 0x14 bytes the constructor copies to +0xf4.
	// A second constructor is 0x005d77d2.
	tWONInterSwitchConnection( const fn_005d7616_param& param_1 );

	virtual bool vfunction3();	// 0x005d7ec8
	virtual void vfunction4();	// 0x005d804b
	virtual bool vfunction5();	// 0x005d80ce

protected:
	virtual ~tWONInterSwitchConnection();	// 0x005d7d3e

	// HYPOTHESIS: returns nothing; the constructor ignores EAX.
	void fn_005d7a18();

	bool						field_d0;	// HYPOTHESIS: the type
	std::string					field_d4;
	tDateAndTime				field_e4;
	fn_005d7616_param			field_f4;
	tOptex						field_108;
	// HYPOTHESIS: the constructor's unwind states give 0x11c to 0x128, 0x1e4 and 0x21e8 a
	// destructor each and 0x12c, 0x21ec and 0x21f0 none. 0x11c is assigned the queue socket through
	// 0x005d91cc; that the others are the same counted pointer is a guess.
	fn_005d91cc_object			field_11c;
	fn_005d91cc_object			field_120;
	fn_005d91cc_object			field_124;
	fn_005d91cc_object			field_128;
	long						field_12c;
	tInterlockedScalar< bool >	field_130;
	tInterlockedScalar< bool >	field_150;
	tInterlockedScalar< bool >	field_170;
	tInterlockedScalar< bool >	field_190;
	tOptex						field_1b0;
	tInterlockedScalar< bool >	field_1c4;
	fn_005d91cc_object			field_1e4;
	char						field_1e8[ 0x2000 ];	// the constructor leaves it unset
	fn_005d91cc_object			field_21e8;
	long						field_21ec;
	long						field_21f0;
};

typedef char tWONInterSwitchConnection_size_is_0x21f4[ sizeof( tWONInterSwitchConnection ) == 0x21f4 ? 1 : -1 ];

#endif
