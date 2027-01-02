#if !defined( ParseSFCSoundTable_h )
#define ParseSFCSoundTable_h

#include "unsorted/fn_0050e501_owner.h"

// HYPOTHESIS: size 0x1c, from the first member of ParseSFCSoundTable the destructor frees. The
// vtable (0x007aaf4c) is not fully declared: only the slots ParseSFCSoundTable's declaration
// needs are here, and which of them the base introduces is a guess apart from slots 3 to 9,
// which ParseSFCSoundTable inherits.
class ParseTabData
{
public:
	// The nested node classes are named by RTTI (vtables 0x007aaf90, 0x007aaf88, 0x007aaf78,
	// 0x007aaf80); each vtable has one slot, the deleting destructor.

	// Size 0xc: ~OutlineNode (0x0050e4b6) deletes the chain from +0x8, linked through +0x4, and
	// clears both; StringNode's constructor (0x0050e166) clears both first, inline.
	class OutlineNode
	{
	public:
		OutlineNode() : field_0004( 0 ), field_0008( 0 ) {}
		virtual ~OutlineNode();

		// HYPOTHESIS: the next node of the same level (0x0050e379 walks rows through it)
		OutlineNode *field_0004;
		// HYPOTHESIS: the first node below this one (0x0050e379 walks a row's cells through it)
		OutlineNode *field_0008;
	};

	// Size 0x14: StringNode's constructor (0x0050e166) stores its first two arguments at +0xc and
	// +0x10 before its own member; 0x0050e379 compares them, unsigned, with a row and a column.
	// ~RowColNode (0x0050e1b0) only resets the vtable; ~StringNode (0x0050e1f3) inlines it.
	class RowColNode : public OutlineNode
	{
	public:
		RowColNode( unsigned long param_1, unsigned long param_2 ) : field_000c( param_1 ), field_0010( param_2 ) {}
		virtual ~RowColNode();

		// HYPOTHESIS: the row
		unsigned long field_000c;
		// HYPOTHESIS: the column (ParseSFCSoundTable reads it as the key, +0x10)
		unsigned long field_0010;
	};

	// Size 0x18: the value at +0x14, read as a number by 0x0050e40a (columns of kind 2). Its
	// deleting destructor (0x0050e1bb, which RowColNode's vtable shares) calls ~RowColNode, so it
	// declares no destructor of its own.
	class IntNode : public RowColNode
	{
	public:
		IntNode( unsigned long param_1, unsigned long param_2, long param_3 );

		long field_0014;

		// MATCH-ONLY: the scalar deleting destructor, written out as a member.
		IntNode* scalar_deleting_destructor( unsigned char flags );
	};

	// Size 0x18: the constructor (0x0050e166) allocates strlen + 1 bytes and copies its third
	// argument to +0x14; ~StringNode (0x0050e1f3) frees it and clears it.
	class StringNode : public RowColNode
	{
	public:
		StringNode( unsigned long param_1, unsigned long param_2, const char *param_3 );
		virtual ~StringNode();

		char *field_0014;
	};

	// HYPOTHESIS: the class of the first member: the constructor (0x0050df10) clears it and the
	// destructor (0x0050df7e) calls 0x0050e501 on it after its own body.
	// MATCH-ONLY: it converts to and from the pointer types the table's other functions use.
	class fn_0050e501_head
	{
	public:
		fn_0050e501_head() : head( 0 ) {}
		~fn_0050e501_head() { ( (fn_0050e501_owner *)this )->fn_0050e501(); }
		operator char *() const { return head; }
		operator RowColNode *() const { return (RowColNode *)head; }
		void operator=( char *p ) { head = p; }

		char *head;
	};

	ParseTabData();
	~ParseTabData();

	// Reads the named file and passes its text to vfunction2; answers the byte vfunction2 answered,
	// or 0 when the file was not read (0x0050dfa3).
	virtual char vfunction1( const char *param_1 );
	virtual char vfunction2( const char *param_1 );
	// HYPOTHESIS: takes a key and the kind of its value; ParseSFCSoundTable's constructor
	// (0x0050e577) calls it once per key. 0x0050e340 reads the key as 16 bits (movzx) and answers
	// a byte.
	virtual char vfunction3( unsigned short param_1, long param_2 );
	virtual void vfunction4( char param_1 );
	virtual void vfunction5( char param_1 );
	virtual void vfunction6( char param_1 );
	// HYPOTHESIS: slots 6 and 7 (0x0050e40a, 0x0050e3be) take a row, a column and an out
	// value; they find the node (0x0050e379), store its +0x14 and answer whether it was found.
	// Slot 6 throws unless the column's kind is 2 (a number), slot 7 throws if it is above 1.
	virtual char vfunction7( unsigned long param_1, unsigned long param_2, long *param_3 );
	virtual char vfunction8( unsigned long param_1, unsigned long param_2, char **param_3 );
	// HYPOTHESIS: the number of rows (0x0050d503 compares a row with it, unsigned).
	virtual unsigned long vfunction9();
	// HYPOTHESIS: takes a cell's text, the text's end (where it writes the terminator), the row, the
	// column and the node added last; answers the new node (0x0050ea68 passes it on to fn_0050e6b2)
	virtual char *vfunction10( const char *param_1, char *param_2, long param_3, long param_4, long param_5 );

	// Grows field_0008 to at least param_1 entries (0x0050e340 passes the key + 100).
	// HYPOTHESIS: a member of this class that answers a byte
	char fn_0050e456( unsigned long param_1 );

