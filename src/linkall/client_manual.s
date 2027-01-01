.include "macros.inc"
# Hand-written link-all definitions (docs/guides/full_source_build.md). Link-all builds only.
.text

# CCreature::CenterHeight is the placeholder name of client fn_3_21258
# (include/game/CCreature.h).
.balign 4
.fn CenterHeight__9CCreatureFv, global
	b fn_3_21258
.endfn CenterHeight__9CCreatureFv
