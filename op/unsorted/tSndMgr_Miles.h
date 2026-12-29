//	tSndMgr_Miles.h: tSndMgr_Miles, the sound manager on the Miles Sound System.
// Evidence:  class (RTTI: base tSndMgr_Base, vftable 0x007ab00c; original file unknown)

#ifndef tSndMgr_Miles_h
#define tSndMgr_Miles_h 1

#include <list>

#include "Common/Callback.h"
#include "unsorted/tSndMgr_Base.h"
#include "unsorted/ParseSFCSoundTable.h"
#include "Common/Thread/Thread.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tbasicsoundfilezip.h"
#include "unsorted/mss.h"

// MATCH-ONLY: the list's node allocation is written out in unsorted/fn_00510700.cpp.
template<> std::list< std::pair< long, long > >::_Nodeptr std::list< std::pair< long, long > >::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

class tSndMgr_Miles;

// HYPOTHESIS: the member classes below are named after their destructors until evidence names
// them; sizes come from the member offsets in tSndMgr_Miles.
struct fn_0050bcd4_entry;
class tBasicFileCache;
class fn_0050cc11_type;

class fn_0050bcd4_object
{
public:
	// 0x0050bcc7, called by tSndMgr_Miles's constructor (0x0050ebcf)
	fn_0050bcd4_object();
	~fn_0050bcd4_object();

	// HYPOTHESIS: a new cache file on an entry's blocks, or 0 when the id has no entry or its
	// first block is flagged.
	tBasicFileCache* fn_0050bd71( long param_1 );
	// HYPOTHESIS: removes an id from the set; returns whether it was held (vfunction37).
	char fn_0050bcf6( long param_1 );
	// HYPOTHESIS: the stored size of an id (vfunction36 subtracts it from field_c after a removal).
	long fn_0050bd4a( long param_1 );
	// HYPOTHESIS: a new cache file for an id, on a first block of its own; param_2 is kept in the
	// entry. 0 when the id's old entry is still in use or memory runs out.
	tBasicFileCache* fn_0050bdc4( long param_1, long param_2 );
	// HYPOTHESIS: 0x0050bed3, called by the destructor before it frees the table.
	void fn_0050bed3();

	// HYPOTHESIS: the table of entries by id, its length, and a flag the destructor sets so that
	// entries still in use are removed too.
	fn_0050bcd4_entry** field_0;
	unsigned long field_4;
	char field_8;
	char pad_0009[0x3];
	// HYPOTHESIS: a byte total and an entry count that vfunction37 lowers after a removal.
	// HYPOTHESIS: unsigned (vfunction36 compares it with jbe).
	unsigned long field_c;
	// HYPOTHESIS: unsigned (vfunction33 compares and divides by it unsigned).
	unsigned long field_10;
	// HYPOTHESIS: a dirty flag that vfunction33 sets after reweighting the list below.
	char field_14;
	char pad_0015[0x3];
};

// HYPOTHESIS: one of two 0x28-byte elements of the object below (0x0050d91b indexes them): the
// object it plays, the one to play next with a name in it (0x0050dbd4), and two flags: the end is
// asked for (0x0050d95c sets it), and the last name was handed out.
struct fn_0050d91b_element
{
	// HYPOTHESIS: the file it plays from (0x0050d9b9 sets it to the zip's).
	tBasicFile *field_0;
	fn_0050cc11_type *field_4;
	fn_0050cc11_type *field_8;
	const char *field_c;
	// HYPOTHESIS: a flag and three values that 0x0050d5ec sets when it starts an object.
	char field_10;
	char pad_11[0x3];
	// HYPOTHESIS: the position and size of the wave data, the bytes left to play and the position
	// to read next (0x0050d9b9, 0x0050d7ed).
	long field_14;
	unsigned long field_18;
	unsigned long field_1c;
	long field_20;
	volatile char field_24;	// HYPOTHESIS: volatile, shared with the callback thread
	volatile char field_25;	// HYPOTHESIS: volatile, as field_24
	char pad_26[0x2];
};

class fn_0050cb59_object
{
public:
	// 0x0050cab5, called by tSndMgr_Miles's constructor (0x0050ebcf)
	fn_0050cb59_object();
	~fn_0050cb59_object();