	// HYPOTHESIS: a member (0x0050e3be calls it with its own this); finds the node at a row and column
	RowColNode *fn_0050e379( unsigned long param_1, unsigned long param_2 );

	// HYPOTHESIS: the first row of the parsed table (0x0050e7f1); next row at +0x4 of a row,
	// next node of the same row at +0x8, key at +0x10, value at +0x14
	fn_0050e501_head field_0004;
	// The kind of each key's value, field_000c entries: vfunction3 (0x0050e340) stores into it,
	// 0x0050e456 grows it, ~ParseTabData (0x0050df7e) frees it.
	long *field_0008;
	unsigned long field_000c;
	// HYPOTHESIS: two flags ParseSFCSoundTable's constructor sets
	char field_0010;
	char field_0011;
	// 0x0050df70 stores the third byte flag at +0x12.
	char field_0012;
	char pad_0013[0x1];
	// HYPOTHESIS: the number of rows; vfunction10 (0x0050e02d) keeps it above every row it adds.
	unsigned long field_0014;
	// HYPOTHESIS: the row 0x0050e379 found last; it starts its search there.
	char *field_0018;
};

// Inline: vfunction10 (0x0050e02d) holds its body.
inline ParseTabData::IntNode::IntNode( unsigned long param_1, unsigned long param_2, long param_3 )
	: RowColNode( param_1, param_2 )
{
	field_0014 = param_3;
}

// Inline: ~StringNode (0x0050e1f3) holds its body.
// FUNCTION: STARFLEETOP 0x0050e1b0
inline ParseTabData::RowColNode::~RowColNode()
{
}

typedef char ParseTabData_OutlineNode_size_is_0xc[ sizeof( ParseTabData::OutlineNode ) == 0xc ? 1 : -1 ];
typedef char ParseTabData_RowColNode_size_is_0x14[ sizeof( ParseTabData::RowColNode ) == 0x14 ? 1 : -1 ];
typedef char ParseTabData_IntNode_size_is_0x18[ sizeof( ParseTabData::IntNode ) == 0x18 ? 1 : -1 ];
typedef char ParseTabData_StringNode_size_is_0x18[ sizeof( ParseTabData::StringNode ) == 0x18 ? 1 : -1 ];
typedef char ParseTabData_size_is_0x1c[ sizeof( ParseTabData ) == 0x1c ? 1 : -1 ];

// HYPOTHESIS: size 0x3c, from its place in tSndMgr_Miles (+0x1f24 up to the next member at
// +0x1f60); most fields are not known yet. The vtable (0x007aaf98) has 21 slots. Only the
// slots tSndMgr_Miles calls carry parameters.
class ParseSFCSoundTable : public ParseTabData
{
public:
	ParseSFCSoundTable();
	~ParseSFCSoundTable();

	virtual char vfunction1( const char *param_1 );
	virtual char vfunction2( const char *param_1 );
	virtual char *vfunction10( const char *param_1, char *param_2, long param_3, long param_4, long param_5 );

	// HYPOTHESIS: slots 11 to 19 take a sound id; tSndMgr_Miles::vfunction29 (0x0050f2fc) reads
	// from them the file name, a looping flag, a priority, two ranges and a group with its limit.
	virtual const char *vfunction11( long param_1 );
	virtual long vfunction12( long param_1 );
	virtual char vfunction13( long param_1 );
	virtual long vfunction14( long param_1 );
	virtual long vfunction15( long param_1 );
	virtual char vfunction16( long param_1, unsigned long *param_2, unsigned long *param_3 );
	virtual char vfunction17( long param_1, unsigned long *param_2, unsigned long *param_3 );
	virtual long vfunction18( long param_1 );
	virtual unsigned long vfunction19( long param_1, char *param_2 );
	// HYPOTHESIS: takes a 1-based chain number of field_0024; answers the value under key 5
	virtual long vfunction20( unsigned long param_1 );
	// HYPOTHESIS: takes the two zip directories of tSndMgr_Miles (sounds, voice)
	virtual void vfunction21( void *param_1, void *param_2 );

	// HYPOTHESIS: a member of this class (0x0050e7f1 calls it with its own this); takes the value
	// under key 13 of a row (0x0050e7f1) or the chain count field_002c (0x0050ea68), and the row.
	// Answers a byte: whether the row was stored.
	char fn_0050e6b2( long param_1, char *param_2 );

	// HYPOTHESIS: a member of this class; it lies among its functions and reads +0x1c and +0x20.
	// Returns the node of chain param_1 whose key is param_2.
	char *fn_0050e84e( unsigned long param_1, long param_2 );

	// HYPOTHESIS: two blocks the destructor frees. The first holds field_0020 chain heads
	// (0x0050e84e); the node type is not known (next node at +0x8, key at +0x10).
	char *field_001c;
	unsigned long field_0020;
	char *field_0024;
	unsigned long field_0028;
	// HYPOTHESIS: the number of chain heads in field_0024 (0x0050ea3b); nodes as in field_001c.
	unsigned long field_002c;
	char field_0030;
	char pad_0031[0x3];
	// HYPOTHESIS: the two zip directories vfunction21 (0x0050eafb) stores
	void *field_0034;
	void *field_0038;
};

typedef char ParseSFCSoundTable_size_is_0x3c[ sizeof( ParseSFCSoundTable ) == 0x3c ? 1 : -1 ];

#endif
