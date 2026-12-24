//	fn_0055dd78_erase.h: the body of the library's single-element tree erase (as 0x0055dd78),
//	written once for the copies whose trees are held as stand-in classes.

#ifndef fn_0055dd78_erase_h
#define fn_0055dd78_erase_h 1

#include <algorithm>

// MATCH-ONLY: the library's _Min and _Max, which stop at a node's nil flag; left is at +0x0,
// right at +0x8.
template<class N> inline N* fn_0055dd78_min( N* p, int flag )
{
	while( !*( (char*)p->left + flag ) )
		p = p->left;
	return p;
}

template<class N> inline N* fn_0055dd78_max( N* p, int flag )
{
	while( !*( (char*)p->right + flag ) )
		p = p->right;
	return p;
}

// HYPOTHESIS: 0x00556fd0 and 0x00558526 are the tree's left and right rotations.
// MATCH-ONLY: a macro, so that each copy is a member of its own stand-in class. The colour is a
// byte at COLOR (red 0, black 1) and the nil flag follows it; DESTROY ends the node's value.
#define FN_0055DD78_ERASE_BODY( NODE, IT, NODEOF, HEAD, NIL, SIZE, COLOR, DESTROY ) \
	NODE* x; \
	NODE* y = (NODE*)( IT++ ).NODEOF; \
	NODE* z = y; \
	if( y->left == NIL ) \
		x = y->right; \
	else if( y->right == NIL ) \
		x = y->left; \
	else \
		y = fn_0055dd78_min( y->right, COLOR + 1 ), x = y->right; \
	if( y != z ) \
	{ \
		z->left->parent = y; \
		y->left = z->left; \
		if( y == z->right ) \
			x->parent = y; \
		else \
		{ \
			x->parent = y->parent; \
			y->parent->left = x; \
			y->right = z->right; \
			z->right->parent = y; \
		} \
		if( HEAD->parent == z ) \
			HEAD->parent = y; \
		else if( z->parent->left == z ) \
			z->parent->left = y; \
		else \
			z->parent->right = y; \
		y->parent = z->parent; \
		std::swap( *( (char*)y + COLOR ), *( (char*)z + COLOR ) ); \
		y = z; \
	} \
	else \
	{ \
		x->parent = y->parent; \
		if( HEAD->parent == z ) \
			HEAD->parent = x; \
		else if( z->parent->left == z ) \
			z->parent->left = x; \
		else \
			z->parent->right = x; \
		if( HEAD->left != z ) \
			; \
		else if( z->right == NIL ) \
			HEAD->left = z->parent; \
		else \
			HEAD->left = fn_0055dd78_min( x, COLOR + 1 ); \
		if( HEAD->right != z ) \
			; \
		else if( z->left == NIL ) \
			HEAD->right = z->parent; \
		else \
			HEAD->right = fn_0055dd78_max( x, COLOR + 1 ); \
	} \
	if( *( (char*)y + COLOR ) == 1 ) \
	{ \
		for( ; x != HEAD->parent && *( (char*)x + COLOR ) == 1; x = x->parent ) \
			if( x == x->parent->left ) \
			{ \
				NODE* w = x->parent->right; \
				if( *( (char*)w + COLOR ) == 0 ) \
				{ \
					*( (char*)w + COLOR ) = 1; \
					*( (char*)x->parent + COLOR ) = 0; \
					fn_00556fd0( x->parent ); \
					w = x->parent->right; \
				} \
				if( *( (char*)w->left + COLOR ) == 1 && *( (char*)w->right + COLOR ) == 1 ) \
				{ \
					*( (char*)w + COLOR ) = 0; \
					continue; \
				} \
				else if( *( (char*)w->right + COLOR ) == 1 ) \
				{ \
					*( (char*)w->left + COLOR ) = 1; \
					*( (char*)w + COLOR ) = 0; \
					fn_00558526( w ); \
					w = x->parent->right; \
				} \
				*( (char*)w + COLOR ) = *( (char*)x->parent + COLOR ); \
				*( (char*)x->parent + COLOR ) = 1; \
				*( (char*)w->right + COLOR ) = 1; \
				fn_00556fd0( x->parent ); \
				break; \
			} \
			else \
			{ \
				NODE* w = x->parent->left; \
				if( *( (char*)w + COLOR ) == 0 ) \
				{ \
					*( (char*)w + COLOR ) = 1; \
					*( (char*)x->parent + COLOR ) = 0; \
					fn_00558526( x->parent ); \
					w = x->parent->left; \
				} \
				if( *( (char*)w->right + COLOR ) == 1 && *( (char*)w->left + COLOR ) == 1 ) \
				{ \
					*( (char*)w + COLOR ) = 0; \
					continue; \
				} \
				else if( *( (char*)w->left + COLOR ) == 1 ) \
				{ \
					*( (char*)w->right + COLOR ) = 1; \
					*( (char*)w + COLOR ) = 0; \
					fn_00556fd0( w ); \
					w = x->parent->left; \
				} \
				*( (char*)w + COLOR ) = *( (char*)x->parent + COLOR ); \
				*( (char*)x->parent + COLOR ) = 1; \
				*( (char*)w->left + COLOR ) = 1; \
				fn_00558526( x->parent ); \
				break; \
			} \
		*( (char*)x + COLOR ) = 1; \
	} \
	DESTROY; \
	::operator delete( y ); \
	--SIZE; \
	return IT;

#endif
