.syntax unified
.thumb
.cpu cortex-m4
.fpu fpv4-sp-d16

.global lerp_2d
.type lerp_2d, %function

lerp_2d:
	VSUB.F32  S10, S1, S0
	VSUB.F32  S11, S3, S2
	VSUB.F32  S12, S8, S0
	VSUB.F32  S13, S9, S2
	VDIV.F32  S0, S12, S10
	VDIV.F32  S1, S13, S11
	VSUB.F32  S2, S5, S4
	VSUB.F32  S3, S7, S6
	VMUL.F32  S2, S2, S0
	VMUL.F32  S3, S3, S0
	VADD.F32  S2, S2, S4
	VADD.F32  S3, S3, S6
	VSUB.F32  S3, S3, S2
	VMUL.F32  S3, S3, S1
	VADD.F32  S0, S2, S3
	
	BX        LR