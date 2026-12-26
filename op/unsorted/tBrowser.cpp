// Unit:      unsorted/tBrowser.cpp
// Functions: 0x0068af90 to 0x0068b320, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define fn_tBrowser_cpp 1	// MATCH-ONLY: tVisObject.h declares 0x0068b7d0 for this unit
#include "unsorted/tBrowser.h"
#include "unsorted/tHtmlParser.h"	// fn_0068d830_Item
#include "unsorted/fn_0068edd0_owner.h"
#include "unsorted/tAsset.h"	// tBrowserAsset

// HYPOTHESIS: loads a page into the browser named, or into the one given when the name is empty.
tBrowser *fn_0068b3d0( tString page, tString name, tBrowser *browser );

// FUNCTION: STARFLEETOP 0x0068af90
tBrowser::tBrowser()
{
	field_64 = 0;
	field_90 = 0;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x0068b030
tBrowser *tBrowser::scalar_deleting_destructor( unsigned char flags )
{
	this->tBrowser::~tBrowser();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0068b050
tBrowser::~tBrowser()
{
	if ( field_90 )
		delete field_90;
}

// FUNCTION: STARFLEETOP 0x0068b120
void tBrowser::fn_0068b120()
{
	if ( field_90 )
	{
		delete field_90;
		field_90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0068b140
void tBrowser::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tBrowserAsset *browserAsset = dynamic_cast< tBrowserAsset * >( asset );
	if ( asset )
	{
		field_34.mSet( 0, 0, browserAsset->field_5C, browserAsset->field_5E );
		field_64 = browserAsset->field_88;
		fn_0068b3d0( browserAsset->field_60, "", this );
	}
}

// FUNCTION: STARFLEETOP 0x0068b200
bool tBrowser::vfunction31( c_tListBox_Base_Event *event )
{
	if ( event->field_00 < 1 || event->field_00 > 7 || !field_90 )
		return false;

	int		x = event->field_04;
	int		y = event->field_08;
	bool	inside = vfunction36( x, y );
	bool	handled = false;

	switch ( event->field_00 )
	{
		case 1:
			handled = inside != 0;
			break;

		case 4:
			if ( field_90 )
			{
				if ( inside )
				{
					short	left = x - field_34.left;
					short	top = y - field_34.top;
					fn_0068edd0_owner	*link = field_90->fn_0068ebe0( tPoint( left, top ) );
					if ( link )
						fn_0068b3d0( *link->fn_006a9ea0(), *(tString *)link->fn_0068edd0(), this );
					handled = true;
				}
				else
					handled = false;
			}
			break;

		default:
			return false;
	}
	return handled;
}

// FUNCTION: STARFLEETOP 0x0068b320
void tBrowser::vfunction8( const tRect *area )
{
	if ( field_90 && field_10 )
	{
		tRect	rect( field_34 );
		rect.mClip( area );
		if ( !rect.mIsEmpty() )
			field_90->fn_0068d7a0( field_14, field_34.fn_0068b7d0(), area, field_64 & 1 );
	}
}
