#include <vector>
#include "unsorted/tAsset.h"
#include "Tiger/tstring.h"
#include "Tiger/tStream.h"
#include <utility>
#include "unsorted/tListBox_Base.h"	// HYPOTHESIS: the class of g_00c69100 is declared there for now
#include "unsorted/tScrollBar.h"	// c_tScrollBar_FieldA8
#include "unsorted/tCastMgr.h"
#include "unsorted/c_00692f60_Error.h"
#include "unsorted/fn_0067bfc0_vector.h"
#define FN_00677940_NO_VOID_VECTOR
#include "unsorted/fn_00677940_vector.h"

// HYPOTHESIS: element type unknown; 0x34 bytes per element, vector at this+0.
struct fn_00677b60_Element
{
    char pad[0x34];
};

class fn_00677b60_Owner
{
public:
    std::vector<fn_00677b60_Element> field_0;
    int fn_00677b60();
};

void *fn_00695150( int zero, int size );
int fn_00695180( void *p ) throw();
extern unsigned char g_00883ffa;	// HYPOTHESIS: set, the images read are byte-swapped

// HYPOTHESIS: the head of an image as the cast file holds it; the pixels follow, after 256
// colours when it has 8 bits a pixel.
struct fn_006770a0_Image
{
    short field_00;	// HYPOTHESIS: the width
    short field_02;	// HYPOTHESIS: the height
    short field_04;
    short field_06;
    short field_08;
    short field_0A;	// HYPOTHESIS: the bits of a pixel
    short field_0C;
    short field_0E;	// HYPOTHESIS: 2 when a table of 4-byte values, one a row, comes first
    unsigned long field_10;	// HYPOTHESIS: the size of the data in bytes
    unsigned short field_14[1];
};

// HYPOTHESIS: the original expands a 2-byte and a 4-byte swap here; their names are not known.
inline void fn_006770a0_swap2( unsigned short *p )
{
    unsigned short a = *p;
    *p = (unsigned short)( ( a >> 8 ) | ( a << 8 ) );
}

inline void fn_006770a0_swap4( unsigned short *p )
{
    unsigned short b = p[1];
    unsigned short a = p[0];
    p[0] = (unsigned short)( ( b >> 8 ) | ( b << 8 ) );
    p[1] = (unsigned short)( ( a >> 8 ) | ( a << 8 ) );
}

// FUNCTION: STARFLEETOP 0x00677060
c_00677060_Result *c_00c69100_Object::fn_00677060( int id )
{
    if (id != 0)
    {
        if ((unsigned int)id <= field_170.size())
            return (c_00677060_Result *)field_170[id - 1];
    }
    return 0;
}

