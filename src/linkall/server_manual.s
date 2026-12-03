.include "macros.inc"
# Hand-written link-all definitions (docs/full_source_build.md): names the
# shared sources use that the original server module doesn't have (it inlines
# or compiles out that code). Link-all builds only.
.text

# ControllerOf(CCreature*): inlined in the server; alone's out-of-line copy.
.balign 4
.fn ControllerOf__FP9CCreature, global
	lhz r0, 0x4(r3)
	rlwinm. r0, r0, 0, 27, 27
	bnelr
.L_hang:
	b .L_hang
	blr
.endfn ControllerOf__FP9CCreature

# SAccountPlayer::GetName: inlined in the server; alone's out-of-line copy.
.balign 4
.fn GetName__14SAccountPlayerFv, global
	lis r4, lbl_804D6DA4@ha
	lwz r0, lbl_804D6DA4@l(r4)
	cmpwi r0, 0x0
	bne .L_named
	lis r3, lbl_8017CCD0@ha
	addi r3, r3, lbl_8017CCD0@l
	blr
.L_named:
	addi r3, r3, 0x480
	blr
.endfn GetName__14SAccountPlayerFv

# SCreature's vtable slots 0x90/0x94 are null in the original (pure virtual);
# the source declares them. Never called: trap like the game's own hangs.
.balign 4
.fn V90__9SCreatureFi, global
	b V90__9SCreatureFi
.endfn V90__9SCreatureFi

.balign 4
.fn V94__9SCreatureFv, global
	b V94__9SCreatureFv
.endfn V94__9SCreatureFv

# The script's alone-only speaker lookups (alone FirstAccountPlayer, fn_2_C9CAC):
# the server compiles that branch out (ScriptThread11A5D0.cpp). Unreachable here.
.balign 4
.fn PlayerC9C70__Fv, global
	b PlayerC9C70__Fv
.endfn PlayerC9C70__Fv

.balign 4
.fn PlayerC9CAC__Fv, global
	b PlayerC9CAC__Fv
.endfn PlayerC9CAC__Fv

# Where the source's SZoneCollectInfo stores its own vtable, the original
# stores SPlayerNetIDArray's: a copy of that one under the source's name.
.data
.balign 4
.obj __vt__16SZoneCollectInfo, global
	.4byte lbl_4_data_61A8
	.4byte 0x00000000
	.4byte Find__17SPlayerNetIDArrayFUs
	.4byte 0x00000000
.endobj __vt__16SZoneCollectInfo
