.include "macros.inc"
# Hand-written link-all definitions (docs/full_source_build.md): names the
# sources use that the original alone module doesn't have. Link-all builds only.
.text

# CCreature::CenterHeight is the placeholder name of alone fn_2_3CD0C
# (client fn_3_21258; include/game/CCreature.h).
.balign 4
.fn CenterHeight__9CCreatureFv, global
	b fn_2_3CD0C
.endfn CenterHeight__9CCreatureFv

# CSocket::IsConnected: inlined everywhere in alone; the client's out-of-line copy.
.balign 4
.fn IsConnected__7CSocketFv, global
	lwz r0, 0x18(r3)
	subfic r0, r0, 0x5
	cntlzw r0, r0
	srwi r3, r0, 5
	blr
.endfn IsConnected__7CSocketFv

# SCreature's vtable slots 0x90/0x94 are null in the original (pure virtual);
# the source declares them. Never called: trap like the game's own hangs.
.balign 4
# link-all expected-ref V90__9SCreatureFi: vtable slot only; null in the original, so a call crashes there too
# link-all expected-ref V94__9SCreatureFv: vtable slot only; null in the original, so a call crashes there too
.fn V90__9SCreatureFi, global
	lis r12, 0xDEAD
	lwz r0, 0x20(r12) # link-all trap 20: a crash at 0xDEAD0020 means V90__9SCreatureFi was reached
	b .
.endfn V90__9SCreatureFi

.balign 4
.fn V94__9SCreatureFv, global
	lis r12, 0xDEAD
	lwz r0, 0x21(r12) # link-all trap 21: a crash at 0xDEAD0021 means V94__9SCreatureFv was reached
	b .
.endfn V94__9SCreatureFv
