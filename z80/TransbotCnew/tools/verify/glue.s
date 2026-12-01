; Calls an asm routine with chosen registers and captures them afterwards.
; Fill the global "cg" (af,bc,de,hl,ix,iy,fn - all 16-bit, in that order), then call call_asm().
; Registers are loaded/stored by pointing SP at cg so POP/PUSH do the work.
	.module glue
	.globl _cg
	.globl _call_asm
	.area _CODE
_call_asm::
	push ix
	push iy
	ld hl,#_cg_after
	push hl
	ld hl,(_cg+12)		; fn
	push hl
	ld (_cg_sp),sp		; SP -> [fn][after]
	ld sp,#_cg
	pop af
	pop bc
	pop de
	pop hl
	pop ix
	pop iy
	ld sp,(_cg_sp)
	ret			; "return" into fn; fn returns to _cg_after
_cg_after:
	ld (_cg_sp2),sp
	ld sp,#_cg+12
	push iy
	push ix
	push hl
	push de
	push bc
	push af
	ld sp,(_cg_sp2)
	pop iy
	pop ix
	ret
	.area _DATA
_cg_sp:
	.ds 2
_cg_sp2:
	.ds 2
