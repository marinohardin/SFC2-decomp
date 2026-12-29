//	tCastMgr.h
//
//	The cast manager and its two containers.
//
#if !defined( tCastMgr_h )
#define tCastMgr_h

#include "Tiger/tFile.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_006780a0_map.h"
#include <vector>

// HYPOTHESIS: the map tCastMgr holds at +0x180. It is not this compiler's own std::map (0x10
// bytes, one static nil node): its tree keeps an allocator byte at +0, a comparison byte at +1,
// the head node at +4, a nil node of its own at +8, the multi flag at +0xc and the size at
// +0x10, and the constructor builds both nodes inline. Each node holds 8 bytes of value at +0xc.
struct fn_00675db0_map
{
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		long	first;
		long	second;
		char	color;
		char	isnil;
	};
	struct _Pr
	{
	};
	struct _A
	{
	};

	fn_00675db0_map( const _Pr& pred = _Pr(), const _A& al = _A() )
		: allocator( al ), key_compare( pred ), _Multi( false )
	{
		_Init();
	}
	// The original's out-of-line copy of this destructor is 0x006780a0.
	~fn_00675db0_map()
	{
		( (fn_006780a0_map *)this )->destroyMember();
	}
	void _Init()
	{
		_Nil = _Buynode( 0, 1 );
		_Nil->isnil = 1;
		_Nil->left = 0;
		_Nil->right = 0;
		_Head = _Buynode( _Nil, 0 );
		_Head->left = _Head;
		_Head->right = _Head;
		_Size = 0;
	}
	node* _Buynode( node* parent, char color )
	{
		node* s = (node*)operator new( sizeof( node ) );
		s->parent = parent;
		s->color = color;
		s->isnil = 0;
		return s;
	}

	_A	allocator;
	_Pr	key_compare;
	node*	_Head;
	node*	_Nil;
	bool	_Multi;
	unsigned int	_Size;
};

// HYPOTHESIS: the 0x34-byte entries of field_194: a file name, then its length at +0x30.
struct fn_00675fe0_Entry
{
	tString	name;
	char	field_28[0x8];
	unsigned int	length;
};

// HYPOTHESIS: the array tCastMgr holds at +0x194, laid out like std::vector (an allocator
// byte and three pointers).
struct fn_00675db0_vector
{
	struct _A
	{
		void deallocate( void* p, unsigned int )
		{
			operator delete( p );
		}
	};

	fn_00675db0_vector( const _A& al = _A() )
		: allocator( al ), _First( 0 ), _Last( 0 ), _End( 0 )
	{
	}
	~fn_00675db0_vector()
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = 0, _Last = 0, _End = 0;
	}
	void _Destroy( fn_00675fe0_Entry* first, fn_00675fe0_Entry* last )
	{
		for ( ; first != last; ++first )
			first->~fn_00675fe0_Entry();
	}

	_A	allocator;
	fn_00675fe0_Entry*	_First;
	fn_00675fe0_Entry*	_Last;
	fn_00675fe0_Entry*	_End;
};

// HYPOTHESIS: the layout is read from the constructor alone; the element types of the
// containers are not known yet.
class tCastMgr
{
public:
	tCastMgr();
	virtual void vfunction1();	// slot 0: 0x00676250 calls it there
	virtual ~tCastMgr();
	void* scalar_deleting_destructor(unsigned char flags);
	// MATCH-ONLY: throw(): the constructor (0x00675db0) sets no unwind state before this call.
	void fn_00675d90() throw();
	int fn_00675f90( unsigned int limit, int base );
	unsigned char fn_00675fe0( unsigned int pos );
	// HYPOTHESIS: opens a cast by its file's name (0x00672b60 passes "./Assets/Sprites/sprites.q3").
	unsigned char fn_00676250( char* name );
	void *fn_00677460( unsigned int id );	// HYPOTHESIS: counts a use of a sprite list and returns its data; 0x006777f0 ends it
	void fn_006777f0( unsigned int id );

	char	field_04[0x104];
	tBufFile	field_108;
	char	field_160[0x10];
	std::vector<void *>	field_170;
	fn_00675db0_map	field_180;
	fn_00675db0_vector	field_194;
	int	field_1a4;
};

// HYPOTHESIS: 0x1a8, the end of the last member; no allocation confirms it.
typedef char tCastMgr_size_is_0x1a8[ sizeof( tCastMgr ) == 0x1a8 ? 1 : -1 ];

#endif
