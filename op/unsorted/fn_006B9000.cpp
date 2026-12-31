// Unit:      unsorted/fn_006B9000.cpp
// Functions: 0x006b9290 to 0x006b9f20, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <stdlib.h>
#include <string.h>

#include "unsorted/fn_004021d1_Checksum.h"

extern void* g_007b9cb4[];    // a vftable

// The strings are the original's, each with its explicit second terminator.
// FUNCTION: STARFLEETOP 0x006b9290
const char* D3DErrorCodeToString( HRESULT hr )
{
	switch ( hr )
	{
	case DD_OK:
		return "No error.\0";
	case DDERR_ALREADYINITIALIZED:
		return "This object is already initialized.\0";
	case DDERR_BLTFASTCANTCLIP:
		return "Return if a clipper object is attached to the source surface passed into a BltFast call.\0";
	case DDERR_CANNOTATTACHSURFACE:
		return "This surface can not be attached to the requested surface.\0";
	case DDERR_CANNOTDETACHSURFACE:
		return "This surface can not be detached from the requested surface.\0";
	case DDERR_CANTCREATEDC:
		return "Windows can not create any more DCs.\0";
	case DDERR_CANTDUPLICATE:
		return "Can't duplicate primary & 3D surfaces, or surfaces that are implicitly created.\0";
	case DDERR_CLIPPERISUSINGHWND:
		return "An attempt was made to set a cliplist for a clipper object that is already monitoring an hwnd.\0";
	case DDERR_COLORKEYNOTSET:
		return "No src color key specified for this operation.\0";
	case DDERR_CURRENTLYNOTAVAIL:
		return "Support is currently not available.\0";
	case DDERR_DIRECTDRAWALREADYCREATED:
		return "A DirectDraw object representing this driver has already been created for this process.\0";
	case DDERR_EXCEPTION:
		return "An exception was encountered while performing the requested operation.\0";
	case DDERR_EXCLUSIVEMODEALREADYSET:
		return "An attempt was made to set the cooperative level when it was already set to exclusive.\0";
	case DDERR_GENERIC:
		return "Generic failure.\0";
	case DDERR_HEIGHTALIGN:
		return "Height of rectangle provided is not a multiple of reqd alignment.\0";
	case DDERR_HWNDALREADYSET:
		return "The CooperativeLevel HWND has already been set. It can not be reset while the process has surfaces or palettes created.\0";
	case DDERR_HWNDSUBCLASSED:
		return "HWND used by DirectDraw CooperativeLevel has been subclassed, this prevents DirectDraw from restoring state.\0";
	case DDERR_IMPLICITLYCREATED:
		return "This surface can not be restored because it is an implicitly created surface.\0";
	case DDERR_INCOMPATIBLEPRIMARY:
		return "Unable to match primary surface creation request with existing primary surface.\0";
	case DDERR_INVALIDCAPS:
		return "One or more of the caps bits passed to the callback are incorrect.\0";
	case DDERR_INVALIDCLIPLIST:
		return "DirectDraw does not support the provided cliplist.\0";
	case DDERR_INVALIDDIRECTDRAWGUID:
		return "The GUID passed to DirectDrawCreate is not a valid DirectDraw driver identifier.\0";
	case DDERR_INVALIDMODE:
		return "DirectDraw does not support the requested mode.\0";
	case DDERR_INVALIDOBJECT:
		return "DirectDraw received a pointer that was an invalid DIRECTDRAW object.\0";
	case DDERR_INVALIDPARAMS:
		return "One or more of the parameters passed to the function are incorrect.\0";
	case DDERR_INVALIDPIXELFORMAT:
		return "The pixel format was invalid as specified.\0";
	case DDERR_INVALIDPOSITION:
		return "Returned when the position of the overlay on the destination is no longer legal for that destination.\0";
	case DDERR_INVALIDRECT:
		return "Rectangle provided was invalid.\0";
	case DDERR_LOCKEDSURFACES:
		return "Operation could not be carried out because one or more surfaces are locked.\0";
	case DDERR_NO3D:
		return "There is no 3D present.\0";
	case DDERR_NOALPHAHW:
		return "Operation could not be carried out because there is no alpha accleration hardware present or available.\0";
	case DDERR_NOBLTHW:
		return "No blitter hardware present.\0";
	case DDERR_NOCLIPLIST:
		return "No cliplist available.\0";
	case DDERR_NOCLIPPERATTACHED:
		return "No clipper object attached to surface object.\0";
	case DDERR_NOCOLORCONVHW:
		return "Operation could not be carried out because there is no color conversion hardware present or available.\0";
	case DDERR_NOCOLORKEY:
		return "Surface doesn't currently have a color key\0";
	case DDERR_NOCOLORKEYHW:
		return "Operation could not be carried out because there is no hardware support of the destination color key.\0";
	case DDERR_NOCOOPERATIVELEVELSET:
		return "Create function called without DirectDraw object method SetCooperativeLevel being called.\0";
	case DDERR_NODC:
		return "No DC was ever created for this surface.\0";
	case DDERR_NODDROPSHW:
		return "No DirectDraw ROP hardware.\0";
	case DDERR_NODIRECTDRAWHW:
		return "A hardware-only DirectDraw object creation was attempted but the driver did not support any hardware.\0";
	case DDERR_NOEMULATION:
		return "Software emulation not available.\0";
	case DDERR_NOEXCLUSIVEMODE:
		return "Operation requires the application to have exclusive mode but the application does not have exclusive mode.\0";
	case DDERR_NOFLIPHW:
		return "Flipping visible surfaces is not supported.\0";
	case DDERR_NOGDI:
		return "There is no GDI present.\0";
	case DDERR_NOHWND:
		return "Clipper notification requires an HWND or no HWND has previously been set as the CooperativeLevel HWND.\0";
	case DDERR_NOMIRRORHW:
		return "Operation could not be carried out because there is no hardware present or available.\0";
	case DDERR_NOOVERLAYDEST:
		return "Returned when GetOverlayPosition is called on an overlay that UpdateOverlay has never been called on to establish a destination.\0";
	case DDERR_NOOVERLAYHW:
		return "Operation could not be carried out because there is no overlay hardware present or available.\0";
	case DDERR_NOPALETTEATTACHED:
		return "No palette object attached to this surface.\0";
	case DDERR_NOPALETTEHW:
		return "No hardware support for 16 or 256 color palettes.\0";
	case DDERR_NORASTEROPHW:
		return "Operation could not be carried out because there is no appropriate raster op hardware present or available.\0";
	case DDERR_NOROTATIONHW:
		return "Operation could not be carried out because there is no rotation hardware present or available.\0";
	case DDERR_NOSTRETCHHW:
		return "Operation could not be carried out because there is no hardware support for stretching.\0";
	case DDERR_NOT4BITCOLOR:
		return "DirectDrawSurface is not in 4 bit color palette and the requested operation requires 4 bit color palette.\0";
	case DDERR_NOT4BITCOLORINDEX:
		return "DirectDrawSurface is not in 4 bit color index palette and the requested operation requires 4 bit color index palette.\0";
	case DDERR_NOT8BITCOLOR:
		return "DirectDrawSurface is not in 8 bit color mode and the requested operation requires 8 bit color.\0";
	case DDERR_NOTAOVERLAYSURFACE:
		return "Returned when an overlay member is called for a non-overlay surface.\0";
	case DDERR_NOTEXTUREHW:
		return "Operation could not be carried out because there is no texture mapping hardware present or available.\0";
	case DDERR_NOTFLIPPABLE:
		return "An attempt has been made to flip a surface that is not flippable.\0";
	case DDERR_NOTFOUND:
		return "Requested item was not found.\0";
	case DDERR_NOTLOCKED:
		return "Surface was not locked.  An attempt to unlock a surface that was not locked at all, or by this process, has been attempted.\0";
	case DDERR_NOTPALETTIZED:
		return "The surface being used is not a palette-based surface.\0";
	case DDERR_NOVSYNCHW:
		return "Operation could not be carried out because there is no hardware support for vertical blank synchronized operations.\0";
	case DDERR_NOZBUFFERHW:
		return "Operation could not be carried out because there is no hardware support for zbuffer blitting.\0";
	case DDERR_NOZOVERLAYHW:
		return "Overlay surfaces could not be z layered based on their BltOrder because the hardware does not support z layering of overlays.\0";
	case DDERR_OUTOFCAPS:
		return "The hardware needed for the requested operation has already been allocated.\0";
	case DDERR_OUTOFMEMORY:
		return "DirectDraw does not have enough memory to perform the operation.\0";
	case DDERR_OUTOFVIDEOMEMORY:
		return "DirectDraw does not have enough memory to perform the operation.\0";
	case DDERR_OVERLAYCANTCLIP:
		return "The hardware does not support clipped overlays.\0";
	case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
		return "Can only have ony color key active at one time for overlays.\0";
	case DDERR_OVERLAYNOTVISIBLE:
		return "Returned when GetOverlayPosition is called on a hidden overlay.\0";
	case DDERR_PALETTEBUSY:
		return "Access to this palette is being refused because the palette is already locked by another thread.\0";
	case DDERR_PRIMARYSURFACEALREADYEXISTS:
		return "This process already has created a primary surface.\0";
	case DDERR_REGIONTOOSMALL:
		return "Region passed to Clipper::GetClipList is too small.\0";
	case DDERR_SURFACEALREADYATTACHED:
		return "This surface is already attached to the surface it is being attached to.\0";
	case DDERR_SURFACEALREADYDEPENDENT:
		return "This surface is already a dependency of the surface it is being made a dependency of.\0";
	case DDERR_SURFACEBUSY:
		return "Access to this surface is being refused because the surface is already locked by another thread.\0";
	case DDERR_SURFACEISOBSCURED:
		return "Access to surface refused because the surface is obscured.\0";
	case DDERR_SURFACELOST:
		return "Access to this surface is being refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have Restore called on it.\0";
	case DDERR_SURFACENOTATTACHED:
		return "The requested surface is not attached.\0";
	case DDERR_TOOBIGHEIGHT:
		return "Height requested by DirectDraw is too large.\0";
	case DDERR_TOOBIGSIZE:
		return "Size requested by DirectDraw is too large, but the individual height and width are OK.\0";
	case DDERR_TOOBIGWIDTH:
		return "Width requested by DirectDraw is too large.\0";
	case DDERR_UNSUPPORTED:
		return "Action not supported.\0";
	case DDERR_UNSUPPORTEDFORMAT:
		return "FOURCC format requested is unsupported by DirectDraw.\0";
	case DDERR_UNSUPPORTEDMASK:
		return "Bitmask in the pixel format requested is unsupported by DirectDraw.\0";
	case DDERR_VERTICALBLANKINPROGRESS:
		return "Vertical blank is in progress.\0";
	case DDERR_WASSTILLDRAWING:
		return "Informs DirectDraw that the previous Blt which is transfering information to or from this Surface is incomplete.\0";
	case DDERR_WRONGMODE:
		return "This surface can not be restored because it was created in a different mode.\0";
	case DDERR_XALIGN:
		return "Rectangle provided was not horizontally aligned on required boundary.\0";
	case D3DERR_BADMAJORVERSION:
		return "D3DERR_BADMAJORVERSION\0";
	case D3DERR_BADMINORVERSION:
		return "D3DERR_BADMINORVERSION\0";
	case D3DERR_EXECUTE_LOCKED:
		return "D3DERR_EXECUTE_LOCKED\0";
	case D3DERR_EXECUTE_NOT_LOCKED:
		return "D3DERR_EXECUTE_NOT_LOCKED\0";
	case D3DERR_EXECUTE_CREATE_FAILED:
		return "D3DERR_EXECUTE_CREATE_FAILED\0";
	case D3DERR_EXECUTE_DESTROY_FAILED:
		return "D3DERR_EXECUTE_DESTROY_FAILED\0";
	case D3DERR_EXECUTE_LOCK_FAILED:
		return "D3DERR_EXECUTE_LOCK_FAILED\0";
	case D3DERR_EXECUTE_UNLOCK_FAILED:
		return "D3DERR_EXECUTE_UNLOCK_FAILED\0";
	case D3DERR_EXECUTE_FAILED:
		return "D3DERR_EXECUTE_FAILED\0";
	case D3DERR_EXECUTE_CLIPPED_FAILED:
		return "D3DERR_EXECUTE_CLIPPED_FAILED\0";
	case D3DERR_TEXTURE_NO_SUPPORT:
		return "D3DERR_TEXTURE_NO_SUPPORT\0";
	case D3DERR_TEXTURE_CREATE_FAILED:
		return "D3DERR_TEXTURE_CREATE_FAILED\0";
	case D3DERR_TEXTURE_DESTROY_FAILED:
		return "D3DERR_TEXTURE_DESTROY_FAILED\0";
	case D3DERR_TEXTURE_LOCK_FAILED:
		return "D3DERR_TEXTURE_LOCK_FAILED\0";
	case D3DERR_TEXTURE_NOT_LOCKED:
		return "D3DERR_TEXTURE_NOT_LOCKED\0";
	case D3DERR_TEXTURE_LOCKED:
		return "D3DERR_TEXTURELOCKED\0";
	case D3DERR_TEXTURE_UNLOCK_FAILED:
		return "D3DERR_TEXTURE_UNLOCK_FAILED\0";
	case D3DERR_TEXTURE_LOAD_FAILED:
		return "D3DERR_TEXTURE_LOAD_FAILED\0";
	case D3DERR_MATRIX_CREATE_FAILED:
		return "D3DERR_MATRIX_CREATE_FAILED\0";
	case D3DERR_MATRIX_DESTROY_FAILED:
		return "D3DERR_MATRIX_DESTROY_FAILED\0";
	case D3DERR_MATRIX_SETDATA_FAILED:
		return "D3DERR_MATRIX_SETDATA_FAILED\0";
	case D3DERR_SETVIEWPORTDATA_FAILED:
		return "D3DERR_SETVIEWPORTDATA_FAILED\0";
	case D3DERR_MATERIAL_CREATE_FAILED:
		return "D3DERR_MATERIAL_CREATE_FAILED\0";
	case D3DERR_MATERIAL_DESTROY_FAILED:
		return "D3DERR_MATERIAL_DESTROY_FAILED\0";
	case D3DERR_MATERIAL_SETDATA_FAILED:
		return "D3DERR_MATERIAL_SETDATA_FAILED\0";
	case D3DERR_LIGHT_SET_FAILED:
		return "D3DERR_LIGHT_SET_FAILED\0";
	default:
		return "Unrecognized error value.\0";
	}
}

