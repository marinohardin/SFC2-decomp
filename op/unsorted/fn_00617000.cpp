// Unit:      unsorted/fn_00617000.cpp
// Functions: 0x00617055 to 0x00617fb0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <dplay.h>
#include <map>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00613f80_Target.h"
#include "unsorted/fn_006141b0_class.h"
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00432c88_Object.h"
#include "unsorted/tNetSessionBase.h"
#include "unsorted/MapObject.h"	// eMapObjectType
#include "unsorted/fn_0060f950_Object.h"
void fn_006123b0( const char* pText );

// HYPOTHESIS: the value kept in the map; 0x00614270 is its destructor.
class fn_00614270_Entry
{
public:
	~fn_00614270_Entry();
};

#include "unsorted/fn_006172c0_owner.h"

// The map type the executable's one copy of erase (0x00612e70) is named for.
typedef std::map< char, eMapObjectType > fn_00612e70_map;

// HYPOTHESIS: the 0xa7 bytes the harness compares match; it stops there, because the funclet
// table has no parent for this function's catch block (0x006170ff), so the tail is unchecked.
// FUNCTION: STARFLEETOP 0x00617080
void fn_006172c0_owner::fn_00617080( std::vector< fn_00617080_Entry* >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldContainer", fn_00619a20_Context() );
		std::vector< fn_00617080_Entry* >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( *it != 0 )
				delete *it;
			it = pEntries->erase( it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// FUNCTION: STARFLEETOP 0x00617140
void fn_006172c0_owner::fn_00617140( std::vector< fn_00613f80_Target* >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldContainer", fn_00619a20_Context() );
		std::vector< fn_00613f80_Target* >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( *it != 0 )
				delete *it;
			it = pEntries->erase( it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// MATCH-ONLY: the casts name the shared erase by its one symbol.
// HYPOTHESIS: all but one register matches: the original passes erase's result through eax, the
// rebuilt code through ecx.
// FUNCTION: STARFLEETOP 0x00617210
void fn_006172c0_owner::fn_00617210( std::map< long, fn_006141b0_class* >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldMap", fn_00619a20_Context() );
		std::map< long, fn_006141b0_class* >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( ( *it ).second != 0 )
				delete ( *it ).second;
			(fn_00612e70_map::iterator&)it = ( (fn_00612e70_map*)pEntries )->erase( (fn_00612e70_map::iterator&)it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// MATCH-ONLY: the casts name the shared erase by its one symbol.
// FUNCTION: STARFLEETOP 0x006172c0
void fn_006172c0_owner::fn_006172c0( std::map< long, long >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldMap", fn_00619a20_Context() );
		std::map< long, long >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( ( *it ).second != 0 )
				delete (fn_00614270_Entry*)( *it ).second;
			(fn_00612e70_map::iterator&)it = ( (fn_00612e70_map*)pEntries )->erase( (fn_00612e70_map::iterator&)it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The compiler's own dplay.h is older than these four results; the executable gives the values.
#if !defined( DPERR_CONNECTIONLOST )
#define DPERR_CONNECTIONLOST	MAKE_DPHRESULT( 360 )
#define DPERR_UNKNOWNMESSAGE	MAKE_DPHRESULT( 370 )
#define DPERR_CANCELFAILED	MAKE_DPHRESULT( 380 )
#define DPERR_INVALIDPRIORITY	MAKE_DPHRESULT( 390 )
#endif

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global not identified; its destructor is the shared
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00617390
void fn_00617390()
{
	atexit( fn_004bd431 );
}

// The text for a DirectPlay result; empty for a result that is not listed.
// FUNCTION: STARFLEETOP 0x006173a0
fn_0060f640_str fn_006173a0( long hr )
{
	fn_0060f640_str text;
	switch ( hr )
	{
	case DP_OK:
		text.fn_0060f810( "DP_OK:The request completed successfully." );
		break;
	case CLASS_E_NOAGGREGATION:
		text.fn_0060f810( "CLASS_E_NOAGGREGATION:A non-NULL value was passed for the pUnkOuter parameter in DirectPlayCreate, DirectPlayLobbyCreate, or IDirectPlayLobby3::Connect." );
		break;
	case DPERR_ACCESSDENIED:
		text.fn_0060f810( "DPERR_ACCESSDENIED:The session is full, or an incorrect password was supplied." );
		break;
	case DPERR_ACTIVEPLAYERS:
		text.fn_0060f810( "DPERR_ACTIVEPLAYERS:The requested operation cannot be performed because there are existing active players." );
		break;
	case DPERR_ALREADYINITIALIZED:
		text.fn_0060f810( "DPERR_ALREADYINITIALIZED:This object is already initialized." );
		break;
	case DPERR_APPNOTSTARTED:
		text.fn_0060f810( "DPERR_APPNOTSTARTED:The application has not been started yet." );
		break;
	case DPERR_AUTHENTICATIONFAILED:
		text.fn_0060f810( "DPERR_AUTHENTICATIONFAILED:The password or credentials supplied could not be authenticated." );
		break;
	case DPERR_BUFFERTOOLARGE:
		text.fn_0060f810( "DPERR_BUFFERTOOLARGE:The data buffer is too large to store." );
		break;
	case DPERR_BUFFERTOOSMALL:
		text.fn_0060f810( "DPERR_BUFFERTOOSMALL:The supplied buffer is not large enough to contain the requested data." );
		break;
	case DPERR_BUSY:
		text.fn_0060f810( "DPERR_BUSY:A message cannot be sent because the transmission medium is busy." );
		break;
	case DPERR_CANCELFAILED:
		text.fn_0060f810( "DPERR_CANCELFAILED:The message could not be canceled, possibly because it is a group message that has already been to sent to one or more members of the group." );
		break;
	case DPERR_CANNOTCREATESERVER:
		text.fn_0060f810( "DPERR_CANNOTCREATESERVER:The server cannot be created for the new session." );
		break;
	case DPERR_CANTADDPLAYER:
		text.fn_0060f810( "DPERR_CANTADDPLAYER:The player cannot be added to the session." );
		break;
	case DPERR_CANTCREATEGROUP:
		text.fn_0060f810( "DPERR_CANTCREATEGROUP:A new group cannot be created." );
		break;
	case DPERR_CANTCREATEPLAYER:
		text.fn_0060f810( "DPERR_CANTCREATEPLAYER:A new player cannot be created." );
		break;
	case DPERR_CANTCREATEPROCESS:
		text.fn_0060f810( "DPERR_CANTCREATEPROCESS:Cannot start the application." );
		break;
	case DPERR_CANTCREATESESSION:
		text.fn_0060f810( "DPERR_CANTCREATESESSION:A new session cannot be created." );
		break;
	case DPERR_CANTLOADCAPI:
		text.fn_0060f810( "DPERR_CANTLOADCAPI:No credentials were supplied and the CryptoAPI package (CAPI) to use for cryptography services cannot be loaded." );
		break;
	case DPERR_CANTLOADSECURITYPACKAGE:
		text.fn_0060f810( "DPERR_CANTLOADSECURITYPACKAGE:The software security package cannot be loaded." );
		break;
	case DPERR_CANTLOADSSPI:
		text.fn_0060f810( "DPERR_CANTLOADSSPI:No credentials were supplied, and the Security Support Provider Interface (SSPI) that will prompt for credentials cannot be loaded." );
		break;
	case DPERR_CAPSNOTAVAILABLEYET:
		text.fn_0060f810( "DPERR_CAPSNOTAVAILABLEYET:The capabilities of the DirectPlay object have not been determined yet. This error will occur if the DirectPlay object is implemented on a connectivity solution that requires polling to determine available bandwidth and latency." );
		break;
	case DPERR_CONNECTING:
		text.fn_0060f810( "DPERR_CONNECTING:The method is in the process of connecting to the network. The application should keep using the method until it returns DP_OK, indicating successful completion, or until it returns a different error." );
		break;
	case DPERR_CONNECTIONLOST:
		text.fn_0060f810( "DPERR_CONNECTIONLOST:The service provider connection was reset while data was being sent." );
		break;
	case DPERR_ENCRYPTIONFAILED:
		text.fn_0060f810( "DPERR_ENCRYPTIONFAILED:The requested information could not be digitally encrypted. Encryption is used for message privacy. This error is only relevant in a secure session." );
		break;
	case DPERR_ENCRYPTIONNOTSUPPORTED:
		text.fn_0060f810( "DPERR_ENCRYPTIONNOTSUPPORTED:The type of encryption requested in the DPSECURITYDESC structure is not available. This error is only relevant in a secure session." );
		break;
	case DPERR_EXCEPTION:
		text.fn_0060f810( "DPERR_EXCEPTION:An exception occurred when processing the request." );
		break;
	case DPERR_GENERIC:
		text.fn_0060f810( "DPERR_GENERIC:An undefined error condition occurred." );
		break;
	case DPERR_INVALIDFLAGS:
		text.fn_0060f810( "DPERR_INVALIDFLAGS:The flags passed to this method are invalid." );
		break;
	case DPERR_INVALIDGROUP:
		text.fn_0060f810( "DPERR_INVALIDGROUP:The group ID is not recognized as a valid group ID for this game session." );
		break;
	case DPERR_INVALIDINTERFACE:
		text.fn_0060f810( "DPERR_INVALIDINTERFACE:The interface parameter is invalid." );
		break;
	case DPERR_INVALIDOBJECT:
		text.fn_0060f810( "DPERR_INVALIDOBJECT:The DirectPlay object pointer is invalid." );
		break;
	case DPERR_INVALIDPARAMS:
		text.fn_0060f810( "DPERR_INVALIDPARAMS:One or more of the parameters passed to the method are invalid." );
		break;
	case DPERR_INVALIDPASSWORD:
		text.fn_0060f810( "DPERR_INVALIDPASSWORD:An invalid password was supplied when attempting to join a session that requires a password." );
		break;
	case DPERR_INVALIDPLAYER:
		text.fn_0060f810( "DPERR_INVALIDPLAYER:The player ID is not recognized as a valid player ID for this game session." );
		break;
	case DPERR_INVALIDPRIORITY:
		text.fn_0060f810( "DPERR_INVALIDPRIORITY:The specified priority is not within the range of allowed priorities, which is inclusively 0-65535." );
		break;
	case DPERR_LOGONDENIED:
		text.fn_0060f810( "DPERR_LOGONDENIED:The session could not be opened because credentials are required, and either no credentials were supplied, or the credentials were invalid." );
		break;
	case DPERR_NOCAPS:
		text.fn_0060f810( "DPERR_NOCAPS:The communication link that DirectPlay is attempting to use is not capable of this function." );
		break;
	case DPERR_NOCONNECTION:
		text.fn_0060f810( "DPERR_NOCONNECTION:No communication link was established." );
		break;
	case DPERR_NOINTERFACE:
		text.fn_0060f810( "DPERR_NOINTERFACE:The interface is not supported." );
		break;
	case DPERR_NOMESSAGES:
		text.fn_0060f810( "DPERR_NOMESSAGES:There are no messages in the receive queue." );
		break;
	case DPERR_NONAMESERVERFOUND:
		text.fn_0060f810( "DPERR_NONAMESERVERFOUND:No name server (host) could be found or created. A host must exist to create a player." );
		break;
	case DPERR_NONEWPLAYERS:
		text.fn_0060f810( "DPERR_NONEWPLAYERS:The session is not accepting any new players." );
		break;
	case DPERR_NOPLAYERS:
		text.fn_0060f810( "DPERR_NOPLAYERS:There are no active players in the session." );
		break;
	case DPERR_NOSESSIONS:
		text.fn_0060f810( "DPERR_NOSESSIONS:There are no existing sessions for this game." );
		break;
	case DPERR_NOTLOBBIED:
		text.fn_0060f810( "DPERR_NOTLOBBIED:Returned by the IDirectPlayLobby3::Connect method if the application was not started by using the IDirectPlayLobby3::RunApplication method, or if there is no DPLCONNECTION structure currently initialized for this DirectPlayLobby object." );
		break;
	case DPERR_NOTLOGGEDIN:
		text.fn_0060f810( "DPERR_NOTLOGGEDIN:An action cannot be performed because a player or client application is not logged in. Returned by the IDirectPlay4::Send method when the client application tries to send a secure message without being logged in." );
		break;
	case DPERR_OUTOFMEMORY:
		text.fn_0060f810( "DPERR_OUTOFMEMORY:There is insufficient memory to perform the requested operation." );
		break;
	case DPERR_PENDING:
		text.fn_0060f810( "DPERR_PENDING:Not an error, this return indicates that an asynchronous send has reached the point where it is successfully queued. See SendEx for more information." );
		break;
	case DPERR_PLAYERLOST:
		text.fn_0060f810( "DPERR_PLAYERLOST:A player has lost the connection to the session." );
		break;
	case DPERR_SENDTOOBIG:
		text.fn_0060f810( "DPERR_SENDTOOBIG:The message being sent by the IDirectPlay4::Send method is too large." );
		break;
	case DPERR_SESSIONLOST:
		text.fn_0060f810( "DPERR_SESSIONLOST:The connection to the session has been lost." );
		break;
	case DPERR_SIGNFAILED:
		text.fn_0060f810( "DPERR_SIGNFAILED:The requested information could not be digitally signed. Digital signatures are used to establish the authenticity of messages." );
		break;
	case DPERR_TIMEOUT:
		text.fn_0060f810( "DPERR_TIMEOUT:The operation could not be completed in the specified time." );
		break;
	case DPERR_UNAVAILABLE:
		text.fn_0060f810( "DPERR_UNAVAILABLE:The requested function is not available at this time." );
		break;
	case DPERR_UNINITIALIZED:
		text.fn_0060f810( "DPERR_UNINITIALIZED:The requested object has not been initialized." );
		break;
	case DPERR_UNKNOWNAPPLICATION:
		text.fn_0060f810( "DPERR_UNKNOWNAPPLICATION:An unknown application was specified." );
		break;
	case DPERR_UNKNOWNMESSAGE:
		text.fn_0060f810( "DPERR_UNKNOWNMESSAGE:The message ID isn't valid. Returned from IDirectPlay4::CancelMessage if the ID of the message to be cancelled is invalid." );
		break;
	case DPERR_UNSUPPORTED:
		text.fn_0060f810( "DPERR_UNSUPPORTED:The function or feature is not available in this implementation or on this service provider. Returned from IDirectPlay4::GetGroupConnectionSettings and IDirectPlay4::SetGroupConnectionSettings if they are called from a session that is not a lobby session. Returned from IDirectPlay4::SendEx if the priority or timeout is set, and these are not supported by the service provider and DirectPlay protocol is not on. Returned from IDirectPlay4::GetMessageQueue if you check the send queue and this is not supported by the service provider and DirectPlay protocol is not on." );
		break;
	case DPERR_USERCANCEL:
		text.fn_0060f810( "DPERR_USERCANCEL:Can be returned in two ways. 1) The user canceled the connection process during a call to the IDirectPlay4::Open method. 2) The user clicked Cancel in one of the DirectPlay service provider dialog boxes during a call to IDirectPlay4::EnumSessions." );
		break;
	}
	return text;
}

// HYPOTHESIS: the owner is not known. 0x00617cd0 fills four longs of its first argument's
// record (+0x40 to +0x4c) from a byte buffer through 0x00617d50, which does not use this.
// Its size and the fields 0x00617bc0 reads fit DirectPlay's DPSESSIONDESC2.
struct fn_00617cd0_Record
{
	long f0;
	unsigned long f4;	// HYPOTHESIS: the session's flags
	GUID f8;	// HYPOTHESIS: the session's id
	GUID f18;
	unsigned long f28;	// HYPOTHESIS: the most players
	unsigned long f2c;	// HYPOTHESIS: the current players
	const char* f30;	// HYPOTHESIS: the session's name
	const char* f34;
	long f38;
	long f3c;
	long f40;
	long f44;
	long f48;
	long f4c;
};

// HYPOTHESIS: 0x00617bc0 does not use this either; it is taken to be a member because it sits beside
// the two that are.
class fn_00617cd0_owner
{
public:

	void fn_00617bc0( const fn_00617cd0_Record* pRecord, tNetSessionBase** ppObject );
	long fn_00617cd0( fn_00617cd0_Record* pRecord, const char* pData, int size );
	void fn_00617d50( long* pValue, int* pLeft, const void* pData );
};

// The values fit DirectPlay's results (0x88770000 + n), turned into other codes.
// A code that is not listed leaves result unset, as the original does: the compiler keeps result
// in the argument's stack slot, so such a code comes back unchanged only by that accident.
// With a default that returns hr, the table lookups use another register.
// FUNCTION: STARFLEETOP 0x00617960
long fn_0060f950_Object::fn_00617960( long hr )
{
	long result;
	switch ( hr )
	{
	case 0:
		result = 0;
		break;
	case 0x887700dc:
		result = 0x46b;
		break;
	case 0x8877014a:
		result = 0x46e;
		break;
	case 0x8877000a:
		result = 0x46f;
		break;
	case 0x88770154:
		result = 0x470;
		break;
	case 0x8877001e:
		result = 0x401;
		break;
	case 0x88770028:
	case 0x8877003c:
	case 0x88770096:
		result = 0x1b;
		break;
	case 0x887700f0:
		result = 0x4da;
		break;
	case 0x80070057:
	case 0x88770078:
	case 0x88770186:
		result = 0x16;
		break;
	case 0x88770082:
	case 0x887700fa:
		result = 2;
		break;
	case 0x8877010e:
		result = 0x834;
		break;
	case 0x887700e6:
		result = 0x834;
		break;
	case 0x80004001:
		result = 1;
		break;
	case 0x88770005:
		result = 6;
		break;
	case 0x8877015e:
		result = 0x14b9;
		break;
	case 0x88770168:
	case 0x88770816:
		result = 0x1451;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00617bc0
void fn_00617cd0_owner::fn_00617bc0( const fn_00617cd0_Record* pRecord, tNetSessionBase** ppObject )
{
	unsigned long flags = pRecord->f4;
	long data[4];
	data[0] = pRecord->f40;
	data[1] = pRecord->f44;
	data[2] = pRecord->f48;
	data[3] = pRecord->f4c;
	if ( flags & 0x20 )
		flags = 0x1000;
	*ppObject = new tNetSessionBase( pRecord->f30, fn_00432c88_Object( pRecord->f8 ).m_0, flags,
		pRecord->f28, pRecord->f2c, data, sizeof( data ) );
}

// FUNCTION: STARFLEETOP 0x00617cd0
long fn_00617cd0_owner::fn_00617cd0( fn_00617cd0_Record* pRecord, const char* pData, int size )
{
	if ( size > 0x10 )
		return 0x401;
	int left = size;
	if ( pData != 0 )
	{
		const long* pValues = (const long*)pData;
		fn_00617d50( &pRecord->f40, &left, pValues++ );
		fn_00617d50( &pRecord->f44, &left, pValues++ );
		fn_00617d50( &pRecord->f48, &left, pValues++ );
		fn_00617d50( &pRecord->f4c, &left, pValues++ );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00617d50
void fn_00617cd0_owner::fn_00617d50( long* pValue, int* pLeft, const void* pData )
{
	*pValue = 0;
	if ( pData != 0 )
	{
		if ( *pLeft >= 4 )
		{
			*pValue = *(const long*)pData;
			*pLeft -= 4;
		}
		else if ( *pLeft > 0 )
		{
			memcpy( pValue, pData, *pLeft );
			*pLeft = 0;
		}
	}
}

#include "unsorted/fn_00617da0_owner.h"



































// The number of the key's entry, or the lowest one from 1 that no entry has.
// FUNCTION: STARFLEETOP 0x00617da0
long fn_00617da0_owner::fn_00617da0( unsigned long key ) const
{
	long number = 0;
	fn_00617da0_map::const_iterator it = f80.find( key );
	if ( it != f80.end() )
	{
		long found = ( *it ).second->f20;
		if ( found != 0 )
			return found;
	}
	bool used = true;
	while ( used )
	{
		used = false;
		++number;
		for ( it = f80.begin(); it != f80.end(); ++it )
		{
			if ( ( *it ).second->f20 == number )
			{
				used = true;
				break;
			}
		}
	}
	return number;
}

#include "unsorted/fn_00617e60_owner.h"


















// FUNCTION: STARFLEETOP 0x00617e60
void fn_00617e60_owner::fn_00617e60( const void* pData, unsigned long size )
{
	fn_00617e60_Block* pBlock = (fn_00617e60_Block*)malloc( size + sizeof( fn_00617e60_Block ) );
	pBlock->f0 = fD8;
	pBlock->f4 = fD8;
	pBlock->fSize = size;
	memcpy( pBlock->fData, pData, size );
	fn_006184f0( pBlock );
}

// Once a second: the rate from the bytes sent since the last time, less those still queued.
// FUNCTION: STARFLEETOP 0x00617eb0
void fn_00616000_DirectPlayHolder::fn_00617eb0()
{
	unsigned long now = g_00c3b62c->fn_00614330();
	if ( (unsigned long)f154 + 1000 < now )
	{
		float sent = 0.0f;
		unsigned long messages = 0;
		unsigned long bytes = 0;
		if ( v38( &messages, &bytes ) == 0 )
		{
			if ( (unsigned long)f14c < bytes )
				sent = 0.0f;
			else
				sent = (unsigned long)f14c - bytes;
		}
		f158 = ( (unsigned long)f150 + sent ) / ( ( now - f154 ) * 0.001f );
		f14c = (unsigned long)f14c - sent;
		f150 = 0;
		f154 = g_00c3b62c->fn_00614330();
	}
}

// HYPOTHESIS: a player; the list 0x00617fb0 adds it to is kept in the order of +0x1c.
struct fn_00617fb0_Player
{
	char fPad[0x1c];
	unsigned long f1c;
	char fPad20[0x18];
	long f38;
};

// MATCH-ONLY: the vector's members by the names the executable's one copy of each is known under.
class tCoopThread;
typedef std::vector< tCoopThread* > fn_00617fb0_vector;

// FUNCTION: STARFLEETOP 0x00617fb0
void fn_00616000_DirectPlayHolder::fn_00617fb0( std::vector< fn_00617fb0_Player* >* pPlayers, fn_00617fb0_Player* pPlayer )
{
	std::vector< fn_00617fb0_Player* >::iterator it = pPlayers->begin();
	int count = pPlayers->size();
	for ( int i = 0; i < count; ++it, ++i )
	{
		fn_00617fb0_Player* pOther = *it;
		if ( pOther->f1c >= pPlayer->f1c )
		{
			if ( pOther->f1c == pPlayer->f1c )
			{
				fn_006123b0( "Error: player should not have same id" );
				if ( v16() )
				{
					long data[2];
					data[0] = pPlayer->f38;
					data[1] = ( (fn_00617da0_owner*)this )->fn_00617da0( 0 );
					fn_006161f0( 0, fD8, data, sizeof( data ), 1, 4 );
				}
				return;
			}
			break;
		}
	}
	( (fn_00617fb0_vector*)pPlayers )->insert( (fn_00617fb0_vector::iterator)it, (tCoopThread* const&)pPlayer );
}
