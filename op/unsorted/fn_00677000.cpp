#include <vector>
#include "unsorted/tAsset.h"
#include "Tiger/tstring.h"
#include "Tiger/tStream.h"
#include <utility>
#include "unsorted/tListBox_Base.h"	// HYPOTHESIS: the class of g_00c69100 is declared there for now
#include "unsorted/tScrollBar.h"	// c_tScrollBar_FieldA8
#include "unsorted/tCastMgr.h"
#include "unsorted/c_00692f60_Error.h"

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
void fn_00695180( void *p ) throw();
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

// HYPOTHESIS: 0x34-byte element: a string followed by a second, zero-initialised field group.
struct fn_00677bd0_Element
{
    tString name;
    int field_a;
    int field_b;
    int field_c;
    fn_00677bd0_Element();
    void fn_00677bf0(tStream* stream);
};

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
