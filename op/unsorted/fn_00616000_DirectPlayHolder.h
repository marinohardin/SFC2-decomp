//	fn_00616000_DirectPlayHolder.h: the class that holds the DirectPlay object (0x006160a0 and on).

#ifndef fn_00616000_DirectPlayHolder_h
#define fn_00616000_DirectPlayHolder_h

#include <windows.h>
#include <list>
#include <map>
#include <vector>

#include "unsorted/tNetControl.h"

class fn_00613f80_Target;
class fn_00616000_DirectPlayObject;
class fn_00616000_LobbyObject;
struct fn_006166c0_Name;
struct fn_00616470_Message;
struct fn_00616d30_Data;
struct fn_00616ee0_Caps;
struct fn_00617fb0_Player;

class fn_00616000_DirectPlayHolder
{
public:
	// HYPOTHESIS: the class is virtual: 0x00617eb0 calls slot 38 and 0x00617fb0 slot 16. The other
	// slots only hold the places.
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual bool v16();	// HYPOTHESIS: 0x00617fb0 answers a repeated player only when it is true
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	// HYPOTHESIS: fills two counts, the second in bytes, and returns zero on success, as
	// IDirectPlay4::GetMessageQueue does for the messages still to be sent.
	virtual long v38( unsigned long* pMessages, unsigned long* pBytes );

	// HYPOTHESIS: lists the connections an application can use and hands out the map of them.
	// The third argument is never read (ret 0xc); its type is unknown.
	long fn_00614520( const GUID* pApplication, std::map< long, long >** ppProviders, int unused );
	void fn_00614990();
	long fn_006160a0( int a, int b );
	long fn_00616150( int a );
	long fn_006161f0( int to, int from, const void* pData, unsigned long size, int flags, long type );
	long fn_00616330( int from, int to, int flags, const void* pData, unsigned long size, int priority, int timeout, void* pContext, unsigned long* pMsgID );
	// HYPOTHESIS: the fifth argument is never read (ret 0x14); its type is unknown.
	long fn_00616470( long* pA, long* pB, void* pData, unsigned long* pSize, int unused );
	long fn_00616540( fn_00613f80_Target* pTarget );
	long fn_00616620( void* pDesc );
	// HYPOTHESIS: a member that leaves this unread; the arguments' class is a guess from the
	// shared name getter 0x0060f6d0.
	fn_006166c0_Name fn_006166c0( c_004329af_entry* pShort, c_004329af_entry* pLong );
	std::vector< c_004329af_entry >* fn_00616700();
	void fn_006169a0();
	void fn_006169e0();
	void fn_00616aa0();
	void fn_00616ac0();
	void fn_00616b70();
	// HYPOTHESIS: returns the lobby's connection settings in a buffer the caller frees.
	long fn_00616b90( unsigned long appId, void** ppSettings );
	long fn_00616c20( unsigned long appId, void* pSettings );
	// HYPOTHESIS: a true argument waits for settings; false cancels the wait (DPLWAIT_CANCEL).
	long fn_00616c50( bool wait );
	long fn_00616c80( unsigned long flags );
	long fn_00616d30( int player, fn_00616d30_Data* pData );
	long fn_00616e30( int player, fn_00616d30_Data* pData );
	// HYPOTHESIS: a true argument asks for the guaranteed caps (DPGETCAPS_GUARANTEED).
	long fn_00616ee0( bool guaranteed, fn_00616ee0_Caps* pCaps );
	unsigned long fn_00616fb0();
	// HYPOTHESIS: takes the provider map; the parameter type is a guess.
	void fn_00616fd0( std::map< long, long >* pProviders );
	void fn_00617eb0();
	void fn_00617fb0( std::vector< fn_00617fb0_Player* >* pPlayers, fn_00617fb0_Player* pPlayer );
	void fn_0061a610();
	void fn_0061a6f0( void* pData );	// HYPOTHESIS: handles a message from the system
	// HYPOTHESIS: handles a message from another player.
	void fn_0061b050( void* pData, long from, long to, unsigned long size );
	char fPad[0x14];
	long f18;
	char fPad1C[0x24];
	long field_40;	// HYPOTHESIS: cleared by 0x00614990 when it releases the object
	fn_00616000_DirectPlayObject* fDirectPlayObject;
	fn_00616000_LobbyObject* fLobby;
	// HYPOTHESIS: the modem addresses EnumAddress fills.
	std::vector< c_004329af_entry > fAddresses;
	// HYPOTHESIS: the insert at 0x006135a0 is map<long, long>'s (an SDK match); the values are
	// read as pointers.
	std::map< long, long > fProviders;
	char fPad70[0x38];
	unsigned long fA8;	// HYPOTHESIS: the size of the buffer at +0xac
	void* fAC;	// HYPOTHESIS: the buffer 0x0061a610 receives messages into
	// HYPOTHESIS: a std::list of received messages (head at +0xb4, size at +0xb8).
	std::list<fn_00616470_Message*> fMessages;
	char fPadBC[0x1c];
	long fD8;	// HYPOTHESIS: the local player's id; 0x00617fb0 sends to it
	char fPadDC[0x5c];
	bool f138;
	char fPad139[0x13];
	long f14c;
	long f150;
	long f154;
	float f158;	// HYPOTHESIS: the bytes sent per second
	HANDLE f15c;	// HYPOTHESIS: signalled when messages are waiting
	HANDLE f160;	// HYPOTHESIS: signalled to end the receiving thread
	HANDLE f164;	// HYPOTHESIS: the receiving thread, 0x0061a550
	CRITICAL_SECTION fMessagesLock;
};

#endif // fn_00616000_DirectPlayHolder_h
