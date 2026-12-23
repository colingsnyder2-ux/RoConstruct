// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
typedef union {
	unsigned short _Word[8];
	float _Float;
	double _Double;
	long double _Long_double;
} _Dconst;

extern "C" extern const _Dconst _Inf;
extern "C" const _Dconst _Inf = {{0, 0, 0, 0x7FF0}};
