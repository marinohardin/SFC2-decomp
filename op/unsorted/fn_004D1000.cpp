#include <algorithm>
#include <new>
#include <set>
#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_004d216d_iter.h"
#include "unsorted/tListIterator_004cf9b3.h"
#include "unsorted/tObject_0092deb4.h"

#include "unsorted/fn_004d1fcf_owner.h"
class tNotifiee;
template<> void std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::_Init();



















































// HYPOTHESIS: the character sits behind a single-access wrapper at +0x85a4.
// FUNCTION: STARFLEETOP 0x004d16b2
tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > > tObject_0092deb4::fn_004d16b2()
{
	return ((tSingleAccessWrapper< fn_0042a480_object > *)((char *)this + 0x85a4))->Lock();
}

// The owner of 0x004d16cf is in unsorted/fn_004d16cf_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_004d16cf_owner.h"









// FUNCTION: STARFLEETOP 0x004d16cf
tSingleAccessWrapper< std::vector< int > >::iPtr fn_004d16cf_owner::fn_004d16cf()
{
	return m_85bc.Lock();
}

#include "Tiger/tstring.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/C_00c3a80c.h"

void fn_004cbd87(const char* spec, int index, tString& result);

// HYPOTHESIS: each entry argument at 0x0060c6d5 is the 32-bit address
// of the same tString. The current shared declaration takes an int.
// Slot 5 supplies a tString to operator+=, as it does to the assignment
// in fn_00478000.cpp, though its declared result is const char*.
// FUNCTION: STARFLEETOP 0x004d16ec
void tObject_0092deb4::fn_004d16ec()
{
	tString line;
	int index = vfunction33();
	if (gObject_0090be60->fn_00427695(index, 2) != -1)
	{
		fn_004cbd87("AlliedFltLoss", 0, line);
		int losses = gObject_0090be60->fn_004276e4(index, 2, 0);
		line.mAppendInt32s(losses);
		g_00c3a80c->fn_0060c6d5((int)&line);
	}
	if (gObject_0090be60->fn_00427695(index, 6) != -1)
	{
		fn_004cbd87("EmyFleetLoss", 0, line);
		int losses = gObject_0090be60->fn_004276e4(index, 6, 0);
		line.mAppendInt32s(losses);
		g_00c3a80c->fn_0060c6d5((int)&line);
	}
	fn_004cbd87("PlayerFltLoss", 0, line);
	int losses = gObject_0090be60->fn_004276e4(index, 1, 0);
	line.mAppendInt32s(losses);
	g_00c3a80c->fn_0060c6d5((int)&line);
	line = "";
	g_00c3a80c->fn_0060c6d5((int)&line);

	int internal, damage;
	float efficiency;
	if (gObject_0090be60->fn_00427695(index, 2) != -1)
	{
		internal = gObject_0090be60->fn_004276e4(index, 2, 1);
		damage = gObject_0090be60->fn_004276e4(index, 2, 3);
		efficiency = 100.0f;
		if (damage)
			efficiency = (float)(damage - internal) / damage * 100.0;

		fn_004cbd87("AlliedFltShEff", 0, line);
		line.mAppendInt32s((int)efficiency);
		line += "%";
		g_00c3a80c->fn_0060c6d5((int)&line);
		fn_004cbd87("IntDmgAlliedFl", 0, line);
		line.mAppendInt32s(internal);
		g_00c3a80c->fn_0060c6d5((int)&line);
		fn_004cbd87("DmgAlliedFleet", 0, line);
		line.mAppendInt32s(damage);
		g_00c3a80c->fn_0060c6d5((int)&line);
		line = "";
		g_00c3a80c->fn_0060c6d5((int)&line);
	}

	if (gObject_0090be60->fn_00427695(index, 6) != -1)
	{
		internal = gObject_0090be60->fn_004276e4(index, 6, 1);
		damage = gObject_0090be60->fn_004276e4(index, 6, 3);
		efficiency = 100.0f;
		if (damage)
			efficiency = (float)(damage - internal) / damage * 100.0;

		fn_004cbd87("EmyFltShldEff", 0, line);
		line.mAppendInt32s((int)efficiency);
		line += "%";
		g_00c3a80c->fn_0060c6d5((int)&line);
		fn_004cbd87("IntDmgEmyFleet", 0, line);
		line.mAppendInt32s(internal);
		g_00c3a80c->fn_0060c6d5((int)&line);
		fn_004cbd87("DmgEnemyFleet", 0, line);
		line.mAppendInt32s(damage);
		g_00c3a80c->fn_0060c6d5((int)&line);
		line = "";
		g_00c3a80c->fn_0060c6d5((int)&line);
	}

	internal = gObject_0090be60->fn_004276e4(index, 1, 1);
	damage = gObject_0090be60->fn_004276e4(index, 1, 3);
	efficiency = 100.0f;
	if (damage)
		efficiency = (float)(damage - internal) / damage * 100.0;

	fn_004cbd87("PlayerFltShEff", 0, line);
	line.mAppendInt32s((int)efficiency);
	line += "%";
	g_00c3a80c->fn_0060c6d5((int)&line);
	fn_004cbd87("IntDmgPlayerFlt", 0, line);
	line.mAppendInt32s(internal);
	g_00c3a80c->fn_0060c6d5((int)&line);
	fn_004cbd87("DmgPlayerFleet", 0, line);
	line.mAppendInt32s(damage);
	g_00c3a80c->fn_0060c6d5((int)&line);

	fn_004cbd87("BattleReport", 0, line);
	line += " ";
	line += *(const tString*)vfunction5();
	line += "\n";
	g_00c3a80c->fn_0060c6d5((int)&line);
}

