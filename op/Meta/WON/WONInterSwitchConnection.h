//	WONInterSwitchConnection.h
//
//	tWONInterSwitchConnection, the pipe between two switches over the lobby service. Name and base
//	from the exe's RTTI, vftable 0x007b4a98.
//
#if !defined( WONInterSwitchConnection_h )
#define WONInterSwitchConnection_h

#include <string>
#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"

// Layout from the constructor 0x005d7616 and the two flags the overrides read; 0x005d428b
// allocates 0x21f4 bytes.
class tWONInterSwitchConnection : public nSwitch::tInterSwitchConnection
{
public:
	// HYPOTHESIS: the parameter points at the 0x14 bytes the constructor copies to +0xf4. A
	// second constructor is 0x005d77d2.
	tWONInterSwitchConnection( const void* param_1 );

	virtual bool vfunction3();	// 0x005d7ec8
	virtual void vfunction4();	// 0x005d804b
	virtual bool vfunction5();	// 0x005d80ce

protected:
	virtual ~tWONInterSwitchConnection();	// 0x005d7d3e

	bool						field_d0;	// HYPOTHESIS: the type
	std::string					field_d4;
	char						field_e4[ 0x10 ];	// a tDateAndTime by its constructor (0x006f87d0)
	char						field_f4[ 0x14 ];
	tOptex						field_108;
	void*						field_11c;	// HYPOTHESIS: a pointer to the queue socket the constructor makes
	char						field_120[ 0x10 ];
	// HYPOTHESIS: two interlocked scalars of 0x20 bytes; their types are not recovered.
	char						field_130[ 0x40 ];
	tInterlockedScalar< bool >	field_170;
	tInterlockedScalar< bool >	field_190;
	tOptex						field_1b0;
	tInterlockedScalar< bool >	field_1c4;
	char						field_1e4[ 0x21f4 - 0x1e4 ];
};

typedef char tWONInterSwitchConnection_size_is_0x21f4[ sizeof( tWONInterSwitchConnection ) == 0x21f4 ? 1 : -1 ];

#endif
