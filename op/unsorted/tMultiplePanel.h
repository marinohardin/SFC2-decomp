//	tMultiplePanel.h: tMultiplePanel, the area 6 panel that steps through several weapons.
// Evidence:  RTTI; vtable 0x007a07e4 (nine slots: tArea6Panel's seven, slots 4 and 5
//            overridden, two added); the factory 0x0048f0e0 allocates 0x14 bytes for each
//            multiple panel; 0x00493855 walks the weapon array at +0xc with the index at +0x10
//            (original file unknown)

#ifndef tMultiplePanel_h
#define tMultiplePanel_h 1

#include "unsorted/tArea6Panel.h"

class tBaseWeapon;

class tMultiplePanel : public tArea6Panel
{
public:
	tMultiplePanel();									// 0x0049367a
	virtual void vfunction5( int *p );					// slot 4, 0x00493891
	// 0x0048f67f: calls slot 7.
	virtual void vfunction6();							// slot 5
	virtual void vfunction8();							// slot 7, 0x00493726
	// 0x00493855: the next weapon from the index on whose byte at +0x136 is set, or 0; an
	// argument of 0 starts again at the first.
	virtual tBaseWeapon *vfunction9( int n );			// slot 8

	tBaseWeapon **field_0c;		// 25 weapons (0x19)
	int field_10;				// the index into field_0c
};
typedef char tMultiplePanel_size_is_0x14[ sizeof( tMultiplePanel ) == 0x14 ? 1 : -1 ];

#endif // tMultiplePanel_h
