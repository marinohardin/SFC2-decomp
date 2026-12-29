//	fn_00616000_DirectPlayObject.h: the DirectPlay interface fn_00616000_DirectPlayHolder holds.

#ifndef fn_00616000_DirectPlayObject_h
#define fn_00616000_DirectPlayObject_h

#include <windows.h>

// HYPOTHESIS: a DirectPlay COM interface (this is pushed, methods are __stdcall); slots 7 and 8
// fit IDirectPlay4::DeletePlayerFromGroup and DestroyGroup.
class fn_00616000_DirectPlayObject
{
public:
	virtual long __stdcall v0();
	virtual long __stdcall v1();
	// HYPOTHESIS: slot 2 fits IUnknown::Release.
	virtual unsigned long __stdcall Release();
	// HYPOTHESIS: slot 3 fits IDirectPlay4::AddPlayerToGroup (group, player).
	virtual long __stdcall v3( int a, int b );
	// HYPOTHESIS: slot 4 fits IDirectPlay4::Close.
	virtual long __stdcall Close();
	// HYPOTHESIS: slot 5 fits IDirectPlay4::CreateGroup (group, name, data, size, flags);
	// "CreateGroup failed".
	virtual long __stdcall CreateGroup( unsigned long* pGroup, void* pName, void* pData, unsigned long size, unsigned long flags );
	// HYPOTHESIS: slot 6 fits IDirectPlay4::CreatePlayer (player, name, event, data, size, flags);
	// "CreatePlayer failed".
	virtual long __stdcall CreatePlayer( unsigned long* pPlayer, void* pName, void* hEvent, void* pData, unsigned long size, unsigned long flags );
	virtual long __stdcall v7( int a, int b );
	virtual long __stdcall v8( int a );
	// HYPOTHESIS: slot 9 fits IDirectPlay4::DestroyPlayer (player); "DestroyPlayer failed".
	virtual long __stdcall DestroyPlayer( unsigned long player );
	virtual long __stdcall v10();
	// HYPOTHESIS: slot 11 fits IDirectPlay4::EnumGroups (session, callback, context, flags).
	virtual long __stdcall EnumGroups( GUID* pSession, int ( __stdcall *pCallback )( unsigned long player, unsigned long type, const void* pName, unsigned long flags, void* pContext ), void* pContext, unsigned long flags );
	// HYPOTHESIS: slot 12 fits IDirectPlay4::EnumPlayers (session, callback, context, flags);
	// "mDPEnumPlayers failed".
	virtual long __stdcall EnumPlayers( GUID* pSession, int ( __stdcall *pCallback )( unsigned long player, unsigned long type, const void* pName, unsigned long flags, void* pContext ), void* pContext, unsigned long flags );
	virtual long __stdcall v13();
	// HYPOTHESIS: slot 14 fits IDirectPlay4::GetCaps (caps, flags).
	virtual long __stdcall GetCaps( void* pCaps, unsigned long flags );
	virtual long __stdcall v15();
	virtual long __stdcall v16();
	virtual long __stdcall v17();
	// HYPOTHESIS: slot 18 fits IDirectPlay4::GetPlayerAddress (player, data, size).
	virtual long __stdcall GetPlayerAddress( int player, void* pData, unsigned long* pSize );
	virtual long __stdcall v19();
	// HYPOTHESIS: slot 20 fits IDirectPlay4::GetPlayerData (player, data, size, flags).
	virtual long __stdcall GetPlayerData( int player, void* pData, unsigned long* pSize, unsigned long flags );
	// HYPOTHESIS: slot 21 fits IDirectPlay4::GetPlayerName (player, data, size).
	virtual long __stdcall GetPlayerName( int player, void* pData, unsigned long* pSize );
	// HYPOTHESIS: slot 22 fits IDirectPlay4::GetSessionDesc (data, size); 0x8877001e is DPERR_BUFFERTOOSMALL.
	virtual long __stdcall GetSessionDesc( void* pData, unsigned long* pSize );
	virtual long __stdcall v23();
	// HYPOTHESIS: slot 24 fits IDirectPlay4::Open (session, flags); "Open failed".
	virtual long __stdcall Open( void* pDesc, unsigned long flags );
	// HYPOTHESIS: slot 25 fits IDirectPlay4::Receive (from, to, flags, data, size).
	virtual long __stdcall Receive( long* pFrom, long* pTo, unsigned long flags, void* pData, unsigned long* pSize );
	// HYPOTHESIS: slot 26 fits IDirectPlay4::Send (from, to, flags, data, size); "Send failed".
	virtual long __stdcall Send( int from, int to, int flags, void* pData, unsigned long size );
	virtual long __stdcall v27();
	virtual long __stdcall v28();
	// HYPOTHESIS: slot 29 fits IDirectPlay4::SetPlayerData (player, data, size, flags).
	virtual long __stdcall SetPlayerData( int player, void* pData, unsigned long size, unsigned long flags );
	// HYPOTHESIS: slot 30 fits IDirectPlay4::SetPlayerName (player, name, flags).
	virtual long __stdcall SetPlayerName( int player, void* pName, unsigned long flags );
	// HYPOTHESIS: slot 31 fits IDirectPlay4::SetSessionDesc (data, flags).
	virtual long __stdcall SetSessionDesc( void* pDesc, unsigned long flags );
	virtual long __stdcall v32();
	virtual long __stdcall v33();
	virtual long __stdcall v34();
	// HYPOTHESIS: slot 35 fits IDirectPlay4::EnumConnections (application, callback, context,
	// flags); "EnumConnections failed".
	virtual long __stdcall EnumConnections( const GUID* pApplication, int ( __stdcall *pCallback )( const GUID* pId, void* pConnection, unsigned long size, const void* pName, unsigned long flags, void* pContext ), void* pContext, unsigned long flags );
	virtual long __stdcall v36();
	virtual long __stdcall v37();
	// HYPOTHESIS: slot 38 fits IDirectPlay4::InitializeConnection (connection, flags).
	virtual long __stdcall InitializeConnection( void* pConnection, unsigned long flags );
	virtual long __stdcall v39();
	virtual long __stdcall v40();
	virtual long __stdcall v41();
	virtual long __stdcall v42();
	virtual long __stdcall v43();
	virtual long __stdcall v44();
	virtual long __stdcall v45();
	// HYPOTHESIS: slot 46 fits IDirectPlay4::GetPlayerFlags (player, flags).
	virtual long __stdcall GetPlayerFlags( int player, unsigned long* pFlags );
	virtual long __stdcall v47();
	virtual long __stdcall v48();
	// HYPOTHESIS: slot 49 fits IDirectPlay4::SendEx; "SendEx failed".
	virtual long __stdcall SendEx( int from, int to, int flags, void* pData, unsigned long size, int priority, int timeout, void* pContext, unsigned long* pMsgID );
	// HYPOTHESIS: slot 50 fits IDirectPlay4::GetMessageQueue (from, to, flags, messages, bytes).
	virtual long __stdcall GetMessageQueue( int from, int to, unsigned long flags, unsigned long* pCount, unsigned long* pBytes );
	// HYPOTHESIS: slot 51 fits IDirectPlay4::CancelMessage (message, flags).
	virtual long __stdcall CancelMessage( unsigned long message, unsigned long flags );
};

#endif // fn_00616000_DirectPlayObject_h