// FUNCTION: STARFLEETOP 0x006b9b00
fn_004021d1_Checksum::fn_004021d1_Checksum()
{
	m04 = -1;
}

// HYPOTHESIS: only these members of the class are known here.
namespace CryptoPP { class CRC32
{
public:
	virtual unsigned int DigestSize() const;
	virtual void Update( const unsigned char* input, unsigned int length );
	virtual void Final( unsigned char* digest );

	unsigned long field_04;	// the checksum so far
}; }

extern const unsigned long g_007b98a0[];	// the checksum's table

// FUNCTION: STARFLEETOP 0x006b9b10
unsigned int CryptoPP::CRC32::DigestSize() const
{
	return 4;
}

// HYPOTHESIS: only the destructor (0x006b9b40) and its deleting form are known.
class fn_006b9b20_object
{
public:
	void fn_006b9b40();
	fn_006b9b20_object* fn_006b9b20( unsigned int flags );
	fn_006b9b20_object* fn_006b9c20( unsigned int flags );
};

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
// FUNCTION: STARFLEETOP 0x006b9b20
fn_006b9b20_object* fn_006b9b20_object::fn_006b9b20( unsigned int flags )
{
	fn_006b9b40();
	if ( flags & 1 )
		operator delete( this );
	return this;
}

