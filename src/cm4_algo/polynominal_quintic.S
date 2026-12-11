.syntax unified
.thumb
.cpu cortex-m4
.fpu fpv4-sp-d16

.global polynomial_quintic
.type polynomial_quintic, %function

polynomial_quintic:
	VFMA.F32  S1, S0, S6
	VFMA.F32  S2, S1, S6
	VFMA.F32  S3, S2, S6
	VFMA.F32  S4, S3, S6
	VFMA.F32  S5, S4, S6
	
	VMOV.F32  S0, S5
	
	BX        LR
	