	// HYPOTHESIS: reads a table's rows into field_3b8, one object per block of rows; zero when
	// the table is not well formed.
	char fn_0050ccaa( ParseTabData *param_1 );
	// HYPOTHESIS: reads param_4 rows below row param_3, at column param_5, as links from an object
	// of field_3b8 to another; param_2 is the object the block belongs to.
	char fn_0050cef5( ParseTabData *param_1, fn_0050cc11_type *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 );
	// HYPOTHESIS: reads a table's blocks of links, each below a row that names its object.
	char dc_ReadLinks( ParseTabData *table );
	// HYPOTHESIS: loads the music from a zip and its table; zero when a step failed.
	char dc_LoadMusic( tSndMgr_Miles *soundManager, const char *zipName, const char *tableName );
	// HYPOTHESIS: asks for a music track by number; sets *param_2 when it starts at once.
	void fn_0050d5ec( unsigned short param_1, char *param_2 );
	// HYPOTHESIS: the current track's playback rate, sample format, type flags and ADPCM block size.
	void dc_GetMusicFormat( long *rate, long *type, unsigned long *flags, unsigned long *blockSize );
	// HYPOTHESIS: whether an element has both its values; it asserts the index is 0 or 1.
	long fn_0050d91b( long param_1 );
	// HYPOTHESIS: stops the music; vfunction22 then clears the two fields after it.
	void dc_RequestMusicEnd( char param_1 );
	// HYPOTHESIS: the next name an element plays, or 0 at the end.
	const char *dc_GetNextMusicName( long element );
	// HYPOTHESIS: opens the named music file for an element; zero when it is not a wave file.
	char fn_0050d9b9( const char *param_1, unsigned short param_2 );
	// HYPOTHESIS: a value of the playing music, read by vfunction23.
	long fn_0050d7d8();
	// HYPOTHESIS: fills a buffer with the next music data, sets *param_3 to its length; zero at the end.
	char dc_ReadMusicData( void *buffer, unsigned long size, unsigned long *length, long element );

	// HYPOTHESIS: the layout from the constructor (0x0050cab5) and the members above.
	// HYPOTHESIS: volatile where the original stores a constant with a plain mov, as these are
	// shared with the callback thread.
	volatile short field_0;	// signed: 0x0050d5ec reads it with movsx
	volatile char field_2;
	char field_3;
	volatile char field_4;
	char pad_0005[0x3];
	// HYPOTHESIS: the object playing and the one asked for (0x0050dbd4).
	fn_0050cc11_type *field_8;
	fn_0050cc11_type *field_c;
	fn_0050d91b_element field_10[2];
	tSndZipInfoMgr field_60;
	tBasicFile *field_2b4;
	char field_2b8[0x100];	// HYPOTHESIS: the name 0x0050dbd4 answers
	std::list<int> field_3b8;
	tSndMgr_Miles *field_3c4;
};

typedef char fn_0050cb59_object_size_is_0x3c8[sizeof(fn_0050cb59_object) == 0x3c8 ? 1 : -1];

// The two callbacks tSndMgr_Miles's constructor (0x0050ebcf) builds in place, with their vtables
// (0x007ab0b4, two slots; 0x007ab0a4, three slots); RTTI names both and their base.
class tMilesCallBack : public tCallback<long>
{
public:
	tMilesCallBack() { field_4 = 0; }

	virtual void Callback( long result );

	tSndMgr_Miles *field_4;
};

class tAILServeCallBack : public tCallback<long>
{
public:
	tAILServeCallBack() { field_8 = 0; field_4 = 0; }

	virtual void Callback( long result );
	// HYPOTHESIS: a third slot (+0x08) that reports whether the callback is still running.
	virtual char vfunction3();

	char field_4;
	tSndMgr_Miles *field_8;
};