// The library's set constructor (<set>) for tNotifier's set of tNotifiee pointers.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004d1b74
template<> std::set<tNotifiee *>::set(const std::less<tNotifiee *> &_Pred, const std::allocator<tNotifiee *> &_Al)
	: _Tr(_Pred, false, _Al)
{
}

// MATCH-ONLY: never called; the call makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_004d1b74_user()
{
	std::set<tNotifiee *> notifiees;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004d1b97
void fn_004d1fcf_owner::fn_004d1b97()
{
	fn_004d1c60( iterator( m04->left ), iterator( m04 ) );
	::operator delete( m04 );
	m04 = 0;
	mSize = 0;
	::operator delete( m08 );
	m08 = 0;
}

// HYPOTHESIS: the library's tree insert with a position hint (<xtree>), for the 4-byte value of
// 0x004d1cd4.
// FUNCTION: STARFLEETOP 0x004d1bcf
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1bcf( iterator p, void* const& v )
{
	if( mSize == 0 )
		;
	else if( p == iterator( m04->left ) )
	{
		if( v < p.mPtr->value )
			return fn_004d1fff( m04, p.mPtr, v );
	}
	else if( p == iterator( m04 ) )
	{
		if( m04->right->value < v )
			return fn_004d1fff( m08, m04->right, v );
	}
	else
	{
		iterator pb = p;
		( (fn_004d216d_iter*)&pb )->fn_004d216d();
		if( pb.mPtr->value < v && v < p.mPtr->value )
			if( pb.mPtr->right == m08 )
				return fn_004d1fff( m08, pb.mPtr, v );
			else
				return fn_004d1fff( m04, p.mPtr, v );
	}
	return fn_004d1cd4( v ).first;
}

// FUNCTION: STARFLEETOP 0x004d1c60
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1c60( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == m04->left && last.mPtr == m04 )
	{
		fn_004d1fcf( m04->parent );
		m04->parent = m08;
		mSize = 0;
		m04->left = m04;
		m04->right = m04;
		first = iterator( m04->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_00450ce5();
			fn_004d1d6f( it );
		}
	}
	return first;
}

// HYPOTHESIS: the library's unique-key tree insert, as 0x005fb3df, for a 4-byte value; +0xc is its
// multi flag, 0x004d216d the iterator's decrement and 0x004d1fff the insert step.
// FUNCTION: STARFLEETOP 0x004d1cd4
fn_004d1fcf_owner::result fn_004d1fcf_owner::fn_004d1cd4( void* const& v )
{
	fn_004d1fcf_node* x = m04->parent;
	fn_004d1fcf_node* y = m04;
	bool less = true;
	while( x != m08 )
	{
		y = x;
		less = v < x->value;
		x = less ? x->left : x->right;
	}
	if( m0c )
		return result( fn_004d1fff( x, y, v ), true );
	iterator p = iterator( y );
	if( !less )
		;
	else if( p.mPtr == m04->left )
		return result( fn_004d1fff( x, y, v ), true );
	else
		( (fn_004d216d_iter*)&p )->fn_004d216d();
	if( p.mPtr->value < v )
		return result( fn_004d1fff( x, y, v ), true );
	return result( p, false );
}

