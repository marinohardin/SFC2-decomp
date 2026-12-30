#include <string.h>

#include "unsorted/tSndMgr_Base.h"
#include "unsorted/ParseSFCSoundTable.h"
#include "Common/Thread/Thread.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tbasicsoundfilezip.h"
#include "unsorted/mss.h"
#include "unsorted/tEntity.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tEntityMgr.h"


// The object at 0x00918888, whose slot 8 returns an int.
#include "unsorted/tObject_00918888.h"
#include "unsorted/tAIHelmOfficer.h"















// HYPOTHESIS: the camera's view and projection matrices and the left and right edges of the
// screen; fn_0050fa3c projects an entity with them to pan its sound.
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_0092f528;
extern long g_00918100;
extern long g_00918108;

// HYPOTHESIS: a free function called before AIL_startup; its role is not known.
int fn_006f3870();

// HYPOTHESIS: skips a number of bytes in a file (dc_SetUpSampleFromWaveHeader passes over wave chunks with it).
void dc_SkipWaveBytes( tBasicFile *param_1, unsigned short param_2 );

// The class and its members' classes are in unsorted/tSndMgr_Miles.h; empty lines keep the line
// numbers.
#include "unsorted/tSndMgr_Miles.h"























































































































































































































// FUNCTION: STARFLEETOP 0x0050ebcf
tSndMgr_Miles::tSndMgr_Miles()
{
	field_2414 = 0;
	field_1f14 = 50;
	field_8 = 0.0;
	field_1f10 = -1;
	field_2410 = 0;
	field_244c = 0;
	field_1f18 = 100;
	field_1f20 = 100;
	field_2418 = 0;
	field_241c = 0;
	field_2408 = 0;
	field_240c = 0;
	field_2420.field_c = 0;
	field_2420.field_10 = 0;
	field_2420.field_14 = 0;
	field_4230 = 0;
	field_4231 = 0;
	// MATCH-ONLY: the two pointers keep the later stores behind these; probably inline setters.
	tMilesCallBack *callback = &field_4238;
	callback->field_4 = this;
	tAILServeCallBack *serve = &field_4240;
	serve->field_8 = this;
	field_2448 = -1;
	field_2444 = 0;
	field_4234 = 8;
	memset( field_10, 0, sizeof( field_10 ) );
}

// The SDK's inline destructor, which Common/Callback.h leaves to the units.
// FUNCTION: STARFLEETOP 0x0050ed52
template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// The deleting destructor of tCallback<long>.
// FUNCTION: STARFLEETOP 0x0050ed59 ??_G?$tCallback@J@@UAEPAXI@Z

// MATCH-ONLY: serves the functions above, which VC6 emits with the class's vftable.
template class tCallback< long >;

// FUNCTION: STARFLEETOP 0x0050ed7a
long tSndMgr_Miles::vfunction7( long param_1, long param_2 )
{
	return vfunction29( param_1, param_2, 0, 100 );
}

// FUNCTION: STARFLEETOP 0x0050ed8e
void tSndMgr_Miles::vfunction19( long param_1 )
{
	field_1f20 = param_1;
}

// FUNCTION: STARFLEETOP 0x0050ed9b
long tSndMgr_Miles::vfunction20()
{
	return field_1f20;
}

// FUNCTION: STARFLEETOP 0x0050eda2
void tSndMgr_Miles::vfunction28( long param_1 )
{
	if ( param_1 > 32 )
		field_4234 = 32;
	else if ( param_1 < 8 )
		field_4234 = 8;
	else
		field_4234 = param_1;
}

// FUNCTION: STARFLEETOP 0x0050edc5
char tSndMgr_Miles::vfunction31()
{
	return field_4230;
}

// FUNCTION: STARFLEETOP 0x0050edcc
// FUNCTION: STARFLEETOP 0x0050ede8
tSndMgr_Miles::~tSndMgr_Miles()
{
	vfunction3();
}

