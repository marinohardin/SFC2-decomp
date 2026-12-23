// DirectX's own vector, as d3dtypes.h declares it under D3D_OVERLOADS; only the members this
// constructor needs are written here.
typedef float D3DVALUE;

struct _D3DVECTOR
{
    D3DVALUE x;
    D3DVALUE y;
    D3DVALUE z;

    _D3DVECTOR( D3DVALUE _x, D3DVALUE _y, D3DVALUE _z );
};

// MATCH-ONLY: DirectX defines this constructor inline and the exe holds the out-of-line copy a
// caller made the compiler emit. That caller is not known, so the definition is not inline here.
// FUNCTION: STARFLEETOP 0x00637730
_D3DVECTOR::_D3DVECTOR( D3DVALUE _x, D3DVALUE _y, D3DVALUE _z )
{
    x = _x;
    y = _y;
    z = _z;
}