// HYPOTHESIS: the library's single-element tree erase, as 0x0055820c, for a 4-byte value.
// FUNCTION: STARFLEETOP 0x004d1d6f
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1d6f( iterator it )
{
	fn_004d1fcf_node* x;
	fn_004d1fcf_node* y = ( it++ ).mPtr;
	fn_004d1fcf_node* z = y;
	if( y->left == m08 )
		x = y->right;
	else if( y->right == m08 )
		x = y->left;
	else
		y = _Min( y->right ), x = y->right;
	if( y != z )
	{
		z->left->parent = y;
		y->left = z->left;
		if( y == z->right )
			x->parent = y;
		else
		{
			x->parent = y->parent;
			y->parent->left = x;
			y->right = z->right;
			z->right->parent = y;
		}
		if( m04->parent == z )
			m04->parent = y;
		else if( z->parent->left == z )
			z->parent->left = y;
		else
			z->parent->right = y;
		y->parent = z->parent;
		std::swap( y->color, z->color );
		y = z;
	}
	else
	{
		x->parent = y->parent;
		if( m04->parent == z )
			m04->parent = x;
		else if( z->parent->left == z )
			z->parent->left = x;
		else
			z->parent->right = x;
		if( m04->left != z )
			;
		else if( z->right == m08 )
			m04->left = z->parent;
		else
			m04->left = _Min( x );
		if( m04->right != z )
			;
		else if( z->left == m08 )
			m04->right = z->parent;
		else
			m04->right = _Max( x );
	}
	if( y->color == 1 )
	{
		while( x != m04->parent && x->color == 1 )
			if( x == x->parent->left )
			{
				fn_004d1fcf_node* w = x->parent->right;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00556fd0( x->parent );
					w = x->parent->right;
				}
				if( w->left->color == 1 && w->right->color == 1 )
				{
					w->color = 0;
					x = x->parent;
				}
				else
				{
					if( w->right->color == 1 )
					{
						w->left->color = 1;
						w->color = 0;
						fn_00558526( w );
						w = x->parent->right;
					}
					w->color = x->parent->color;
					x->parent->color = 1;
					w->right->color = 1;
					fn_00556fd0( x->parent );
					break;
				}
			}
			else
			{
				fn_004d1fcf_node* w = x->parent->left;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00558526( x->parent );
					w = x->parent->left;
				}
				if( w->right->color == 1 && w->left->color == 1 )
				{
					w->color = 0;
					x = x->parent;
				}
				else
				{
					if( w->left->color == 1 )
					{
						w->right->color = 1;
						w->color = 0;
						fn_00556fd0( w );
						w = x->parent->left;
					}
					w->color = x->parent->color;
					x->parent->color = 1;
					w->left->color = 1;
					fn_00558526( x->parent );
					break;
				}
			}
		x->color = 1;
	}
	::operator delete( y );
	--mSize;
	return it;
}

// FUNCTION: STARFLEETOP 0x004d1fcf
void fn_004d1fcf_owner::fn_004d1fcf(fn_004d1fcf_node *node)
{
    fn_004d1fcf_node *current = node;
    if (node != m08) {
        do {
            fn_004d1fcf(current->right);
            current = current->left;
            operator delete(node);
            node = current;
        } while (current != m08);
    }
}

void fn_004d2206( unsigned long* dst, unsigned long* src );

// HYPOTHESIS: the library's tree insert step (link and rebalance), as 0x004c6f38, for that value.
// FUNCTION: STARFLEETOP 0x004d1fff
fn_004d1fcf_owner::iterator fn_004d1fcf_owner::fn_004d1fff( fn_004d1fcf_node* x, fn_004d1fcf_node* y, void* const& v )
{
	fn_004d1fcf_node* z = (fn_004d1fcf_node*)::operator new( sizeof( fn_004d1fcf_node ) );
	z->parent = y;
	z->color = 0;
	z->isnil = 0;
	z->left = m08;
	z->right = m08;
	fn_004d2206( (unsigned long*)&z->value, (unsigned long*)&v );
	++mSize;
	if( y == m04 || x != m08 || v < y->value )
	{
		y->left = z;
		if( y == m04 )
		{
			m04->parent = z;
			m04->right = z;
		}
		else if( y == m04->left )
			m04->left = z;
	}
	else
	{
		y->right = z;
		if( y == m04->right )
			m04->right = z;
	}
	for( x = z; x != m04->parent && x->parent->color == 0; )
		if( x->parent == x->parent->parent->left )
		{
			y = x->parent->parent->right;
			if( y->color == 0 )
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if( x == x->parent->right )
				{
					x = x->parent;
					fn_00556fd0( x );
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00558526( x->parent->parent );
			}
		}
		else
		{
			y = x->parent->parent->left;
			if( y->color == 0 )
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if( x == x->parent->left )
				{
					x = x->parent;
					fn_00558526( x );
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00556fd0( x->parent->parent );
			}
		}
	m04->parent->color = 1;
	return iterator( z );
}
