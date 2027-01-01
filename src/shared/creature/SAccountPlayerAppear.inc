// Message 0x17C: an account player appears (SAccountPlayer.cpp includes this
// before SendAppear on the server, where it is inlined, and after it in
// alone, where it stays out of line). Placeholder names.
APPEAR_INLINE void HostSendAppear(u16 id, const Vec2& pos, const Angle& facing, u16 kind, u32 look3,
                                  u8 b44, s8 b161, s8 b162, f32 f58, f32 f5C, s16 hp, s16 power,
                                  u8 level, u32 exp, u32 resist, void* state, void* look, u32 mask,
                                  void* letters, void* params, s8 b4A, u8 b40, u32 w5C0, s16 h5C4,
                                  u16 h24, u8 b160, s8 busy, s8 b49, u8 b5C6, s8 skill, u32 charge) {
    if (BeginHostMsg(0x17C)) {
        HostWriteU16(id);
        HostWriteFloat(pos.x);
        HostWriteFloat(pos.y);
        HostWriteFloat(facing.value);
        HostWriteU16(kind);
        HostWriteU32(look3);
        HostWriteU8(b44);
        HostWriteS8(b161);
        HostWriteS8(b162);
        HostWriteFloat(f58);
        HostWriteFloat(f5C);
        HostWriteS16(hp);
        HostWriteS16(power);
        HostWriteU8(level);
        HostWriteSize(exp);
        HostWriteU32(resist);
        HostWriteData(state, 0x2E);
        HostWriteData(look, 4);
        HostWriteU32(mask);
        HostWriteData(letters, 0x10);
        HostWriteData(params, 3);
        HostWriteS8(b4A);
        HostWriteU8(b40);
        HostWriteSize(w5C0);
        HostWriteS16(h5C4);
        HostWriteU16(h24);
        HostWriteU8(b160);
        HostWriteS8(busy);
        HostWriteS8(b49);
        HostWriteU8(b5C6);
        HostWriteS8(skill);
        HostWriteSize(charge);
        EndHostMsg();
    }
}