// HYPOTHESIS: one sample channel of tSndMgr_Miles (stride 0x7c from +0x10); only the Miles
// sample handle at its start is known. HYPOTHESIS: the handle is volatile (the original re-reads
// it after every store and call), as the Miles callbacks touch the channel from their thread.
struct fn_0050eea7_sample
{
	volatile HSAMPLE field_0;
	char pad_4[0x4];
	// HYPOTHESIS: the sound id and the table entry vfunction29 plays.
	// HYPOTHESIS: the id is volatile, as fn_00510470 moves nothing across its reads.
	volatile long field_8;
	long field_c;
	volatile char field_10;	// vfunction30 rereads it after its store
	char pad_11[3];
	// HYPOTHESIS: three Miles locked buffers, freed with AIL_mem_free_lock.
	void *field_14;
	// HYPOTHESIS: the size and file offset of the data in its zip, and the play handle.
	// HYPOTHESIS: the size is volatile, as field_8.
	volatile unsigned long field_18;
	long field_1c;
	// HYPOTHESIS: the two stream buffers Miles plays in turn, and their size (dc_ServiceSample).
	void *field_20[2];
	volatile unsigned long field_28;
	// HYPOTHESIS: volatile, as dc_SetUpSampleFromWaveHeader rereads it after its store.
	volatile unsigned long field_2c;
	// HYPOTHESIS: the data chunk's size twice and its file position (dc_SetUpSampleFromWaveHeader).
	// HYPOTHESIS: signed (vfunction37 tests it with jle) and volatile, shared with the
	// callback thread (vfunction37 reads it only after forming the channel's address).
	volatile long field_30;
	// HYPOTHESIS: the loop length and start, and the playing flag, are volatile: dc_ServiceSample
	// rereads them and stores the flag with a plain mov.
	volatile unsigned long field_34;
	volatile unsigned long field_38;
	volatile char field_3c;
	char pad_3d[0x3];
	tBasicFile *field_40;
	// HYPOTHESIS: volatile, as fn_00510470 reads it only after forming the channel's address.
	volatile char field_44;
	char pad_45[0x3];
	tBasicFile *field_48;
	tBasicFile *field_4c;
	tBasicFile *field_50;
	// HYPOTHESIS: state flags shared with the callback thread, hence volatile.
	volatile char field_54;
	volatile char field_55;
	volatile char field_56;
	volatile char field_57;
	// HYPOTHESIS: a fade length in milliseconds, a counter and its start time (vfunction22).
	// HYPOTHESIS: the length is unsigned (dc_ServiceSample compares and divides by it unsigned).
	volatile unsigned long field_58;
	volatile long field_5c;
	volatile long field_60;
	// HYPOTHESIS: the channel's priority; dc_FindGroupSampleToReplace compares it unsigned and rereads it.
	volatile unsigned long field_64;
	char field_68;
	char pad_69[0x3];
	// HYPOTHESIS: volume (0..127), pan (64 centred) and a start offset.
	long field_6c;
	long field_70;
	// HYPOTHESIS: a playback rate overriding the file's; volatile, as dc_SetUpSampleFromWaveHeader rereads it.
	volatile long field_74;
	char field_78;
	// HYPOTHESIS: set when the channel's data is IMA ADPCM; volatile, as dc_SetUpSampleFromWaveHeader rereads it.
	volatile char field_79;
	char pad_7a[0x2];
};

// HYPOTHESIS: slot layout from the analysis' vtable numbering, which counts from 1
// (vfunction29 is called through +0x70); the others keep their analysis names.
class tSndMgr_Miles : public tSndMgr_Base
{
public:
	tSndMgr_Miles();
	virtual ~tSndMgr_Miles();
	virtual char vfunction2( HWND param_1 );
	virtual void vfunction3();
	virtual void vfunction4();
	// HYPOTHESIS: vfunction5 tests whether a sound id is playing, vfunction6 a general state; both
	// return a byte flag (vfunction4 tests al after each call).
	virtual char vfunction5( long param_1 );
	virtual char vfunction6();
	virtual long vfunction7( long param_1, long param_2 );
	virtual void vfunction8( long param_1 );
	virtual void vfunction9();
	// HYPOTHESIS: second parameter unused (ret 8, never read)
	virtual long vfunction10( long param_1, long param_2 );
	virtual void vfunction11( long param_1 );
	virtual void vfunction12();
	virtual void vfunction13( long param_1 );
	virtual void vfunction14( long param_1, long param_2 );
	virtual long vfunction15( long param_1, long param_2 );
	virtual void vfunction16( long param_1, long param_2, long param_3 );
	virtual void vfunction17( long param_1 );
	virtual long vfunction18();
	virtual void vfunction19( long param_1 );
	virtual long vfunction20();
	virtual void vfunction21( long param_1 );
	virtual void vfunction22( double param_1, char param_2 );
	virtual long vfunction23();
	virtual void vfunction24( long param_1 );
	virtual long vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28( long param_1 );
	// HYPOTHESIS: fourth parameter is a byte flag, fifth a volume-like 0..100 value
	virtual long vfunction29( long param_1, long param_2, char param_3, unsigned long param_4 );
	virtual void vfunction30();
	virtual char vfunction31();
	virtual long vfunction32( long param_1 );
	virtual void vfunction33( long param_1 );
	virtual void vfunction34( long param_1 );
	virtual void vfunction35();
	// HYPOTHESIS: returns whether the total in field_2420 is within its limit.
	virtual char vfunction36();
	virtual void vfunction37( long param_1 );

