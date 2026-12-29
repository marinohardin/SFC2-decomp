//	tTextEdit.h: name from the RTTI; original file unknown.

#ifndef tTextEdit_h
#define tTextEdit_h 1

#define TCONTROL_SLOT46_TAKES_POINT	// MATCH-ONLY: see tControl.h
#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee
#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/c_00684c00.h"

// HYPOTHESIS: only the members the functions written so far need.
// Vftables 0x007b8b1c, and 0x007b8bdc for the tVisNotifiee part at +0xe4.
class tTextEdit : public tControl, public tVisNotifiee
{
public:
	tTextEdit();	// 0x00697160
	virtual ~tTextEdit();	// 0x00698480
	void *scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction37( tAsset *asset );	// 0x00697230
	virtual bool vfunction31( c_tListBox_Base_Event *event );	// 0x00697b70: handles the keys (type 8)
	virtual void vfunction44( tPoint pt );	// 0x00697cb0
	virtual void vfunction45( tPoint pt );	// 0x00697d80
	virtual void vfunction46( tPoint pt );	// 0x00697da0
	virtual void *vfunction23();	// 0x00698540: the text
	virtual void vfunction8( const tRect *area );	// 0x00697fd0: draws
	virtual void vfunction1( long param_1 );	// 0x00697560, the tVisNotifiee part's

	// HYPOTHESIS: the types; 0x00697560 hands the first's result to the second.
	int fn_00697380();
	void fn_00697400( int value );
	void fn_006973e0();	// HYPOTHESIS: the set step's caller; its name is not known
	// HYPOTHESIS: 0x00698550 is tVisObject's slot 24 (the symbol table lists it from the vftable);
	// it sets the text.
	virtual void vfunction24( const tString &s );

	// HYPOTHESIS: the width of the first count characters of the text, in its font.
	int fn_00697470( unsigned short count );
	// HYPOTHESIS: turns an x inside the control into a position in the text.
	short fn_006974f0( int x );
	// HYPOTHESIS: what they do is unknown; the key handler (0x00697b70) calls them with the key
	// and returns what they return. The last two may set the flag that asks for 0x00697790.
	bool fn_006975a0( int key );
	bool fn_00697790();
	bool fn_006978b0( int key, int *flag );
	bool fn_00697a40( int key, int *flag );

	// HYPOTHESIS: what they draw is unknown; 0x00697fd0 calls the first before the text and the
	// second after it, when slot 10 answers.
	void fn_00697e20( const tRect *area );
	void fn_00697f10( const tRect *area );

	// HYPOTHESIS: names and types unknown; the constructor builds the first four and clears the rest.
	fn_0068a440_Object field_114;
	c_00684c00 field_150;
	c_00684c00 field_180;
	tString field_1b0;
	unsigned short field_1d8;	// HYPOTHESIS: one end of the selection
	unsigned short field_1da;	// HYPOTHESIS: the other end
	bool field_1dc;
	bool field_1dd;
	unsigned short field_1de;	// the constructor leaves it alone; 0x00697cb0 sets it to field_1e0
	unsigned short field_1e0;	// HYPOTHESIS: the caret's position
	unsigned short field_1e2;	// HYPOTHESIS: the most characters the text may have, 0 for no limit
};

#endif	// tTextEdit_h
