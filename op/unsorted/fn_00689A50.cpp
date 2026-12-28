// Unit:      unsorted/fn_00689A50.cpp
// Functions: 0x00689a50 to 0x00689f30, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tStream.h"
#include "unsorted/tAsset.h"
#include "unsorted/tTypefaceName.h"
#include "unsorted/tTableBox.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tMapDisplay__tMapFrame.h"

int fn_00675ec0( const tString &name );	// defined in unsorted/tCastMgr.cpp
extern tMainStage *g_00c690d0;

#ifndef max
#define max( a, b )	( ( ( a ) > ( b ) ) ? ( a ) : ( b ) )
#endif

class fn_0068a340_Value;
void fn_0068a340( fn_0068a340_Value *p, const fn_0068a340_Value &v );

// MATCH-ONLY: the library's _Construct and _Destroy for the entry, sent to the names the evidence
// gives their out-of-line copies: 0x0068a340 (claimed in unsorted/fn_0068A000.cpp with a class of
// its own that has the entry's layout) and 0x006210f0, one body for every class whose only member
// to destroy is a tString at +4, known as tTypefaceName's destructor.
namespace std
{
template<> inline void _Construct( c_00689740_Entry *_P, const c_00689740_Entry& _V )
{
	fn_0068a340( (fn_0068a340_Value *)_P, (const fn_0068a340_Value &)_V );
}

template<> inline void _Destroy( c_00689740_Entry *_P )
{
	((tTypefaceName *)_P)->~tTypefaceName();
}
}

// Makes the object of every cell, sizes the rows and columns to the largest object in them, and
// places the objects by the table's and each cell's alignment.
// FUNCTION: STARFLEETOP 0x00689a50
void tTableBox::fn_00689a50( tAsset *asset )
{
	field_48 = asset->field_04;
	tTableAsset *table = dynamic_cast< tTableAsset * >( asset );
	if ( table )
	{
		unsigned short gapX = table->field_66;
		unsigned short gapY = table->field_64;
		unsigned short rows = table->field_62;
		unsigned short columns = table->field_60;
		int r, c, n;

		tVisObject **cells = new tVisObject *[ rows * columns ];
		unsigned short *rowPos = new unsigned short[ rows ];
		unsigned short *columnPos = new unsigned short[ columns ];
		unsigned short *rowHeight = new unsigned short[ rows ];
		unsigned short *columnWidth = new unsigned short[ columns ];

		for ( c = 0; c < columns; c++ )
			columnWidth[ c ] = 0;
		for ( r = 0; r < rows; r++ )
			rowHeight[ r ] = 0;

		n = 0;
		for ( r = 0; r < rows; r++ )
		{
			for ( c = 0; c < columns; c++, n++ )
			{
				c_00689740_Entry &entry = table->field_6C[ n ];
				tVisObject *object = 0;
				int id;
				if ( entry.field_00 == 0 )
				{
					if ( entry.field_04.mStrLen() == 0 )
						goto made;
					id = fn_00675ec0( entry.field_04 );
				}
				else
					id = fn_0067cc50( entry.field_00 );
				object = g_00c690d0 ? g_00c690d0->fn_00674840( id, (tVisGroup *)(tVisObject *)this, 0, 0, -1 ) : 0;
made:
				cells[ n ] = object;
				if ( object )
				{
					rowHeight[ r ] = max( rowHeight[ r ], (unsigned short)object->field_34.mHeight() );
					columnWidth[ c ] = max( columnWidth[ c ], (unsigned short)object->field_34.mWidth() );
				}
			}
		}

		field_34.mSet( 0, 0, 0, 0 );

		short x = gapX;
		for ( c = 0; c < columns; c++ )
		{
			columnPos[ c ] = x;
			x += gapX + columnWidth[ c ];
		}
		field_34.right = x;

		short y = gapY;
		for ( r = 0; r < rows; r++ )
		{
			rowPos[ r ] = y;
			y += gapY + rowHeight[ r ];
		}
		field_34.bottom = y;

		int dx = 0;
		int dy = 0;
		switch ( table->field_68 & 3 )
		{
		case 3:
			dx = ( table->field_5C - field_34.right ) / 2;
			break;
		case 2:
			dx = table->field_5C - field_34.right;
			break;
		}
		field_34.right += dx;
		field_34.left += dx;
		switch ( table->field_68 & 0xc )
		{
		case 0xc:
			dy = ( table->field_5E - field_34.bottom ) / 2;
			break;
		case 8:
			dy = table->field_5E - field_34.bottom;
			break;
		}
		field_34.top += dy;
		field_34.bottom += dy;

		n = 0;
		for ( r = 0; r < rows; r++ )
		{
			for ( c = 0; c < columns; c++, n++ )
			{
				tVisObject *object = cells[ n ];
				if ( object )
				{
					int left = columnPos[ c ];
					int top = rowPos[ r ];
					int width = object->field_34.mWidth();
					int height = object->field_34.mHeight();
					switch ( table->field_6C[ n ].field_2C )
					{
					case 3:
						// MATCH-ONLY: slot 8 through the frame's declaration, whose parameters are ints: the
						// call zero-extends the width, which tObjBase::vfunction9 as declared does not give.
						( (tMapDisplay::tMapFrame *)(tObjBase *)object )->vfunction9( 0, 0, columnWidth[ c ], height );
						break;
					case 2:
						left += ( columnWidth[ c ] - width ) / 2;
						break;
					case 1:
						left += columnWidth[ c ] - width;
						break;
					}
					object->vfunction7( left + dx, top + dy );
				}
			}
		}

		( (tVisGroup *)(tVisObject *)this )->fn_0067d6a0( 0 );
	}
}

// FUNCTION: STARFLEETOP 0x00689f00
tStream& tStream::fn_00689f00( short& v )
{
	fn_slot2( &v, 2 );
	if ( fSwap )
	{
		unsigned short &u = (unsigned short &)v;
		u = (unsigned short)( ( u >> 8 ) | ( u << 8 ) );
	}
	return *this;
}

// The library's vector::insert( iterator, size_type, const T& ) for tTableAsset's entries.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00689f30
template<> void std::vector<c_00689740_Entry>::insert( c_00689740_Entry* _P, unsigned int _M, const c_00689740_Entry& _X )
{
	if ( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x00689f30 is inline, and this makes VC6 emit it.
void fn_00689f30_use( std::vector<c_00689740_Entry>* v, const c_00689740_Entry& value )
{
	void (std::vector<c_00689740_Entry>::*insert)( c_00689740_Entry*, unsigned int, const c_00689740_Entry& ) = &std::vector<c_00689740_Entry>::insert;
	(v->*insert)( v->end(), 1, value );
}
