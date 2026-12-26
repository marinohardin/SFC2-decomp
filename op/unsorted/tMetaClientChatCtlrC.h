#ifndef TMETACLIENTCHATCTLRC_H
#define TMETACLIENTCHATCTLRC_H

#include <map>
#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"
#include "unsorted/nChat__tServerInfo.h"
#include "unsorted/tChatChannel.h"

class tMetaClientChatPanel;

// HYPOTHESIS: the objects tMetaClientChatCtlrC owns at +0x180 to +0x18c; its destructor only shows
// a virtual destructor in slot 0. They may be of four classes.
class fn_005f8375_member
{
public:
	virtual ~fn_005f8375_member();
};

// tMetaClientChatCtlrC (name from RTTI). Its vtable 0x007b5884 holds the scalar deleting destructor
// 0x005f834a in slot 0; 0x190 bytes is the operator new argument in 0x005fc090.
// HYPOTHESIS: the member types are those of the destructors 0x005f8375 calls.
class tMetaClientChatCtlrC
{
public:
	// HYPOTHESIS: 0x005f8066; 0x005fc090 passes the panel and a string of the client's character.
	tMetaClientChatCtlrC( tMetaClientChatPanel* panel, const std::string& name );
	virtual ~tMetaClientChatCtlrC();
	// HYPOTHESIS: the parameters follow the panel's calls: 0x005fc4d3 passes the text typed, 0x005fc618 1 or 0.
	void fn_005f9569( const std::string& text );
	void fn_005fa649( bool value );
	// HYPOTHESIS: 0x005f7113 calls these on the panel's controller with the chat channels' answer:
	// the last takes the answer's string, the one before it a flag and a name.
	void fn_005f969a();
	void fn_005f9767();
	void fn_005f97b2();
	void fn_005fa1a4( bool value, const std::string& name );
	void fn_005fa5a8( const std::string& name );

protected:
	// +0x04: not recovered.
	int8u							field_4[0x8 - 0x4];
	nChat::tServerInfo				field_8;
	std::vector< tChatChannel >		field_58;
	std::string						field_68;
	std::string						field_78;
	// +0x88: HYPOTHESIS: the connection that 0x006c2910 and 0x006c27d0 take first.
	void*							field_88;
	// +0x8c: not recovered.
	int8u							field_8c[0xbc - 0x8c];
	std::string						field_bc;
	std::string						field_cc;
	std::string						field_dc;
	std::string						field_ec;
	// +0xfc: not recovered.
	int8u							field_fc[0x100 - 0xfc];
	std::map< std::string, int >	field_100;
	std::map< int, int >			field_114;
	std::map< int, std::string >	field_128;
	std::string						field_13c;
	std::string						field_14c;
	std::string						field_15c;
	tOptex							field_16c;
	fn_005f8375_member*				field_180;
	fn_005f8375_member*				field_184;
	fn_005f8375_member*				field_188;
	fn_005f8375_member*				field_18c;
};

typedef char tMetaClientChatCtlrC_size_is_0x190[ sizeof( tMetaClientChatCtlrC ) == 0x190 ? 1 : -1 ];

#endif
