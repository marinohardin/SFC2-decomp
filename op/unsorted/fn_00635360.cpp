#include <windows.h>

#include "Tiger/tFSCookiePart.h"
#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include "unsorted/fn_006dc5c0_tree.h"

typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_00684120_tree::iterator::_Inc();
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P );

// HYPOTHESIS: the SDK library match names 0x006353f0 ~map of the map of request queues, so this is
// written on that map's tree. Not exact: VC6 expands the last begin() here, the original calls it.
// fn_00636ef0 is the tree's _Erase and fn_006848e0 the deleting destructor of its value.
class fn_006353f0_tree : public fn_00684120_tree
{
public:
	struct value
	{
		void	*fn_006848e0( unsigned int flags );
	};

	void	fn_006353f0();
	void	fn_00636ef0( _Nodeptr root );

	// MATCH-ONLY: the library's _Erase and range erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			fn_00636ef0( _Right( next ) );
			next = _Left( next );
			( (value *)&_Value( root ) )->fn_006848e0( 0 );
			operator delete( root );
		}
	}
	void	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			( (fn_006dc5c0_tree *)this )->begin();
		}
	}
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006353f0
void fn_006353f0_tree::fn_006353f0()
{
	eraseRange( begin(), end() );
	operator delete( _Head );
	_Head = 0, _Size = 0;
	operator delete( _Nil );
	_Nil = 0;
}

// FUNCTION: STARFLEETOP 0x00635770
tCookie::tCookie( int32u cookie )
{
	fCookie = cookie;
}

// FUNCTION: STARFLEETOP 0x00635790
iTruth twVolume::operator==( const twVolume &other ) const
{
	return f_44 == other.f_44 && f_2c.fCookie == other.f_2c.fCookie;
}

// FUNCTION: STARFLEETOP 0x006357d0
tPath tFileSystemCookieManager<twVolume,twDir,twPath>::mMake( twPath &path )
{
	f_04++;
	return fPathCookies.mMake( path );
}
