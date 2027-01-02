#ifndef TMETACLIENTCHATCTLRC_H
#define TMETACLIENTCHATCTLRC_H

#include <iosfwd>
#include <map>
#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"
#include "unsorted/nChat__tServerInfo.h"
#include "unsorted/tChatChannel.h"

class fn_005faabe_owner;
class tBattles;
class tEntityControlShip;
class tMetaClientChatPanel;

// HYPOTHESIS: the chat library's callbacks, with the object they are handed in the last word, as
// tChatCtlrS's at +0x4c. The constructor 0x005f8066 clears and fills it. Four are functions the
// linker folded at 0x005faf34 and two at 0x005faeed. Their parameters are not known, only that no
// two are one function (the constructor stores each address by itself), so the types of the first
// parameters here merely differ.
struct fn_005f8066_callbacks
{
	void	(*m_00)( int, int, int, int, int, fn_005faabe_owner* );
	void	(*m_04)( int, int, int, int, tEntityControlShip* );
	void	(*m_08)( long, int, int, int, tEntityControlShip* );
	void	(*m_0c)( int, int, int, int, int, int, int );
	void	(*m_10)( long, long, int, int, tEntityControlShip* );
	void	(*m_14)( long, int, int, int );
	void	(*m_18)( int, int, int, int );
	void	(*m_1c)( long, long, long, int, tEntityControlShip* );
	void	(*m_20)( std::stringstream*, bool, tBattles* );
	void*	m_24;
	void*	m_28;
	void*	m_2c;
};

// HYPOTHESIS: the objects tMetaClientChatCtlrC owns at +0x180 to +0x18c; its destructor only shows
// a virtual destructor in slot 0. Its constructor (0x005f8066) stores tHeartbeatTimers at +0x180 and
// +0x188, and the callbacks they signal (tMemberCallback, vftable 0x007b5874) at +0x184 and +0x18c.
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
	// 0x005f8066; 0x005fc090 passes the panel and a string of the client's character.
	tMetaClientChatCtlrC( tMetaClientChatPanel* panel, const std::string& name );
	virtual ~tMetaClientChatCtlrC();
	// HYPOTHESIS: the parameters follow the panel's calls: 0x005fc4d3 passes the text typed, 0x005fc618 1 or 0.
	void fn_005f9569( const std::string& text );
	void fn_005fa649( bool value );
	// HYPOTHESIS: 0x005f7113 calls these on the panel's controller with the chat channels' answer:
	// the last takes the answer's string, the one before it a flag and a name.
	void fn_005f969a();
	// Connects to the chat server; 0x005f969a tests the byte it returns.
	bool fn_005f97fd();
	void fn_005f9767();
	void fn_005f97b2();
	void fn_005fa1a4( bool value, const std::string& name );
	void fn_005fa5a8( const std::string& name );
	unsigned long fn_005f90e9( const std::string& name );
	// The constructor calls the first three.
	void fn_005f8558();
	void fn_005f8b14();
	void fn_005f8c0b();
	// HYPOTHESIS: the callback the constructor puts at +0x18c; the one at +0x184 is claimed as
	// fn_005fa6f0_owner::fn_005fa6f0.
	void fn_005fa719( int32u context );
	// HYPOTHESIS: replaces the channel at +0xcc by the one named; no caller is known.
	void fn_005f9602( const std::string& name );
	// Print the channels and the commands to the panel; the last two are the callbacks they hand
	// to each channel and to each of a command's strings.
	void fn_005f9a6d();
	void fn_005f9b09();
	void fn_005f9bdc( const std::string& text );
	void fn_005f9bed( const tChatChannel& channel );
	// HYPOTHESIS: 0x005f9569 passes the first the text typed and two locals it fills, and the
	// other two those locals.
	void fn_005f9d8c( const std::string& text, std::string* message, int* channel );
	void fn_005fa004( const std::string& message, int channel );
	void fn_005fa076( const std::string& message, int channel );
	// Whether the text holds one of a command's strings; the text after it and the command are
	// stored through the last two.
	bool fn_005f9ea5( int command, const std::string& text, std::string* message, int* channel );
	// HYPOTHESIS: the parameter follows 0x005fa076's call.
	void fn_005fa2d7( const std::string& message );
	// HYPOTHESIS: the parameter follows what 0x005fa649 and 0x005fa719 pass.
	void fn_005fa117( const std::string& text );
	// HYPOTHESIS: no caller is known; the string is taken for the name to answer.
	void fn_005fa530( const std::string& name );
	// HYPOTHESIS: the chat library's callback for a nick in use, as 0x005ca48e, whose parameters
	// these are; the second is not read.
	void fn_005fa96e( int chat, int a2, const char* nick );

protected:
	tMetaClientChatPanel*			field_4;
	nChat::tServerInfo				field_8;
	std::vector< tChatChannel >		field_58;
	std::string						field_68;
	std::string						field_78;
	// +0x88: HYPOTHESIS: the connection that 0x006c2910 and 0x006c27d0 take first.
	void*							field_88;
	fn_005f8066_callbacks			field_8c;
	std::string						field_bc;
	std::string						field_cc;
	std::string						field_dc;
	std::string						field_ec;
	bool							field_fc;
	std::map< std::string, int >	field_100;
	std::map< int, int >			field_114;
	std::map< int, std::vector< std::string > >	field_128;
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
