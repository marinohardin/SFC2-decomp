#include "Tiger/tstring.h"
#include <new>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_008f5170.h"
#include "unsorted/fn_00571a58_owner.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tObject_0040ce21.h"
class tObject;
class fn_005bbd03_elem;
// fn_00425066_tree is in unsorted/fn_00425066_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_00425066_tree.h"

#include <algorithm>
#include <vector>
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042500f
template<> std::vector< tString >::iterator std::vector< tString >::erase( iterator first, iterator last )
{
	tString *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042500f_use( std::vector< tString >& v )
{
	tString* (std::vector< tString >::*range_erase)( tString*, tString* ) = &std::vector< tString >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}









// FUNCTION: STARFLEETOP 0x00425066
void fn_00425066_tree::fn_00425066(node* n)
{
	for (node* y = n; n != fNil; n = y) {
		fn_00425066(y->right);
		y = y->left;
		n->value.~fn_00425066_value();
		operator delete(n);
	}
}

// FUNCTION: STARFLEETOP 0x0042509e
void fn_00425066_tree::fn_0042509e()
{
	node* n = (node*)operator new(sizeof(node));
	n->parent = 0;
	n->color = 1;
	n->isnil = 0;
	fNil = n;
	fNil->isnil = 1;
	fNil->left = 0;
	fNil->right = 0;
	node* sentinel = fNil;
	node* h = (node*)operator new(sizeof(node));
	h->parent = sentinel;
	h->color = 0;
	h->isnil = 0;
	fHead = h;
	h->left = h;
	fHead->right = fHead;
	fSize = 0;
}

// fn_0042511e_tree is in unsorted/fn_0042511e_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0042511e_tree.h"




















// FUNCTION: STARFLEETOP 0x004250ee
void fn_00425066_tree::fn_004250ee(node* n)
{
	for (node* y = n; n != fNil; n = y) {
		fn_004250ee(y->right);
		y = y->left;
		operator delete(n);
	}
}

// FUNCTION: STARFLEETOP 0x0042511e
void fn_0042511e_tree::fn_0042511e()
{
	node* n = (node*)operator new(sizeof(node));
	n->parent = 0;
	n->color = 1;
	n->isnil = 0;
	fNil = n;
	fNil->isnil = 1;
	fNil->left = 0;
	fNil->right = 0;
	node* sentinel = fNil;
	node* h = (node*)operator new(sizeof(node));
	h->parent = sentinel;
	h->color = 0;
	h->isnil = 0;
	fHead = h;
	h->left = h;
	fHead->right = fHead;
	fSize = 0;
}

// The library's _Construct for this element is defined below, at 0x004253f4.




namespace std { template<> inline void _Construct( tString* _P, const tString& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for tString.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042516e
template<> void std::vector< tString >::insert( iterator _P, size_type _M, const tString& _X )
{
	if( _End - _Last < _M )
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
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x0042516e is inline, and this makes VC6 emit it.
void fn_0042516e_use( std::vector< tString >* v, const tString& value )
{
	void (std::vector< tString >::*insert)( tString*, unsigned int, const tString& ) = &std::vector< tString >::insert;
	(v->*insert)( v->end(), 1, value );
}

#include "unsorted/fn_004253c2_iterator.h"

























// FUNCTION: STARFLEETOP 0x004253c2
void fn_004253c2_iterator::fn_004253c2()
{
	if (!fNode->right->isnil)
		fNode = fn_Min(fNode->right);
	else {
		node* p;
		while (fNode == (p = fNode->parent)->right)
			fNode = p;
		if (fNode->right != p)
			fNode = p;
	}
}








// The library's _Construct for a tString. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x004253f4
template<> inline void std::_Construct( tString* _P, const tString& _V )
{
	new ((void*)_P) tString(_V);
}

// HYPOTHESIS: globals are a char and three longs/pointers; the char store reads an uninitialized local, as the original does.
struct fn_004255b5_vector
{
	char fAlloc;
	unsigned int* fFirst;
	unsigned int* fLast;
	unsigned int* fEnd;

	void fn_00425ed6(unsigned int* first, unsigned int* last);
};
#include "unsorted/g_008f5188_Owner.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00425436
void fn_00425436()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008f5198; its name is not known.
// FUNCTION: STARFLEETOP 0x00425447
tMatrix g_008f5198;

// FUNCTION: STARFLEETOP 0x0042548c
// FUNCTION: STARFLEETOP 0x00425480
// FUNCTION: STARFLEETOP 0x00425463
fn_005717f7_vector g_008f5188_Owner::g_008f5188;

// HYPOTHESIS: a singly linked list of nodes (id +0, next +4, two words at +8 and +0xc); this
// removes the node with the given id unless it is unchanged and no force was asked for.
struct fn_004254a7_list
{
	struct node
	{
		int mID;
		node* mNext;
		int mValue;
		int mStamp;
		node() : mID(0), mNext(0), mValue(-1), mStamp(0) {}
	};
	void fn_004254a7(int id, int value, char force);
	void fn_00425501(int id, int value);

	node* fHead;
};

extern int g_00c7c140;

// FUNCTION: STARFLEETOP 0x004254a7
void fn_004254a7_list::fn_004254a7(int id, int value, char force)
{
	node* p = fHead;
	node* prev = 0;
	for (;;) {
		if (p == 0)
			return;
		if (p->mID == id)
			break;
		node* next = p->mNext;
		prev = p;
		p = next;
	}
	if (force == 0 && value != 2 && p->mStamp == g_00c7c140 && p->mValue == value)
		return;
	if (prev != 0)
		prev->mNext = p->mNext;
	else
		fHead = p->mNext;
	p->mNext = 0;
	operator delete(p);
}

// FUNCTION: STARFLEETOP 0x00425501
void fn_004254a7_list::fn_00425501(int id, int value)
{
	if (id != 0) {
		node* p = fHead;
		while (p != 0) {
			if (p->mID == id) {
				p->mStamp = g_00c7c140;
				p->mValue = value;
				return;
			}
			p = p->mNext;
		}
		node* n = new node;
		n->mStamp = g_00c7c140;
		n->mID = id;
		n->mValue = value;
		n->mNext = fHead;
		fHead = n;
	}
}

// HYPOTHESIS: a constructor of a 0x10-byte object owning a 0x100 by 0x100 table of 0x80000 bytes
// (0x10000 elements of 8 bytes, each built by the constructor at 0x005298a6).
struct fn_0042556b_element
{
	fn_0042556b_element() throw();
	char fPad[8];
};

struct fn_0042556b_table
{
	fn_0042556b_table() throw();
	~fn_0042556b_table() throw();

	fn_0042556b_element* fElements;
	int fWidth;
	int fHeight;
	int fDepth;
};

// FUNCTION: STARFLEETOP 0x0042556b
fn_0042556b_table::fn_0042556b_table() throw()
{
	fWidth = 0x100;
	fHeight = 0x100;
	fDepth = 0x80;
	fn_0042556b_element* e = (fn_0042556b_element*)operator new(0x80000);
	if (e != 0) {
		fn_0042556b_element* p = e;
		for (int i = 0x10000; i != 0; i--) {
			p->fn_0042556b_element::fn_0042556b_element();
			p++;
		}
	} else {
		e = 0;
	}
	fElements = e;
}

// HYPOTHESIS: the point built by the constructor at 0x00412f08 from the two floats of the query.
struct fn_00412f08_point
{
	fn_00412f08_point(const float* p) throw();
	fn_00412f08_point(const fn_00412f08_point& o) throw();
	float fX;
	float fY;
	float fZ;
};


extern void fn_00425f71(unsigned int* first, unsigned int* last, int v);
extern unsigned int* fn_00425f08(fn_004255b5_vector* v, unsigned int* first, unsigned int* last);



// HYPOTHESIS: the static at 0x008f5184 is built by 0x0040ce21 from a string; its class is unknown.
struct fn_0040ce21_object
{
	fn_0040ce21_object(const char* s);
	~fn_0040ce21_object() {}
	int fPad;
};

// HYPOTHESIS: a plain three-word value (no constructor) passed by value.
struct fn_00425d5f_words
{
	int a;
	int b;
	int c;
	fn_00425d5f_words(const fn_00425d5f_words& o) { a = o.a; b = o.b; c = o.c; }
};

// HYPOTHESIS: the class owning the query and the cell visitor; unknown.
#include "unsorted/fn_004255b5_class.h"















extern char __fastcall fn_004260fa(tEntity*);

// FUNCTION: STARFLEETOP 0x004255b5
std::vector<tPhysicalEntity *> *tObject_008f5170::fn_004255b5(tPoint3 aPoint, float r)
{
	static tObject_0040ce21 s("Round up the usual suspects?");
	((std::vector<tObject *> &)g_008f5188_Owner::g_008f5188).clear();
	unsigned int col0, row0, col1, row1;
	// HYPOTHESIS: the corners are points; only their x and y are used.
	tPoint3 low(aPoint.x - r, aPoint.y - r, 0.0f);
	((fn_004255b5_class*)this)->fn_004259bd(low.x, low.y, &col0, &row0);
	tPoint3 high(aPoint.x + r, aPoint.y + r, 0.0f);
	((fn_004255b5_class*)this)->fn_004259bd(high.x, high.y, &col1, &row1);
	for (unsigned int row = row0; row <= row1; row++) {
		for (unsigned int col = col0; col <= col1; col++) {
			// MATCH-ONLY: the cast makes the by-value point a tPoint3, whose copy constructor (0x00412f08) the original calls.
			(((fn_004255b5_class*)this)->*(void (fn_004255b5_class::*)(unsigned int, unsigned int, tPoint3, float))&fn_004255b5_class::fn_004256b1)(col, row, aPoint, r);
		}
	}
	fn_00425f71(((fn_004255b5_vector &)g_008f5188_Owner::g_008f5188).fFirst, ((fn_004255b5_vector &)g_008f5188_Owner::g_008f5188).fLast, 0);
	fn_00425f08((fn_004255b5_vector *)&g_008f5188_Owner::g_008f5188, ((fn_004255b5_vector &)g_008f5188_Owner::g_008f5188).fFirst, ((fn_004255b5_vector &)g_008f5188_Owner::g_008f5188).fLast);
	return (std::vector<tPhysicalEntity *> *)&g_008f5188_Owner::g_008f5188;
}

// The exit destructor of `s`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004256b0 _$E13

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004256b1
void fn_004255b5_class::fn_004256b1(unsigned int col, unsigned int row, fn_00412f08_point p, float r)
{
	static fn_0040ce21_object s("Clean it up Yummm!");
	// HYPOTHESIS: the list is a chain of (entity, next) nodes; seen as void** pairs here.
	void*** list = (void***)((tObject_008f5170*)this)->fn_00425726(col, row);
	if (list != 0) {
		for (void** n = *list; n != 0; n = (void**)n[1]) {
			if (g_008e1060.mGetDistanceFromEntityToPoint((tEntity*)n[0], *(const tPoint3*)&p) <= r)
				((fn_00571a58_owner*)&g_008f5188_Owner::g_008f5188)->fn_00571a69((int)n);
		}
	}
}

// The exit destructor of `s`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00425725 _$E15

// FUNCTION: STARFLEETOP 0x00425726
tObject_00425726_list *tObject_008f5170::fn_00425726(int32 column, int32 row)
{
	// HYPOTHESIS: the object's layout is not declared in its header yet; the fields are
	// read through this: +0 cells (8 bytes each), +4 width, +8 height (the row stride).
	int *self = (int *)this;
	if ((unsigned int)column < (unsigned int)self[1] && (unsigned int)row < (unsigned int)self[2])
		return (tObject_00425726_list *)(self[0] + (self[2] * row + column) * 8);
	return 0;
}

// FUNCTION: STARFLEETOP 0x0042574b
void fn_004255b5_class::fn_0042574b(int unused0, int unused1, float x, float y, float r, unsigned int* col0, unsigned int* col1, unsigned int* row0, unsigned int* row1)
{
	this->fn_004259bd(x - r, y - r, col0, row0);
	this->fn_004259bd(x + r, y + r, col1, row1);
	if (*col0 > *col1)
		*col0 = 0;
	if (*row0 > *row1)
		*row0 = 0;
}

// FUNCTION: STARFLEETOP 0x004257b4
void fn_004255b5_class::fn_004257b4(tEntity* pEntity)
{
	// HYPOTHESIS: fn_00425824 belongs to the cell object like fn_004258de.
	if (pEntity != 0) {
		this->fn_00425824(pEntity, 0);
		((tObject_008f5170*)this)->fn_004258de(pEntity, 0, 0);
		pEntity->fLastMapPos = pEntity->fCurrPos;
		pEntity->fMapRadius = pEntity->vfunction14();
	}
}

// FUNCTION: STARFLEETOP 0x004257f5
void tObject_008f5170::fn_004257f5(tEntity *pEntity, int32 value)
{
	((fn_004255b5_class*)this)->fn_00425824(pEntity, value);
	pEntity->fLastMapPos = pEntity->fCurrPos;
	pEntity->fMapRadius = pEntity->vfunction14();
}

// FUNCTION: STARFLEETOP 0x00425824
void fn_004255b5_class::fn_00425824(tEntity* pEntity, int value)
{
	if (pEntity != 0) {
		float radius = pEntity->vfunction14();
		tPoint3 pos = pEntity->fCurrPos;
		unsigned int col, row;
		this->fn_004259bd(pos.x, pos.y, &col, &row);
		unsigned int col0, col1, row0, row1;
		this->fn_0042574b(col, row, pos.x, pos.y, radius,&col0, &col1, &row0, &row1);
		for (unsigned int c = col0; c <= col1; c++) {
			for (unsigned int r = row0; r <= row1; r++) {
				fn_004254a7_list* list = (fn_004254a7_list*)((tObject_008f5170*)this)->fn_00425726(c, r);
				if (list == 0)
					return;
				list->fn_00425501((int)pEntity, value);
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004258de
void tObject_008f5170::fn_004258de(tEntity *pEntity, int32 kind, int32 value)
{
	if (pEntity != 0) {
		// HYPOTHESIS: the original copied the three words through a plain local before the call.
		struct { int a; int b; int c; } pos;
		pos.a = *(int *)&pEntity->fLastMapPos.x;
		pos.b = *(int *)&pEntity->fLastMapPos.y;
		pos.c = *(int *)&pEntity->fLastMapPos.z;
		((fn_004255b5_class*)this)->fn_00425928(*(tPoint3 *)&pos, pEntity->fMapRadius, pEntity, kind, value);
	}
}

// FUNCTION: STARFLEETOP 0x00425928
void fn_004255b5_class::fn_00425928(tPoint3 aPoint, float aRadius, tEntity* pEntity, int kind, int value)
{
	unsigned int col, row;
	this->fn_004259bd(aPoint.x, aPoint.y, &col, &row);
	unsigned int col0, col1, row0, row1;
	this->fn_0042574b(col, row, aPoint.x, aPoint.y, aRadius, &col0, &col1, &row0, &row1);
	for (unsigned int c = col0; c <= col1; c++) {
		for (unsigned int r = row0; r <= row1; r++) {
			fn_004254a7_list* list = (fn_004254a7_list*)((tObject_008f5170*)this)->fn_00425726(c, r);
			if (list != 0)
				list->fn_004254a7((int)pEntity, kind, value);
		}
	}
}

// FUNCTION: STARFLEETOP 0x004259bd
void fn_004255b5_class::fn_004259bd(float x, float y, unsigned int* col, unsigned int* row)
{
	// HYPOTHESIS: +0xc holds the cell offset; adding the magic constant leaves the rounded value in the low word.
	x = x * 0.01f + 12582912.0f;
	y = y * 0.01f;
	*col = *(short*)&x + *(int*)((char*)this + 0xc);
	y += 12582912.0f;
	*row = *(short*)&y + *(int*)((char*)this + 0xc);
	if (*col >= 0x100)
		*col = 0xff;
	if (*row >= 0x100)
		*row = 0xff;
}

// FUNCTION: STARFLEETOP 0x00425a18
char fn_004255b5_class::fn_00425a18(tEntity* a, tEntity* b, char c)
{
	if (a == 0 || b == 0)
		return 0;
	if (a == b)
		return 1;
	if (c == 0) {
		if (a->fTeam == b->fTeam)
			return 1;
		if (b->vfunction9())
			return 1;
	}
	tPoint3 posA = a->fCurrPos;
	tPoint3 posB = b->fCurrPos;
	return fn_00425aad(fn_004260fa, posA, posB, a, b, 0);
}

// MATCH-ONLY: the cast makes the by-value start point a tPoint3, whose copy constructor (0x00412f08) the original calls.
typedef char (fn_004255b5_class::*fn_00425d5f_call)(char (__fastcall *)(tEntity*), int, int, tPoint3, tPoint3, float, tPoint3, tEntity*, tEntity*);

// FUNCTION: STARFLEETOP 0x00425aad
char fn_004255b5_class::fn_00425aad(char (__fastcall *callback)(tEntity*), tPoint3 a, tPoint3 b, tEntity* pA, tEntity* pB, int* cell)
{
	tPoint3 delta;
	delta = b - a;
	float length = delta.mLength();
	tPoint3 dir;
	if (length >= 1e-7f)
		dir.mSet(delta.x / length, delta.y / length, delta.z / length);
	else
		dir.x = dir.y = dir.z = 0.0f;

	int col, row, endCol, endRow;
	this->fn_004259bd(a.x, a.y, (unsigned int*)&col, (unsigned int*)&row);
	this->fn_004259bd(b.x, b.y, (unsigned int*)&endCol, (unsigned int*)&endRow);
	int dRow = endRow - row;
	int dCol = endCol - col;

	if (dCol == 0) {
		int y = row;
		int step;
		int n = dRow;
		if (n > 0)
			step = 1;
		else if (n < 0) {
			n = -n;
			step = -1;
		}
		n++;
		// MATCH-ONLY: the test before the loop, here and below, keeps VC6 from merging the two copies of the loop's condition.
		if (n > 0) {
			while (n-- > 0) {
				char ok = (this->*(fn_00425d5f_call)&fn_004255b5_class::fn_00425d5f)(callback, col, y, delta, dir, length, a, pA, pB);
				if (ok != 1) {
					if (cell != 0) {
						cell[0] = col;
						cell[1] = y;
					}
					return ok;
				}
				y += step;
			}
		}
		return 1;
	}
	if (dRow == 0) {
		int step;
		// MATCH-ONLY: written out again instead of using dCol; the registers of both differences depend on it.
		int n = endCol - col;
		if (n > 0)
			step = 1;
		else if (n < 0) {
			n = -n;
			step = -1;
		}
		n++;
		if (n > 0) {
			while (n-- > 0) {
				char ok = (this->*(fn_00425d5f_call)&fn_004255b5_class::fn_00425d5f)(callback, col, row, delta, dir, length, a, pA, pB);
				if (ok != 1) {
					if (cell != 0) {
						cell[0] = col;
						cell[1] = row;
					}
					return ok;
				}
				col += step;
			}
		}
		return 1;
	}
	{
		int stepCol, stepRow;
		int absCol = dCol;
		int absRow = dRow;
		if (dCol > 0)
			stepCol = 1;
		else {
			stepCol = -1;
			absCol = -dCol;
		}
		if (dRow > 0)
			stepRow = 1;
		else {
			stepRow = -1;
			absRow = -dRow;
		}
		int major, n;
		if (absRow > absCol) {
			major = absRow;
			n = absRow + 1;
		} else {
			major = absCol;
			n = absCol + 1;
		}
		int errCol = major >> 1;
		int errRow = errCol;
		while (n-- > 0) {
			errCol += absCol;
			if (errCol > major) {
				errCol -= major;
				col += stepCol;
			}
			errRow += absRow;
			if (errRow > major) {
				errRow -= major;
				row += stepRow;
			}
			char ok = (this->*(fn_00425d5f_call)&fn_004255b5_class::fn_00425d5f)(callback, col, row, delta, dir, length, a, pA, pB);
			if (ok != 1) {
				if (cell != 0) {
					cell[0] = col;
					cell[1] = row;
				}
				return ok;
			}
		}
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00425d5f
char fn_004255b5_class::fn_00425d5f(char (__fastcall *callback)(tEntity*), int col, int row, tPoint3 a, tPoint3 b, float r, fn_00425d5f_words c, tEntity* pA, tEntity* pB)
{
	char ok = 1;
	// HYPOTHESIS: the list is a chain of (entity, next) nodes; seen as void** pairs, as in fn_004256b1.
	void*** list = (void***)((tObject_008f5170*)this)->fn_00425726(col, row);
	if (list != 0) {
		for (void** n = *list; n != 0 && n[0] != 0; n = (void**)n[1]) {
			if (n[0] != pA && n[0] != pB && callback((tEntity*)n[0])) {
				ok = fn_00425def((tEntity*)n[0], a, b, r, c);
				if (ok == 0)
					return 0;
			}
		}
	}
	return ok;
}

// FUNCTION: STARFLEETOP 0x00425def
char fn_004255b5_class::fn_00425def(tEntity* e, tPoint3 a, tPoint3 b, float r, fn_00425d5f_words c)
{
	float radius = e->vfunction14();
	// HYPOTHESIS: the three-word locals are the original's copies of the returned points.
	fn_00425d5f_words d = *(fn_00425d5f_words*)&(const tPoint3&)(e->fCurrPos - *(tPoint3*)&c);
	float t = *(tPoint3*)&d * b;
	if (t < 0.0f || t > r)
		return 1;
	tPoint3 p;
	{
		tPoint3 scaled = b * t;
		p = scaled;
	}
	fn_00425d5f_words q = *(fn_00425d5f_words*)&(const tPoint3&)(p - *(tPoint3*)&d);
	if (*(tPoint3*)&q * *(tPoint3*)&q < radius * radius)
		return 0;
	return 1;
}

// HYPOTHESIS: the 10-byte function is the dynamic initializer of a global of this table type.
// FUNCTION: STARFLEETOP 0x00425ecc
// FUNCTION: STARFLEETOP 0x00425ec0
// FUNCTION: STARFLEETOP 0x00425eb6
fn_0042556b_table g_fn_0042556b_table;

// HYPOTHESIS: the destructor releases the element array.
fn_0042556b_table::~fn_0042556b_table() throw()
{
	operator delete(fElements);
}

// The library's vector range erase for a pointer element, claimed where the linker kept it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00425ed6
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}
// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00425ed6_use( std::vector< tObject* >& v )
{
	tObject** (std::vector< tObject* >::*range_erase)( tObject**, tObject** ) = &std::vector< tObject* >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// MATCH-ONLY: the instance is declared with this one member and no body, as in
// unsorted/tMapCtlrS_005B6F8A.cpp. With the library's template VC6 emits this unit's own copies of
// assign, insert and erase.
template<> class std::vector< fn_005bbd03_elem*, std::allocator< fn_005bbd03_elem* > >
{
public:
	void assign( size_t _N, fn_005bbd03_elem* const& _X );
};

// FUNCTION: STARFLEETOP 0x00425f08
unsigned int* fn_00425f08(fn_004255b5_vector* v, unsigned int* first, unsigned int* last)
{
	unsigned int* a = std::adjacent_find(first, last);
	if (a != last) {
		unsigned int* prev = a;
		unsigned int* out = ++a;
		for (unsigned int* b = out; b != last; ++b) {
			if (*prev != *b) {
				*out = *b;
				prev = out++;
			}
		}
		// MATCH-ONLY: the folded copy of the library's assign is claimed under this element type.
		((std::vector<fn_005bbd03_elem*>*)v)->assign(out - first, 0);
	}
	return v->fFirst;
}

void fn_00425fef(unsigned int* first, unsigned int* last, int depth);
void fn_004260a4(unsigned int* first, unsigned int* last, int depth);

// MATCH-ONLY: the library's unguarded insert, which the original inlined.
inline void fn_00425f71_insert(unsigned int* last, unsigned int val)
{
	for (unsigned int* prev = last; val < *--prev; last = prev)
		*last = *prev;
	*last = val;
}

// FUNCTION: STARFLEETOP 0x00425f71
void fn_00425f71(unsigned int* first, unsigned int* last, int depth)
{
	if (last - first <= 16) {
		fn_004260a4(first, last, 0);
	} else {
		fn_00425fef(first, last, 0);
		fn_004260a4(first, first + 16, 0);
		for (first += 16; first != last; ++first)
			fn_00425f71_insert(first, *first);
	}
}

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00425fe3
void fn_00425fe3()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00425fef
void fn_00425fef(unsigned int* first, unsigned int* last, int depth)
{
	while (last - first > 16) {
		unsigned int c = last[-1];
		unsigned int pivot = *first;
		unsigned int b = first[(last - first) / 2];
		if (pivot < b) {
			if (b < c)
				pivot = b;
			else if (pivot < c)
				pivot = c;
		} else if (pivot >= c) {
			pivot = c;
			if (b >= c)
				pivot = b;
		}
		unsigned int* p = last;
		unsigned int* q = first;
		for (;; ++q) {
			for (; *q < pivot; ++q)
				;
			for (; pivot < *--p;)
				;
			if (p <= q)
				break;
			unsigned int t = *q;
			*q = *p;
			*p = t;
		}
		if (last - q <= q - first) {
			fn_00425fef(q, last, 0);
			last = q;
		} else {
			fn_00425fef(first, q, 0);
			first = q;
		}
	}
}
