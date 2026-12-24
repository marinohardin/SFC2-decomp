//	fn_005c954a_owner.h: shared by unsorted/fn_005C9000.cpp and unsorted/fn_005CA000.cpp.

#if !defined( fn_005c954a_owner_h )
#define fn_005c954a_owner_h 1

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/nChat__tChannelSeed.h"

// HYPOTHESIS: the owner is unknown; the callee is passed two sizes and a value, the same way for the pair at +0x164 and the pair at +0x16c.
class fn_005c954a_sink
{
public:
	virtual void vfunction0();
	virtual void vfunction1( int a, int b, int c, int d );
};

class fn_005c954a_owner
{
public:
	void fn_005c954a();
	void fn_005c9ea3();
	bool fn_005c9d83();
	std::string fn_005c9e21( const std::vector< std::string > & a1 );
	long fn_005ca0ea();

	// MATCH-ONLY: the vector's push_back is reached through the folded copy claimed at 0x00571a69.
	void AppendSeed( nChat::tChannelSeed * const & seed ) { ( (fn_00571a58_owner &)m_1c ).fn_00571a69( (int)&seed ); }

	// HYPOTHESIS: the seeds of the channels to join, in one list (+0x1c) and by the chat connection
	// that joins them (the map at +0x8). The string at +0x2c decorates their names; +0xcc and the
	// strings at +0xdc are such names. +0xec limits the channels of one connection.
	char	pad00[0x8];
	char	m_8[0x14];
	std::vector< nChat::tChannelSeed * >	m_1c;
	std::string	m_2c;
	char	pad3c[0x7c - 0x3c];
	char	m_7c[0xcc - 0x7c];	// the nChat::tServerInfo of tChatCtlrS
	std::string	m_cc;
	std::vector< std::string >	m_dc;
	int	m_ec;
	char	padf0[0x14c - 0xf0];
	tOptex	m_14c;
	char	pad160[0x4];
	fn_005c954a_sink *	m_164;
	int	m_168;
	fn_005c954a_sink *	m_16c;
	int	m_170;
};

#endif
