//	twView3DMgrDLL.h: tView3DMgr, the part that lists and creates the 3D views, and twView3DMgrDLL,
//	which takes them from DLLs.
//	Evidence:  RTTI (twView3DMgrDLL: tView3DMgr: tPart), vftable 0x0079925c; names and signatures of
//	slots 6 to 8 are the SDK library's symbols (?mFreeView3D@twView3DMgrDLL@@UAEPAVtView3D@@PAUtView3DInfo@@@Z
//	at 0x006a6740); original file unknown.

#ifndef twView3DMgrDLL_h
#define twView3DMgrDLL_h 1

#include "Tiger/tpart.h"

class tView3D;

// HYPOTHESIS: the size; 0x006a6740 reads the last member declared here.
struct tView3DInfo
{
	char field_0000[0x104];
	int field_0104;    // the DLL's number, which mCreateView3D passes to twDLLMgrBase's slot 3
	tView3D *field_0108;    // the view mCreateView3D made; mFreeView3D closes and clears it
	void *field_010c;    // the DLL's record, which mFreeView3D passes to twDLLMgrBase's slot 4
};

typedef char tView3DInfo_field_0108_is_0x108[ (int)&((tView3DInfo *)0)->field_0108 == 0x108 ? 1 : -1 ];
typedef char tView3DInfo_field_010c_is_0x10c[ (int)&((tView3DInfo *)0)->field_010c == 0x10c ? 1 : -1 ];

// tPart's virtuals fill slots 0 to 5.
class tView3DMgr : public tPart
{
public:
	virtual unsigned char mEnumerate( unsigned char (*param_1)( tView3DInfo *, void * ), void *param_2 ) = 0;
	virtual tView3D *mCreateView3D( tView3DInfo *param_1 ) = 0;
	virtual tView3D *mFreeView3D( tView3DInfo *param_1 ) = 0;
};

// The class uses no member of its own: the DLL manager is the global at 0x00c7c190.
class twView3DMgrDLL : public tView3DMgr
{
public:
	twView3DMgrDLL();    // 0x00435af6
	virtual iTruth mIsValid( void );    // slot 1, 0x004350bb
	virtual iTruth mIsReady( void );    // slot 2, 0x004350bb
	virtual void mActivate( void );    // slot 4, 0x006a65d0
	virtual void mDeactivate( void );    // slot 5, 0x006a6680
	virtual unsigned char mEnumerate( unsigned char (*param_1)( tView3DInfo *, void * ), void *param_2 );    // slot 6, 0x006a6690
	virtual tView3D *mCreateView3D( tView3DInfo *param_1 );    // slot 7, 0x006a6710
	virtual tView3D *mFreeView3D( tView3DInfo *param_1 );    // slot 8, 0x006a6740, returns 0
};

// HYPOTHESIS: the size is tPart's.
typedef char twView3DMgrDLL_size_is_0xc[ sizeof( twView3DMgrDLL ) == 0xc ? 1 : -1 ];

#endif // twView3DMgrDLL_h
