//	fn_00612c20_map.h: the map whose insert is STARFLEETOP 0x00612c20 (unsorted/fn_00612000.cpp), which
//	0x00611c30 (unsorted/fn_00611000.cpp) calls.

#ifndef fn_00612c20_map_h
#define fn_00612c20_map_h

#include <map>

// MATCH-ONLY: the iterator's _Dec (0x006d40d0), which the original shares between its trees, declared
// as a specialization, so that VC6 calls it and emits no copy of it.
typedef std::map<char, long>::_Imp fn_00612c20_decTree;
template<> void fn_00612c20_decTree::iterator::_Dec();

// HYPOTHESIS: a map with a signed 32-bit key; its value type is not known. The SDK library match
// gives this insert, 0x007060e0 and 0x00720ee0 one name, so it keeps its address as its name.
class fn_00612c20_map : public std::map<long, long>::_Imp
{
public:
	typedef std::map<long, long>::_Kfn	_Kfn;

	_Pairib	fn_00612c20( const value_type& _X );

private:
	// MATCH-ONLY: the tree's insert(_V), with _Dec by its shared name.
	_Pairib	insertValue( const value_type& _V )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		bool _Ans = true;
		while ( _X != _Nil )
		{
			_Y = _X;
			_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
			_X = _Ans ? _Left( _X ) : _Right( _X );
		}
		if ( _Multi )
			return _Pairib( _Insert( _X, _Y, _V ), true );
		iterator _P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( _P == begin() )
			return _Pairib( _Insert( _X, _Y, _V ), true );
		else
			( (fn_00612c20_decTree::iterator *)&_P )->_Dec();
		if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
			return _Pairib( _Insert( _X, _Y, _V ), true );
		return _Pairib( _P, false );
	}
};

#endif // fn_00612c20_map_h