// MATCH-ONLY: the destructor, written as a member so that 0x006b9b20 calls it by this name.
// FUNCTION: STARFLEETOP 0x006b9b40
void fn_006b9b20_object::fn_006b9b40()
{
	*(void**) this = g_007b9cb4;
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006b9be0_Type
{
	~g_006b9be0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006b9be0 _$E3
g_006b9be0_Type g_006b9be0;

// HYPOTHESIS: a callback and its context, one of five at +0x190 (0x006b9cb0).
struct fn_006b9cb0_entry
{
	void (*m0)();
	void* m4;
};

// HYPOTHESIS: 0x448 bytes (0x006b9f20); only the members that function sets are known.
struct fn_006b9c80_object
{
	char m000[0x100];
	int m100;
	int m104;
	int m108;
	char m10c[0x84];
	fn_006b9cb0_entry m190[5];
	char m1b8[0x244];
	int m3fc;
	int m400;
	int m404;
	char m408[0x3c];
	int m444;
};

int fn_006b9f20( void* object );
int fn_006ba580( fn_006b9c80_object** handle, char* name );
void fn_006baac0( fn_006b9c80_object** handle, const char* text );
int fn_006bad30( fn_006b9c80_object** handle, const char*, const char*, const char*, int, int, int, void (*callback)(), void* context );

// HYPOTHESIS: what 0x006b9d00 and 0x006b9d90 pass to the callback: two words, both zero there.
struct fn_006b9d00_argument
{
	int m0;
	int m4;
};

typedef void (*fn_006b9d00_callback)( fn_006b9c80_object** handle, fn_006b9d00_argument* argument, void* context );
void fn_006bb790( fn_006b9c80_object** handle, int );

// FUNCTION: STARFLEETOP 0x006b9b50
void CryptoPP::CRC32::Update( const unsigned char* input, unsigned int length )
{
	while ( length-- )
		field_04 = g_007b98a0[ (unsigned char) field_04 ^ *input++ ] ^ ( field_04 >> 8 );
}

// FUNCTION: STARFLEETOP 0x006b9b90
void CryptoPP::CRC32::Final( unsigned char* digest )
{
	unsigned long value = ~field_04;
	for ( int i = 0; i < 4; ++i )
		digest[ i ] = (unsigned char) ( value >> ( i * 8 ) );
	field_04 = 0xffffffff;
}

// HYPOTHESIS: only these virtual functions are known; the name of slot 0 is not.
namespace CryptoPP { class HashModule
{
public:
	virtual void fn_vfunction0();
	virtual void Update( const unsigned char* input, unsigned int length );
	virtual void Final( unsigned char* digest );
	virtual void CalculateDigest( unsigned char* digest, const unsigned char* input, int length );
}; }

// FUNCTION: STARFLEETOP 0x006b9bf0
void CryptoPP::HashModule::CalculateDigest( unsigned char* digest, const unsigned char* input, int length )
{
	Update( input, length );
	Final( digest );
}

// MATCH-ONLY: stands in for a compiler-generated scalar deleting destructor with the
// destructor inlined; it stores the same vftable as 0x006b9b40.
// FUNCTION: STARFLEETOP 0x006b9c20
fn_006b9b20_object* fn_006b9b20_object::fn_006b9c20( unsigned int flags )
{
	*(void**) this = g_007b9cb4;
	if ( flags & 1 )
		operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006b9c40
int fn_006b9c40( void* object )
{
	if ( !object )
		return 2;
	return fn_006b9f20( object );
}

void fn_006ba060( void** handle );

// FUNCTION: STARFLEETOP 0x006b9c60
void fn_006b9c60( void* object )
{
	void** handle = (void**) object;
	if ( handle && *handle )
		fn_006ba060( handle );
}

// HYPOTHESIS: the second argument of 0x006ba580 is a string; only the null pointer is passed here.
// FUNCTION: STARFLEETOP 0x006b9c80
int fn_006b9c80( fn_006b9c80_object** handle )
{
	if ( !handle || !*handle )
		return 2;
	if ( (*handle)->m104 )
		return 0;
	return fn_006ba580( handle, 0 );
}

// FUNCTION: STARFLEETOP 0x006b9cb0
int fn_006b9cb0( void* object, int index, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	fn_006b9c80_object* data;
	if ( handle && ( data = *handle ) != 0 )
	{
		if ( index >= 0 && index < 5 )
		{
			data->m190[index].m0 = callback;
			data->m190[index].m4 = context;
			return 0;
		}
		fn_006baac0( handle, "Invalid func." );
	}
	return 2;
}

// FUNCTION: STARFLEETOP 0x006b9d00
int fn_006b9d00( void* object, const char* nickname, const char* email, const char* password, int a5, int a6, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( !handle || !*handle )
		return 2;
	if ( !callback )
	{
		fn_006baac0( handle, "No callback." );
		return 2;
	}
	if ( (*handle)->m104 )
	{
		fn_006b9d00_argument argument;
		memset( &argument, 0, sizeof( argument ) );
		( (fn_006b9d00_callback) callback )( handle, &argument, context );
		return 0;
	}
	return fn_006bad30( handle, nickname, email, password, a5, 0, a6, callback, context );
}

// FUNCTION: STARFLEETOP 0x006b9d90
int fn_006b9d90( void* object, const char* nickname, const char* email, const char* password, int a5, int a6, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( !handle || !*handle )
		return 2;
	if ( !callback )
	{
		fn_006baac0( handle, "No callback." );
		return 2;
	}
	if ( (*handle)->m104 )
	{
		fn_006b9d00_argument argument;
		memset( &argument, 0, sizeof( argument ) );
		( (fn_006b9d00_callback) callback )( handle, &argument, context );
		return 0;
	}
	return fn_006bad30( handle, nickname, email, password, a5, 1, a6, callback, context );
}

// FUNCTION: STARFLEETOP 0x006b9e20
void fn_006b9e20( void* object )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( handle && *handle && !(*handle)->m104 )
		fn_006bb790( handle, 1 );
}

// HYPOTHESIS: what 0x006b9e50 passes to the callback; the last word is zero there.
struct fn_006b9e50_argument
{
	int m00;
	char m04[0x34];
	int m38;
};

typedef void (*fn_006b9e50_callback)( fn_006b9c80_object** handle, fn_006b9e50_argument* argument, void* context );
int fn_006bbd10( fn_006b9c80_object** handle, const char* email, int, void (*callback)(), void* context );

// FUNCTION: STARFLEETOP 0x006b9e50
int fn_006b9e50( void* object, const char* email, int a3, void (*callback)(), void* context )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	if ( !handle || !*handle )
		return 2;
	if ( !callback )
	{
		fn_006baac0( handle, "No callback." );
		return 2;
	}
	if ( strlen( email ) >= 0x33 )
	{
		fn_006baac0( handle, "Email too long." );
		return 2;
	}
	if ( (*handle)->m104 )
	{
		fn_006b9e50_argument argument;
		memset( &argument, 0, sizeof( argument ) );
		strcpy( argument.m04, email );
		argument.m38 = 0;
		( (fn_006b9e50_callback) callback )( handle, &argument, context );
		return 0;
	}
	return fn_006bbd10( handle, email, a3, callback, context );
}

void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( fn_006b9c80_object** handle, const char* message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

// HYPOTHESIS: the original calls GetTickCount through its import thunk, not the import
// pointer, so it saw a prototype without dllimport.
extern "C" unsigned long __stdcall GetTickCount( void );
int fn_006ba0f0( fn_006b9c80_object** handle );
void fn_006ba060( fn_006b9c80_object** handle );
int fn_006bd130( fn_006b9c80_object** handle );
int fn_006bda10( fn_006b9c80_object** handle );
void fn_006bf560();

// FUNCTION: STARFLEETOP 0x006b9f20
int fn_006b9f20( void* object )
{
	fn_006b9c80_object** handle = (fn_006b9c80_object**) object;
	fn_006b9c80_object* data;
	int result;
	int i;

	*handle = 0;
	data = (fn_006b9c80_object*) malloc( sizeof( fn_006b9c80_object ) );
	if ( !data )
		return 1;
	memset( data, 0, sizeof( fn_006b9c80_object ) );
	data->m000[0] = 0;
	data->m3fc = 0;
	data->m100 = 1;
	data->m104 = 0;
	data->m108 = 0;
	if ( !fn_006bd130( &data ) )
	{
		operator delete( data );
		return 1;
	}
	data->m404 = 0;
	for ( i = 0; i < 5; i++ )
	{
		data->m190[i].m0 = 0;
		data->m190[i].m4 = 0;
	}
	data->m444 = 0;
	( (fn_006c9980_Message) LogThreadEvent )( &data, "\n\n\n\n\n*************\ngpiInitialize\n" );
	result = fn_006ba0f0( &data );
	if ( result )
	{
		fn_006ba060( &data );
		return result;
	}
	fn_006bf560();
	srand( GetTickCount() );
	result = fn_006bda10( &data );
	if ( result )
	{
		fn_006ba060( &data );
		return result;
	}
	*handle = data;
	return 0;
}
