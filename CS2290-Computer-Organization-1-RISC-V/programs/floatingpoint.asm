.data
x:		.float  0.71
pi:		.float	3.14159
d_pi:  	.double 3.141592653589793
AGN:	.double	6.0221408e+23
planck:	.double	6.62607015e-34
list:	.float	1.2,2.3,3.4,4.5

.text
	la		a0,d_pi
	fld 	ft0, (a0)
	la		a0,pi
	flw		ft1,(a0)