// FUNCTION: STARFLEETOP 0x0050eea7
char tSndMgr_Miles::vfunction2( HWND param_1 )
{
	// HYPOTHESIS: a static wave format, as the exe keeps it at a fixed address (0x00969330)
	static PCMWAVEFORMAT format;

	if ( !field_2414 )
	{
		field_1f60.mInit( "assets/sound/SFCSounds.zip" );
		field_21b4.mInit( "assets/sound/SFCVoice.zip" );

		ParseSFCSoundTable *table = &field_1f24;
		table->vfunction21( &field_1f60, &field_21b4 );
		table->vfunction1( "assets/sound/sounds.txt" );

		AIL_set_redist_directory( "Drivers\\" );
		fn_006f3870();
		field_2414 = AIL_startup() != 0;
		if ( field_2414 )
		{
			format.wf.wFormatTag = WAVE_FORMAT_PCM;
			format.wf.nChannels = 2;
			format.wf.nSamplesPerSec = 22050;
			format.wf.nAvgBytesPerSec = 88200;
			format.wf.nBlockAlign = 4;
			format.wBitsPerSample = 16;
			long result = AIL_waveOutOpen( &field_2418, 0, WAVE_MAPPER, (LPWAVEFORMAT)&format );
			AIL_last_error();
			field_2414 = result == 0;
			if ( field_2418 )
				AIL_set_DirectSound_HWND( field_2418, param_1 );

			unsigned long i = 0;
			while ( field_2414 && i < field_4234 )
			{
				field_10[i].field_0 = AIL_allocate_sample_handle( field_2418 );
				if ( field_10[i].field_0 )
				{
					AIL_init_sample( field_10[i].field_0 );
					AIL_set_sample_user_data( field_10[i].field_0, 0, (long)this );
					AIL_set_sample_user_data( field_10[i].field_0, 1, i );
				}
				else
					field_2414 = 0;
				i++;
			}

			if ( field_2414 )
			{
				field_2410 = AIL_minimum_sample_buffer_size( field_2418, 22050, DIG_F_STEREO_16 );
				if ( field_2410 < 0x8000 )
					field_2410 = 0x8000;

				field_2414 = 0;
				field_2408 = tBasicFile::mNewBasicFile();
				if ( field_2408 && tBasicFile::mInit( 1 ) )
					field_2414 = field_2408->mOpenForRead( "assets/sound/SFCSounds.zip" );
				field_240c = tBasicFile::mNewBasicFile();
				if ( field_240c && field_2414 && tBasicFile::mInit( 1 ) )
					field_240c->mOpenForRead( "assets/sound/SFCVoice.zip" );

				if ( field_2414 )
					field_2450.dc_LoadMusic( this, "Assets\\SOUND\\SFCMusic.zip", "assets\\sound\\SFCMusic.txt" );
			}
		}

		field_241c = param_1;


		field_2818.StartWork( &field_4238, (int32)this );
		field_2818.mSetPriority( (tThread::ThreadPriority)6 );
		return field_2414;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x0050f0f7
void tSndMgr_Miles::vfunction3()
{
	field_4230 = 1;
	while ( field_4231 )
		Sleep( 10 );
	while ( field_4240.vfunction3() )
		Sleep( 10 );

	field_1f60.mDone();
	field_21b4.mDone();

	for ( int i = 0; field_2414 && i < 32; i++ )
	{
		fn_0050eea7_sample *sample = &field_10[i];
		if ( sample->field_48 )
		{
			sample->field_48->mClose();
			sample->field_48->mDispose();
			sample->field_48 = 0;
		}
		if ( sample->field_4c )
		{
			sample->field_4c->mClose();
			sample->field_4c->mDispose();
			sample->field_4c = 0;
		}
		if ( sample->field_50 )
		{
			sample->field_50->mDispose();
			sample->field_50 = 0;
		}
		sample->field_40 = 0;
		if ( sample->field_0 )
			AIL_release_sample_handle( sample->field_0 );
		if ( sample->field_14 )
			AIL_mem_free_lock( sample->field_14 );
		if ( sample->field_20[0] )
			AIL_mem_free_lock( sample->field_20[0] );
		if ( sample->field_20[1] )
			AIL_mem_free_lock( sample->field_20[1] );
	}

	if ( field_2408 )
		field_2408->mDispose();
	if ( field_240c )
		field_240c->mDispose();
	field_2408 = 0;
	field_240c = 0;
	memset( field_10, 0, sizeof( field_10 ) );
	if ( field_2418 )
		AIL_waveOutClose( field_2418 );
	field_2418 = 0;
	AIL_shutdown();
	field_2414 = 0;
}

// FUNCTION: STARFLEETOP 0x0050f24d
void tSndMgr_Miles::vfunction4()
{
	if ( field_2414 )
	{
		long volume = 0;
		if ( vfunction6() )
			volume = AIL_sample_volume( field_10[0].field_0 );
		if ( field_2444 )
		{
			if ( vfunction5( field_2444 ) )
				AIL_set_sample_volume( field_10[field_2448].field_0, 0x7f - volume );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050f2a2
char tSndMgr_Miles::vfunction5( long param_1 )
{
	if ( field_2414 && param_1 && dc_FindSampleByHandle( &param_1 ) )
	{
		return field_10[param_1].field_10 || field_10[param_1].field_55 || field_10[param_1].field_56;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050f2ec
char tSndMgr_Miles::vfunction6()
{
	if ( !field_2414 )
	{
		return 0;
	}
	return field_10[0].field_10;
}

// FUNCTION: STARFLEETOP 0x0050f2fc
long tSndMgr_Miles::vfunction29( long param_1, long param_2, char param_3, unsigned long param_4 )
{
	if ( !field_2414 )
		return 0;

	ParseSFCSoundTable *table = &field_1f24;
	unsigned long low;
	unsigned long high;
	if ( table->vfunction17( param_1, &low, &high ) )
		param_4 = high * 127 / 100;

	unsigned long volume;
	long pan = 64;
	if ( ( param_1 < 1400 || param_1 > 5000 ) && param_2 > 0 )
	{
		// HYPOTHESIS: the original holds the entity id in the volume's local (one frame slot for
		// both; a separate local takes another slot).
		volume = -1;
		if ( gObject_00918888->vfunction8() == 3 || gObject_00918888->vfunction8() == 4 )
		{
			if ( ( (tEntityMgr *)&gObject_008e1060 )->mGetPlayersControledEntity() )
			{
				volume = ( (tEntityMgr *)&gObject_008e1060 )->mGetPlayersControledEntity()->vfunction12();
				if ( !( (tEntityMgr *)&gObject_008e1060 )->mFindID( volume ) )
					volume = ( (tObject_00525081 *)&gObject_008e1060 )->fn_00525081();
			}
		}
		else
			volume = ( (tObject_00525081 *)&gObject_008e1060 )->fn_00525081();

		long level = dc_GetVolumeByDistance( param_2, volume );
		if ( level < 0 )
			volume = param_4;
		else
			volume = level * param_4 / 127;
		pan = fn_0050fa3c( param_2 );
	}
	else
		volume = param_4 * 127 / 100;

	long start = 0;
	if ( table->vfunction16( param_1, &low, &high ) )
	{
		fn_0090be9c_type *source = g_0090be9c;
		double ratio = (double)source->vfunction7() / (double)source->field_20;
		start = (long)( ( high - low ) * ratio + low );
	}

	const char *name = table->vfunction11( param_1 );
	if ( name )
	{
		char fromSounds = 1;
		const tSndZipInfoMgr::tSndZipEntry *entry = field_1f60.dc_FindEntry( name );
		if ( !entry )
		{
			entry = field_21b4.dc_FindEntry( name );
			fromSounds = 0;
		}
		// HYPOTHESIS: the rest sits in its own block; the frame shows the name's slot shared with
		// locals declared after it.
		if ( entry )
		{
			long priority = table->vfunction15( param_1 );
			long group = table->vfunction18( param_1 );
			char replace;
			unsigned long limit = table->vfunction19( group, &replace );
			long index;
			char second;
			if ( !limit || dc_CountGroupSamples( group ) < limit )
				index = dc_FindSampleForPriority( priority, &second );
			else
			{
				if ( !replace )
					return 0;
				index = dc_FindGroupSampleToReplace( priority, group );
			}

			if ( index != -1 )
			{
				field_244c++;
				// HYPOTHESIS: volatile, as the Miles callbacks read the channel; the stores keep
				// their order.
				volatile fn_0050eea7_sample *sample;
				if ( second )
					sample = &field_f90[index];
				else
					sample = &field_10[index];
				sample->field_8 = param_1;
				sample->field_c = group;
				sample->field_18 = entry->field_8;
				sample->field_2c = entry->field_4;
				sample->field_1c = field_244c;
				if ( param_3 )
					sample->field_68 = 1;
				else
					sample->field_68 = table->vfunction13( param_1 );
				sample->field_64 = priority;
				sample->field_6c = volume;
				sample->field_70 = pan;
				sample->field_74 = start;
				sample->field_56 = 0;
				sample->field_55 = 0;
				sample->field_54 = 0;
				sample->field_57 = 0;
				sample->field_79 = 0;
				sample->field_78 = 0;
				field_10[index].field_56 = 0;
				field_10[index].field_55 = 0;
				field_10[index].field_54 = 0;
				field_10[index].field_57 = 0;
				field_10[index].field_44 = fromSounds;
				if ( second )
					field_10[index].field_56 = 1;
				else
					field_10[index].field_55 = 1;
				return field_244c;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050f5f8
void tSndMgr_Miles::vfunction8( long param_1 )
{
	if ( field_2414 )
	{
		if ( dc_FindSampleByHandle( &param_1 ) )
			field_10[param_1].field_54 = 1;
		else
		{
			for ( unsigned long i = 1; i < field_4234; i++ )
			{
				if ( field_10[i].field_56 && field_f90[i].field_8 == param_1 )
				{
					field_10[i].field_56 = 0;
					field_10[i].field_54 = 1;
					return;
				}
			}
			if ( dc_FindSampleByHandle( &param_1 ) )
				field_10[param_1].field_54 = 1;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050f66f
void tSndMgr_Miles::vfunction9()
{
	for ( unsigned short i = 1; i < field_4234; i++ )
		field_10[i].field_54 = 1;
}

// FUNCTION: STARFLEETOP 0x0050f691
long tSndMgr_Miles::vfunction10( long param_1, long param_2 )
{
	if ( !field_2414 )
		return 0;
	return vfunction29( param_1, -1, 0, field_1f20 );
}

// FUNCTION: STARFLEETOP 0x0050f6b4
void tSndMgr_Miles::vfunction11( long param_1 )
{
	if ( field_2414 )
	{
		vfunction12();
		field_2448 = field_2444 = vfunction29( param_1, -1, 1, 10 );
		dc_FindSampleByHandle( &field_2448 );
	}
}

// FUNCTION: STARFLEETOP 0x0050f6f0
void tSndMgr_Miles::vfunction12()
{
	if ( field_2414 )
	{
		if ( field_2444 )
			vfunction8( field_2444 );
		field_2444 = 0;
		field_2448 = -1;
	}
}

// FUNCTION: STARFLEETOP 0x0050f720
void tSndMgr_Miles::vfunction13( long param_1 )
{
	vfunction7( 0x2c, param_1 );
	vfunction7( 0x2d, param_1 );
}

// FUNCTION: STARFLEETOP 0x0050f73f
void tSndMgr_Miles::vfunction14( long param_1, long param_2 )
{
	vfunction7( 0x2e, param_2 );
	vfunction8( param_1 );
}

// FUNCTION: STARFLEETOP 0x0050f75c
long tSndMgr_Miles::vfunction15( long param_1, long param_2 )
{
	switch ( param_1 )
	{
	case 0:
		vfunction7( 10, param_2 );
		return vfunction7( 0xb, param_2 );
	case 1:
		vfunction7( 0xd, param_2 );
		return vfunction7( 0xe, param_2 );
	case 2:
		vfunction7( 0x10, param_2 );
		return vfunction7( 0x11, param_2 );
	case 3:
		vfunction7( 0x13, param_2 );
		return vfunction7( 0x14, param_2 );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050f7d3
void tSndMgr_Miles::vfunction16( long param_1, long param_2, long param_3 )
{
	vfunction8( param_1 );
	switch ( param_2 )
	{
	case 0:
		vfunction7( 0xc, param_3 );
		break;
	case 1:
		vfunction7( 0xf, param_3 );
		break;
	case 2:
		vfunction7( 0x12, param_3 );
		break;
	case 3:
		vfunction7( 0x15, param_3 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0050f81e
void tSndMgr_Miles::vfunction17( long param_1 )
{
	field_1f18 = param_1;
	if ( field_2414 )
		AIL_set_digital_master_volume( field_2418, param_1 * 127 / 100 );
}

// FUNCTION: STARFLEETOP 0x0050f84c
long tSndMgr_Miles::vfunction18()
{
	return field_1f18;
}

// FUNCTION: STARFLEETOP 0x0050f853
void tSndMgr_Miles::vfunction21( long param_1 )
{
	if ( field_2414 )
	{
		char found = 0;
		field_2450.fn_0050d5ec( param_1, &found );
		if ( found || !field_10[0].field_10 )
		{
			AIL_init_sample( field_10[0].field_0 );
			vfunction32( 0 );
			long rate;
			unsigned long flags;
			unsigned long blockSize;
			field_2450.dc_GetMusicFormat( &rate, &param_1, &flags, &blockSize );
			AIL_set_sample_playback_rate( field_10[0].field_0, rate );
			AIL_set_sample_type( field_10[0].field_0, param_1, flags );
			AIL_set_sample_volume( field_10[0].field_0, field_1f14 * 127 / 100 );
			if ( param_1 == 7 || param_1 == 5 )
				AIL_set_sample_adpcm_block_size( field_10[0].field_0, blockSize );
			field_10[0].field_56 = 0;
			field_10[0].field_54 = 0;
			field_10[0].field_57 = 0;
			field_10[0].field_64 = 1000;
			field_10[0].field_78 = 1;
			field_10[0].field_10 = 1;
			field_10[0].field_3c = 1;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050f92b
void tSndMgr_Miles::vfunction22( double param_1, char param_2 )
{
	if ( field_2414 )
	{
		if ( param_2 )
		{
			fn_0050cb59_object *music = &field_2450;
			music->dc_RequestMusicEnd( 1 );
			music->field_8 = 0;
			music->field_c = 0;
			field_10[0].field_54 = 1;
		}
		else if ( param_1 < 0.1 )
			field_2450.dc_RequestMusicEnd( 1 );
		else if ( !field_10[0].field_57 )
		{
			field_10[0].field_58 = param_1 * 1000.0;
			field_10[0].field_5c = 0;
			field_10[0].field_60 = g_00c7c120.mGetTick();
			field_10[0].field_57 = 1;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050f9af
long tSndMgr_Miles::vfunction23()
{
	if ( field_2414 && vfunction6() )
		return field_2450.fn_0050d7d8();
	return -1;
}

// FUNCTION: STARFLEETOP 0x0050f9d6
void tSndMgr_Miles::vfunction24( long param_1 )
{
	field_1f14 = param_1;
}

// FUNCTION: STARFLEETOP 0x0050f9e3
long tSndMgr_Miles::vfunction25()
{
	return field_1f14;
}

// FUNCTION: STARFLEETOP 0x0050f9ea
long tSndMgr_Miles::dc_GetVolumeByDistance( long entity1, long entity2 )
{
	float distance = ( (tEntityMgr *)&gObject_008e1060 )->mGetDistanceFromEntities( entity1, entity2 );
	if ( distance < 0.0f )
		return -1;
	// HYPOTHESIS: a fast float-to-int round: adding 1.5 * 2^23 leaves the rounded value in
	// the low bits of the float.
	float round = 127.0f - distance * 0.2857143f + 12582912.0f;
	long volume = *(short *)&round;
	if ( volume < 0 )
	{
		// MATCH-ONLY: an if/else assigning 0 or 1 folds into setge; the original branches.
		if ( volume < -50 )
			return 0;
		volume = 1;
	}
	return volume;
}

// FUNCTION: STARFLEETOP 0x0050fa3c
long tSndMgr_Miles::fn_0050fa3c( long param_1 )
{
	tPhysicalEntity *entity = (tPhysicalEntity *)( (tEntityMgr *)&gObject_008e1060 )->fn_00424a24( ( (tEntityMgr *)&gObject_008e1060 )->mFindID( param_1 ) );
	if ( !entity )
		return 0;
	tPoint3 position = entity->vfunction29( tPoint3( 0.0f, 0.0f, 0.0f ), true );
	gMatrix_0092f5b8.mTransform( position );
	tPoint4 screen;
	gMatrix_0092f528.mTransform( screen, position );
	long center = ( g_00918100 + g_00918108 ) >> 1;
	long half = g_00918108 - center;
	if ( half == 0 )
		return 0;
	long pan = ( 1.0f / screen.w * screen.x - center ) * 100.0f / half;
	if ( pan > 100 )
		pan = 100;
	if ( pan < -100 )
		pan = -100;
	return ( pan * 127 + 12701 ) / 200;
}

// FUNCTION: STARFLEETOP 0x0050fb04
unsigned long tSndMgr_Miles::dc_CountGroupSamples( long group )
{
	unsigned long count = 0;
	for ( unsigned long i = 1; i < field_4234; i++ )
	{
		if ( ( field_10[i].field_10 || field_10[i].field_55 || field_10[i].field_56 ) && field_10[i].field_c == group )
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x0050fb3e
long tSndMgr_Miles::dc_FindGroupSampleToReplace( unsigned long priority, long group )
{
	long found = -1;
	for ( unsigned long i = 0; i < field_4234; i++ )
	{
		if ( field_10[i].field_c == group && field_10[i].field_64 <= priority && !field_10[i].field_56 && ( found == -1 || field_10[i].field_64 <= field_10[found].field_64 ) )
			found = i;
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x0050fba4
long tSndMgr_Miles::dc_FindSampleForPriority( long priority, char *replaces )
{
	unsigned long i;
	for ( i = 1; i < field_4234; i++ )
	{
		if ( !field_10[i].field_10 && !field_10[i].field_3c && !field_10[i].field_55 && !field_10[i].field_56 )
		{
			*replaces = 0;
			return i;
		}
	}
	long found = -1;
	for ( i = 1; i < field_4234; i++ )
	{
		if ( field_10[i].field_64 < priority && !field_10[i].field_55 && !field_10[i].field_56 )
		{
			if ( found == -1 )
				*replaces = 1;
			else if ( field_10[i].field_64 >= field_10[found].field_64 )
				continue;
			found = i;
		}
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x0050fc33
char tSndMgr_Miles::dc_FindSampleByHandle( long *handle )	// *handle becomes the index of the sample
{
	for ( unsigned long i = 1; i < field_4234; i++ )
	{
		if ( field_10[i].field_1c == *handle )
		{
			*handle = i;
			return 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050fc69
char tSndMgr_Miles::dc_SetUpSampleFromWaveHeader( long sample, long bytesLeft )
{
	char id[5] = "1234";
	unsigned long size;
	unsigned short format;
	unsigned short channels;
	long rate;
	long bytesPerSec;
	unsigned short blockAlign;
	unsigned short bits;

	field_10[sample].field_40->mRead( id, 4 );
	field_10[sample].field_40->mRead( &size, 4 );
	if ( !strcmp( id, "RIFF" ) )
	{
		field_10[sample].field_40->mRead( id, 4 );
		bytesLeft -= 12;
		if ( !strcmp( id, "WAVE" ) )
		{
			while ( bytesLeft > 8 )
			{
				field_10[sample].field_40->mRead( id, 4 );
				field_10[sample].field_40->mRead( &size, 4 );
				bytesLeft -= 8 + size;
				if ( !strcmp( id, "fmt " ) )
				{
					field_10[sample].field_40->mRead( &format, 2 );
					if ( format != 1 && format != 0x11 )
						return 0;
					field_10[sample].field_40->mRead( &channels, 2 );
					field_10[sample].field_40->mRead( &rate, 4 );
					field_10[sample].field_40->mRead( &bytesPerSec, 4 );
					field_10[sample].field_40->mRead( &blockAlign, 2 );
					field_10[sample].field_40->mRead( &bits, 2 );
					if ( size > 16 )
						dc_SkipWaveBytes( field_10[sample].field_40, size - 16 );
				}
				else if ( !strcmp( id, "data" ) )
				{
					field_10[sample].field_2c = field_10[sample].field_40->mFilePos();
					field_10[sample].field_38 = field_10[sample].field_2c;
					field_10[sample].field_34 = size;
					field_10[sample].field_30 = size;
					field_10[sample].field_79 = format == 0x11;
					if ( !field_10[sample].field_74 )
						AIL_set_sample_playback_rate( field_10[sample].field_0, rate );
					else
						AIL_set_sample_playback_rate( field_10[sample].field_0, field_10[sample].field_74 );
					long type;
					if ( field_10[sample].field_79 )
						type = channels == 2 ? 7 : 5;
					else if ( channels == 2 && bits == 16 )
						type = 3;
					else if ( channels == 1 && bits == 16 )
						type = 1;
					else if ( channels == 2 && bits == 8 )
						type = 2;
					else
						type = 0;
					AIL_set_sample_type( field_10[sample].field_0, type, bits != 8 );
					if ( field_10[sample].field_79 )
						AIL_set_sample_adpcm_block_size( field_10[sample].field_0, blockAlign );
					AIL_set_sample_volume( field_10[sample].field_0, field_10[sample].field_6c );
					AIL_set_sample_pan( field_10[sample].field_0, field_10[sample].field_70 );
					field_10[sample].field_3c = 1;
					return 1;
				}
				else
					dc_SkipWaveBytes( field_10[sample].field_40, size );
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050feb2
void dc_SkipWaveBytes( tBasicFile *file, unsigned short byteCount )
{
	char buffer[512];

	while ( byteCount )
	{
		unsigned long count = byteCount;
		if ( count > 512 )
			count = 512;
		file->mRead( buffer, count );
		byteCount -= count;
	}
}

// FUNCTION: STARFLEETOP 0x0050fef5
void tSndMgr_Miles::vfunction37( long param_1 )
{
	if ( field_10[param_1].field_30 > 0 && field_10[param_1].field_4c )
	{
		field_10[param_1].field_4c->mClose();
		field_10[param_1].field_4c->mDispose();
		field_10[param_1].field_4c = 0;
		if ( field_2420.fn_0050bcf6( field_10[param_1].field_8 ) )
		{
			vfunction34( field_10[param_1].field_8 );
			field_2420.field_c -= field_10[param_1].field_18;
			field_2420.field_10--;
		}
	}
	if ( field_10[param_1].field_48 )
	{
		field_10[param_1].field_48->mClose();
		field_10[param_1].field_48->mDispose();
		field_10[param_1].field_48 = 0;
	}
	if ( field_10[param_1].field_4c )
	{
		field_10[param_1].field_4c->mClose();
		field_10[param_1].field_4c->mDispose();
		field_10[param_1].field_4c = 0;
	}
	if ( field_10[param_1].field_50 )
	{
		field_10[param_1].field_50->mDispose();
		field_10[param_1].field_50 = 0;
	}
	field_10[param_1].field_79 = 0;
	field_10[param_1].field_78 = 0;
	field_10[param_1].field_56 = 0;
	field_10[param_1].field_55 = 0;
	field_10[param_1].field_54 = 0;
	field_10[param_1].field_57 = 0;
	field_10[param_1].field_30 = 0;
	field_10[param_1].field_40 = 0;
}

// FUNCTION: STARFLEETOP 0x0050ffb1
char tSndMgr_Miles::dc_ServiceSample( long sample )
{
	if ( field_10[sample].field_30 == -1 )
		return 0;
	if ( field_10[sample].field_57 )
	{
		long volume;
		if ( field_10[sample].field_78 )
			volume = field_1f14 * 127 / 100;
		else
			volume = field_10[sample].field_6c;
		long now = g_00c7c120.mGetTick();
		field_10[sample].field_5c += now - field_10[sample].field_60;
		if ( field_10[sample].field_5c < field_10[sample].field_58 )
		{
			unsigned long faded = ( field_10[sample].field_58 - field_10[sample].field_5c ) * volume / field_10[sample].field_58;
			field_10[sample].field_60 = now;
			AIL_set_sample_volume( field_10[sample].field_0, faded );
		}
		else
		{
			vfunction37( sample );
			AIL_end_sample( field_10[sample].field_0 );
			if ( field_10[sample].field_78 )
			{
				field_2450.field_8 = 0;
				field_2450.field_c = 0;
			}
			return 0;
		}
	}
	long buffer = AIL_sample_buffer_ready( field_10[sample].field_0 );
	if ( buffer == -1 )
		return 1;
	unsigned long length;
	if ( field_10[sample].field_78 )
	{
		if ( field_10[sample].field_54 )
		{
			vfunction37( sample );
			field_2450.field_8 = 0;
			field_2450.field_c = 0;
			AIL_end_sample( field_10[sample].field_0 );
			return 0;
		}
		if ( !field_2450.dc_ReadMusicData( field_10[sample].field_20[buffer], field_10[sample].field_28, &length, 0 ) )
		{
			AIL_load_sample_buffer( field_10[sample].field_0, buffer, field_10[sample].field_20[buffer], 0 );
			field_10[sample].field_3c = 0;
			return 0;
		}
		if ( !field_10[sample].field_57 )
			AIL_set_sample_volume( field_10[sample].field_0, field_1f14 * 127 / 100 );
	}
	else
	{
		if ( field_10[sample].field_54 )
		{
			vfunction37( sample );
			AIL_end_sample( field_10[sample].field_0 );
			return 0;
		}
		if ( field_10[sample].field_30 > 0 )
		{
			length = field_10[sample].field_30;
			if ( length > field_10[sample].field_28 )
				length = field_10[sample].field_28;
			if ( !field_10[sample].field_40->mSeekSet( field_10[sample].field_2c ) || length != field_10[sample].field_40->mRead( field_10[sample].field_20[buffer], length ) )
			{
				vfunction37( sample );
				AIL_end_sample( field_10[sample].field_0 );
				return 0;
			}
			field_10[sample].field_2c = field_10[sample].field_40->mFilePos();
			field_10[sample].field_30 -= length;
		}
		else
		{
			length = 0;
			field_10[sample].field_30 = -1;
		}
		while ( field_10[sample].field_68 && !field_10[sample].field_30 )
		{
			unsigned long count = field_10[sample].field_34;
			field_10[sample].field_30 = field_10[sample].field_34;
			if ( count > field_10[sample].field_28 - length )
				count = field_10[sample].field_28 - length;
			if ( !field_10[sample].field_40->mSeekSet( field_10[sample].field_38 ) )
			{
				vfunction37( sample );
				AIL_end_sample( field_10[sample].field_0 );
				return 0;
			}
			if ( count )
			{
				if ( count != field_10[sample].field_40->mRead( (char *)field_10[sample].field_20[buffer] + length, count ) )
				{
					vfunction37( sample );
					AIL_end_sample( field_10[sample].field_0 );
					return 0;
				}
				field_10[sample].field_2c = field_10[sample].field_40->mFilePos();
				field_10[sample].field_30 -= count;
			}
			length += count;
		}
	}
	AIL_load_sample_buffer( field_10[sample].field_0, buffer, field_10[sample].field_20[buffer], length );
	return 1;
}

// FUNCTION: STARFLEETOP 0x0051024f
long tSndMgr_Miles::vfunction32( long param_1 )
{
	long count = 1;
	if ( !param_1 )
		count = 4;
	field_10[param_1].field_28 = field_2410 * count;
	if ( !field_10[param_1].field_20[0] )
		field_10[param_1].field_20[0] = AIL_mem_alloc_lock( field_10[param_1].field_28 );
	if ( !field_10[param_1].field_20[1] )
		field_10[param_1].field_20[1] = AIL_mem_alloc_lock( field_10[param_1].field_28 );
	return field_10[param_1].field_20[0] && field_10[param_1].field_20[1];
}

// FUNCTION: STARFLEETOP 0x005102ab
void tSndMgr_Miles::vfunction33( long param_1 )
{
	unsigned long step;
	unsigned long share;
	// MATCH-ONLY: the division is written in both branches; with only the step chosen there, the
	// compiler drops the branch the original has.
	if ( field_2420.field_10 < 5 )
	{
		step = 25;
		share = step / field_2420.field_10;
	}
	else
	{
		step = 100;
		share = step / field_2420.field_10;
	}
	for ( std::list< std::pair< long, long > >::iterator node = field_2438.begin(); node != field_2438.end(); node++ )
	{
		if ( (*node).first == param_1 )
			(*node).second += step;
		else
			(*node).second -= share;
	}
	field_2420.field_14 = 1;
}

// FUNCTION: STARFLEETOP 0x005102f8
void tSndMgr_Miles::vfunction34( long param_1 )
{
	for ( std::list< std::pair< long, long > >::iterator node = field_2438.begin(); node != field_2438.end(); node++ )
	{
		if ( (*node).first == param_1 )
		{
			field_2438.erase( node );




			return;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00510334
void tSndMgr_Miles::vfunction35()
{
	char swapped = 0;
	if ( field_2420.field_14 )
	{
		std::list< std::pair< long, long > >::iterator node = field_2438.begin();
		if ( node != field_2438.end() )
		{
			std::list< std::pair< long, long > >::iterator next = node;
			++next;
			while ( next != field_2438.end() )
			{
				if ( (*node).second > (*next).second )
				{
					std::pair< long, long > swap = *node;
					*node = *next;
					*next = swap;
					++node;
					++node;
					if ( node == field_2438.end() )
						break;
					next = node;
					++next;
					swapped = 1;
				}
				else
				{
					node = next;
					++next;
				}
			}
			field_2420.field_14 = swapped;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051039b
char tSndMgr_Miles::vfunction36()
{
	if ( field_2420.field_c <= 0x271000 )
		return 1;
	vfunction35();
	for ( std::list< std::pair< long, long > >::iterator node = field_2438.begin(); node != field_2438.end(); node++ )
	{
		char found = 0;
		for ( unsigned short i = 1; i < field_4234 && !found; i++ )
			found = field_10[i].field_8 == (*node).first;
		if ( !found )
		{
			long size = field_2420.fn_0050bd4a( (*node).first );
			if ( field_2420.fn_0050bcf6( (*node).first ) )
			{
				std::list< std::pair< long, long > >::iterator erased = node++;
				field_2420.field_c -= size;
				field_2420.field_10--;
				field_2438.erase( erased );
			}
			if ( field_2420.field_c <= 0x271000 )
				return 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0051070f
void tSndMgr_Miles::vfunction30()
{
	field_4231 = 1;
	while ( !field_4230 )
	{
		char idle = 1;
		if ( !field_2414 )
			break;
		unsigned long i;
		for ( i = 1; i < field_4234; i++ )
		{
			if ( field_10[i].field_56 )
			{
				idle = 0;
				vfunction37( i );
				AIL_end_sample( field_10[i].field_0 );
				field_10[i].field_8 = field_f90[i].field_8;
				field_10[i].field_c = field_f90[i].field_c;
				field_10[i].field_18 = field_f90[i].field_18;
				field_10[i].field_2c = field_f90[i].field_2c;
				field_10[i].field_1c = field_f90[i].field_1c;
				field_10[i].field_68 = field_f90[i].field_68;
				field_10[i].field_64 = field_f90[i].field_64;
				field_10[i].field_6c = field_f90[i].field_6c;
				field_10[i].field_70 = field_f90[i].field_70;
				field_10[i].field_74 = field_f90[i].field_74;
				field_10[i].field_56 = 0;
				field_10[i].field_55 = 1;
			}
			if ( field_10[i].field_55 )
			{
				idle = 0;
				fn_00510470( i );
			}
		}
		for ( i = 0; i < field_4234; i++ )
		{
			if ( field_10[i].field_55 )
			{
				idle = 0;
				fn_00510470( i );
			}
			if ( field_10[i].field_3c && !dc_ServiceSample( i ) )
			{
				field_10[i].field_3c = 0;
				if ( field_10[i].field_48 )
				{
					field_10[i].field_48->mClose();
					field_10[i].field_48->mDispose();
					field_10[i].field_48 = 0;
				}
				if ( field_10[i].field_4c )
				{
					field_10[i].field_4c->mClose();
					field_10[i].field_4c->mDispose();
					field_10[i].field_4c = 0;
				}
				if ( field_10[i].field_50 )
				{
					field_10[i].field_50->mDispose();
					field_10[i].field_50 = 0;
				}
				field_10[i].field_40 = 0;
			}
			if ( field_10[i].field_10 )
			{
				// HYPOTHESIS: 4 and 16 are the Miles states of a sample that still plays.
				unsigned long status = AIL_sample_status( field_10[i].field_0 );
				field_10[i].field_10 = status == 4 || status == 16;
				if ( !field_10[i].field_10 && field_10[i].field_78 )
				{
					field_2450.field_8 = 0;
					field_2450.field_c = 0;
				}
			}
		}
		double now = g_00c7c120.field_28;
		if ( now - field_8 >= 50000.0 )
		{
			field_8 = now;
			AIL_serve();
			vfunction35();
			vfunction36();
		}
		if ( idle )
			Sleep( 20 );
	}
	field_4231 = 0;
}
