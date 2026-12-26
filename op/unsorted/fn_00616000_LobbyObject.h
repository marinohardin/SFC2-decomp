//	fn_00616000_LobbyObject.h: the DirectPlay lobby interface fn_00616000_DirectPlayHolder holds.

#ifndef fn_00616000_LobbyObject_h
#define fn_00616000_LobbyObject_h

#include <windows.h>

// HYPOTHESIS: a DirectPlay lobby COM interface; slot 5 fits IDirectPlayLobby::EnumAddress
// (callback, address, size, context).
class fn_00616000_LobbyObject
{
public:
	virtual long __stdcall v0();
	virtual long __stdcall v1();
	// HYPOTHESIS: slot 2 fits IUnknown::Release.
	virtual unsigned long __stdcall Release();
	virtual long __stdcall v3();
	virtual long __stdcall v4();
	virtual long __stdcall EnumAddress( int ( __stdcall *pCallback )( const GUID& guid, unsigned long size, const void* pData, void* pContext ), const void* pAddress, unsigned long size, void* pContext );
	virtual long __stdcall v6();
	virtual long __stdcall v7();
	// HYPOTHESIS: slot 8 fits IDirectPlayLobby::GetConnectionSettings (application, data, size).
	virtual long __stdcall GetConnectionSettings( unsigned long appId, void* pData, unsigned long* pSize );
	virtual long __stdcall v9();
	virtual long __stdcall v10();
	virtual long __stdcall v11();
	// HYPOTHESIS: slot 12 fits IDirectPlayLobby::SetConnectionSettings (flags, application, data).
	virtual long __stdcall SetConnectionSettings( unsigned long flags, unsigned long appId, void* pSettings );
	virtual long __stdcall v13();
	// HYPOTHESIS: slot 14 fits IDirectPlayLobby2::CreateCompoundAddress (elements, count, address,
	// size); "CreateCompoundAddres failed".
	virtual long __stdcall CreateCompoundAddress( const void* pElements, unsigned long count, void* pAddress, unsigned long* pSize );
	// HYPOTHESIS: slot 15 fits IDirectPlayLobby3::ConnectEx (flags, interface id, interface, outer).
	virtual long __stdcall ConnectEx( unsigned long flags, const GUID& riid, void** ppInterface, void* pOuter );
	virtual long __stdcall v16();
	virtual long __stdcall v17();
	// HYPOTHESIS: slot 18 fits IDirectPlayLobby2::WaitForConnectionSettings (flags).
	virtual long __stdcall WaitForConnectionSettings( unsigned long flags );
};

#endif // fn_00616000_LobbyObject_h
