#ifndef TCHATCHANNEL_H
#define TCHATCHANNEL_H

// tChatChannel (name from RTTI). Only what the matched code uses is declared.
// HYPOTHESIS: a streamable object holding two strings (written by 0x005c8e7a); the size is 0x2c,
// the stride of the game's std::for_each over a range of channels (0x005fbb74). StreamOut and
// StreamIn are the names of the SDK's tStreamable virtuals that its vtable slots override.

#include <vector>

#include "Common/DataStore/Streamable.h"

class tChatChannel : public nDataStore::tStreamable
{
public:
	tChatChannel();
#ifdef TCHATCHANNEL_DESTRUCTOR	// MATCH-ONLY: declared, so that the unit makes no implicit copy of 0x0055d636
	virtual ~tChatChannel();
#endif
	// MATCH-ONLY: probably the compiler's implicit copy constructor in the original; it is
	// written out so that it can carry its address (0x0055d699).
	tChatChannel( const tChatChannel& other );
	tChatChannel( const std::string& param_1, const std::string& param_2 );
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );
	// MATCH-ONLY: the compiler's deleting destructor, written out (0x0055d72a).
	tChatChannel* scalar_deleting_destructor( unsigned char flags );

protected:
	std::string m_0c;
	std::string m_1c;
};

// The vector's destructor (0x005bd3db) is written out in unsorted/fn_005BD000.cpp.
template<> std::vector< tChatChannel >::~vector();

#endif
