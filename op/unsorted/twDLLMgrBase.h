//	twDLLMgrBase.h: twDLLMgrBase, which finds driver DLLs, lists them and makes objects from them.
//	The class name is the executable's RTTI (.?AVtwDLLMgrBase@@).
#ifndef twDLLMgrBase_h
#define twDLLMgrBase_h 1

// Slot order from the vtable 0x007b9284 (five slots, no destructor among them). Size 0xc: the
// constructor (0x006b58a0) stores the vtable pointer and clears two fields.
class twDLLMgrBase
{
public:
	// One DLL found. mInit (0x006b58c0) allocates 0x13c bytes for it and fills it.
	class tDLLInfo
	{
	public:
		tDLLInfo	*field_000;			// the next one; mInit adds at the head
		char		field_004[0x104];	// the path LoadLibraryA gets
		int			field_108;			// the id mCreateInterface looks for: the count when it was added
		int			field_10c;			// uses of the loaded library; FreeLibrary at 0
		void		*field_110;			// the library's HMODULE
		void		*field_114;			// mEnumerate's copy of the data the DLL's function gives
		int			field_118;
		int			field_11c[8];
	};

	twDLLMgrBase();
	// Inline in the original: 0x006a65b0, the destructor of the global at 0x00c7c190, stores this
	// vtable and calls 0x006b5ca0 directly.
	~twDLLMgrBase() { mDone(); }

	// HYPOTHESIS: a folder, a folder below it and a file pattern; 0x006a65d0 passes 0 or a
	// folder, "dmp3dDLL_Release" and a pattern of DLL names.
	virtual unsigned char mInit( const char *path, const char *subPath, const char *pattern );    // slot 0, 0x006b58c0
	virtual void mDone();    // slot 1, 0x006b5ca0
	// Calls the callback for each DLL whose version function gives at least the version; the
	// callback stops it by returning 0.
	virtual unsigned char mEnumerate( const char *infoFunction, unsigned char (*callback)( tDLLInfo *, void * ), void *data, const char *versionFunction, int version );    // slot 2, 0x006b5d30
	virtual void *mCreateInterface( const char *createFunction, int id );    // slot 3, 0x006b5ee0
	virtual void mFreeInterface( tDLLInfo *info );    // slot 4, 0x006b5fa0

	tDLLInfo	*field_4;	// the first DLL
	int			field_8;	// how many
};

typedef char twDLLMgrBase_tDLLInfo_size_is_0x13c[ sizeof( twDLLMgrBase::tDLLInfo ) == 0x13c ? 1 : -1 ];
typedef char twDLLMgrBase_size_is_0xc[ sizeof( twDLLMgrBase ) == 0xc ? 1 : -1 ];

#endif // twDLLMgrBase_h