// HYPOTHESIS: counts a use of an image and returns its data, which the first use reads from the
// cast file; throws when there is none.
// FUNCTION: STARFLEETOP 0x006770a0
c_tScrollBar_FieldA8 *c_00c69100_Object::fn_006770a0( int id )
{
    tBmpAsset *item = dynamic_cast<tBmpAsset *>( (tAsset *)fn_00677060( id ) );
    if ( item )
    {
        item->field_60++;
        if ( item->field_60 == 1 )
        {
            ( (tCastMgr *)this )->fn_00675fe0( id );
            item->field_66 = (int)fn_00695150( 0, item->field_5C );
            if ( item->field_66 )
            {
                tBufFile *file = &( (tCastMgr *)this )->field_108;
                file->mSeekSet( item->field_62 );
                if ( file->mRead( (void *)item->field_66, item->field_5C ) == item->field_5C )
                {
                    fn_006770a0_Image *image = (fn_006770a0_Image *)item->field_66;
                    if ( g_00883ffa )
                    {
                        fn_006770a0_swap2( (unsigned short *)&image->field_00 );
                        fn_006770a0_swap2( (unsigned short *)&image->field_02 );
                        fn_006770a0_swap2( (unsigned short *)&image->field_04 );
                        fn_006770a0_swap2( (unsigned short *)&image->field_06 );
                        fn_006770a0_swap2( (unsigned short *)&image->field_08 );
                        fn_006770a0_swap2( (unsigned short *)&image->field_0A );
                        fn_006770a0_swap2( (unsigned short *)&image->field_0C );
                        fn_006770a0_swap2( (unsigned short *)&image->field_0E );
                        fn_006770a0_swap4( (unsigned short *)&image->field_10 );
                        if ( image->field_0A == 8 )
                        {
                            unsigned short *p = image->field_14;
                            for ( int i = 0; i < 256; i++ )
                            {
                                fn_006770a0_swap2( p );
                                p++;
                            }
                            if ( image->field_0E == 2 )
                            {
                                unsigned short *row = image->field_14 + 256;
                                int count = image->field_02;
                                while ( count-- )
                                {
                                    fn_006770a0_swap4( row );
                                    row += 2;
                                }
                            }
                        }
                        else
                        {
                            switch ( image->field_0E )
                            {
                            case 2:
                                {
                                    unsigned short *p = image->field_14;
                                    int count = image->field_02;
                                    if ( image->field_0A == 32 )
                                        count *= 4;
                                    else
                                    {
                                        unsigned short *q = image->field_14 + count * 2;
                                        int left = ( image->field_10 >> 1 ) - count * 2;
                                        while ( left-- )
                                        {
                                            fn_006770a0_swap2( q );
                                            q++;
                                        }
                                    }
                                    while ( count-- )
                                    {
                                        fn_006770a0_swap4( p );
                                        p += 2;
                                    }
                                }
                                break;
                            default:
                                {
                                    unsigned short *p = image->field_14;
                                    int left = image->field_10 >> 1;
                                    while ( left-- )
                                    {
                                        fn_006770a0_swap2( p );
                                        p++;
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
                else
                {
                    fn_00695180( (void *)item->field_66 );
                    item->field_66 = 0;
                }
            }
        }
        if ( item->field_66 )
            return (c_tScrollBar_FieldA8 *)item->field_66;
    }
    int error = fn_006741e0( "tQ3Error_Q3CAST_ReadSprite" );
    static tString sEmpty( g_0083b344 );
    throw c_00692f60_Error( g_00c690d0 ? g_00c690d0->fn_006740f0( error ) : sEmpty, 1 );
}

// FUNCTION: STARFLEETOP 0x00677380
c_tScrollBar_FieldA8 *c_00c69100_Object::fn_00677380( int id )
{
    if (id != 0)
    {
        if ((unsigned int)id <= field_170.size())
        {
            tCastItem* item = dynamic_cast<tCastItem*>(static_cast<tAsset*>(field_170[id - 1]));
            if (item)
                return (c_tScrollBar_FieldA8 *)item->field_66;
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x006773e0
void c_00c69100_Object::fn_006773e0( int id )
{
    if (id != 0)
    {
        if ((unsigned int)id <= field_170.size())
        {
            tCastItem* item = dynamic_cast<tCastItem*>(static_cast<tAsset*>(field_170[id - 1]));
            if (item && item->field_60 != 0 && --item->field_60 == 0 && item->field_66 != 0)
            {
                fn_00695180((void*)item->field_66);
                item->field_66 = 0;
            }
        }
    }
}

// HYPOTHESIS: ends a use of a sprite list and, with the last one, of the images it names; an
// entry of type 1 names one image, one of type 2 the image and the two before it.
// FUNCTION: STARFLEETOP 0x006777f0
void tCastMgr::fn_006777f0( unsigned int id )
{
    if ( id != 0 && id <= field_170.size() )
    {
        tCastItem *item = dynamic_cast<tCastItem *>( (tAsset *)field_170[id - 1] );
        if ( item && item->field_60 != 0 && --item->field_60 == 0 && item->field_66 != 0 )
        {
            unsigned char *p = (unsigned char *)item->field_66;
            unsigned int count = *(unsigned short *)p;
            p += 0xc;
            for ( unsigned int i = 0; i < count; i++ )
            {
                unsigned char left = *p++;
                while ( left-- > 0 )
                {
                    p++;
                    unsigned short type = *(unsigned short *)p;
                    unsigned short image = (unsigned short)fn_00675f90( id, *(unsigned short *)( p + 2 ) );
                    switch ( type )
                    {
                    case 2:
                        ( (c_00c69100_Object *)this )->fn_006773e0( image );
                        ( (c_00c69100_Object *)this )->fn_006773e0( image - 1 );
                        ( (c_00c69100_Object *)this )->fn_006773e0( image - 2 );
                        break;
                    case 1:
                        ( (c_00c69100_Object *)this )->fn_006773e0( image );
                        break;
                    }
                    p += 8;
                }
            }
            fn_00695180( (void *)item->field_66 );
            item->field_66 = 0;
        }
    }
}

// FUNCTION: STARFLEETOP 0x00677940
inline unsigned int std::vector<tCoopThread*>::size() const
{
    return _First == 0 ? 0 : _Last - _First;
}

namespace std {
// The out-of-line element copy construction 0x0067c520 (the library's _Construct).
void _Construct( CryptoPP::ProjectivePoint* dest, const CryptoPP::ProjectivePoint& src );
// The library's fill (0x0067c3d0) and copy_backward (0x0067c410) of these elements.
template<> void fill( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L, const CryptoPP::ProjectivePoint& _X );
template<> CryptoPP::ProjectivePoint* copy_backward( CryptoPP::ProjectivePoint* _F, CryptoPP::ProjectivePoint* _L,
    CryptoPP::ProjectivePoint* _X );
}
template<> void std::vector<CryptoPP::ProjectivePoint>::_Ufill( CryptoPP::ProjectivePoint* _F, unsigned int _N,
    const CryptoPP::ProjectivePoint& _X );

// MATCH-ONLY: the original calls _Ufill out of line (0x0067c000); a call through a pointer to it does.
typedef std::vector<CryptoPP::ProjectivePoint> fn_00677960_vector;
typedef void ( fn_00677960_vector::*fn_00677960_fill )( CryptoPP::ProjectivePoint*, unsigned int,
    const CryptoPP::ProjectivePoint& );

// MATCH-ONLY: 0x00677b90 is claimed as a free __stdcall function; the original calls it as a member
// of the vector (the library's _Destroy) and loads ecx.
typedef void ( fn_00677960_vector::*fn_00677960_destroy )( CryptoPP::ProjectivePoint*, CryptoPP::ProjectivePoint* );
void __stdcall fn_00677b90(std::pair<const tString, int>* first, std::pair<const tString, int>* last);
static inline fn_00677960_destroy fn_00677960_Destroy( void ( __stdcall *function )( std::pair<const tString, int>*,
    std::pair<const tString, int>* ) )
{
    union
    {
        void ( __stdcall *function )( std::pair<const tString, int>*, std::pair<const tString, int>* );
        fn_00677960_destroy member;
    } destroy;
    destroy.function = function;
    return destroy.member;
}

// MATCH-ONLY: never called; takes the address of the specialization below so that VC6 emits it.
void fn_00677960_emit( std::vector<CryptoPP::ProjectivePoint> *v, const CryptoPP::ProjectivePoint& x )
{
    typedef std::vector<CryptoPP::ProjectivePoint> tVector;
    CryptoPP::ProjectivePoint* ( tVector::*insert )( CryptoPP::ProjectivePoint*,
        const CryptoPP::ProjectivePoint& ) = &tVector::insert;
    ( v->*insert )( 0, x );
}

// The library's insert of one element, with its insert of a count of elements expanded.
// FUNCTION: STARFLEETOP 0x00677960
template<> CryptoPP::ProjectivePoint* std::vector<CryptoPP::ProjectivePoint>::insert( CryptoPP::ProjectivePoint* _P,
    const CryptoPP::ProjectivePoint& _X )
{
    size_type _O = _P - begin();
    const size_type _M = 1;
    if ( _End - _Last < _M )
    {
        size_type _N = size() + ( _M < size() ? size() : _M );
        iterator _S = allocator.allocate( _N, (void *)0 );
        iterator _F = _First;
        iterator _Q = _S;
        for ( ; _F != _P; ++_Q, ++_F )
            std::_Construct( _Q, *_F );
        std::_Construct( _Q, _X );
        ( (fn_0067bfc0_vector *)this )->fn_0067bfc0( _P, _Last, _Q + _M );
        ( this->*fn_00677960_Destroy( fn_00677b90 ) )( _First, _Last );
        allocator.deallocate( _First, _End - _First );
        _End = _S + _N;
        _Last = _S + ( (fn_00677b60_Owner *)this )->fn_00677b60() + _M;
        _First = _S;
    }
    else if ( _Last - _P < _M )
    {
        ( (fn_0067bfc0_vector *)this )->fn_0067bfc0( _P, _Last, _P + _M );
        fn_00677960_fill fill_raw = &fn_00677960_vector::_Ufill;
        ( this->*fill_raw )( _Last, _M - ( _Last - _P ), _X );
        std::fill( _P, _Last, _X );
        _Last += _M;
    }
    else
    {
        ( (fn_0067bfc0_vector *)this )->fn_0067bfc0( _Last - _M, _Last, _Last );
        std::copy_backward( _P, _Last - _M, _Last );
        std::fill( _P, _P + _M, _X );
        _Last += _M;
    }
    return begin() + _O;
}

// FUNCTION: STARFLEETOP 0x00677b60
int fn_00677b60_Owner::fn_00677b60()
{
    return field_0.size();
}

// FUNCTION: STARFLEETOP 0x00677b90
void __stdcall fn_00677b90(std::pair<const tString, int>* first, std::pair<const tString, int>* last)
{
    // HYPOTHESIS: elements are string/int pairs, as the destructor symbol at the callee says.
    typedef std::pair<const tString, int> tPair;
    // HYPOTHESIS: the elements are 0x34 bytes, a pair followed by 8 more bytes.
    for (; first != last; first = (tPair*)((char*)first + 0x34))
        first->~tPair();
}

#include "unsorted/tFileStream.h"

// FUNCTION: STARFLEETOP 0x00677bc0
long tFileStream::fn_00677bc0()
{
    return fFile->mFilePos();
}

#include "unsorted/fn_00677bd0_Element.h"










// FUNCTION: STARFLEETOP 0x00677bd0
fn_00677bd0_Element::fn_00677bd0_Element()
{
    field_b = 0;
    field_a = 0;
    field_c = 0;
}

// FUNCTION: STARFLEETOP 0x00677bf0
void fn_00677bd0_Element::fn_00677bf0(tStream* stream)
{
    tStream& s = *stream >> name;
    unsigned short* p = (unsigned short*)&field_a;
    s.fn_slot2(p, 4);
    if (s.fSwap)
    {
        unsigned short hi = p[1];
        unsigned short lo = p[0];
        p[0] = (unsigned short)((hi >> 8) | (hi << 8));
        p[1] = (unsigned short)((lo >> 8) | (lo << 8));
    }
    p = (unsigned short*)&field_b;
    s.fn_slot2(p, 4);
    if (s.fSwap)
    {
        unsigned short hi = p[1];
        unsigned short lo = p[0];
        p[0] = (unsigned short)((hi >> 8) | (hi << 8));
        p[1] = (unsigned short)((lo >> 8) | (lo << 8));
    }
    p = (unsigned short*)&field_c;
    s.fn_slot2(p, 4);
    if (s.fSwap)
    {
        unsigned short hi = p[1];
        unsigned short lo = p[0];
        p[0] = (unsigned short)((hi >> 8) | (hi << 8));
        p[1] = (unsigned short)((lo >> 8) | (lo << 8));
    }
}

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x00677d00
tAsset* tAsset::fn_00677d00( unsigned int flags )
{
	this->tAsset::~tAsset();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()

// MATCH-ONLY: makes VC6 emit size, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
unsigned int fn_emit_00677940( const std::vector<tCoopThread*>& threads ) { return threads.size(); }
#pragma inline_depth()