	// HYPOTHESIS: maps a sound id to its channel index in place; returns whether it found one.
	char dc_FindSampleByHandle( long *handle );
	// HYPOTHESIS: helpers of vfunction29: a volume for a group and an entity id, a pan for a
	// group, a group's channel count, and two channel searches returning -1 when none is free.
	long dc_GetVolumeByDistance( long entity1, long entity2 );
	long fn_0050fa3c( long param_1 );
	unsigned long dc_CountGroupSamples( long group );
	long dc_FindGroupSampleToReplace( unsigned long priority, long group );
	long dc_FindSampleForPriority( long priority, char *replaces );
	// HYPOTHESIS: reads a channel's wave header from its file and sets up the Miles sample.
	char dc_SetUpSampleFromWaveHeader( long sample, long bytesLeft );
	// HYPOTHESIS: refills a streaming channel's next Miles buffer; returns whether it still plays.
	char dc_ServiceSample( long sample );
	// HYPOTHESIS: a member function (ret 4) that vfunction30 calls with a channel's index.
	void fn_00510470( unsigned long param_1 );

	char pad_0004[0x4];
	// HYPOTHESIS: a time, which vfunction30 (0x0051070f) reads and stores. HYPOTHESIS: volatile, as
	// the constructor (0x0050ebcf) moves no later store above this one.
	volatile double field_8;
	// HYPOTHESIS: 32 channels, the most vfunction28 allows; the shutdown clears 0xf80 bytes.
	fn_0050eea7_sample field_10[32];
	// HYPOTHESIS: a second bank of 32 channels, for sounds found in the voice zip.
	fn_0050eea7_sample field_f90[32];
	// HYPOTHESIS: the constructor sets it to -1; its role is not known.
	long field_1f10;
	// HYPOTHESIS: music volume, 0..100 (vfunction21 scales it to Miles' 0..127)
	long field_1f14;
	// HYPOTHESIS: master volume, 0..100 (vfunction17 scales it to Miles' 0..127)
	long field_1f18;
	char pad_1f1c[0x4];
	long field_1f20;
	ParseSFCSoundTable field_1f24;
	tSndZipInfoMgr field_1f60;
	tSndZipInfoMgr field_21b4;
	tBasicFile *field_2408;
	tBasicFile *field_240c;
	unsigned long field_2410;
	char field_2414;
	char pad_2415[3];
	HDIGDRIVER field_2418;
	HWND field_241c;
	fn_0050bcd4_object field_2420;
	// HYPOTHESIS: pairs of a sound id and a weight (vfunction33 to vfunction36). The constructor
	// builds the list inline (its node allocation is 0x00510955); the destructor is 0x005d6a72.
	std::list< std::pair< long, long > > field_2438;
	// HYPOTHESIS: an id handed to vfunction5 and the channel index it plays on.
	long field_2444;
	long field_2448;
	// HYPOTHESIS: counts the sounds started; vfunction29 returns it as the play handle.
	long field_244c;
	fn_0050cb59_object field_2450;
	// HYPOTHESIS: two tThread members (destructor 0x006ff170, size 0xd0c); tThread is declared
	// only inside Common/Thread/ThreadPool.cpp, so they stay byte arrays until a header holds it.
	tThread field_2818;
	tThread field_3524;
	// HYPOTHESIS: flags shared with the callback thread (stop request, busy), hence volatile.
	volatile char field_4230;
	volatile char field_4231;
	char pad_4232[2];
	unsigned long field_4234;
	tMilesCallBack field_4238;
	tAILServeCallBack field_4240;
};

// The constructor (0x0050ebcf) stores at +0x4248; the double at +0x8 rounds the size up.
typedef char tSndMgr_Miles_size_is_0x4250[sizeof(tSndMgr_Miles) == 0x4250 ? 1 : -1];

#endif	// tSndMgr_Miles_h
