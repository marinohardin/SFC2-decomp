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
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/WONAPI__SocketOp.h"

class fn_006e19b0_object;

// HYPOTHESIS: the 0x14 bytes the constructor 0x005d7616 copies to +0xf4 in one block move; the
// other constructor (0x005d77d2) builds the member with 0x006cf290, so it is that class.
typedef fn_006cf290_object fn_005d7616_param;

// HYPOTHESIS: what +0x21ec and +0x21f0 point at: the destructor 0x005d7d3e deletes each
// through slot 0 and first calls slot 5 of the one at +0x21ec. The classes are not recovered, nor
// whether they are one.
class fn_005d7d3e_object
{
public:
	virtual ~fn_005d7d3e_object();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
};

// Layout from the constructor 0x005d7616 and the two flags the overrides read; 0x005d428b
// allocates 0x21f4 bytes.
class tWONInterSwitchConnection : public nSwitch::tInterSwitchConnection
{
public:
	// HYPOTHESIS: the parameter is a reference to the 0x14 bytes the constructor copies to +0xf4.
	tWONInterSwitchConnection( const fn_005d7616_param& param_1 );
	tWONInterSwitchConnection( const std::string& param_1 );	// 0x005d77d2

	virtual bool vfunction3();	// 0x005d7ec8
	virtual void vfunction4();	// 0x005d804b
	virtual bool vfunction5();	// 0x005d80ce
	virtual void vfunction6();	// 0x005d80e0
	virtual void vfunction7();	// 0x005d7ed9
	virtual std::string vfunction9();	// 0x005d837b
	virtual void vfunction14( int32u size, const byte* data );	// 0x005d80e1
	// HYPOTHESIS: returns nothing; the argument is not read.
	void fn_005d8d1d( long param_1 );
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tWONInterSwitchConnection* scalar_deleting_destructor( unsigned char flags );

protected:
	virtual ~tWONInterSwitchConnection();	// 0x005d7d3e

	// HYPOTHESIS: returns nothing; the constructor ignores EAX.
	void fn_005d7a18();
	// HYPOTHESIS: the access of the members below, and that they return nothing. 0x005d8476 and
	// 0x005d8afc are the completions of a receive and of a close that 0x005d7a18 makes, 0x005d8a2d
	// its work item.
	void fn_005d7b4e();
	void fn_005d8476( WONAPI::SmartPtr< WONAPI::AsyncOp > op );
	void fn_005d8a2d( int32 context );
	void fn_005d8afc( WONAPI::SmartPtr< WONAPI::AsyncOp > op );
	// HYPOTHESIS: these return nothing. Each sends one message: the answer to a ping, one of the
	// single byte 2, and the connection request.
	void fn_005d870f( fn_006e19b0_object* message );
	void fn_005d887a();
	void fn_005d8940();
	// The text for an error of the connection: the prefix, the number and its description.
	std::string fn_005d8d47( const std::string& prefix, long error );

	bool						field_d0;	// HYPOTHESIS: the type
	std::string					field_d4;
	tDateAndTime				field_e4;
	fn_005d7616_param			field_f4;
	tOptex						field_108;
	// 0x11c is assigned the queue socket through 0x005d91cc; the destructor 0x005d7d3e releases it,
	// 0x120 to 0x128 and 0x1e4 through 0x0046de63, and 0x21e8 through tRefCount::Release.
	fn_005d91cc_object			field_11c;
	fn_005d91cc_object			field_120;
	fn_005d91cc_object			field_124;
	fn_005d91cc_object			field_128;
	tCallback< int32 >*			field_12c;	// 0x005d7a18 makes it, over 0x005d8a2d
	tInterlockedScalar< bool >	field_130;
	tInterlockedScalar< bool >	field_150;
	tInterlockedScalar< bool >	field_170;
	tInterlockedScalar< bool >	field_190;
	tOptex						field_1b0;
	tInterlockedScalar< bool >	field_1c4;
	fn_005d91cc_object			field_1e4;
	char						field_1e8[ 0x2000 ];	// the constructor leaves it unset
	tSmartPtr< tRefCount >		field_21e8;	// HYPOTHESIS: the pointed-at class
	fn_005d7d3e_object*			field_21ec;
	fn_005d7d3e_object*			field_21f0;
};

typedef char tWONInterSwitchConnection_size_is_0x21f4[ sizeof( tWONInterSwitchConnection ) == 0x21f4 ? 1 : -1 ];

#endif
