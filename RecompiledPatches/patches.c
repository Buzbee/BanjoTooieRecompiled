#include "recomp.h"
#include "funcs.h"

extern uint32_t builtin_base_event_index;
#define base_event_index builtin_base_event_index

RECOMP_FUNC void analog_stick_0000011C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080111C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801120: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80801124: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80801128: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080112C: or          $s0, $a1, $zero
    ctx->r16 = ctx->r5 | 0;
    // 0x80801130: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    // 0x80801134: sw          $zero, 0x0($a1)
    MEM_W(0X0, ctx->r5) = 0;
    // 0x80801138: sw          $zero, 0x0($a0)
    MEM_W(0X0, ctx->r4) = 0;
    // 0x8080113C: jal         0x8F000004
    // 0x80801140: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801140: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_0:
    // 0x80801144: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80801148: beq         $at, $zero, L_808011A4
    if (ctx->r1 == 0) {
        // 0x8080114C: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808011A4;
    }
    // 0x8080114C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80801150: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801154: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801158: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x8080115C: bne         $at, $zero, L_808011A4
    if (ctx->r1 != 0) {
        // 0x80801160: nop
    
            goto L_808011A4;
    }
    // 0x80801160: nop

    // 0x80801164: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80801168: jal         0x8F000020
    // 0x8080116C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    tooie_right_stick(rdram, ctx);
        goto after_1;
    // 0x8080116C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
    // 0x80801170: lwc1        $f2, 0x0($s1)
    ctx->f2.u32l = MEM_W(ctx->r17, 0X0);
    // 0x80801174: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80801178: nop

    // 0x8080117C: c.ueq.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x80801180: nop

    // 0x80801184: bc1f        L_808011A4
    if (!c1cs) {
        // 0x80801188: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_808011A4;
    }
    // 0x80801188: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x8080118C: lwc1        $f2, 0x0($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X0);
    // 0x80801190: c.ueq.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x80801194: nop

    // 0x80801198: bc1t        L_808011A4
    if (c1cs) {
        // 0x8080119C: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808011A4;
    }
    // 0x8080119C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808011A0: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_808011A4:
    // 0x808011A4: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808011A8: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808011AC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808011B0: jr          $ra
    // 0x808011B4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808011B4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void flag_get_raw_00000914(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801914: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80801918: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8080191C: sltiu       $at, $a0, 0x20
    ctx->r1 = ctx->r4 < 0X20 ? 1 : 0;
    // 0x80801920: beq         $at, $zero, L_8080193C
    if (ctx->r1 == 0) {
        // 0x80801924: nop
    
            goto L_8080193C;
    }
    // 0x80801924: nop

    // 0x80801928: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x8080192C: lw          $at, -0x4670($at)
    ctx->r1 = MEM_W(ctx->r1, -0X4670);
    // 0x80801930: srlv        $at, $at, $a0
    ctx->r1 = S32(U32(ctx->r1) >> (ctx->r4 & 31));
    // 0x80801934: j           L_80801A18
    // 0x80801938: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
        goto L_80801A18;
    // 0x80801938: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
L_8080193C:
    // 0x8080193C: addiu       $at, $a0, -0x29
    ctx->r1 = ADD32(ctx->r4, -0X29);
    // 0x80801940: sltiu       $at, $at, 0x57C
    ctx->r1 = ctx->r1 < 0X57C ? 1 : 0;
    // 0x80801944: beq         $at, $zero, L_80801968
    if (ctx->r1 == 0) {
        // 0x80801948: nop
    
            goto L_80801968;
    }
    // 0x80801948: nop

    // 0x8080194C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801950: lw          $at, -0x3890($at)
    ctx->r1 = MEM_W(ctx->r1, -0X3890);
    // 0x80801954: addiu       $a1, $a0, -0x28
    ctx->r5 = ADD32(ctx->r4, -0X28);
    // 0x80801958: jal         0x80000000
    // 0x8080195C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_0;
    // 0x8080195C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_0:
    // 0x80801960: j           L_80801A18
    // 0x80801964: nop

        goto L_80801A18;
    // 0x80801964: nop

L_80801968:
    // 0x80801968: addiu       $at, $a0, -0x641
    ctx->r1 = ADD32(ctx->r4, -0X641);
    // 0x8080196C: sltiu       $at, $at, 0xAC
    ctx->r1 = ctx->r1 < 0XAC ? 1 : 0;
    // 0x80801970: beq         $at, $zero, L_80801998
    if (ctx->r1 == 0) {
        // 0x80801974: nop
    
            goto L_80801998;
    }
    // 0x80801974: nop

    // 0x80801978: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080197C: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x80801980: lw          $at, 0x4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X4);
    // 0x80801984: addiu       $a1, $a0, -0x640
    ctx->r5 = ADD32(ctx->r4, -0X640);
    // 0x80801988: jal         0x80000000
    // 0x8080198C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_1;
    // 0x8080198C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_1:
    // 0x80801990: j           L_80801A18
    // 0x80801994: nop

        goto L_80801A18;
    // 0x80801994: nop

L_80801998:
    // 0x80801998: addiu       $at, $a0, -0x9C5
    ctx->r1 = ADD32(ctx->r4, -0X9C5);
    // 0x8080199C: sltiu       $at, $at, 0xFF
    ctx->r1 = ctx->r1 < 0XFF ? 1 : 0;
    // 0x808019A0: beq         $at, $zero, L_808019C8
    if (ctx->r1 == 0) {
        // 0x808019A4: nop
    
            goto L_808019C8;
    }
    // 0x808019A4: nop

    // 0x808019A8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808019AC: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x808019B0: lw          $at, 0x8($at)
    ctx->r1 = MEM_W(ctx->r1, 0X8);
    // 0x808019B4: addiu       $a1, $a0, -0x9C4
    ctx->r5 = ADD32(ctx->r4, -0X9C4);
    // 0x808019B8: jal         0x80000000
    // 0x808019BC: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_2;
    // 0x808019BC: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_2:
    // 0x808019C0: j           L_80801A18
    // 0x808019C4: nop

        goto L_80801A18;
    // 0x808019C4: nop

L_808019C8:
    // 0x808019C8: addiu       $at, $a0, -0xBB9
    ctx->r1 = ADD32(ctx->r4, -0XBB9);
    // 0x808019CC: sltiu       $at, $at, 0x5D
    ctx->r1 = ctx->r1 < 0X5D ? 1 : 0;
    // 0x808019D0: beq         $at, $zero, L_808019F4
    if (ctx->r1 == 0) {
        // 0x808019D4: nop
    
            goto L_808019F4;
    }
    // 0x808019D4: nop

    // 0x808019D8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808019DC: addiu       $at, $at, -0x3880
    ctx->r1 = ADD32(ctx->r1, -0X3880);
    // 0x808019E0: addiu       $a1, $a0, -0xBB8
    ctx->r5 = ADD32(ctx->r4, -0XBB8);
    // 0x808019E4: jal         0x80000000
    // 0x808019E8: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_3;
    // 0x808019E8: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_3:
    // 0x808019EC: j           L_80801A18
    // 0x808019F0: nop

        goto L_80801A18;
    // 0x808019F0: nop

L_808019F4:
    // 0x808019F4: addiu       $at, $a0, -0xD49
    ctx->r1 = ADD32(ctx->r4, -0XD49);
    // 0x808019F8: sltiu       $at, $at, 0x2C
    ctx->r1 = ctx->r1 < 0X2C ? 1 : 0;
    // 0x808019FC: beq         $at, $zero, L_80801A18
    if (ctx->r1 == 0) {
        // 0x80801A00: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80801A18;
    }
    // 0x80801A00: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80801A04: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801A08: addiu       $at, $at, -0x3874
    ctx->r1 = ADD32(ctx->r1, -0X3874);
    // 0x80801A0C: addiu       $a1, $a0, -0xD48
    ctx->r5 = ADD32(ctx->r4, -0XD48);
    // 0x80801A10: jal         0x80000000
    // 0x80801A14: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_4;
    // 0x80801A14: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_4:
L_80801A18:
    // 0x80801A18: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80801A1C: jr          $ra
    // 0x80801A20: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80801A20: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_808000B4_baeggaim(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801D30: addiu       $sp, $sp, -0x80
    ctx->r29 = ADD32(ctx->r29, -0X80);
    // 0x80801D34: sdc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X78, ctx->r29);
    // 0x80801D38: sdc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X70, ctx->r29);
    // 0x80801D3C: sdc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X68, ctx->r29);
    // 0x80801D40: sdc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X60, ctx->r29);
    // 0x80801D44: sdc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X58, ctx->r29);
    // 0x80801D48: sdc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X50, ctx->r29);
    // 0x80801D4C: sw          $ra, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r31;
    // 0x80801D50: sw          $s5, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->r21;
    // 0x80801D54: sw          $s4, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r20;
    // 0x80801D58: sw          $s3, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r19;
    // 0x80801D5C: sw          $s2, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r18;
    // 0x80801D60: sw          $s1, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r17;
    // 0x80801D64: sw          $s0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r16;
    // 0x80801D68: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80801D6C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80801D70: lw          $at, 0x68($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X68);
    // 0x80801D74: lbu         $s5, 0x9($at)
    ctx->r21 = MEM_BU(ctx->r1, 0X9);
    // 0x80801D78: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x80801D7C: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x80801D80: addiu       $s2, $a1, 0x4
    ctx->r18 = ADD32(ctx->r5, 0X4);
    // 0x80801D84: jal         0x80000000
    // 0x80801D88: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    _baeggcursor_entrypoint_3(rdram, ctx);
        goto after_0;
    // 0x80801D88: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_0:
    // 0x80801D8C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801D90: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801D94: bne         $at, $zero, L_80801E5C
    if (ctx->r1 != 0) {
        // 0x80801D98: nop
    
            goto L_80801E5C;
    }
    // 0x80801D98: nop

    // 0x80801D9C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801DA0: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80801DA4: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80801DA8: beq         $at, $zero, L_80801E5C
    if (ctx->r1 == 0) {
        // 0x80801DAC: nop
    
            goto L_80801E5C;
    }
    // 0x80801DAC: nop

    // 0x80801DB0: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80801DB4: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80801DB8: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80801DBC: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801DC0: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80801DC4: bne         $at, $s0, L_80801E5C
    if (ctx->r1 != ctx->r16) {
        // 0x80801DC8: nop
    
            goto L_80801E5C;
    }
    // 0x80801DC8: nop

    // 0x80801DCC: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80801DD0: jal         0x8F000028
    // 0x80801DD4: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_gyro(rdram, ctx);
        goto after_1;
    // 0x80801DD4: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_1:
    // 0x80801DD8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801DDC: jal         0x80000000
    // 0x80801DE0: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    func_80095738(rdram, ctx);
        goto after_2;
    // 0x80801DE0: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    after_2:
    // 0x80801DE4: beq         $v0, $zero, L_80801F14
    if (ctx->r2 == 0) {
        // 0x80801DE8: or          $s3, $v0, $zero
        ctx->r19 = ctx->r2 | 0;
            goto L_80801F14;
    }
    // 0x80801DE8: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
L_80801DEC:
    // 0x80801DEC: jal         0x8F000004
    // 0x80801DF0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801DF0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_3:
    // 0x80801DF4: or          $s4, $v0, $zero
    ctx->r20 = ctx->r2 | 0;
    // 0x80801DF8: jal         0x80000000
    // 0x80801DFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_4;
    // 0x80801DFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80801E00: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80801E04: jal         0x80000000
    // 0x80801E08: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_5;
    // 0x80801E08: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80801E0C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80801E10: addiu       $a0, $sp, 0x28
    ctx->r4 = ADD32(ctx->r29, 0X28);
    // 0x80801E14: jal         0x80801050
    // 0x80801E18: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    tooie_aim_stick(rdram, ctx);
        goto after_6;
    // 0x80801E18: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_6:
    // 0x80801E1C: beq         $v0, $zero, L_80801F34
    if (ctx->r2 == 0) {
        // 0x80801E20: nop
    
            goto L_80801F34;
    }
    // 0x80801E20: nop

    // 0x80801E24: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80801E28: lwc1        $f28, 0x28($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80801E2C: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80801E30: nop

    // 0x80801E34: bc1f        L_80801E40
    if (!c1cs) {
        // 0x80801E38: nop
    
            goto L_80801E40;
    }
    // 0x80801E38: nop

    // 0x80801E3C: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_80801E40:
    // 0x80801E40: lwc1        $f24, 0x24($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80801E44: c.eq.s      $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x80801E48: nop

    // 0x80801E4C: bc1f        L_80801F3C
    if (!c1cs) {
        // 0x80801E50: nop
    
            goto L_80801F3C;
    }
    // 0x80801E50: nop

    // 0x80801E54: j           L_80801F3C
    // 0x80801E58: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
        goto L_80801F3C;
    // 0x80801E58: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_80801E5C:
    // 0x80801E5C: jal         0x80000000
    // 0x80801E60: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_7;
    // 0x80801E60: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80801E64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E68: lwc1        $f2, 0x555C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80801E6C: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801E70: add.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80801E74: jal         0x80000000
    // 0x80801E78: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x80801E78: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80801E7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E80: lwc1        $f2, 0x55FC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55FC);
    // 0x80801E84: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801E88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E8C: lwc1        $f4, 0x55B4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55B4);
    // 0x80801E90: add.s       $f22, $f0, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f22.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80801E94: add.s       $f14, $f20, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = ctx->f20.fl + ctx->f4.fl;
    // 0x80801E98: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x80801E9C: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x80801EA0: jal         0x80000000
    // 0x80801EA4: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_9;
    // 0x80801EA4: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_9:
    // 0x80801EA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801EAC: lwc1        $f2, 0x55D0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x80801EB0: add.s       $f14, $f22, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f22.fl + ctx->f2.fl;
    // 0x80801EB4: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x80801EB8: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x80801EBC: jal         0x80000000
    // 0x80801EC0: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_10;
    // 0x80801EC0: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_10:
    // 0x80801EC4: swc1        $f0, 0x4($s1)
    MEM_W(0X4, ctx->r17) = ctx->f0.u32l;
    // 0x80801EC8: mfc1        $a2, $f0
    ctx->r6 = (int32_t)ctx->f0.u32l;
    // 0x80801ECC: lw          $a1, 0x0($s1)
    ctx->r5 = MEM_W(ctx->r17, 0X0);
    // 0x80801ED0: jal         0x80000000
    // 0x80801ED4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_11;
    // 0x80801ED4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
L_80801ED8:
    // 0x80801ED8: lw          $s0, 0x34($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X34);
    // 0x80801EDC: lw          $s1, 0x38($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X38);
    // 0x80801EE0: lw          $s2, 0x3C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X3C);
    // 0x80801EE4: lw          $s3, 0x40($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X40);
    // 0x80801EE8: lw          $s4, 0x44($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X44);
    // 0x80801EEC: lw          $s5, 0x48($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X48);
    // 0x80801EF0: lw          $ra, 0x4C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X4C);
    // 0x80801EF4: ldc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X50);
    // 0x80801EF8: ldc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X58);
    // 0x80801EFC: ldc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X60);
    // 0x80801F00: ldc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X68);
    // 0x80801F04: ldc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X70);
    // 0x80801F08: ldc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X78);
    // 0x80801F0C: jr          $ra
    // 0x80801F10: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
    return;
    // 0x80801F10: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
L_80801F14:
    // 0x80801F14: jal         0x80000000
    // 0x80801F18: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_1(rdram, ctx);
        goto after_12;
    // 0x80801F18: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x80801F1C: beq         $v0, $zero, L_80801DEC
    if (ctx->r2 == 0) {
        // 0x80801F20: nop
    
            goto L_80801DEC;
    }
    // 0x80801F20: nop

    // 0x80801F24: mtc1        $zero, $f28
    ctx->f28.u32l = 0;
    // 0x80801F28: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x80801F2C: j           L_80801F68
    // 0x80801F30: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
        goto L_80801F68;
    // 0x80801F30: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
L_80801F34:
    // 0x80801F34: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
    // 0x80801F38: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_80801F3C:
    // 0x80801F3C: andi        $at, $s4, 0x2
    ctx->r1 = ctx->r20 & 0X2;
    // 0x80801F40: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80801F44: bne         $at, $zero, L_80801F50
    if (ctx->r1 != 0) {
        // 0x80801F48: nop
    
            goto L_80801F50;
    }
    // 0x80801F48: nop

    // 0x80801F4C: neg.s       $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = -ctx->f24.fl;
L_80801F50:
    // 0x80801F50: andi        $at, $s4, 0x1
    ctx->r1 = ctx->r20 & 0X1;
    // 0x80801F54: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80801F58: bne         $at, $zero, L_80801F64
    if (ctx->r1 != 0) {
        // 0x80801F5C: nop
    
            goto L_80801F64;
    }
    // 0x80801F5C: nop

    // 0x80801F60: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80801F64:
    // 0x80801F64: sltiu       $s4, $s3, 0x1
    ctx->r20 = ctx->r19 < 0X1 ? 1 : 0;
L_80801F68:
    // 0x80801F68: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80801F6C: beq         $s5, $at, L_80801F90
    if (ctx->r21 == ctx->r1) {
        // 0x80801F70: nop
    
            goto L_80801F90;
    }
    // 0x80801F70: nop

    // 0x80801F74: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x80801F78: beq         $s5, $at, L_80801F90
    if (ctx->r21 == ctx->r1) {
        // 0x80801F7C: nop
    
            goto L_80801F90;
    }
    // 0x80801F7C: nop

    // 0x80801F80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F84: sw          $zero, 0x5830($at)
    MEM_W(0X5830, ctx->r1) = 0;
    // 0x80801F88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F8C: sw          $zero, 0x5834($at)
    MEM_W(0X5834, ctx->r1) = 0;
L_80801F90:
    // 0x80801F90: jal         0x80000000
    // 0x80801F94: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_13;
    // 0x80801F94: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_13:
    // 0x80801F98: jal         0x80000000
    // 0x80801F9C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800A8984(rdram, ctx);
        goto after_14;
    // 0x80801F9C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_14:
    // 0x80801FA0: beq         $v0, $zero, L_80801FB4
    if (ctx->r2 == 0) {
        // 0x80801FA4: nop
    
            goto L_80801FB4;
    }
    // 0x80801FA4: nop

    // 0x80801FA8: lwc1        $f0, 0xF4($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0XF4);
    // 0x80801FAC: j           L_80801FB8
    // 0x80801FB0: nop

        goto L_80801FB8;
    // 0x80801FB0: nop

L_80801FB4:
    // 0x80801FB4: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_80801FB8:
    // 0x80801FB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FBC: lwc1        $f4, 0x5564($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5564);
    // 0x80801FC0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FC4: lwc1        $f2, 0x559C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80801FC8: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80801FCC: nop

    // 0x80801FD0: bc1t        L_80801FE0
    if (c1cs) {
        // 0x80801FD4: nop
    
            goto L_80801FE0;
    }
    // 0x80801FD4: nop

    // 0x80801FD8: j           L_80801FF8
    // 0x80801FDC: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
        goto L_80801FF8;
    // 0x80801FDC: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80801FE0:
    // 0x80801FE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FE4: lwc1        $f4, 0x555C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80801FE8: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80801FEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FF0: lwc1        $f6, 0x5620($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5620);
    // 0x80801FF4: mul.s       $f26, $f4, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
L_80801FF8:
    // 0x80801FF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FFC: lwc1        $f4, 0x5600($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5600);
    // 0x80802000: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80802004: nop

    // 0x80802008: bc1f        L_80802014
    if (!c1cs) {
        // 0x8080200C: nop
    
            goto L_80802014;
    }
    // 0x8080200C: nop

    // 0x80802010: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80802014:
    // 0x80802014: jal         0x80000000
    // 0x80802018: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_15;
    // 0x80802018: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080201C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802020: lwc1        $f2, 0x55C4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55C4);
    // 0x80802024: jal         0x80000000
    // 0x80802028: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    func_800D8FF8(rdram, ctx);
        goto after_16;
    // 0x80802028: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    after_16:
    // 0x8080202C: mul.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f20.fl, ctx->f0.fl);
    // 0x80802030: beq         $s4, $zero, L_80802188
    if (ctx->r20 == 0) {
        // 0x80802034: mul.s       $f22, $f0, $f26
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
            goto L_80802188;
    }
    // 0x80802034: mul.s       $f22, $f0, $f26
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
    // 0x80802038: lwc1        $f2, 0x1C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x8080203C: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
    // 0x80802040: nop

    // 0x80802044: c.ueq.s     $f28, $f30
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f28.fl == ctx->f30.fl;
    // 0x80802048: nop

    // 0x8080204C: bc1f        L_8080208C
    if (!c1cs) {
        // 0x80802050: lwc1        $f20, 0x20($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
            goto L_8080208C;
    }
    // 0x80802050: lwc1        $f20, 0x20($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80802054: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802058: nop

    // 0x8080205C: c.ueq.s     $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x80802060: nop

    // 0x80802064: bc1f        L_8080208C
    if (!c1cs) {
        // 0x80802068: nop
    
            goto L_8080208C;
    }
    // 0x80802068: nop

    // 0x8080206C: c.ueq.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x80802070: nop

    // 0x80802074: bc1f        L_8080208C
    if (!c1cs) {
        // 0x80802078: nop
    
            goto L_8080208C;
    }
    // 0x80802078: nop

    // 0x8080207C: c.eq.s      $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x80802080: nop

    // 0x80802084: bc1t        L_8080212C
    if (c1cs) {
        // 0x80802088: nop
    
            goto L_8080212C;
    }
    // 0x80802088: nop

L_8080208C:
    // 0x8080208C: swc1        $f2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f2.u32l;
    // 0x80802090: swc1        $f22, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f22.u32l;
    // 0x80802094: jal         0x80000000
    // 0x80802098: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_17;
    // 0x80802098: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
    // 0x8080209C: jal         0x80000000
    // 0x808020A0: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_18;
    // 0x808020A0: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    after_18:
    // 0x808020A4: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808020A8: jal         0x80000000
    // 0x808020AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_19;
    // 0x808020AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_19:
    // 0x808020B0: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
    // 0x808020B4: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x808020B8: jal         0x80000000
    // 0x808020BC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_20;
    // 0x808020BC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_20:
    // 0x808020C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020C4: lwc1        $f0, 0x55C4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55C4);
    // 0x808020C8: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808020CC: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808020D0: mul.s       $f22, $f0, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
    // 0x808020D4: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x808020D8: lwc1        $f2, 0x2C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808020DC: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x808020E0: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x808020E4: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x808020E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808020EC: jal         0x80000000
    // 0x808020F0: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_21;
    // 0x808020F0: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_21:
    // 0x808020F4: bne         $v0, $zero, L_80802118
    if (ctx->r2 != 0) {
        // 0x808020F8: nop
    
            goto L_80802118;
    }
    // 0x808020F8: nop

    // 0x808020FC: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x80802100: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802104: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802108: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x8080210C: jal         0x80000000
    // 0x80802110: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_22;
    // 0x80802110: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    after_22:
    // 0x80802114: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80802118:
    // 0x80802118: sw          $zero, 0x30($sp)
    MEM_W(0X30, ctx->r29) = 0;
    // 0x8080211C: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x80802120: jal         0x80000000
    // 0x80802124: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_23;
    // 0x80802124: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    after_23:
    // 0x80802128: lwc1        $f22, 0x18($sp)
    ctx->f22.u32l = MEM_W(ctx->r29, 0X18);
L_8080212C:
    // 0x8080212C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802130: sw          $zero, 0x5830($at)
    MEM_W(0X5830, ctx->r1) = 0;
    // 0x80802134: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802138: jal         0x80000000
    // 0x8080213C: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_24;
    // 0x8080213C: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_24:
    // 0x80802140: beq         $v0, $zero, L_8080217C
    if (ctx->r2 == 0) {
        // 0x80802144: nop
    
            goto L_8080217C;
    }
    // 0x80802144: nop

    // 0x80802148: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x8080214C: beq         $s5, $at, L_80802160
    if (ctx->r21 == ctx->r1) {
        // 0x80802150: nop
    
            goto L_80802160;
    }
    // 0x80802150: nop

    // 0x80802154: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802158: bne         $s5, $at, L_808021CC
    if (ctx->r21 != ctx->r1) {
        // 0x8080215C: nop
    
            goto L_808021CC;
    }
    // 0x8080215C: nop

L_80802160:
    // 0x80802160: lwc1        $f0, 0x1C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80802164: mul.s       $f0, $f26, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f26.fl, ctx->f0.fl);
    // 0x80802168: mul.s       $f2, $f24, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x8080216C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802170: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802174: lwc1        $f2, 0x5834($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5834);
    // 0x80802178: add.s       $f30, $f2, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f2.fl + ctx->f0.fl;
L_8080217C:
    // 0x8080217C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802180: j           L_808021CC
    // 0x80802184: swc1        $f30, 0x5834($at)
    MEM_W(0X5834, ctx->r1) = ctx->f30.u32l;
        goto L_808021CC;
    // 0x80802184: swc1        $f30, 0x5834($at)
    MEM_W(0X5834, ctx->r1) = ctx->f30.u32l;
L_80802188:
    // 0x80802188: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x8080218C: beq         $s5, $at, L_808021A0
    if (ctx->r21 == ctx->r1) {
        // 0x80802190: nop
    
            goto L_808021A0;
    }
    // 0x80802190: nop

    // 0x80802194: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802198: bne         $s5, $at, L_808021CC
    if (ctx->r21 != ctx->r1) {
        // 0x8080219C: nop
    
            goto L_808021CC;
    }
    // 0x8080219C: nop

L_808021A0:
    // 0x808021A0: beq         $s3, $zero, L_808021D8
    if (ctx->r19 == 0) {
        // 0x808021A4: nop
    
            goto L_808021D8;
    }
    // 0x808021A4: nop

    // 0x808021A8: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x808021AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021B0: lwc1        $f2, 0x5834($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5834);
    // 0x808021B4: add.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808021B8: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x808021BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021C0: lwc1        $f4, 0x5830($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5830);
    // 0x808021C4: j           L_80802288
    // 0x808021C8: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
        goto L_80802288;
    // 0x808021C8: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_808021CC:
    // 0x808021CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021D0: j           L_808022B0
    // 0x808021D4: lwc1        $f0, 0x5830($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5830);
        goto L_808022B0;
    // 0x808021D4: lwc1        $f0, 0x5830($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5830);
L_808021D8:
    // 0x808021D8: jal         0x80000000
    // 0x808021DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_25;
    // 0x808021DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_25:
    // 0x808021E0: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x808021E4: nop

    // 0x808021E8: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x808021EC: nop

    // 0x808021F0: bc1f        L_808021FC
    if (!c1cs) {
        // 0x808021F4: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_808021FC;
    }
    // 0x808021F4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808021F8: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
L_808021FC:
    // 0x808021FC: jal         0x80000000
    // 0x80802200: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_26;
    // 0x80802200: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_26:
    // 0x80802204: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80802208: nop

    // 0x8080220C: bc1f        L_80802218
    if (!c1cs) {
        // 0x80802210: nop
    
            goto L_80802218;
    }
    // 0x80802210: nop

    // 0x80802214: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80802218:
    // 0x80802218: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x8080221C: nop

    // 0x80802220: bc1f        L_8080222C
    if (!c1cs) {
        // 0x80802224: nop
    
            goto L_8080222C;
    }
    // 0x80802224: nop

    // 0x80802228: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_8080222C:
    // 0x8080222C: jal         0x80000000
    // 0x80802230: nop

    func_800D8FF8(rdram, ctx);
        goto after_27;
    // 0x80802230: nop

    after_27:
    // 0x80802234: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802238: lwc1        $f2, 0x5628($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x8080223C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802240: lwc1        $f4, 0x55F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55F8);
    // 0x80802244: mul.s       $f4, $f20, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f20.fl, ctx->f4.fl);
    // 0x80802248: mul.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f4.fl, ctx->f0.fl);
    // 0x8080224C: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802250: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80802254: nop

    // 0x80802258: bc1f        L_80802264
    if (!c1cs) {
        // 0x8080225C: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80802264;
    }
    // 0x8080225C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802260: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_80802264:
    // 0x80802264: lwc1        $f4, 0x5834($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X5834);
    // 0x80802268: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x8080226C: nop

    // 0x80802270: bc1t        L_8080227C
    if (c1cs) {
        // 0x80802274: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_8080227C;
    }
    // 0x80802274: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802278: mov.s       $f22, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    ctx->f22.fl = ctx->f2.fl;
L_8080227C:
    // 0x8080227C: mul.s       $f2, $f4, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f22.fl);
    // 0x80802280: lwc1        $f0, 0x5830($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5830);
    // 0x80802284: mul.s       $f0, $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
L_80802288:
    // 0x80802288: lwc1        $f4, 0x20($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X20);
    // 0x8080228C: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x80802290: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80802294: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802298: swc1        $f0, 0x5830($at)
    MEM_W(0X5830, ctx->r1) = ctx->f0.u32l;
    // 0x8080229C: lwc1        $f4, 0x1C($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x808022A0: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x808022A4: sub.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f2.fl - ctx->f4.fl;
    // 0x808022A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022AC: swc1        $f2, 0x5834($at)
    MEM_W(0X5834, ctx->r1) = ctx->f2.u32l;
L_808022B0:
    // 0x808022B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022B4: lwc1        $f2, 0x55DC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x808022B8: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808022BC: nop

    // 0x808022C0: bc1t        L_808022E0
    if (c1cs) {
        // 0x808022C4: nop
    
            goto L_808022E0;
    }
    // 0x808022C4: nop

    // 0x808022C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022CC: lwc1        $f2, 0x555C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x808022D0: c.ole.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x808022D4: nop

    // 0x808022D8: bc1t        L_808022EC
    if (c1cs) {
        // 0x808022DC: nop
    
            goto L_808022EC;
    }
    // 0x808022DC: nop

L_808022E0:
    // 0x808022E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022E4: swc1        $f2, 0x5830($at)
    MEM_W(0X5830, ctx->r1) = ctx->f2.u32l;
    // 0x808022E8: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808022EC:
    // 0x808022EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022F0: lwc1        $f4, 0x55E4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55E4);
    // 0x808022F4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808022F8: lwc1        $f2, 0x5834($v0)
    ctx->f2.u32l = MEM_W(ctx->r2, 0X5834);
    // 0x808022FC: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x80802300: nop

    // 0x80802304: bc1t        L_80802324
    if (c1cs) {
        // 0x80802308: nop
    
            goto L_80802324;
    }
    // 0x80802308: nop

    // 0x8080230C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802310: lwc1        $f4, 0x55FC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55FC);
    // 0x80802314: c.ole.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl <= ctx->f4.fl;
    // 0x80802318: nop

    // 0x8080231C: bc1t        L_8080232C
    if (c1cs) {
        // 0x80802320: nop
    
            goto L_8080232C;
    }
    // 0x80802320: nop

L_80802324:
    // 0x80802324: swc1        $f4, 0x5834($v0)
    MEM_W(0X5834, ctx->r2) = ctx->f4.u32l;
    // 0x80802328: mov.s       $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.fl = ctx->f4.fl;
L_8080232C:
    // 0x8080232C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802330: lwc1        $f4, 0x555C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80802334: add.s       $f20, $f2, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x80802338: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080233C: lwc1        $f2, 0x55D4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D4);
    // 0x80802340: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x80802344: beq         $s5, $at, L_80802358
    if (ctx->r21 == ctx->r1) {
        // 0x80802348: add.s       $f14, $f0, $f2
        CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
            goto L_80802358;
    }
    // 0x80802348: add.s       $f14, $f0, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x8080234C: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802350: bne         $s5, $at, L_80802360
    if (ctx->r21 != ctx->r1) {
        // 0x80802354: nop
    
            goto L_80802360;
    }
    // 0x80802354: nop

L_80802358:
    // 0x80802358: j           L_8080238C
    // 0x8080235C: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
        goto L_8080238C;
    // 0x8080235C: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
L_80802360:
    // 0x80802360: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x80802364: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x80802368: jal         0x80000000
    // 0x8080236C: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_28;
    // 0x8080236C: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_28:
    // 0x80802370: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x80802374: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x80802378: mov.s       $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    ctx->f14.fl = ctx->f20.fl;
    // 0x8080237C: jal         0x80000000
    // 0x80802380: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_29;
    // 0x80802380: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_29:
    // 0x80802384: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802388: lwc1        $f14, 0x0($s1)
    ctx->f14.u32l = MEM_W(ctx->r17, 0X0);
L_8080238C:
    // 0x8080238C: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80802390: mfc1        $a1, $f14
    ctx->r5 = (int32_t)ctx->f14.u32l;
    // 0x80802394: nop

    // 0x80802398: mfc1        $a2, $f20
    ctx->r6 = (int32_t)ctx->f20.u32l;
    // 0x8080239C: nop

    // 0x808023A0: jal         0x80000000
    // 0x808023A4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_30;
    // 0x808023A4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_30:
    // 0x808023A8: j           L_80801ED8
    // 0x808023AC: nop

        goto L_80801ED8;
    // 0x808023AC: nop

;}
RECOMP_FUNC void tooie_aim_stick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801050: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801054: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80801058: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x8080105C: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80801060: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80801064: or          $s0, $a1, $zero
    ctx->r16 = ctx->r5 | 0;
    // 0x80801068: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    // 0x8080106C: jal         0x8F000004
    // 0x80801070: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801070: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_0:
    // 0x80801074: beq         $v0, $zero, L_80801098
    if (ctx->r2 == 0) {
        // 0x80801078: lui         $s2, 0x8012
        ctx->r18 = S32(0X8012 << 16);
            goto L_80801098;
    }
    // 0x80801078: lui         $s2, 0x8012
    ctx->r18 = S32(0X8012 << 16);
    // 0x8080107C: lbu         $at, 0x7760($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X7760);
    // 0x80801080: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x80801084: bne         $at, $zero, L_80801098
    if (ctx->r1 != 0) {
        // 0x80801088: nop
    
            goto L_80801098;
    }
    // 0x80801088: nop

    // 0x8080108C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801090: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80801094: sb          $v0, 0x5840($at)
    MEM_B(0X5840, ctx->r1) = ctx->r2;
L_80801098:
    // 0x80801098: sw          $zero, 0x0($s0)
    MEM_W(0X0, ctx->r16) = 0;
    // 0x8080109C: sw          $zero, 0x0($s1)
    MEM_W(0X0, ctx->r17) = 0;
    // 0x808010A0: jal         0x8F000004
    // 0x808010A4: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x808010A4: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_1:
    // 0x808010A8: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x808010AC: beq         $at, $zero, L_80801104
    if (ctx->r1 == 0) {
        // 0x808010B0: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80801104;
    }
    // 0x808010B0: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808010B4: lbu         $at, 0x7760($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X7760);
    // 0x808010B8: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x808010BC: bne         $at, $zero, L_80801104
    if (ctx->r1 != 0) {
        // 0x808010C0: nop
    
            goto L_80801104;
    }
    // 0x808010C0: nop

    // 0x808010C4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x808010C8: jal         0x8F000020
    // 0x808010CC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    tooie_right_stick(rdram, ctx);
        goto after_2;
    // 0x808010CC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
    // 0x808010D0: lwc1        $f2, 0x0($s1)
    ctx->f2.u32l = MEM_W(ctx->r17, 0X0);
    // 0x808010D4: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x808010D8: nop

    // 0x808010DC: c.ueq.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x808010E0: nop

    // 0x808010E4: bc1f        L_80801104
    if (!c1cs) {
        // 0x808010E8: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_80801104;
    }
    // 0x808010E8: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808010EC: lwc1        $f2, 0x0($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X0);
    // 0x808010F0: c.ueq.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x808010F4: nop

    // 0x808010F8: bc1t        L_80801104
    if (c1cs) {
        // 0x808010FC: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80801104;
    }
    // 0x808010FC: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80801100: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80801104:
    // 0x80801104: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80801108: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x8080110C: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80801110: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80801114: jr          $ra
    // 0x80801118: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80801118: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_80804848_bsfirstp(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808023B0: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x808023B4: sdc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X58, ctx->r29);
    // 0x808023B8: sdc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X50, ctx->r29);
    // 0x808023BC: sdc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X48, ctx->r29);
    // 0x808023C0: sdc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X40, ctx->r29);
    // 0x808023C4: sdc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X38, ctx->r29);
    // 0x808023C8: sdc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X30, ctx->r29);
    // 0x808023CC: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x808023D0: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x808023D4: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x808023D8: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x808023DC: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x808023E0: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x808023E4: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x808023E8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x808023EC: lw          $s3, 0x188($a0)
    ctx->r19 = MEM_W(ctx->r4, 0X188);
    // 0x808023F0: addiu       $a3, $s3, 0x11C
    ctx->r7 = ADD32(ctx->r19, 0X11C);
    // 0x808023F4: addiu       $a1, $zero, 0xA
    ctx->r5 = ADD32(0, 0XA);
    // 0x808023F8: jal         0x80000000
    // 0x808023FC: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_0;
    // 0x808023FC: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    after_0:
    // 0x80802400: addiu       $a3, $s3, 0x124
    ctx->r7 = ADD32(ctx->r19, 0X124);
    // 0x80802404: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802408: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    // 0x8080240C: jal         0x80000000
    // 0x80802410: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_1;
    // 0x80802410: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    after_1:
    // 0x80802414: addiu       $s2, $zero, 0x0
    ctx->r18 = ADD32(0, 0X0);
    // 0x80802418: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x8080241C: beq         $s1, $at, L_808024EC
    if (ctx->r17 == ctx->r1) {
        // 0x80802420: mtc1        $zero, $f22
        ctx->f22.u32l = 0;
            goto L_808024EC;
    }
    // 0x80802420: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80802424: lw          $s4, 0x118($s3)
    ctx->r20 = MEM_W(ctx->r19, 0X118);
    // 0x80802428: lwc1        $f30, 0x124($s3)
    ctx->f30.u32l = MEM_W(ctx->r19, 0X124);
    // 0x8080242C: lwc1        $f28, 0x11C($s3)
    ctx->f28.u32l = MEM_W(ctx->r19, 0X11C);
    // 0x80802430: beq         $s1, $zero, L_80802470
    if (ctx->r17 == 0) {
        // 0x80802434: nop
    
            goto L_80802470;
    }
    // 0x80802434: nop

    // 0x80802438: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8080243C: bne         $s1, $at, L_80802744
    if (ctx->r17 != ctx->r1) {
        // 0x80802440: nop
    
            goto L_80802744;
    }
    // 0x80802440: nop

    // 0x80802444: sltiu       $at, $s4, 0x1
    ctx->r1 = ctx->r20 < 0X1 ? 1 : 0;
    // 0x80802448: bne         $at, $zero, L_80802454
    if (ctx->r1 != 0) {
        // 0x8080244C: nop
    
            goto L_80802454;
    }
    // 0x8080244C: nop

    // 0x80802450: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
L_80802454:
    // 0x80802454: jal         0x80000000
    // 0x80802458: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_2;
    // 0x80802458: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x8080245C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802460: jal         0x80000000
    // 0x80802464: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_3;
    // 0x80802464: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80802468: j           L_80802630
    // 0x8080246C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
        goto L_80802630;
    // 0x8080246C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_80802470:
    // 0x80802470: jal         0x80000000
    // 0x80802474: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A3274(rdram, ctx);
        goto after_4;
    // 0x80802474: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80802478: addiu       $at, $zero, 0x9
    ctx->r1 = ADD32(0, 0X9);
    // 0x8080247C: xor         $at, $v0, $at
    ctx->r1 = ctx->r2 ^ ctx->r1;
    // 0x80802480: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802484: lui         $v0, 0x8012
    ctx->r2 = S32(0X8012 << 16);
    // 0x80802488: lbu         $v0, 0x7760($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X7760);
    // 0x8080248C: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x80802490: and         $s2, $at, $v0
    ctx->r18 = ctx->r1 & ctx->r2;
    // 0x80802494: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802498: bne         $s2, $at, L_80802500
    if (ctx->r18 != ctx->r1) {
        // 0x8080249C: nop
    
            goto L_80802500;
    }
    // 0x8080249C: nop

    // 0x808024A0: bne         $s4, $zero, L_80802500
    if (ctx->r20 != 0) {
        // 0x808024A4: nop
    
            goto L_80802500;
    }
    // 0x808024A4: nop

    // 0x808024A8: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x808024AC: jal         0x80801050
    // 0x808024B0: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_aim_stick(rdram, ctx);
        goto after_5;
    // 0x808024B0: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_5:
    // 0x808024B4: jal         0x8F000004
    // 0x808024B8: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    tooie_option(rdram, ctx);
        goto after_6;
    // 0x808024B8: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    after_6:
    // 0x808024BC: beq         $v0, $zero, L_8080254C
    if (ctx->r2 == 0) {
        // 0x808024C0: nop
    
            goto L_8080254C;
    }
    // 0x808024C0: nop

    // 0x808024C4: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808024C8: add.s       $f24, $f28, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f24.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x808024CC: jal         0x80000000
    // 0x808024D0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_7;
    // 0x808024D0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808024D4: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808024D8: jal         0x80000000
    // 0x808024DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_8;
    // 0x808024DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x808024E0: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x808024E4: j           L_808025AC
    // 0x808024E8: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
        goto L_808025AC;
    // 0x808024E8: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
L_808024EC:
    // 0x808024EC: mov.s       $f20, $f22
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 22);
    ctx->f20.fl = ctx->f22.fl;
    // 0x808024F0: mov.s       $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    ctx->f26.fl = ctx->f22.fl;
    // 0x808024F4: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
    // 0x808024F8: j           L_80802630
    // 0x808024FC: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
        goto L_80802630;
    // 0x808024FC: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_80802500:
    // 0x80802500: beq         $s4, $zero, L_80802528
    if (ctx->r20 == 0) {
        // 0x80802504: nop
    
            goto L_80802528;
    }
    // 0x80802504: nop

    // 0x80802508: jal         0x80000000
    // 0x8080250C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x8080250C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x80802510: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802514: jal         0x80000000
    // 0x80802518: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_10;
    // 0x80802518: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_10:
    // 0x8080251C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x80802520: j           L_80802630
    // 0x80802524: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_80802630;
    // 0x80802524: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_80802528:
    // 0x80802528: jal         0x80000000
    // 0x8080252C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_11;
    // 0x8080252C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x80802530: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802534: jal         0x80000000
    // 0x80802538: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_12;
    // 0x80802538: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x8080253C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802540: mov.s       $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    ctx->f26.fl = ctx->f30.fl;
    // 0x80802544: j           L_80802630
    // 0x80802548: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_80802630;
    // 0x80802548: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_8080254C:
    // 0x8080254C: jal         0x8F000004
    // 0x80802550: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80802550: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_13:
    // 0x80802554: or          $s2, $v0, $zero
    ctx->r18 = ctx->r2 | 0;
    // 0x80802558: jal         0x80000000
    // 0x8080255C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_14;
    // 0x8080255C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_14:
    // 0x80802560: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x80802564: jal         0x80000000
    // 0x80802568: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_15;
    // 0x80802568: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080256C: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802570: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x80802574: add.s       $f2, $f30, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80802578: andi        $at, $s2, 0x2
    ctx->r1 = ctx->r18 & 0X2;
    // 0x8080257C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802580: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802584: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802588: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x8080258C: bne         $at, $zero, L_80802598
    if (ctx->r1 != 0) {
        // 0x80802590: sb          $v1, 0x5838($v0)
        MEM_B(0X5838, ctx->r2) = ctx->r3;
            goto L_80802598;
    }
    // 0x80802590: sb          $v1, 0x5838($v0)
    MEM_B(0X5838, ctx->r2) = ctx->r3;
    // 0x80802594: neg.s       $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = -ctx->f2.fl;
L_80802598:
    // 0x80802598: andi        $at, $s2, 0x1
    ctx->r1 = ctx->r18 & 0X1;
    // 0x8080259C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808025A0: bne         $at, $zero, L_808025AC
    if (ctx->r1 != 0) {
        // 0x808025A4: add.s       $f0, $f28, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_808025AC;
    }
    // 0x808025A4: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x808025A8: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_808025AC:
    // 0x808025AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808025B0: lwc1        $f28, 0x5608($at)
    ctx->f28.u32l = MEM_W(ctx->r1, 0X5608);
    // 0x808025B4: c.olt.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl < ctx->f28.fl;
    // 0x808025B8: nop

    // 0x808025BC: bc1t        L_808025C8
    if (c1cs) {
        // 0x808025C0: mov.s       $f20, $f28
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
            goto L_808025C8;
    }
    // 0x808025C0: mov.s       $f20, $f28
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
    // 0x808025C4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_808025C8:
    // 0x808025C8: c.olt.s     $f2, $f28
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f2.fl < ctx->f28.fl;
    // 0x808025CC: nop

    // 0x808025D0: bc1t        L_808025DC
    if (c1cs) {
        // 0x808025D4: mov.s       $f26, $f28
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
            goto L_808025DC;
    }
    // 0x808025D4: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808025D8: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_808025DC:
    // 0x808025DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808025E0: lwc1        $f0, 0x5628($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x808025E4: c.ole.s     $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f26.fl <= ctx->f0.fl;
    // 0x808025E8: nop

    // 0x808025EC: bc1f        L_8080277C
    if (!c1cs) {
        // 0x808025F0: nop
    
            goto L_8080277C;
    }
    // 0x808025F0: nop

    // 0x808025F4: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x808025F8: nop

    // 0x808025FC: bc1f        L_8080278C
    if (!c1cs) {
        // 0x80802600: nop
    
            goto L_8080278C;
    }
    // 0x80802600: nop

L_80802604:
    // 0x80802604: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802608: nop

    // 0x8080260C: bc1f        L_8080279C
    if (!c1cs) {
        // 0x80802610: nop
    
            goto L_8080279C;
    }
    // 0x80802610: nop

L_80802614:
    // 0x80802614: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80802618: nop

    // 0x8080261C: bc1t        L_80802628
    if (c1cs) {
        // 0x80802620: nop
    
            goto L_80802628;
    }
    // 0x80802620: nop

L_80802624:
    // 0x80802624: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80802628:
    // 0x80802628: addiu       $s2, $zero, 0x1
    ctx->r18 = ADD32(0, 0X1);
    // 0x8080262C: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_80802630:
    // 0x80802630: addiu       $a0, $s3, 0x12C
    ctx->r4 = ADD32(ctx->r19, 0X12C);
    // 0x80802634: jal         0x80000000
    // 0x80802638: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_16;
    // 0x80802638: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    after_16:
    // 0x8080263C: addiu       $a0, $s3, 0x148
    ctx->r4 = ADD32(ctx->r19, 0X148);
    // 0x80802640: jal         0x80000000
    // 0x80802644: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_17;
    // 0x80802644: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    after_17:
    // 0x80802648: addiu       $a0, $s3, 0x164
    ctx->r4 = ADD32(ctx->r19, 0X164);
    // 0x8080264C: jal         0x80000000
    // 0x80802650: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_18;
    // 0x80802650: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    after_18:
    // 0x80802654: addiu       $a0, $s3, 0x180
    ctx->r4 = ADD32(ctx->r19, 0X180);
    // 0x80802658: jal         0x80000000
    // 0x8080265C: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_19;
    // 0x8080265C: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    after_19:
    // 0x80802660: bne         $s1, $zero, L_80802744
    if (ctx->r17 != 0) {
        // 0x80802664: nop
    
            goto L_80802744;
    }
    // 0x80802664: nop

    // 0x80802668: beq         $s2, $zero, L_80802744
    if (ctx->r18 == 0) {
        // 0x8080266C: nop
    
            goto L_80802744;
    }
    // 0x8080266C: nop

    // 0x80802670: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x80802674: jal         0x8F000028
    // 0x80802678: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_gyro(rdram, ctx);
        goto after_20;
    // 0x80802678: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_20:
    // 0x8080267C: jal         0x8F000004
    // 0x80802680: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    tooie_option(rdram, ctx);
        goto after_21;
    // 0x80802680: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    after_21:
    // 0x80802684: beq         $v0, $zero, L_80802690
    if (ctx->r2 == 0) {
        // 0x80802688: nop
    
            goto L_80802690;
    }
    // 0x80802688: nop

    // 0x8080268C: sw          $zero, 0x10($s3)
    MEM_W(0X10, ctx->r19) = 0;
L_80802690:
    // 0x80802690: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x80802694: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802698: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x8080269C: nop

    // 0x808026A0: bc1t        L_808026D8
    if (c1cs) {
        // 0x808026A4: nop
    
            goto L_808026D8;
    }
    // 0x808026A4: nop

    // 0x808026A8: jal         0x80000000
    // 0x808026AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C984(rdram, ctx);
        goto after_22;
    // 0x808026AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_22:
    // 0x808026B0: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808026B4: jal         0x80000000
    // 0x808026B8: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    func_800136E4(rdram, ctx);
        goto after_23;
    // 0x808026B8: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    after_23:
    // 0x808026BC: mfc1        $s1, $f0
    ctx->r17 = (int32_t)ctx->f0.u32l;
    // 0x808026C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808026C4: jal         0x80000000
    // 0x808026C8: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C914(rdram, ctx);
        goto after_24;
    // 0x808026C8: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_24:
    // 0x808026CC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808026D0: jal         0x80000000
    // 0x808026D4: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C944(rdram, ctx);
        goto after_25;
    // 0x808026D4: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_25:
L_808026D8:
    // 0x808026D8: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x808026DC: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x808026E0: nop

    // 0x808026E4: bc1t        L_80802744
    if (c1cs) {
        // 0x808026E8: nop
    
            goto L_80802744;
    }
    // 0x808026E8: nop

    // 0x808026EC: lwc1        $f2, 0x25C($s3)
    ctx->f2.u32l = MEM_W(ctx->r19, 0X25C);
    // 0x808026F0: lwc1        $f4, 0x1EC($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1EC);
    // 0x808026F4: add.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl + ctx->f2.fl;
    // 0x808026F8: lwc1        $f4, 0x20C($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X20C);
    // 0x808026FC: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
    // 0x80802700: lwc1        $f4, 0x1E8($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1E8);
    // 0x80802704: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80802708: nop

    // 0x8080270C: bc1f        L_80802718
    if (!c1cs) {
        // 0x80802710: mov.s       $f8, $f4
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
            goto L_80802718;
    }
    // 0x80802710: mov.s       $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
    // 0x80802714: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80802718:
    // 0x80802718: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080271C: nop

    // 0x80802720: bc1t        L_8080272C
    if (c1cs) {
        // 0x80802724: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_8080272C;
    }
    // 0x80802724: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80802728: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_8080272C:
    // 0x8080272C: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x80802730: nop

    // 0x80802734: bc1t        L_80802740
    if (c1cs) {
        // 0x80802738: nop
    
            goto L_80802740;
    }
    // 0x80802738: nop

    // 0x8080273C: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_80802740:
    // 0x80802740: swc1        $f6, 0x20C($s3)
    MEM_W(0X20C, ctx->r19) = ctx->f6.u32l;
L_80802744:
    // 0x80802744: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80802748: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x8080274C: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80802750: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x80802754: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x80802758: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x8080275C: ldc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X30);
    // 0x80802760: ldc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X38);
    // 0x80802764: ldc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X40);
    // 0x80802768: ldc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X48);
    // 0x8080276C: ldc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X50);
    // 0x80802770: ldc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X58);
    // 0x80802774: jr          $ra
    // 0x80802778: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    return;
    // 0x80802778: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
L_8080277C:
    // 0x8080277C: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802780: nop

    // 0x80802784: bc1t        L_80802604
    if (c1cs) {
        // 0x80802788: mov.s       $f26, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
            goto L_80802604;
    }
    // 0x80802788: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_8080278C:
    // 0x8080278C: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802790: nop

    // 0x80802794: bc1t        L_80802614
    if (c1cs) {
        // 0x80802798: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_80802614;
    }
    // 0x80802798: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_8080279C:
    // 0x8080279C: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x808027A0: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x808027A4: nop

    // 0x808027A8: bc1t        L_80802628
    if (c1cs) {
        // 0x808027AC: nop
    
            goto L_80802628;
    }
    // 0x808027AC: nop

    // 0x808027B0: j           L_80802624
    // 0x808027B4: nop

        goto L_80802624;
    // 0x808027B4: nop

;}
RECOMP_FUNC void tooie_aim_controls_frame(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801000: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801004: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80801008: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8080100C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80801010: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801014: lbu         $s0, 0x5838($at)
    ctx->r16 = MEM_BU(ctx->r1, 0X5838);
    // 0x80801018: sb          $zero, 0x5838($at)
    MEM_B(0X5838, ctx->r1) = 0;
    // 0x8080101C: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801020: lw          $at, 0x583C($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X583C);
    // 0x80801024: beq         $at, $s0, L_80801038
    if (ctx->r1 == ctx->r16) {
        // 0x80801028: nop
    
            goto L_80801038;
    }
    // 0x80801028: nop

    // 0x8080102C: jal         0x8F00002C
    // 0x80801030: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    tooie_shooter_buttons(rdram, ctx);
        goto after_0;
    // 0x80801030: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
    // 0x80801034: sw          $s0, 0x583C($s1)
    MEM_W(0X583C, ctx->r17) = ctx->r16;
L_80801038:
    // 0x80801038: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080103C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80801040: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80801044: jr          $ra
    // 0x80801048: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80801048: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void tooie_analog_camera_frame(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808011B8: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808011BC: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808011C0: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808011C4: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808011C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808011CC: lbu         $at, 0x5840($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5840);
    // 0x808011D0: bne         $at, $zero, L_808011E8
    if (ctx->r1 != 0) {
        // 0x808011D4: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_808011E8;
    }
    // 0x808011D4: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
    // 0x808011D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808011DC: lw          $at, 0x5910($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5910);
    // 0x808011E0: beq         $at, $zero, L_80801204
    if (ctx->r1 == 0) {
        // 0x808011E4: nop
    
            goto L_80801204;
    }
    // 0x808011E4: nop

L_808011E8:
    // 0x808011E8: jal         0x8F000004
    // 0x808011EC: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x808011EC: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_0:
    // 0x808011F0: beq         $v0, $zero, L_80801204
    if (ctx->r2 == 0) {
        // 0x808011F4: nop
    
            goto L_80801204;
    }
    // 0x808011F4: nop

    // 0x808011F8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808011FC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801200: sltiu       $s0, $at, 0x1
    ctx->r16 = ctx->r1 < 0X1 ? 1 : 0;
L_80801204:
    // 0x80801204: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801208: sb          $zero, 0x5840($at)
    MEM_B(0X5840, ctx->r1) = 0;
    // 0x8080120C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801210: sw          $zero, 0x5910($at)
    MEM_W(0X5910, ctx->r1) = 0;
    // 0x80801214: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801218: lw          $at, 0x5844($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X5844);
    // 0x8080121C: beq         $at, $s0, L_80801230
    if (ctx->r1 == ctx->r16) {
        // 0x80801220: nop
    
            goto L_80801230;
    }
    // 0x80801220: nop

    // 0x80801224: jal         0x8F000024
    // 0x80801228: xori        $a0, $s0, 0x1
    ctx->r4 = ctx->r16 ^ 0X1;
    tooie_cstick_buttons(rdram, ctx);
        goto after_1;
    // 0x80801228: xori        $a0, $s0, 0x1
    ctx->r4 = ctx->r16 ^ 0X1;
    after_1:
    // 0x8080122C: sw          $s0, 0x5844($s1)
    MEM_W(0X5844, ctx->r17) = ctx->r16;
L_80801230:
    // 0x80801230: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80801234: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80801238: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8080123C: jr          $ra
    // 0x80801240: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80801240: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800A4878(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808027B8: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x808027BC: sdc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X28, ctx->r29);
    // 0x808027C0: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x808027C4: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x808027C8: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x808027CC: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x808027D0: jal         0x80000000
    // 0x808027D4: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x808027D4: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    after_0:
    // 0x808027D8: lw          $s2, 0x38($s1)
    ctx->r18 = MEM_W(ctx->r17, 0X38);
    // 0x808027DC: lbu         $at, 0x5($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X5);
    // 0x808027E0: beq         $at, $zero, L_80802810
    if (ctx->r1 == 0) {
        // 0x808027E4: nop
    
            goto L_80802810;
    }
    // 0x808027E4: nop

    // 0x808027E8: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x808027EC: jal         0x80000000
    // 0x808027F0: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_1;
    // 0x808027F0: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
L_808027F4:
    // 0x808027F4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x808027F8: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x808027FC: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80802800: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x80802804: ldc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X28);
    // 0x80802808: jr          $ra
    // 0x8080280C: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    return;
    // 0x8080280C: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
L_80802810:
    // 0x80802810: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80802814: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80802818: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x8080281C: jal         0x80000000
    // 0x80802820: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    func_800A4D40(rdram, ctx);
        goto after_2;
    // 0x80802820: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    after_2:
    // 0x80802824: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802828: beq         $at, $zero, L_808027F4
    if (ctx->r1 == 0) {
        // 0x8080282C: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808027F4;
    }
    // 0x8080282C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802830: jal         0x80000000
    // 0x80802834: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_8009CC68(rdram, ctx);
        goto after_3;
    // 0x80802834: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_3:
    // 0x80802838: beq         $v0, $zero, L_80802848
    if (ctx->r2 == 0) {
        // 0x8080283C: nop
    
            goto L_80802848;
    }
    // 0x8080283C: nop

    // 0x80802840: j           L_808027F4
    // 0x80802844: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_808027F4;
    // 0x80802844: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_80802848:
    // 0x80802848: lw          $a0, 0x184($s1)
    ctx->r4 = MEM_W(ctx->r17, 0X184);
    // 0x8080284C: jal         0x80000000
    // 0x80802850: nop

    func_800F65D0(rdram, ctx);
        goto after_4;
    // 0x80802850: nop

    after_4:
    // 0x80802854: beq         $v0, $zero, L_80802894
    if (ctx->r2 == 0) {
        // 0x80802858: nop
    
            goto L_80802894;
    }
    // 0x80802858: nop

    // 0x8080285C: lbu         $at, 0x3B($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X3B);
    // 0x80802860: bne         $at, $zero, L_808027F4
    if (ctx->r1 != 0) {
        // 0x80802864: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808027F4;
    }
    // 0x80802864: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802868: jal         0x80000000
    // 0x8080286C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B4C(rdram, ctx);
        goto after_5;
    // 0x8080286C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_5:
    // 0x80802870: beq         $v0, $zero, L_8080289C
    if (ctx->r2 == 0) {
        // 0x80802874: nop
    
            goto L_8080289C;
    }
    // 0x80802874: nop

    // 0x80802878: jal         0x80801A30
    // 0x8080287C: nop

    tooie_free_camera_snap(rdram, ctx);
        goto after_6;
    // 0x8080287C: nop

    after_6:
    // 0x80802880: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802884: jal         0x80000000
    // 0x80802888: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_7;
    // 0x80802888: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_7:
    // 0x8080288C: j           L_808027F4
    // 0x80802890: nop

        goto L_808027F4;
    // 0x80802890: nop

L_80802894:
    // 0x80802894: j           L_808027F4
    // 0x80802898: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_808027F4;
    // 0x80802898: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_8080289C:
    // 0x8080289C: jal         0x8F000004
    // 0x808028A0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_8;
    // 0x808028A0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_8:
    // 0x808028A4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x808028A8: bne         $v0, $at, L_80802960
    if (ctx->r2 != ctx->r1) {
        // 0x808028AC: nop
    
            goto L_80802960;
    }
    // 0x808028AC: nop

    // 0x808028B0: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x808028B4: jal         0x8080111C
    // 0x808028B8: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    analog_stick_0000011C(rdram, ctx);
        goto after_9;
    // 0x808028B8: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_9:
    // 0x808028BC: beq         $v0, $zero, L_80802960
    if (ctx->r2 == 0) {
        // 0x808028C0: nop
    
            goto L_80802960;
    }
    // 0x808028C0: nop

    // 0x808028C4: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808028C8: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x808028CC: nop

    // 0x808028D0: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x808028D4: nop

    // 0x808028D8: bc1t        L_80802960
    if (c1cs) {
        // 0x808028DC: nop
    
            goto L_80802960;
    }
    // 0x808028DC: nop

    // 0x808028E0: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808028E4: addiu       $at, $at, 0x47A0
    ctx->r1 = ADD32(ctx->r1, 0X47A0);
    // 0x808028E8: lw          $v0, 0x6C($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X6C);
    // 0x808028EC: sll         $v0, $v0, 4
    ctx->r2 = S32(ctx->r2 << 4);
    // 0x808028F0: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x808028F4: lhu         $at, 0xC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0XC);
    // 0x808028F8: beq         $at, $zero, L_80802960
    if (ctx->r1 == 0) {
        // 0x808028FC: nop
    
            goto L_80802960;
    }
    // 0x808028FC: nop

    // 0x80802900: jal         0x8F000004
    // 0x80802904: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80802904: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_10:
    // 0x80802908: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x8080290C: beq         $at, $zero, L_8080291C
    if (ctx->r1 == 0) {
        // 0x80802910: lwc1        $f0, 0x14($sp)
        ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
            goto L_8080291C;
    }
    // 0x80802910: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802914: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x80802918: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
L_8080291C:
    // 0x8080291C: c.ult.s     $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl < ctx->f20.fl;
    // 0x80802920: nop

    // 0x80802924: bc1t        L_80802930
    if (c1cs) {
        // 0x80802928: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_80802930;
    }
    // 0x80802928: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x8080292C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
L_80802930:
    // 0x80802930: jal         0x80000000
    // 0x80802934: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80114D98(rdram, ctx);
        goto after_11;
    // 0x80802934: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x80802938: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080293C: lwc1        $f0, 0x55A0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x80802940: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802944: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80802948: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x8080294C: nop

    // 0x80802950: jal         0x80000000
    // 0x80802954: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_801111D0(rdram, ctx);
        goto after_12;
    // 0x80802954: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x80802958: j           L_808027F4
    // 0x8080295C: nop

        goto L_808027F4;
    // 0x8080295C: nop

L_80802960:
    // 0x80802960: jal         0x8F000004
    // 0x80802964: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80802964: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_13:
    // 0x80802968: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x8080296C: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802970: sltu        $at, $zero, $at
    ctx->r1 = 0 < ctx->r1 ? 1 : 0;
    // 0x80802974: andi        $v0, $v0, 0x1
    ctx->r2 = ctx->r2 & 0X1;
    // 0x80802978: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x8080297C: or          $s2, $v0, $at
    ctx->r18 = ctx->r2 | ctx->r1;
    // 0x80802980: jal         0x80000000
    // 0x80802984: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B70(rdram, ctx);
        goto after_14;
    // 0x80802984: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_14:
    // 0x80802988: beq         $v0, $zero, L_808029A4
    if (ctx->r2 == 0) {
        // 0x8080298C: nop
    
            goto L_808029A4;
    }
    // 0x8080298C: nop

    // 0x80802990: xori        $a1, $s2, 0x1
    ctx->r5 = ctx->r18 ^ 0X1;
    // 0x80802994: jal         0x80000000
    // 0x80802998: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80110EFC(rdram, ctx);
        goto after_15;
    // 0x80802998: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080299C: j           L_808027F4
    // 0x808029A0: nop

        goto L_808027F4;
    // 0x808029A0: nop

L_808029A4:
    // 0x808029A4: jal         0x80000000
    // 0x808029A8: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B94(rdram, ctx);
        goto after_16;
    // 0x808029A8: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_16:
    // 0x808029AC: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x808029B0: beq         $at, $zero, L_808027F4
    if (ctx->r1 == 0) {
        // 0x808029B4: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808027F4;
    }
    // 0x808029B4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808029B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808029BC: jal         0x80000000
    // 0x808029C0: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_80110EFC(rdram, ctx);
        goto after_17;
    // 0x808029C0: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_17:
    // 0x808029C4: j           L_808027F4
    // 0x808029C8: nop

        goto L_808027F4;
    // 0x808029C8: nop

;}
RECOMP_FUNC void tooie_free_camera_snap(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801A30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A34: lbu         $at, 0x5914($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5914);
    // 0x80801A38: beq         $at, $zero, L_80801A4C
    if (ctx->r1 == 0) {
        // 0x80801A3C: nop
    
            goto L_80801A4C;
    }
    // 0x80801A3C: nop

    // 0x80801A40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A44: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80801A48: sb          $v0, 0x5924($at)
    MEM_B(0X5924, ctx->r1) = ctx->r2;
L_80801A4C:
    // 0x80801A4C: jr          $ra
    // 0x80801A50: nop

    return;
    // 0x80801A50: nop

;}
RECOMP_FUNC void func_808002A4_bafpctrl(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808029CC: addiu       $sp, $sp, -0x70
    ctx->r29 = ADD32(ctx->r29, -0X70);
    // 0x808029D0: sdc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X68, ctx->r29);
    // 0x808029D4: sdc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X60, ctx->r29);
    // 0x808029D8: sdc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X58, ctx->r29);
    // 0x808029DC: sdc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X50, ctx->r29);
    // 0x808029E0: sdc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X48, ctx->r29);
    // 0x808029E4: sdc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X40, ctx->r29);
    // 0x808029E8: sw          $ra, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r31;
    // 0x808029EC: sw          $s2, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r18;
    // 0x808029F0: sw          $s1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r17;
    // 0x808029F4: sw          $s0, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r16;
    // 0x808029F8: jal         0x80000000
    // 0x808029FC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x808029FC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80802A00: jal         0x80000000
    // 0x80802A04: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_10(rdram, ctx);
        goto after_1;
    // 0x80802A04: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x80802A08: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802A0C: bne         $v0, $at, L_80802C34
    if (ctx->r2 != ctx->r1) {
        // 0x80802A10: nop
    
            goto L_80802C34;
    }
    // 0x80802A10: nop

    // 0x80802A14: jal         0x80000000
    // 0x80802A18: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_2;
    // 0x80802A18: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x80802A1C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802A20: jal         0x80000000
    // 0x80802A24: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_3;
    // 0x80802A24: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_3:
    // 0x80802A28: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802A2C: jal         0x80000000
    // 0x80802A30: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    func_80095738(rdram, ctx);
        goto after_4;
    // 0x80802A30: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    after_4:
    // 0x80802A34: bne         $v0, $zero, L_80802C00
    if (ctx->r2 != 0) {
        // 0x80802A38: nop
    
            goto L_80802C00;
    }
    // 0x80802A38: nop

    // 0x80802A3C: jal         0x80000000
    // 0x80802A40: nop

    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x80802A40: nop

    after_5:
    // 0x80802A44: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802A48: jal         0x80000000
    // 0x80802A4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    bafpctrl_entrypoint_3(rdram, ctx);
        goto after_6;
    // 0x80802A4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80802A50: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802A54: jal         0x8F000004
    // 0x80802A58: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_7;
    // 0x80802A58: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_7:
    // 0x80802A5C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802A60: jal         0x80000000
    // 0x80802A64: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x80802A64: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80802A68: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x80802A6C: jal         0x80000000
    // 0x80802A70: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x80802A70: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x80802A74: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x80802A78: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x80802A7C: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x80802A80: jal         0x8F000004
    // 0x80802A84: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80802A84: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_10:
    // 0x80802A88: beq         $v0, $zero, L_80802AF0
    if (ctx->r2 == 0) {
        // 0x80802A8C: nop
    
            goto L_80802AF0;
    }
    // 0x80802A8C: nop

    // 0x80802A90: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802A94: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802A98: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x80802A9C: bne         $at, $zero, L_80802AE4
    if (ctx->r1 != 0) {
        // 0x80802AA0: nop
    
            goto L_80802AE4;
    }
    // 0x80802AA0: nop

    // 0x80802AA4: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80802AA8: jal         0x8F000020
    // 0x80802AAC: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_right_stick(rdram, ctx);
        goto after_11;
    // 0x80802AAC: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_11:
    // 0x80802AB0: lwc1        $f28, 0x20($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80802AB4: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802AB8: nop

    // 0x80802ABC: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80802AC0: nop

    // 0x80802AC4: bc1t        L_80802AFC
    if (c1cs) {
        // 0x80802AC8: lwc1        $f30, 0x1C($sp)
        ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
            goto L_80802AFC;
    }
    // 0x80802AC8: lwc1        $f30, 0x1C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
L_80802ACC:
    // 0x80802ACC: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802AD0: nop

    // 0x80802AD4: bc1f        L_80802B14
    if (!c1cs) {
        // 0x80802AD8: nop
    
            goto L_80802B14;
    }
    // 0x80802AD8: nop

    // 0x80802ADC: j           L_80802B14
    // 0x80802AE0: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
        goto L_80802B14;
    // 0x80802AE0: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
L_80802AE4:
    // 0x80802AE4: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802AE8: j           L_80802B14
    // 0x80802AEC: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802B14;
    // 0x80802AEC: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802AF0:
    // 0x80802AF0: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802AF4: j           L_80802B14
    // 0x80802AF8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802B14;
    // 0x80802AF8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802AFC:
    // 0x80802AFC: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802B00: nop

    // 0x80802B04: bc1f        L_80802ACC
    if (!c1cs) {
        // 0x80802B08: mov.s       $f28, $f26
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
            goto L_80802ACC;
    }
    // 0x80802B08: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80802B0C: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802B10: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802B14:
    // 0x80802B14: lui         $s2, 0x8080
    ctx->r18 = S32(0X8080 << 16);
    // 0x80802B18: jal         0x8F000004
    // 0x80802B1C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_12;
    // 0x80802B1C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_12:
    // 0x80802B20: beq         $v0, $zero, L_80802B34
    if (ctx->r2 == 0) {
        // 0x80802B24: nop
    
            goto L_80802B34;
    }
    // 0x80802B24: nop

    // 0x80802B28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802B2C: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802B30: sb          $v0, 0x5840($at)
    MEM_B(0X5840, ctx->r1) = ctx->r2;
L_80802B34:
    // 0x80802B34: lwc1        $f0, 0x55C4($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X55C4);
    // 0x80802B38: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80802B3C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802B40: beq         $at, $zero, L_80802B4C
    if (ctx->r1 == 0) {
        // 0x80802B44: nop
    
            goto L_80802B4C;
    }
    // 0x80802B44: nop

    // 0x80802B48: neg.s       $f30, $f30
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f30.fl); 
    ctx->f30.fl = -ctx->f30.fl;
L_80802B4C:
    // 0x80802B4C: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80802B50: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802B54: beq         $at, $zero, L_80802B60
    if (ctx->r1 == 0) {
        // 0x80802B58: mul.s       $f0, $f22, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
            goto L_80802B60;
    }
    // 0x80802B58: mul.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
    // 0x80802B5C: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80802B60:
    // 0x80802B60: mul.s       $f2, $f0, $f30
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f30.fl);
    // 0x80802B64: mul.s       $f2, $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f20.fl);
    // 0x80802B68: lwc1        $f4, 0x24($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802B6C: add.s       $f12, $f2, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x80802B70: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802B74: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802B78: mul.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f28.fl);
    // 0x80802B7C: mul.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
    // 0x80802B80: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802B84: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802B88: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
    // 0x80802B8C: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802B90: bne         $at, $zero, L_80802BF4
    if (ctx->r1 != 0) {
        // 0x80802B94: nop
    
            goto L_80802BF4;
    }
    // 0x80802B94: nop

    // 0x80802B98: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802B9C: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802BA0: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80802BA4: beq         $at, $zero, L_80802BF4
    if (ctx->r1 == 0) {
        // 0x80802BA8: nop
    
            goto L_80802BF4;
    }
    // 0x80802BA8: nop

    // 0x80802BAC: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80802BB0: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80802BB4: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80802BB8: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80802BBC: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80802BC0: bne         $at, $s0, L_80802BF4
    if (ctx->r1 != ctx->r16) {
        // 0x80802BC4: nop
    
            goto L_80802BF4;
    }
    // 0x80802BC4: nop

    // 0x80802BC8: addiu       $a0, $sp, 0x18
    ctx->r4 = ADD32(ctx->r29, 0X18);
    // 0x80802BCC: jal         0x8F000028
    // 0x80802BD0: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    tooie_gyro(rdram, ctx);
        goto after_13;
    // 0x80802BD0: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    after_13:
    // 0x80802BD4: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802BD8: lwc1        $f2, 0x24($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802BDC: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80802BE0: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802BE4: lwc1        $f0, 0x18($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X18);
    // 0x80802BE8: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802BEC: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802BF0: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80802BF4:
    // 0x80802BF4: jal         0x80000000
    // 0x80802BF8: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_14;
    // 0x80802BF8: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    after_14:
    // 0x80802BFC: swc1        $f0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f0.u32l;
L_80802C00:
    // 0x80802C00: jal         0x80000000
    // 0x80802C04: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_15;
    // 0x80802C04: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80802C08: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802C0C: jal         0x80000000
    // 0x80802C10: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_16;
    // 0x80802C10: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_16:
    // 0x80802C14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802C18: lwc1        $f0, 0x5604($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5604);
    // 0x80802C1C: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802C20: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80802C24: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x80802C28: nop

    // 0x80802C2C: jal         0x80000000
    // 0x80802C30: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C914(rdram, ctx);
        goto after_17;
    // 0x80802C30: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
L_80802C34:
    // 0x80802C34: lw          $s0, 0x30($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X30);
    // 0x80802C38: lw          $s1, 0x34($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X34);
    // 0x80802C3C: lw          $s2, 0x38($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X38);
    // 0x80802C40: lw          $ra, 0x3C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X3C);
    // 0x80802C44: ldc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X40);
    // 0x80802C48: ldc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X48);
    // 0x80802C4C: ldc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X50);
    // 0x80802C50: ldc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X58);
    // 0x80802C54: ldc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X60);
    // 0x80802C58: ldc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X68);
    // 0x80802C5C: jr          $ra
    // 0x80802C60: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
    return;
    // 0x80802C60: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
;}
RECOMP_FUNC void tooie_cheats_tick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801250: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x80801254: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x80801258: sw          $s7, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r23;
    // 0x8080125C: sw          $s6, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r22;
    // 0x80801260: sw          $s5, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r21;
    // 0x80801264: sw          $s4, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r20;
    // 0x80801268: sw          $s3, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r19;
    // 0x8080126C: sw          $s2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r18;
    // 0x80801270: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80801274: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80801278: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x8080127C: ori         $at, $at, 0xAF50
    ctx->r1 = ctx->r1 | 0XAF50;
    // 0x80801280: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x80801284: addiu       $v0, $zero, 0xD1
    ctx->r2 = ADD32(0, 0XD1);
    // 0x80801288: bne         $at, $v0, L_80801738
    if (ctx->r1 != ctx->r2) {
        // 0x8080128C: nop
    
            goto L_80801738;
    }
    // 0x8080128C: nop

    // 0x80801290: jal         0x8F000004
    // 0x80801294: addiu       $a0, $zero, 0xA
    ctx->r4 = ADD32(0, 0XA);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801294: addiu       $a0, $zero, 0xA
    ctx->r4 = ADD32(0, 0XA);
    after_0:
    // 0x80801298: beq         $v0, $zero, L_808013D4
    if (ctx->r2 == 0) {
        // 0x8080129C: nop
    
            goto L_808013D4;
    }
    // 0x8080129C: nop

    // 0x808012A0: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x808012A4: ori         $a0, $v1, 0xAF52
    ctx->r4 = ctx->r3 | 0XAF52;
    // 0x808012A8: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x808012AC: ori         $v0, $zero, 0xFFFE
    ctx->r2 = 0 | 0XFFFE;
    // 0x808012B0: beq         $at, $v0, L_808012D4
    if (ctx->r1 == ctx->r2) {
        // 0x808012B4: nop
    
            goto L_808012D4;
    }
    // 0x808012B4: nop

    // 0x808012B8: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x808012BC: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808012C0: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x808012C4: sb          $a2, 0x58E0($a1)
    MEM_B(0X58E0, ctx->r5) = ctx->r6;
    // 0x808012C8: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808012CC: sh          $at, 0x58B8($a1)
    MEM_H(0X58B8, ctx->r5) = ctx->r1;
    // 0x808012D0: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_808012D4:
    // 0x808012D4: ori         $at, $v1, 0xAF56
    ctx->r1 = ctx->r3 | 0XAF56;
    // 0x808012D8: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x808012DC: beq         $at, $v0, L_80801308
    if (ctx->r1 == ctx->r2) {
        // 0x808012E0: nop
    
            goto L_80801308;
    }
    // 0x808012E0: nop

    // 0x808012E4: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808012E8: ori         $at, $at, 0xAF56
    ctx->r1 = ctx->r1 | 0XAF56;
    // 0x808012EC: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x808012F0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808012F4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808012F8: sb          $a1, 0x58E4($a0)
    MEM_B(0X58E4, ctx->r4) = ctx->r5;
    // 0x808012FC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801300: sh          $v1, 0x58BC($a0)
    MEM_H(0X58BC, ctx->r4) = ctx->r3;
    // 0x80801304: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_80801308:
    // 0x80801308: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x8080130C: ori         $a0, $v1, 0xAF5A
    ctx->r4 = ctx->r3 | 0XAF5A;
    // 0x80801310: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801314: beq         $at, $v0, L_80801338
    if (ctx->r1 == ctx->r2) {
        // 0x80801318: nop
    
            goto L_80801338;
    }
    // 0x80801318: nop

    // 0x8080131C: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801320: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801324: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x80801328: sb          $a2, 0x58E8($a1)
    MEM_B(0X58E8, ctx->r5) = ctx->r6;
    // 0x8080132C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801330: sh          $at, 0x58C0($a1)
    MEM_H(0X58C0, ctx->r5) = ctx->r1;
    // 0x80801334: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_80801338:
    // 0x80801338: ori         $at, $v1, 0xAF5E
    ctx->r1 = ctx->r3 | 0XAF5E;
    // 0x8080133C: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x80801340: beq         $at, $v0, L_8080136C
    if (ctx->r1 == ctx->r2) {
        // 0x80801344: nop
    
            goto L_8080136C;
    }
    // 0x80801344: nop

    // 0x80801348: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x8080134C: ori         $at, $at, 0xAF5E
    ctx->r1 = ctx->r1 | 0XAF5E;
    // 0x80801350: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x80801354: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801358: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x8080135C: sb          $a1, 0x58EC($a0)
    MEM_B(0X58EC, ctx->r4) = ctx->r5;
    // 0x80801360: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801364: sh          $v1, 0x58C4($a0)
    MEM_H(0X58C4, ctx->r4) = ctx->r3;
    // 0x80801368: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_8080136C:
    // 0x8080136C: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x80801370: ori         $a0, $v1, 0xAF62
    ctx->r4 = ctx->r3 | 0XAF62;
    // 0x80801374: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801378: beq         $at, $v0, L_8080139C
    if (ctx->r1 == ctx->r2) {
        // 0x8080137C: nop
    
            goto L_8080139C;
    }
    // 0x8080137C: nop

    // 0x80801380: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801384: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801388: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x8080138C: sb          $a2, 0x58F0($a1)
    MEM_B(0X58F0, ctx->r5) = ctx->r6;
    // 0x80801390: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801394: sh          $at, 0x58C8($a1)
    MEM_H(0X58C8, ctx->r5) = ctx->r1;
    // 0x80801398: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_8080139C:
    // 0x8080139C: ori         $at, $v1, 0xAF66
    ctx->r1 = ctx->r3 | 0XAF66;
    // 0x808013A0: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x808013A4: beq         $at, $v0, L_8080153C
    if (ctx->r1 == ctx->r2) {
        // 0x808013A8: nop
    
            goto L_8080153C;
    }
    // 0x808013A8: nop

    // 0x808013AC: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808013B0: ori         $at, $at, 0xAF66
    ctx->r1 = ctx->r1 | 0XAF66;
    // 0x808013B4: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x808013B8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808013BC: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808013C0: sb          $a1, 0x58F4($a0)
    MEM_B(0X58F4, ctx->r4) = ctx->r5;
    // 0x808013C4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808013C8: sh          $v1, 0x58CC($a0)
    MEM_H(0X58CC, ctx->r4) = ctx->r3;
    // 0x808013CC: j           L_8080153C
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_8080153C;
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808013D4:
    // 0x808013D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808013D8: lbu         $at, 0x58E0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58E0);
    // 0x808013DC: beq         $at, $zero, L_80801410
    if (ctx->r1 == 0) {
        // 0x808013E0: nop
    
            goto L_80801410;
    }
    // 0x808013E0: nop

    // 0x808013E4: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808013E8: ori         $v0, $at, 0xAF52
    ctx->r2 = ctx->r1 | 0XAF52;
    // 0x808013EC: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808013F0: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808013F4: bne         $at, $v1, L_80801408
    if (ctx->r1 != ctx->r3) {
        // 0x808013F8: nop
    
            goto L_80801408;
    }
    // 0x808013F8: nop

    // 0x808013FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801400: lhu         $at, 0x58B8($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58B8);
    // 0x80801404: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801408:
    // 0x80801408: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080140C: sb          $zero, 0x58E0($at)
    MEM_B(0X58E0, ctx->r1) = 0;
L_80801410:
    // 0x80801410: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801414: lbu         $at, 0x58E4($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58E4);
    // 0x80801418: beq         $at, $zero, L_8080144C
    if (ctx->r1 == 0) {
        // 0x8080141C: nop
    
            goto L_8080144C;
    }
    // 0x8080141C: nop

    // 0x80801420: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801424: ori         $v0, $at, 0xAF56
    ctx->r2 = ctx->r1 | 0XAF56;
    // 0x80801428: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x8080142C: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801430: bne         $at, $v1, L_80801444
    if (ctx->r1 != ctx->r3) {
        // 0x80801434: nop
    
            goto L_80801444;
    }
    // 0x80801434: nop

    // 0x80801438: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080143C: lhu         $at, 0x58BC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58BC);
    // 0x80801440: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801444:
    // 0x80801444: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801448: sb          $zero, 0x58E4($at)
    MEM_B(0X58E4, ctx->r1) = 0;
L_8080144C:
    // 0x8080144C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801450: lbu         $at, 0x58E8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58E8);
    // 0x80801454: beq         $at, $zero, L_80801488
    if (ctx->r1 == 0) {
        // 0x80801458: nop
    
            goto L_80801488;
    }
    // 0x80801458: nop

    // 0x8080145C: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801460: ori         $v0, $at, 0xAF5A
    ctx->r2 = ctx->r1 | 0XAF5A;
    // 0x80801464: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801468: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x8080146C: bne         $at, $v1, L_80801480
    if (ctx->r1 != ctx->r3) {
        // 0x80801470: nop
    
            goto L_80801480;
    }
    // 0x80801470: nop

    // 0x80801474: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801478: lhu         $at, 0x58C0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58C0);
    // 0x8080147C: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801480:
    // 0x80801480: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801484: sb          $zero, 0x58E8($at)
    MEM_B(0X58E8, ctx->r1) = 0;
L_80801488:
    // 0x80801488: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080148C: lbu         $at, 0x58EC($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58EC);
    // 0x80801490: beq         $at, $zero, L_808014C4
    if (ctx->r1 == 0) {
        // 0x80801494: nop
    
            goto L_808014C4;
    }
    // 0x80801494: nop

    // 0x80801498: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x8080149C: ori         $v0, $at, 0xAF5E
    ctx->r2 = ctx->r1 | 0XAF5E;
    // 0x808014A0: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808014A4: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808014A8: bne         $at, $v1, L_808014BC
    if (ctx->r1 != ctx->r3) {
        // 0x808014AC: nop
    
            goto L_808014BC;
    }
    // 0x808014AC: nop

    // 0x808014B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014B4: lhu         $at, 0x58C4($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58C4);
    // 0x808014B8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014BC:
    // 0x808014BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C0: sb          $zero, 0x58EC($at)
    MEM_B(0X58EC, ctx->r1) = 0;
L_808014C4:
    // 0x808014C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C8: lbu         $at, 0x58F0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58F0);
    // 0x808014CC: beq         $at, $zero, L_80801500
    if (ctx->r1 == 0) {
        // 0x808014D0: nop
    
            goto L_80801500;
    }
    // 0x808014D0: nop

    // 0x808014D4: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808014D8: ori         $v0, $at, 0xAF62
    ctx->r2 = ctx->r1 | 0XAF62;
    // 0x808014DC: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808014E0: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808014E4: bne         $at, $v1, L_808014F8
    if (ctx->r1 != ctx->r3) {
        // 0x808014E8: nop
    
            goto L_808014F8;
    }
    // 0x808014E8: nop

    // 0x808014EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014F0: lhu         $at, 0x58C8($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58C8);
    // 0x808014F4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014F8:
    // 0x808014F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014FC: sb          $zero, 0x58F0($at)
    MEM_B(0X58F0, ctx->r1) = 0;
L_80801500:
    // 0x80801500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801504: lbu         $at, 0x58F4($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58F4);
    // 0x80801508: beq         $at, $zero, L_8080153C
    if (ctx->r1 == 0) {
        // 0x8080150C: nop
    
            goto L_8080153C;
    }
    // 0x8080150C: nop

    // 0x80801510: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801514: ori         $v0, $at, 0xAF66
    ctx->r2 = ctx->r1 | 0XAF66;
    // 0x80801518: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x8080151C: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801520: bne         $at, $v1, L_80801534
    if (ctx->r1 != ctx->r3) {
        // 0x80801524: nop
    
            goto L_80801534;
    }
    // 0x80801524: nop

    // 0x80801528: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080152C: lhu         $at, 0x58CC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58CC);
    // 0x80801530: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801534:
    // 0x80801534: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801538: sb          $zero, 0x58F4($at)
    MEM_B(0X58F4, ctx->r1) = 0;
L_8080153C:
    // 0x8080153C: jal         0x8F000004
    // 0x80801540: addiu       $a0, $zero, 0xB
    ctx->r4 = ADD32(0, 0XB);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x80801540: addiu       $a0, $zero, 0xB
    ctx->r4 = ADD32(0, 0XB);
    after_1:
    // 0x80801544: beq         $v0, $zero, L_808015B8
    if (ctx->r2 == 0) {
        // 0x80801548: nop
    
            goto L_808015B8;
    }
    // 0x80801548: nop

    // 0x8080154C: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x80801550: ori         $a0, $v1, 0xAF6A
    ctx->r4 = ctx->r3 | 0XAF6A;
    // 0x80801554: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801558: ori         $v0, $zero, 0xFFFE
    ctx->r2 = 0 | 0XFFFE;
    // 0x8080155C: beq         $at, $v0, L_80801580
    if (ctx->r1 == ctx->r2) {
        // 0x80801560: nop
    
            goto L_80801580;
    }
    // 0x80801560: nop

    // 0x80801564: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801568: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x8080156C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x80801570: sb          $a2, 0x58F8($a1)
    MEM_B(0X58F8, ctx->r5) = ctx->r6;
    // 0x80801574: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801578: sh          $at, 0x58D0($a1)
    MEM_H(0X58D0, ctx->r5) = ctx->r1;
    // 0x8080157C: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_80801580:
    // 0x80801580: ori         $at, $v1, 0xAF6E
    ctx->r1 = ctx->r3 | 0XAF6E;
    // 0x80801584: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x80801588: beq         $at, $v0, L_80801630
    if (ctx->r1 == ctx->r2) {
        // 0x8080158C: nop
    
            goto L_80801630;
    }
    // 0x8080158C: nop

    // 0x80801590: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801594: ori         $at, $at, 0xAF6E
    ctx->r1 = ctx->r1 | 0XAF6E;
    // 0x80801598: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x8080159C: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808015A0: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808015A4: sb          $a1, 0x58FC($a0)
    MEM_B(0X58FC, ctx->r4) = ctx->r5;
    // 0x808015A8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808015AC: sh          $v1, 0x58D4($a0)
    MEM_H(0X58D4, ctx->r4) = ctx->r3;
    // 0x808015B0: j           L_80801630
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_80801630;
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808015B8:
    // 0x808015B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015BC: lbu         $at, 0x58F8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58F8);
    // 0x808015C0: beq         $at, $zero, L_808015F4
    if (ctx->r1 == 0) {
        // 0x808015C4: nop
    
            goto L_808015F4;
    }
    // 0x808015C4: nop

    // 0x808015C8: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808015CC: ori         $v0, $at, 0xAF6A
    ctx->r2 = ctx->r1 | 0XAF6A;
    // 0x808015D0: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808015D4: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808015D8: bne         $at, $v1, L_808015EC
    if (ctx->r1 != ctx->r3) {
        // 0x808015DC: nop
    
            goto L_808015EC;
    }
    // 0x808015DC: nop

    // 0x808015E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015E4: lhu         $at, 0x58D0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58D0);
    // 0x808015E8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808015EC:
    // 0x808015EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F0: sb          $zero, 0x58F8($at)
    MEM_B(0X58F8, ctx->r1) = 0;
L_808015F4:
    // 0x808015F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F8: lbu         $at, 0x58FC($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58FC);
    // 0x808015FC: beq         $at, $zero, L_80801630
    if (ctx->r1 == 0) {
        // 0x80801600: nop
    
            goto L_80801630;
    }
    // 0x80801600: nop

    // 0x80801604: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801608: ori         $v0, $at, 0xAF6E
    ctx->r2 = ctx->r1 | 0XAF6E;
    // 0x8080160C: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801610: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801614: bne         $at, $v1, L_80801628
    if (ctx->r1 != ctx->r3) {
        // 0x80801618: nop
    
            goto L_80801628;
    }
    // 0x80801618: nop

    // 0x8080161C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801620: lhu         $at, 0x58D4($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58D4);
    // 0x80801624: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801628:
    // 0x80801628: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080162C: sb          $zero, 0x58FC($at)
    MEM_B(0X58FC, ctx->r1) = 0;
L_80801630:
    // 0x80801630: jal         0x8F000004
    // 0x80801634: addiu       $a0, $zero, 0xC
    ctx->r4 = ADD32(0, 0XC);
    tooie_option(rdram, ctx);
        goto after_2;
    // 0x80801634: addiu       $a0, $zero, 0xC
    ctx->r4 = ADD32(0, 0XC);
    after_2:
    // 0x80801638: beq         $v0, $zero, L_80801678
    if (ctx->r2 == 0) {
        // 0x8080163C: nop
    
            goto L_80801678;
    }
    // 0x8080163C: nop

    // 0x80801640: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801644: ori         $v0, $at, 0xAF72
    ctx->r2 = ctx->r1 | 0XAF72;
    // 0x80801648: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x8080164C: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801650: beq         $at, $v1, L_808016B4
    if (ctx->r1 == ctx->r3) {
        // 0x80801654: nop
    
            goto L_808016B4;
    }
    // 0x80801654: nop

    // 0x80801658: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x8080165C: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801660: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80801664: sb          $a1, 0x5900($a0)
    MEM_B(0X5900, ctx->r4) = ctx->r5;
    // 0x80801668: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080166C: sh          $at, 0x58D8($a0)
    MEM_H(0X58D8, ctx->r4) = ctx->r1;
    // 0x80801670: j           L_808016B4
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
        goto L_808016B4;
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
L_80801678:
    // 0x80801678: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080167C: lbu         $at, 0x5900($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5900);
    // 0x80801680: beq         $at, $zero, L_808016B4
    if (ctx->r1 == 0) {
        // 0x80801684: nop
    
            goto L_808016B4;
    }
    // 0x80801684: nop

    // 0x80801688: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x8080168C: ori         $v0, $at, 0xAF72
    ctx->r2 = ctx->r1 | 0XAF72;
    // 0x80801690: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801694: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801698: bne         $at, $v1, L_808016AC
    if (ctx->r1 != ctx->r3) {
        // 0x8080169C: nop
    
            goto L_808016AC;
    }
    // 0x8080169C: nop

    // 0x808016A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016A4: lhu         $at, 0x58D8($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58D8);
    // 0x808016A8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808016AC:
    // 0x808016AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016B0: sb          $zero, 0x5900($at)
    MEM_B(0X5900, ctx->r1) = 0;
L_808016B4:
    // 0x808016B4: jal         0x8F000004
    // 0x808016B8: addiu       $a0, $zero, 0xD
    ctx->r4 = ADD32(0, 0XD);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x808016B8: addiu       $a0, $zero, 0xD
    ctx->r4 = ADD32(0, 0XD);
    after_3:
    // 0x808016BC: beq         $v0, $zero, L_808016FC
    if (ctx->r2 == 0) {
        // 0x808016C0: nop
    
            goto L_808016FC;
    }
    // 0x808016C0: nop

    // 0x808016C4: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808016C8: ori         $v0, $at, 0xAF9E
    ctx->r2 = ctx->r1 | 0XAF9E;
    // 0x808016CC: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808016D0: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808016D4: beq         $at, $v1, L_80801738
    if (ctx->r1 == ctx->r3) {
        // 0x808016D8: nop
    
            goto L_80801738;
    }
    // 0x808016D8: nop

    // 0x808016DC: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808016E0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808016E4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808016E8: sb          $a1, 0x5904($a0)
    MEM_B(0X5904, ctx->r4) = ctx->r5;
    // 0x808016EC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808016F0: sh          $at, 0x58DC($a0)
    MEM_H(0X58DC, ctx->r4) = ctx->r1;
    // 0x808016F4: j           L_80801738
    // 0x808016F8: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
        goto L_80801738;
    // 0x808016F8: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
L_808016FC:
    // 0x808016FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801700: lbu         $at, 0x5904($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5904);
    // 0x80801704: beq         $at, $zero, L_80801738
    if (ctx->r1 == 0) {
        // 0x80801708: nop
    
            goto L_80801738;
    }
    // 0x80801708: nop

    // 0x8080170C: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801710: ori         $v0, $at, 0xAF9E
    ctx->r2 = ctx->r1 | 0XAF9E;
    // 0x80801714: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801718: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x8080171C: bne         $at, $v1, L_80801730
    if (ctx->r1 != ctx->r3) {
        // 0x80801720: nop
    
            goto L_80801730;
    }
    // 0x80801720: nop

    // 0x80801724: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801728: lhu         $at, 0x58DC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X58DC);
    // 0x8080172C: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801730:
    // 0x80801730: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801734: sb          $zero, 0x5904($at)
    MEM_B(0X5904, ctx->r1) = 0;
L_80801738:
    // 0x80801738: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080173C: lhu         $v1, 0x2DC2($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80801740: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801744: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801748: lb          $v0, 0x0($at)
    ctx->r2 = MEM_B(ctx->r1, 0X0);
    // 0x8080174C: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x80801750: beq         $v1, $at, L_808018E8
    if (ctx->r3 == ctx->r1) {
        // 0x80801754: nop
    
            goto L_808018E8;
    }
    // 0x80801754: nop

    // 0x80801758: beq         $v1, $zero, L_808018E8
    if (ctx->r3 == 0) {
        // 0x8080175C: nop
    
            goto L_808018E8;
    }
    // 0x8080175C: nop

    // 0x80801760: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x80801764: beq         $v1, $at, L_808018E8
    if (ctx->r3 == ctx->r1) {
        // 0x80801768: nop
    
            goto L_808018E8;
    }
    // 0x80801768: nop

    // 0x8080176C: bltz        $v0, L_808018E8
    if (SIGNED(ctx->r2) < 0) {
        // 0x80801770: nop
    
            goto L_808018E8;
    }
    // 0x80801770: nop

    // 0x80801774: slti        $at, $v0, 0x8
    ctx->r1 = SIGNED(ctx->r2) < 0X8 ? 1 : 0;
    // 0x80801778: beq         $at, $zero, L_808018E8
    if (ctx->r1 == 0) {
        // 0x8080177C: nop
    
            goto L_808018E8;
    }
    // 0x8080177C: nop

    // 0x80801780: lui         $v0, 0x8012
    ctx->r2 = S32(0X8012 << 16);
    // 0x80801784: ori         $at, $v0, 0xB3F2
    ctx->r1 = ctx->r2 | 0XB3F2;
    // 0x80801788: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x8080178C: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x80801790: beq         $at, $v1, L_808018E8
    if (ctx->r1 == ctx->r3) {
        // 0x80801794: nop
    
            goto L_808018E8;
    }
    // 0x80801794: nop

    // 0x80801798: ori         $at, $v0, 0xB3F1
    ctx->r1 = ctx->r2 | 0XB3F1;
    // 0x8080179C: lb          $at, 0x0($at)
    ctx->r1 = MEM_B(ctx->r1, 0X0);
    // 0x808017A0: sll         $s1, $at, 1
    ctx->r17 = S32(ctx->r1 << 1);
    // 0x808017A4: addu        $v0, $s1, $at
    ctx->r2 = ADD32(ctx->r17, ctx->r1);
    // 0x808017A8: sll         $at, $at, 3
    ctx->r1 = S32(ctx->r1 << 3);
    // 0x808017AC: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x808017B0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808017B4: addiu       $v0, $v0, 0x5850
    ctx->r2 = ADD32(ctx->r2, 0X5850);
    // 0x808017B8: addu        $s2, $v0, $at
    ctx->r18 = ADD32(ctx->r2, ctx->r1);
    // 0x808017BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808017C0: addiu       $s3, $at, 0x5640
    ctx->r19 = ADD32(ctx->r1, 0X5640);
    // 0x808017C4: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x808017C8: j           L_808017E0
    // 0x808017CC: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
        goto L_808017E0;
    // 0x808017CC: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
L_808017D0:
    // 0x808017D0: sb          $s7, 0x0($s6)
    MEM_B(0X0, ctx->r22) = ctx->r23;
L_808017D4:
    // 0x808017D4: addiu       $s4, $s4, 0x1
    ctx->r20 = ADD32(ctx->r20, 0X1);
    // 0x808017D8: beq         $s4, $s5, L_80801844
    if (ctx->r20 == ctx->r21) {
        // 0x808017DC: addiu       $s3, $s3, 0x2
        ctx->r19 = ADD32(ctx->r19, 0X2);
            goto L_80801844;
    }
    // 0x808017DC: addiu       $s3, $s3, 0x2
    ctx->r19 = ADD32(ctx->r19, 0X2);
L_808017E0:
    // 0x808017E0: addu        $s6, $s2, $s4
    ctx->r22 = ADD32(ctx->r18, ctx->r20);
    // 0x808017E4: lh          $s0, 0x0($s3)
    ctx->r16 = MEM_H(ctx->r19, 0X0);
    // 0x808017E8: jal         0x8F000004
    // 0x808017EC: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    tooie_option(rdram, ctx);
        goto after_4;
    // 0x808017EC: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    after_4:
    // 0x808017F0: beq         $v0, $zero, L_80801820
    if (ctx->r2 == 0) {
        // 0x808017F4: nop
    
            goto L_80801820;
    }
    // 0x808017F4: nop

    // 0x808017F8: jal         0x80801914
    // 0x808017FC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    flag_get_raw_00000914(rdram, ctx);
        goto after_5;
    // 0x808017FC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80801800: bne         $v0, $zero, L_808017D4
    if (ctx->r2 != 0) {
        // 0x80801804: nop
    
            goto L_808017D4;
    }
    // 0x80801804: nop

    // 0x80801808: addiu       $s7, $zero, 0x1
    ctx->r23 = ADD32(0, 0X1);
    // 0x8080180C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801810: jal         0x80000000
    // 0x80801814: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_800DA3B8(rdram, ctx);
        goto after_6;
    // 0x80801814: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_6:
    // 0x80801818: j           L_808017D0
    // 0x8080181C: nop

        goto L_808017D0;
    // 0x8080181C: nop

L_80801820:
    // 0x80801820: lbu         $at, 0x0($s6)
    ctx->r1 = MEM_BU(ctx->r22, 0X0);
    // 0x80801824: beq         $at, $zero, L_808017D4
    if (ctx->r1 == 0) {
        // 0x80801828: nop
    
            goto L_808017D4;
    }
    // 0x80801828: nop

    // 0x8080182C: addiu       $s7, $zero, 0x0
    ctx->r23 = ADD32(0, 0X0);
    // 0x80801830: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801834: jal         0x80000000
    // 0x80801838: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    func_800DA3B8(rdram, ctx);
        goto after_7;
    // 0x80801838: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    after_7:
    // 0x8080183C: j           L_808017D0
    // 0x80801840: nop

        goto L_808017D0;
    // 0x80801840: nop

L_80801844:
    // 0x80801844: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801848: addiu       $at, $at, 0x58A8
    ctx->r1 = ADD32(ctx->r1, 0X58A8);
    // 0x8080184C: addu        $s2, $at, $s1
    ctx->r18 = ADD32(ctx->r1, ctx->r17);
    // 0x80801850: jal         0x8F000004
    // 0x80801854: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_8;
    // 0x80801854: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_8:
    // 0x80801858: beq         $v0, $zero, L_80801878
    if (ctx->r2 == 0) {
        // 0x8080185C: nop
    
            goto L_80801878;
    }
    // 0x8080185C: nop

    // 0x80801860: jal         0x80801914
    // 0x80801864: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    flag_get_raw_00000914(rdram, ctx);
        goto after_9;
    // 0x80801864: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    after_9:
    // 0x80801868: bne         $v0, $zero, L_80801894
    if (ctx->r2 != 0) {
        // 0x8080186C: nop
    
            goto L_80801894;
    }
    // 0x8080186C: nop

    // 0x80801870: j           L_80801884
    // 0x80801874: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801884;
    // 0x80801874: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_80801878:
    // 0x80801878: lbu         $at, 0x0($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X0);
    // 0x8080187C: beq         $at, $zero, L_80801894
    if (ctx->r1 == 0) {
        // 0x80801880: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801894;
    }
    // 0x80801880: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801884:
    // 0x80801884: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    // 0x80801888: jal         0x80000000
    // 0x8080188C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_10;
    // 0x8080188C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_10:
    // 0x80801890: sb          $s0, 0x0($s2)
    MEM_B(0X0, ctx->r18) = ctx->r16;
L_80801894:
    // 0x80801894: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801898: addiu       $at, $at, 0x58A8
    ctx->r1 = ADD32(ctx->r1, 0X58A8);
    // 0x8080189C: addu        $at, $at, $s1
    ctx->r1 = ADD32(ctx->r1, ctx->r17);
    // 0x808018A0: addiu       $s1, $at, 0x1
    ctx->r17 = ADD32(ctx->r1, 0X1);
    // 0x808018A4: jal         0x8F000004
    // 0x808018A8: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_11;
    // 0x808018A8: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_11:
    // 0x808018AC: beq         $v0, $zero, L_808018CC
    if (ctx->r2 == 0) {
        // 0x808018B0: nop
    
            goto L_808018CC;
    }
    // 0x808018B0: nop

    // 0x808018B4: jal         0x80801914
    // 0x808018B8: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    flag_get_raw_00000914(rdram, ctx);
        goto after_12;
    // 0x808018B8: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    after_12:
    // 0x808018BC: bne         $v0, $zero, L_808018E8
    if (ctx->r2 != 0) {
        // 0x808018C0: nop
    
            goto L_808018E8;
    }
    // 0x808018C0: nop

    // 0x808018C4: j           L_808018D8
    // 0x808018C8: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_808018D8;
    // 0x808018C8: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_808018CC:
    // 0x808018CC: lbu         $at, 0x0($s1)
    ctx->r1 = MEM_BU(ctx->r17, 0X0);
    // 0x808018D0: beq         $at, $zero, L_808018E8
    if (ctx->r1 == 0) {
        // 0x808018D4: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_808018E8;
    }
    // 0x808018D4: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_808018D8:
    // 0x808018D8: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    // 0x808018DC: jal         0x80000000
    // 0x808018E0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_13;
    // 0x808018E0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_13:
    // 0x808018E4: sb          $s0, 0x0($s1)
    MEM_B(0X0, ctx->r17) = ctx->r16;
L_808018E8:
    // 0x808018E8: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808018EC: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808018F0: lw          $s2, 0x1C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X1C);
    // 0x808018F4: lw          $s3, 0x20($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X20);
    // 0x808018F8: lw          $s4, 0x24($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X24);
    // 0x808018FC: lw          $s5, 0x28($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X28);
    // 0x80801900: lw          $s6, 0x2C($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X2C);
    // 0x80801904: lw          $s7, 0x30($sp)
    ctx->r23 = MEM_W(ctx->r29, 0X30);
    // 0x80801908: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x8080190C: jr          $ra
    // 0x80801910: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    return;
    // 0x80801910: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_800DA298(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802C64: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80802C68: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80802C6C: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80802C70: addiu       $at, $a0, -0xED
    ctx->r1 = ADD32(ctx->r4, -0XED);
    // 0x80802C74: sltiu       $at, $at, 0x3C
    ctx->r1 = ctx->r1 < 0X3C ? 1 : 0;
    // 0x80802C78: beq         $at, $zero, L_80802C9C
    if (ctx->r1 == 0) {
        // 0x80802C7C: nop
    
            goto L_80802C9C;
    }
    // 0x80802C7C: nop

    // 0x80802C80: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802C84: jal         0x8F000004
    // 0x80802C88: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80802C88: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    after_0:
    // 0x80802C8C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802C90: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802C94: bne         $at, $zero, L_80802CA4
    if (ctx->r1 != 0) {
        // 0x80802C98: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_80802CA4;
    }
    // 0x80802C98: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80802C9C:
    // 0x80802C9C: jal         0x80801914
    // 0x80802CA0: nop

    flag_get_raw_00000914(rdram, ctx);
        goto after_1;
    // 0x80802CA0: nop

    after_1:
L_80802CA4:
    // 0x80802CA4: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80802CA8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80802CAC: jr          $ra
    // 0x80802CB0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80802CB0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8010FC38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802CB4: addiu       $sp, $sp, -0xC8
    ctx->r29 = ADD32(ctx->r29, -0XC8);
    // 0x80802CB8: sdc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0XC0, ctx->r29);
    // 0x80802CBC: sdc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0XB8, ctx->r29);
    // 0x80802CC0: sdc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0XB0, ctx->r29);
    // 0x80802CC4: sdc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0XA8, ctx->r29);
    // 0x80802CC8: sdc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0XA0, ctx->r29);
    // 0x80802CCC: sdc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X98, ctx->r29);
    // 0x80802CD0: sw          $ra, 0x94($sp)
    MEM_W(0X94, ctx->r29) = ctx->r31;
    // 0x80802CD4: sw          $s6, 0x90($sp)
    MEM_W(0X90, ctx->r29) = ctx->r22;
    // 0x80802CD8: sw          $s5, 0x8C($sp)
    MEM_W(0X8C, ctx->r29) = ctx->r21;
    // 0x80802CDC: sw          $s4, 0x88($sp)
    MEM_W(0X88, ctx->r29) = ctx->r20;
    // 0x80802CE0: sw          $s3, 0x84($sp)
    MEM_W(0X84, ctx->r29) = ctx->r19;
    // 0x80802CE4: sw          $s2, 0x80($sp)
    MEM_W(0X80, ctx->r29) = ctx->r18;
    // 0x80802CE8: sw          $s1, 0x7C($sp)
    MEM_W(0X7C, ctx->r29) = ctx->r17;
    // 0x80802CEC: sw          $s0, 0x78($sp)
    MEM_W(0X78, ctx->r29) = ctx->r16;
    // 0x80802CF0: lhu         $v0, 0x16($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X16);
    // 0x80802CF4: lbu         $at, 0x18($a0)
    ctx->r1 = MEM_BU(ctx->r4, 0X18);
    // 0x80802CF8: bne         $at, $zero, L_80802D0C
    if (ctx->r1 != 0) {
        // 0x80802CFC: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80802D0C;
    }
    // 0x80802CFC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802D00: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80802D04: beq         $at, $zero, L_80802D64
    if (ctx->r1 == 0) {
        // 0x80802D08: nop
    
            goto L_80802D64;
    }
    // 0x80802D08: nop

L_80802D0C:
    // 0x80802D0C: addiu       $at, $zero, 0x8
    ctx->r1 = ADD32(0, 0X8);
    // 0x80802D10: beq         $v0, $at, L_80802D58
    if (ctx->r2 == ctx->r1) {
        // 0x80802D14: nop
    
            goto L_80802D58;
    }
    // 0x80802D14: nop

    // 0x80802D18: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80802D1C: beq         $v0, $at, L_80802D44
    if (ctx->r2 == ctx->r1) {
        // 0x80802D20: nop
    
            goto L_80802D44;
    }
    // 0x80802D20: nop

    // 0x80802D24: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802D28: bne         $v0, $at, L_80802D64
    if (ctx->r2 != ctx->r1) {
        // 0x80802D2C: nop
    
            goto L_80802D64;
    }
    // 0x80802D2C: nop

    // 0x80802D30: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80802D34: jal         0x80000000
    // 0x80802D38: nop

    func_80110588(rdram, ctx);
        goto after_0;
    // 0x80802D38: nop

    after_0:
    // 0x80802D3C: j           L_80802D64
    // 0x80802D40: nop

        goto L_80802D64;
    // 0x80802D40: nop

L_80802D44:
    // 0x80802D44: lw          $a0, 0x8($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X8);
    // 0x80802D48: jal         0x80000000
    // 0x80802D4C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncfixposrot_entrypoint_6(rdram, ctx);
        goto after_1;
    // 0x80802D4C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
    // 0x80802D50: j           L_80802D64
    // 0x80802D54: nop

        goto L_80802D64;
    // 0x80802D54: nop

L_80802D58:
    // 0x80802D58: lh          $a0, 0x14($s0)
    ctx->r4 = MEM_H(ctx->r16, 0X14);
    // 0x80802D5C: jal         0x80000000
    // 0x80802D60: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncpod_entrypoint_14(rdram, ctx);
        goto after_2;
    // 0x80802D60: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
L_80802D64:
    // 0x80802D64: lbu         $at, 0x18($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X18);
    // 0x80802D68: bne         $at, $zero, L_80802D78
    if (ctx->r1 != 0) {
        // 0x80802D6C: addiu       $s4, $zero, 0x1
        ctx->r20 = ADD32(0, 0X1);
            goto L_80802D78;
    }
    // 0x80802D6C: addiu       $s4, $zero, 0x1
    ctx->r20 = ADD32(0, 0X1);
    // 0x80802D70: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80802D74: sltu        $s4, $zero, $at
    ctx->r20 = 0 < ctx->r1 ? 1 : 0;
L_80802D78:
    // 0x80802D78: lhu         $s5, 0x16($s0)
    ctx->r21 = MEM_HU(ctx->r16, 0X16);
    // 0x80802D7C: lw          $s3, 0x4($s0)
    ctx->r19 = MEM_W(ctx->r16, 0X4);
    // 0x80802D80: lw          $s2, 0x0($s0)
    ctx->r18 = MEM_W(ctx->r16, 0X0);
    // 0x80802D84: lw          $s6, 0x1C($s0)
    ctx->r22 = MEM_W(ctx->r16, 0X1C);
    // 0x80802D88: jal         0x8F000004
    // 0x80802D8C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80802D8C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_3:
    // 0x80802D90: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802D94: jal         0x8F000004
    // 0x80802D98: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_4;
    // 0x80802D98: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_4:
    // 0x80802D9C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802DA0: sw          $zero, 0x50($sp)
    MEM_W(0X50, ctx->r29) = 0;
    // 0x80802DA4: lw          $a0, 0x54DC($at)
    ctx->r4 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802DA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802DAC: lw          $v1, 0x580C($at)
    ctx->r3 = MEM_W(ctx->r1, 0X580C);
    // 0x80802DB0: sltiu       $at, $s6, 0x8
    ctx->r1 = ctx->r22 < 0X8 ? 1 : 0;
    // 0x80802DB4: beq         $at, $zero, L_80802F30
    if (ctx->r1 == 0) {
        // 0x80802DB8: sw          $zero, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = 0;
            goto L_80802F30;
    }
    // 0x80802DB8: sw          $zero, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = 0;
    // 0x80802DBC: bne         $s6, $a0, L_80802F30
    if (ctx->r22 != ctx->r4) {
        // 0x80802DC0: nop
    
            goto L_80802F30;
    }
    // 0x80802DC0: nop

    // 0x80802DC4: beq         $s6, $v1, L_80802DF0
    if (ctx->r22 == ctx->r3) {
        // 0x80802DC8: nop
    
            goto L_80802DF0;
    }
    // 0x80802DC8: nop

    // 0x80802DCC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802DD0: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80802DD4: sb          $zero, 0x5924($v1)
    MEM_B(0X5924, ctx->r3) = 0;
    // 0x80802DD8: sb          $zero, 0x5914($at)
    MEM_B(0X5914, ctx->r1) = 0;
    // 0x80802DDC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802DE0: sw          $s6, 0x580C($at)
    MEM_W(0X580C, ctx->r1) = ctx->r22;
    // 0x80802DE4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802DE8: lui         $v1, 0x3F80
    ctx->r3 = S32(0X3F80 << 16);
    // 0x80802DEC: sw          $v1, 0x5810($at)
    MEM_W(0X5810, ctx->r1) = ctx->r3;
L_80802DF0:
    // 0x80802DF0: sll         $at, $s6, 2
    ctx->r1 = S32(ctx->r22 << 2);
    // 0x80802DF4: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80802DF8: addiu       $v1, $v1, 0x5490
    ctx->r3 = ADD32(ctx->r3, 0X5490);
    // 0x80802DFC: addu        $at, $v1, $at
    ctx->r1 = ADD32(ctx->r3, ctx->r1);
    // 0x80802E00: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80802E04: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802E08: bgez        $a2, L_80802E28
    if (SIGNED(ctx->r6) >= 0) {
        // 0x80802E0C: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802E28;
    }
    // 0x80802E0C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802E10: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E14: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E18: sltu        $at, $at, $a2
    ctx->r1 = ctx->r1 < ctx->r6 ? 1 : 0;
    // 0x80802E1C: bne         $at, $zero, L_80802E28
    if (ctx->r1 != 0) {
        // 0x80802E20: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802E28;
    }
    // 0x80802E20: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802E24: lw          $v1, 0xE4($a2)
    ctx->r3 = MEM_W(ctx->r6, 0XE4);
L_80802E28:
    // 0x80802E28: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80802E2C: xor         $at, $s1, $a1
    ctx->r1 = ctx->r17 ^ ctx->r5;
    // 0x80802E30: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802E34: and         $at, $at, $s4
    ctx->r1 = ctx->r1 & ctx->r20;
    // 0x80802E38: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x80802E3C: bne         $at, $a3, L_80802F50
    if (ctx->r1 != ctx->r7) {
        // 0x80802E40: nop
    
            goto L_80802F50;
    }
    // 0x80802E40: nop

    // 0x80802E44: andi        $at, $s5, 0xFFFF
    ctx->r1 = ctx->r21 & 0XFFFF;
    // 0x80802E48: bne         $at, $a1, L_80802F48
    if (ctx->r1 != ctx->r5) {
        // 0x80802E4C: nop
    
            goto L_80802F48;
    }
    // 0x80802E4C: nop

    // 0x80802E50: bgez        $s2, L_80802F60
    if (SIGNED(ctx->r18) >= 0) {
        // 0x80802E54: nop
    
            goto L_80802F60;
    }
    // 0x80802E54: nop

    // 0x80802E58: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E5C: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E60: sltu        $at, $at, $s2
    ctx->r1 = ctx->r1 < ctx->r18 ? 1 : 0;
    // 0x80802E64: bne         $at, $zero, L_80802F58
    if (ctx->r1 != 0) {
        // 0x80802E68: nop
    
            goto L_80802F58;
    }
    // 0x80802E68: nop

    // 0x80802E6C: bgez        $s3, L_80802F70
    if (SIGNED(ctx->r19) >= 0) {
        // 0x80802E70: nop
    
            goto L_80802F70;
    }
    // 0x80802E70: nop

    // 0x80802E74: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E78: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E7C: sltu        $at, $at, $s3
    ctx->r1 = ctx->r1 < ctx->r19 ? 1 : 0;
    // 0x80802E80: bne         $at, $zero, L_80802F68
    if (ctx->r1 != 0) {
        // 0x80802E84: nop
    
            goto L_80802F68;
    }
    // 0x80802E84: nop

    // 0x80802E88: bgez        $v1, L_80802F78
    if (SIGNED(ctx->r3) >= 0) {
        // 0x80802E8C: nop
    
            goto L_80802F78;
    }
    // 0x80802E8C: nop

    // 0x80802E90: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E94: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E98: sltu        $at, $at, $v1
    ctx->r1 = ctx->r1 < ctx->r3 ? 1 : 0;
    // 0x80802E9C: bne         $at, $zero, L_80802F7C
    if (ctx->r1 != 0) {
        // 0x80802EA0: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_80802F7C;
    }
    // 0x80802EA0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802EA4: lw          $a0, 0x120($a2)
    ctx->r4 = MEM_W(ctx->r6, 0X120);
    // 0x80802EA8: bgez        $a0, L_80802EC8
    if (SIGNED(ctx->r4) >= 0) {
        // 0x80802EAC: addiu       $a2, $zero, 0x0
        ctx->r6 = ADD32(0, 0X0);
            goto L_80802EC8;
    }
    // 0x80802EAC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80802EB0: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802EB4: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802EB8: sltu        $at, $at, $a0
    ctx->r1 = ctx->r1 < ctx->r4 ? 1 : 0;
    // 0x80802EBC: bne         $at, $zero, L_80802EC8
    if (ctx->r1 != 0) {
        // 0x80802EC0: nop
    
            goto L_80802EC8;
    }
    // 0x80802EC0: nop

    // 0x80802EC4: lw          $a2, 0x4($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X4);
L_80802EC8:
    // 0x80802EC8: lbu         $at, 0x71($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X71);
    // 0x80802ECC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802ED0: bne         $at, $zero, L_80802F7C
    if (ctx->r1 != 0) {
        // 0x80802ED4: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80802F7C;
    }
    // 0x80802ED4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80802ED8: lbu         $at, 0x72($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X72);
    // 0x80802EDC: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80802EE0: bne         $at, $zero, L_80802F10
    if (ctx->r1 != 0) {
        // 0x80802EE4: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802F10;
    }
    // 0x80802EE4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802EE8: addiu       $a0, $a2, -0x41
    ctx->r4 = ADD32(ctx->r6, -0X41);
    // 0x80802EEC: sltiu       $at, $a0, 0x5A
    ctx->r1 = ctx->r4 < 0X5A ? 1 : 0;
    // 0x80802EF0: beq         $at, $zero, L_80804CE4
    if (ctx->r1 == 0) {
        // 0x80802EF4: nop
    
            goto L_80804CE4;
    }
    // 0x80802EF4: nop

    // 0x80802EF8: sll         $at, $a0, 2
    ctx->r1 = S32(ctx->r4 << 2);
    // 0x80802EFC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80802F00: addu        $at, $at, $a0
    gpr jr_addend_80802F08 = ctx->r1;
    ctx->r1 = ADD32(ctx->r1, ctx->r4);
    // 0x80802F04: lw          $at, 0x5658($at)
    ctx->r1 = ADD32(ctx->r1, 0X5658);
    // 0x80802F08: jr          $at
    // 0x80802F0C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    switch (jr_addend_80802F08 >> 2) {
        case 0: goto L_80802F10; break;
        case 1: goto L_80804CF8; break;
        case 2: goto L_80804CF8; break;
        case 3: goto L_80804CF8; break;
        case 4: goto L_80804CF8; break;
        case 5: goto L_80804CF8; break;
        case 6: goto L_80804CF8; break;
        case 7: goto L_80804CF8; break;
        case 8: goto L_80804CF8; break;
        case 9: goto L_80804CF8; break;
        case 10: goto L_80804CF8; break;
        case 11: goto L_80804CF8; break;
        case 12: goto L_80804CF8; break;
        case 13: goto L_80804CF8; break;
        case 14: goto L_80804CF8; break;
        case 15: goto L_80804CF8; break;
        case 16: goto L_80804CF8; break;
        case 17: goto L_80804CF8; break;
        case 18: goto L_80804CF8; break;
        case 19: goto L_80804CF8; break;
        case 20: goto L_80804CF8; break;
        case 21: goto L_80804CF8; break;
        case 22: goto L_80804CF8; break;
        case 23: goto L_80804CF8; break;
        case 24: goto L_80804CF8; break;
        case 25: goto L_80804CF8; break;
        case 26: goto L_80804CF8; break;
        case 27: goto L_80804CF8; break;
        case 28: goto L_80802F10; break;
        case 29: goto L_80804CF8; break;
        case 30: goto L_80804CF8; break;
        case 31: goto L_80804CF8; break;
        case 32: goto L_80804CF8; break;
        case 33: goto L_80804CF8; break;
        case 34: goto L_80804CF8; break;
        case 35: goto L_80804CF8; break;
        case 36: goto L_80804CF8; break;
        case 37: goto L_80804CF8; break;
        case 38: goto L_80804CF8; break;
        case 39: goto L_80804CF8; break;
        case 40: goto L_80804CF8; break;
        case 41: goto L_80804CF8; break;
        case 42: goto L_80804CF8; break;
        case 43: goto L_80804CF8; break;
        case 44: goto L_80804CF8; break;
        case 45: goto L_80804CF8; break;
        case 46: goto L_80804CF8; break;
        case 47: goto L_80804CF8; break;
        case 48: goto L_80804CF8; break;
        case 49: goto L_80804CF8; break;
        case 50: goto L_80804CF8; break;
        case 51: goto L_80804CF8; break;
        case 52: goto L_80802F10; break;
        case 53: goto L_80804CF8; break;
        case 54: goto L_80804CF8; break;
        case 55: goto L_80804CF8; break;
        case 56: goto L_80804CF8; break;
        case 57: goto L_80804CF8; break;
        case 58: goto L_80804CF8; break;
        case 59: goto L_80804CF8; break;
        case 60: goto L_80804CF8; break;
        case 61: goto L_80804CF8; break;
        case 62: goto L_80804CF8; break;
        case 63: goto L_80804CF8; break;
        case 64: goto L_80804CF8; break;
        case 65: goto L_80804CF8; break;
        case 66: goto L_80804CF8; break;
        case 67: goto L_80804CF8; break;
        case 68: goto L_80804CF8; break;
        case 69: goto L_80804CF8; break;
        case 70: goto L_80804CF8; break;
        case 71: goto L_80804CF8; break;
        case 72: goto L_80804CF8; break;
        case 73: goto L_80804CF8; break;
        case 74: goto L_80804CF8; break;
        case 75: goto L_80804CF8; break;
        case 76: goto L_80804CF8; break;
        case 77: goto L_80804CF8; break;
        case 78: goto L_80802F10; break;
        case 79: goto L_80804CF8; break;
        case 80: goto L_80804CF8; break;
        case 81: goto L_80802F10; break;
        case 82: goto L_80802F10; break;
        case 83: goto L_80804CF8; break;
        case 84: goto L_80804CF8; break;
        case 85: goto L_80804CF8; break;
        case 86: goto L_80802F10; break;
        case 87: goto L_80802F10; break;
        case 88: goto L_80804CF8; break;
        case 89: goto L_80802F10; break;
        default: switch_error(__func__, 0x80802F08, 0x80805658);
    }
    // 0x80802F0C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80802F10:
    // 0x80802F10: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F14: lhu         $at, 0x5808($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5808);
    // 0x80802F18: lui         $a2, 0x8013
    ctx->r6 = S32(0X8013 << 16);
    // 0x80802F1C: lhu         $a2, 0x2DC2($a2)
    ctx->r6 = MEM_HU(ctx->r6, 0X2DC2);
    // 0x80802F20: beq         $a2, $at, L_80802F94
    if (ctx->r6 == ctx->r1) {
        // 0x80802F24: nop
    
            goto L_80802F94;
    }
    // 0x80802F24: nop

    // 0x80802F28: j           L_80802F7C
    // 0x80802F2C: nop

        goto L_80802F7C;
    // 0x80802F2C: nop

L_80802F30:
    // 0x80802F30: bne         $s6, $v1, L_80804C44
    if (ctx->r22 != ctx->r3) {
        // 0x80802F34: nop
    
            goto L_80804C44;
    }
    // 0x80802F34: nop

    // 0x80802F38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F3C: lwc1        $f22, 0x5628($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80802F40: j           L_80804C3C
    // 0x80802F44: nop

        goto L_80804C3C;
    // 0x80802F44: nop

L_80802F48:
    // 0x80802F48: j           L_80802F7C
    // 0x80802F4C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F7C;
    // 0x80802F4C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F50:
    // 0x80802F50: j           L_80802F7C
    // 0x80802F54: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F7C;
    // 0x80802F54: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F58:
    // 0x80802F58: j           L_80802F7C
    // 0x80802F5C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F7C;
    // 0x80802F5C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F60:
    // 0x80802F60: j           L_80802F7C
    // 0x80802F64: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F7C;
    // 0x80802F64: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F68:
    // 0x80802F68: j           L_80802F7C
    // 0x80802F6C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F7C;
    // 0x80802F6C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F70:
    // 0x80802F70: j           L_80802F7C
    // 0x80802F74: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F7C;
    // 0x80802F74: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F78:
    // 0x80802F78: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F7C:
    // 0x80802F7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F80: sb          $zero, 0x5914($at)
    MEM_B(0X5914, ctx->r1) = 0;
    // 0x80802F84: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802F88: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80802F8C: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80802F90: sh          $at, 0x5808($a2)
    MEM_H(0X5808, ctx->r6) = ctx->r1;
L_80802F94:
    // 0x80802F94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F98: lwc1        $f22, 0x5628($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80802F9C: beq         $a1, $zero, L_80804C3C
    if (ctx->r5 == 0) {
        // 0x80802FA0: nop
    
            goto L_80804C3C;
    }
    // 0x80802FA0: nop

    // 0x80802FA4: bne         $a0, $zero, L_80804C3C
    if (ctx->r4 != 0) {
        // 0x80802FA8: nop
    
            goto L_80804C3C;
    }
    // 0x80802FA8: nop

    // 0x80802FAC: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802FB0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802FB4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802FB8: sw          $v0, 0x5910($at)
    MEM_W(0X5910, ctx->r1) = ctx->r2;
    // 0x80802FBC: lwc1        $f22, 0x8($v1)
    ctx->f22.u32l = MEM_W(ctx->r3, 0X8);
    // 0x80802FC0: lwc1        $f26, 0x8($s2)
    ctx->f26.u32l = MEM_W(ctx->r18, 0X8);
    // 0x80802FC4: lwc1        $f30, 0x4($v1)
    ctx->f30.u32l = MEM_W(ctx->r3, 0X4);
    // 0x80802FC8: lwc1        $f0, 0x1C($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X1C);
    // 0x80802FCC: swc1        $f0, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f0.u32l;
    // 0x80802FD0: lwc1        $f0, 0x4($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X4);
    // 0x80802FD4: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x80802FD8: lwc1        $f0, 0x0($v1)
    ctx->f0.u32l = MEM_W(ctx->r3, 0X0);
    // 0x80802FDC: swc1        $f0, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->f0.u32l;
    // 0x80802FE0: lwc1        $f28, 0x18($s2)
    ctx->f28.u32l = MEM_W(ctx->r18, 0X18);
    // 0x80802FE4: lwc1        $f0, 0x0($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X0);
    // 0x80802FE8: jal         0x80000000
    // 0x80802FEC: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x80802FEC: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    after_5:
    // 0x80802FF0: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802FF4: addiu       $a0, $sp, 0x50
    ctx->r4 = ADD32(ctx->r29, 0X50);
    // 0x80802FF8: jal         0x8F000020
    // 0x80802FFC: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    tooie_right_stick(rdram, ctx);
        goto after_6;
    // 0x80802FFC: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    after_6:
    // 0x80803000: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803004: lwc1        $f0, 0x5600($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5600);
    // 0x80803008: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x8080300C: nop

    // 0x80803010: bc1f        L_8080301C
    if (!c1cs) {
        // 0x80803014: nop
    
            goto L_8080301C;
    }
    // 0x80803014: nop

    // 0x80803018: mov.s       $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.fl = ctx->f20.fl;
L_8080301C:
    // 0x8080301C: mtc1        $zero, $f24
    ctx->f24.u32l = 0;
    // 0x80803020: nop

    // 0x80803024: c.olt.s     $f20, $f24
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f20.fl < ctx->f24.fl;
    // 0x80803028: nop

    // 0x8080302C: bc1t        L_80803038
    if (c1cs) {
        // 0x80803030: nop
    
            goto L_80803038;
    }
    // 0x80803030: nop

    // 0x80803034: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
L_80803038:
    // 0x80803038: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x8080303C: beq         $at, $zero, L_80803050
    if (ctx->r1 == 0) {
        // 0x80803040: nop
    
            goto L_80803050;
    }
    // 0x80803040: nop

    // 0x80803044: lwc1        $f0, 0x50($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80803048: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x8080304C: swc1        $f0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->f0.u32l;
L_80803050:
    // 0x80803050: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80803054: beq         $at, $zero, L_80803064
    if (ctx->r1 == 0) {
        // 0x80803058: lwc1        $f20, 0x4C($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
            goto L_80803064;
    }
    // 0x80803058: lwc1        $f20, 0x4C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
    // 0x8080305C: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
    // 0x80803060: swc1        $f20, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->f20.u32l;
L_80803064:
    // 0x80803064: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803068: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x8080306C: c.ueq.s     $f20, $f6
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f20.fl == ctx->f6.fl;
    // 0x80803070: nop

    // 0x80803074: bc1t        L_80803080
    if (c1cs) {
        // 0x80803078: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80803080;
    }
    // 0x80803078: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x8080307C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803080:
    // 0x80803080: lwc1        $f16, 0x50($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80803084: c.ueq.s     $f16, $f6
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f16.fl == ctx->f6.fl;
    // 0x80803088: nop

    // 0x8080308C: bc1t        L_80803098
    if (c1cs) {
        // 0x80803090: nop
    
            goto L_80803098;
    }
    // 0x80803090: nop

    // 0x80803094: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80803098:
    // 0x80803098: or          $at, $v0, $v1
    ctx->r1 = ctx->r2 | ctx->r3;
    // 0x8080309C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808030A0: lbu         $v1, 0x5914($v0)
    ctx->r3 = MEM_BU(ctx->r2, 0X5914);
    // 0x808030A4: bne         $v1, $zero, L_8080340C
    if (ctx->r3 != 0) {
        // 0x808030A8: andi        $v0, $at, 0x1
        ctx->r2 = ctx->r1 & 0X1;
            goto L_8080340C;
    }
    // 0x808030A8: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
    // 0x808030AC: beq         $v0, $zero, L_8080340C
    if (ctx->r2 == 0) {
        // 0x808030B0: nop
    
            goto L_8080340C;
    }
    // 0x808030B0: nop

    // 0x808030B4: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x808030B8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808030BC: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808030C0: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x808030C4: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x808030C8: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x808030CC: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x808030D0: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x808030D4: nop

    // 0x808030D8: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x808030DC: nop

    // 0x808030E0: bc1f        L_808030F0
    if (!c1cs) {
        // 0x808030E4: nop
    
            goto L_808030F0;
    }
    // 0x808030E4: nop

    // 0x808030E8: j           L_808030F4
    // 0x808030EC: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
        goto L_808030F4;
    // 0x808030EC: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_808030F0:
    // 0x808030F0: sqrt.s      $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = sqrtf(ctx->f0.fl);
L_808030F4:
    // 0x808030F4: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808030F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808030FC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80803100: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803104: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803108: swc1        $f0, 0x5918($a1)
    MEM_W(0X5918, ctx->r5) = ctx->f0.u32l;
    // 0x8080310C: sb          $a0, 0x5914($at)
    MEM_B(0X5914, ctx->r1) = ctx->r4;
    // 0x80803110: c.eq.s      $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f8.fl == ctx->f10.fl;
    // 0x80803114: nop

    // 0x80803118: bc1f        L_80803124
    if (!c1cs) {
        // 0x8080311C: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80803124;
    }
    // 0x8080311C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803120: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80803124:
    // 0x80803124: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803128: lwc1        $f0, 0x5618($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5618);
    // 0x8080312C: add.s       $f0, $f30, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803130: lwc1        $f2, 0x3C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803134: sub.s       $f4, $f2, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80803138: c.eq.s      $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f4.fl == ctx->f10.fl;
    // 0x8080313C: nop

    // 0x80803140: bc1f        L_8080314C
    if (!c1cs) {
        // 0x80803144: nop
    
            goto L_8080314C;
    }
    // 0x80803144: nop

    // 0x80803148: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_8080314C:
    // 0x8080314C: and         $v1, $a0, $v1
    ctx->r3 = ctx->r4 & ctx->r3;
    // 0x80803150: bne         $v1, $zero, L_80803290
    if (ctx->r3 != 0) {
        // 0x80803154: nop
    
            goto L_80803290;
    }
    // 0x80803154: nop

    // 0x80803158: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x8080315C: nop

    // 0x80803160: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803164: nop

    // 0x80803168: bc1t        L_808031DC
    if (c1cs) {
        // 0x8080316C: nop
    
            goto L_808031DC;
    }
    // 0x8080316C: nop

    // 0x80803170: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x80803174: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803178: nop

    // 0x8080317C: bc1t        L_808031F0
    if (c1cs) {
        // 0x80803180: nop
    
            goto L_808031F0;
    }
    // 0x80803180: nop

L_80803184:
    // 0x80803184: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80803188: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080318C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803190: lwc1        $f10, 0x55A4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x80803194: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803198: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080319C: lwc1        $f12, 0x554C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x808031A0: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x808031A4: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031AC: lwc1        $f12, 0x5570($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x808031B0: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x808031B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031B8: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031BC: lwc1        $f12, 0x562C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x808031C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031C4: lwc1        $f14, 0x5630($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x808031C8: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x808031CC: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031D0: add.s       $f2, $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x808031D4: j           L_80803290
    // 0x808031D8: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803290;
    // 0x808031D8: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808031DC:
    // 0x808031DC: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x808031E0: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x808031E4: nop

    // 0x808031E8: bc1f        L_80803184
    if (!c1cs) {
        // 0x808031EC: nop
    
            goto L_80803184;
    }
    // 0x808031EC: nop

L_808031F0:
    // 0x808031F0: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x808031F4: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x808031F8: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x808031FC: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803200: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803204: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803208: lwc1        $f10, 0x55A4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x8080320C: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803210: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803214: lwc1        $f14, 0x554C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x80803218: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x8080321C: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803220: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803224: lwc1        $f14, 0x5570($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80803228: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x8080322C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803230: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803234: lwc1        $f14, 0x55EC($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X55EC);
    // 0x80803238: lwc1        $f16, 0x562C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x8080323C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803240: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803244: lwc1        $f18, 0x5630($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x80803248: add.s       $f10, $f10, $f18
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f18.fl;
    // 0x8080324C: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803250: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803254: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803258: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x8080325C: nop

    // 0x80803260: bc1f        L_80803284
    if (!c1cs) {
        // 0x80803264: sub.s       $f10, $f14, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_80803284;
    }
    // 0x80803264: sub.s       $f10, $f14, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x80803268: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080326C: lwc1        $f0, 0x558C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x80803270: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803274: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803278: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080327C: j           L_80803290
    // 0x80803280: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
        goto L_80803290;
    // 0x80803280: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
L_80803284:
    // 0x80803284: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803288: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x8080328C: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
L_80803290:
    // 0x80803290: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803294: lwc1        $f0, 0x5620($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5620);
    // 0x80803298: div.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = DIV_S(ctx->f10.fl, ctx->f0.fl);
    // 0x8080329C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032A0: lwc1        $f0, 0x563C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X563C);
    // 0x808032A4: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x808032A8: nop

    // 0x808032AC: bc1f        L_808032B8
    if (!c1cs) {
        // 0x808032B0: nop
    
            goto L_808032B8;
    }
    // 0x808032B0: nop

    // 0x808032B4: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808032B8:
    // 0x808032B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032BC: lwc1        $f2, 0x55C8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x808032C0: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808032C4: nop

    // 0x808032C8: bc1f        L_808032D4
    if (!c1cs) {
        // 0x808032CC: nop
    
            goto L_808032D4;
    }
    // 0x808032CC: nop

    // 0x808032D0: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808032D4:
    // 0x808032D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032D8: swc1        $f0, 0x591C($at)
    MEM_W(0X591C, ctx->r1) = ctx->f0.u32l;
    // 0x808032DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032E0: lwc1        $f0, 0x5604($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5604);
    // 0x808032E4: c.ule.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x808032E8: nop

    // 0x808032EC: bc1f        L_80803384
    if (!c1cs) {
        // 0x808032F0: nop
    
            goto L_80803384;
    }
    // 0x808032F0: nop

    // 0x808032F4: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x808032F8: bne         $at, $zero, L_80803398
    if (ctx->r1 != 0) {
        // 0x808032FC: mov.s       $f10, $f28
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
            goto L_80803398;
    }
    // 0x808032FC: mov.s       $f10, $f28
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
L_80803300:
    // 0x80803300: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80803304: nop

    // 0x80803308: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x8080330C: nop

    // 0x80803310: bc1t        L_80803490
    if (c1cs) {
        // 0x80803314: nop
    
            goto L_80803490;
    }
    // 0x80803314: nop

    // 0x80803318: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x8080331C: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803320: nop

    // 0x80803324: bc1t        L_808034A4
    if (c1cs) {
        // 0x80803328: nop
    
            goto L_808034A4;
    }
    // 0x80803328: nop

L_8080332C:
    // 0x8080332C: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80803330: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803334: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803338: lwc1        $f4, 0x55A4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x8080333C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803340: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803344: lwc1        $f8, 0x554C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x80803348: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x8080334C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803350: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803354: lwc1        $f8, 0x5570($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80803358: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x8080335C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803360: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803364: lwc1        $f8, 0x562C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x80803368: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080336C: lwc1        $f12, 0x5630($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x80803370: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803374: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803378: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x8080337C: j           L_8080339C
    // 0x80803380: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_8080339C;
    // 0x80803380: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803384:
    // 0x80803384: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803388: lwc1        $f0, 0x55AC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x8080338C: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x80803390: beq         $at, $zero, L_80803300
    if (ctx->r1 == 0) {
        // 0x80803394: add.s       $f10, $f28, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_80803300;
    }
    // 0x80803394: add.s       $f10, $f28, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
L_80803398:
    // 0x80803398: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_8080339C:
    // 0x8080339C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033A0: lwc1        $f2, 0x5620($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5620);
    // 0x808033A4: div.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808033A8: add.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f10.fl + ctx->f0.fl;
    // 0x808033AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033B0: lwc1        $f0, 0x557C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X557C);
    // 0x808033B4: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x808033B8: nop

    // 0x808033BC: bc1f        L_808033C8
    if (!c1cs) {
        // 0x808033C0: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_808033C8;
    }
    // 0x808033C0: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808033C4: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808033C8:
    // 0x808033C8: lwc1        $f2, 0x5590($v1)
    ctx->f2.u32l = MEM_W(ctx->r3, 0X5590);
    // 0x808033CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033D0: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808033D4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808033D8: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    // 0x808033DC: sw          $a1, 0x5800($a0)
    MEM_W(0X5800, ctx->r4) = ctx->r5;
    // 0x808033E0: sb          $zero, 0x5930($v1)
    MEM_B(0X5930, ctx->r3) = 0;
    // 0x808033E4: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808033E8: nop

    // 0x808033EC: bc1f        L_808033F8
    if (!c1cs) {
        // 0x808033F0: sw          $a1, 0x5804($at)
        MEM_W(0X5804, ctx->r1) = ctx->r5;
            goto L_808033F8;
    }
    // 0x808033F0: sw          $a1, 0x5804($at)
    MEM_W(0X5804, ctx->r1) = ctx->r5;
    // 0x808033F4: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808033F8:
    // 0x808033F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033FC: swc1        $f0, 0x5920($at)
    MEM_W(0X5920, ctx->r1) = ctx->f0.u32l;
    // 0x80803400: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803404: sw          $zero, 0x5934($at)
    MEM_W(0X5934, ctx->r1) = 0;
    // 0x80803408: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_8080340C:
    // 0x8080340C: beq         $v0, $zero, L_80803420
    if (ctx->r2 == 0) {
        // 0x80803410: swc1        $f22, 0x44($sp)
        MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
            goto L_80803420;
    }
    // 0x80803410: swc1        $f22, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
    // 0x80803414: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803418: j           L_80803470
    // 0x8080341C: sb          $zero, 0x5924($at)
    MEM_B(0X5924, ctx->r1) = 0;
        goto L_80803470;
    // 0x8080341C: sb          $zero, 0x5924($at)
    MEM_B(0X5924, ctx->r1) = 0;
L_80803420:
    // 0x80803420: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803424: lbu         $at, 0x5924($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5924);
    // 0x80803428: and         $at, $v1, $at
    ctx->r1 = ctx->r3 & ctx->r1;
    // 0x8080342C: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80803430: bne         $at, $v0, L_80803470
    if (ctx->r1 != ctx->r2) {
        // 0x80803434: nop
    
            goto L_80803470;
    }
    // 0x80803434: nop

    // 0x80803438: add.s       $f0, $f24, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f24.fl + ctx->f24.fl;
    // 0x8080343C: c.ole.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803440: nop

    // 0x80803444: bc1t        L_808035A0
    if (c1cs) {
        // 0x80803448: mov.s       $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
            goto L_808035A0;
    }
    // 0x80803448: mov.s       $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
    // 0x8080344C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803450: lwc1        $f2, 0x55E8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55E8);
    // 0x80803454: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80803458: nop

    // 0x8080345C: bc1t        L_80803538
    if (c1cs) {
        // 0x80803460: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803538;
    }
    // 0x80803460: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803464: lwc1        $f8, 0x5628($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x80803468: j           L_808035A0
    // 0x8080346C: nop

        goto L_808035A0;
    // 0x8080346C: nop

L_80803470:
    // 0x80803470: beq         $v1, $zero, L_80803CA0
    if (ctx->r3 == 0) {
        // 0x80803474: nop
    
            goto L_80803CA0;
    }
    // 0x80803474: nop

    // 0x80803478: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080347C: lwc1        $f0, 0x5618($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5618);
    // 0x80803480: add.s       $f18, $f30, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f18.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803484: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803488: j           L_80803CCC
    // 0x8080348C: lwc1        $f8, 0x5918($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5918);
        goto L_80803CCC;
    // 0x8080348C: lwc1        $f8, 0x5918($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5918);
L_80803490:
    // 0x80803490: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803494: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803498: nop

    // 0x8080349C: bc1f        L_8080332C
    if (!c1cs) {
        // 0x808034A0: nop
    
            goto L_8080332C;
    }
    // 0x808034A0: nop

L_808034A4:
    // 0x808034A4: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x808034A8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x808034AC: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x808034B0: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x808034B4: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808034B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034BC: lwc1        $f8, 0x55A4($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x808034C0: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808034C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034C8: lwc1        $f14, 0x554C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x808034CC: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x808034D0: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808034D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034D8: lwc1        $f14, 0x5570($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x808034DC: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x808034E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034E4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808034E8: lwc1        $f14, 0x55EC($v1)
    ctx->f14.u32l = MEM_W(ctx->r3, 0X55EC);
    // 0x808034EC: lwc1        $f16, 0x562C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x808034F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034F4: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808034F8: lwc1        $f18, 0x5630($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x808034FC: add.s       $f8, $f8, $f18
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f18.fl;
    // 0x80803500: mul.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803504: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803508: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x8080350C: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803510: nop

    // 0x80803514: bc1f        L_80803734
    if (!c1cs) {
        // 0x80803518: sub.s       $f0, $f14, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_80803734;
    }
    // 0x80803518: sub.s       $f0, $f14, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x8080351C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803520: lwc1        $f2, 0x558C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x80803524: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803528: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x8080352C: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803530: j           L_8080339C
    // 0x80803534: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_8080339C;
    // 0x80803534: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_80803538:
    // 0x80803538: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080353C: lwc1        $f2, 0x5588($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x80803540: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803544: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803548: lwc1        $f2, 0x55A8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x8080354C: div.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803550: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803554: lwc1        $f4, 0x5560($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80803558: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080355C: lwc1        $f8, 0x5628($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x80803560: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x80803564: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803568: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x8080356C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803570: lwc1        $f4, 0x5594($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x80803574: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803578: mul.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x8080357C: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x80803580: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803584: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803588: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080358C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803590: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803594: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803598: div.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f0.fl);
    // 0x8080359C: sub.s       $f8, $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f0.fl;
L_808035A0:
    // 0x808035A0: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x808035A4: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808035A8: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808035AC: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x808035B0: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x808035B4: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x808035B8: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x808035BC: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x808035C0: nop

    // 0x808035C4: bc1f        L_808035D4
    if (!c1cs) {
        // 0x808035C8: nop
    
            goto L_808035D4;
    }
    // 0x808035C8: nop

    // 0x808035CC: j           L_808035D8
    // 0x808035D0: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
        goto L_808035D8;
    // 0x808035D0: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
L_808035D4:
    // 0x808035D4: sqrt.s      $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = sqrtf(ctx->f0.fl);
L_808035D8:
    // 0x808035D8: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808035DC: c.eq.s      $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f14.fl == ctx->f6.fl;
    // 0x808035E0: nop

    // 0x808035E4: bc1f        L_808035F0
    if (!c1cs) {
        // 0x808035E8: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_808035F0;
    }
    // 0x808035E8: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808035EC: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808035F0:
    // 0x808035F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035F4: lwc1        $f0, 0x5618($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5618);
    // 0x808035F8: add.s       $f30, $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808035FC: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803600: sub.s       $f12, $f0, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80803604: c.eq.s      $f12, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f12.fl == ctx->f6.fl;
    // 0x80803608: nop

    // 0x8080360C: bc1f        L_80803618
    if (!c1cs) {
        // 0x80803610: nop
    
            goto L_80803618;
    }
    // 0x80803610: nop

    // 0x80803614: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80803618:
    // 0x80803618: and         $v0, $v1, $v0
    ctx->r2 = ctx->r3 & ctx->r2;
    // 0x8080361C: bne         $v0, $zero, L_8080374C
    if (ctx->r2 != 0) {
        // 0x80803620: nop
    
            goto L_8080374C;
    }
    // 0x80803620: nop

    // 0x80803624: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803628: nop

    // 0x8080362C: c.olt.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x80803630: nop

    // 0x80803634: bc1t        L_80803644
    if (c1cs) {
        // 0x80803638: nop
    
            goto L_80803644;
    }
    // 0x80803638: nop

    // 0x8080363C: j           L_80803648
    // 0x80803640: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_80803648;
    // 0x80803640: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80803644:
    // 0x80803644: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_80803648:
    // 0x80803648: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x8080364C: nop

    // 0x80803650: bc1f        L_808036DC
    if (!c1cs) {
        // 0x80803654: nop
    
            goto L_808036DC;
    }
    // 0x80803654: nop

    // 0x80803658: mov.s       $f22, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 16);
    ctx->f22.fl = ctx->f16.fl;
    // 0x8080365C: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80803660: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803664: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803668: lwc1        $f4, 0x55A4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x8080366C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803670: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803674: lwc1        $f6, 0x554C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x80803678: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080367C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803680: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803684: lwc1        $f6, 0x5570($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80803688: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080368C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803690: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803694: lwc1        $f6, 0x55EC($v1)
    ctx->f6.u32l = MEM_W(ctx->r3, 0X55EC);
    // 0x80803698: lwc1        $f16, 0x562C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x8080369C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036A0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036A4: lwc1        $f18, 0x5630($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x808036A8: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x808036AC: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036B0: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x808036B4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808036B8: c.ult.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x808036BC: nop

    // 0x808036C0: bc1f        L_80803748
    if (!c1cs) {
        // 0x808036C4: sub.s       $f6, $f6, $f0
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_80803748;
    }
    // 0x808036C4: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x808036C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036CC: lwc1        $f0, 0x558C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x808036D0: add.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f0.fl;
    // 0x808036D4: j           L_8080374C
    // 0x808036D8: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
        goto L_8080374C;
    // 0x808036D8: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_808036DC:
    // 0x808036DC: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808036E0: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808036E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036E8: lwc1        $f4, 0x55A4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x808036EC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036F4: lwc1        $f6, 0x554C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x808036F8: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808036FC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803700: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803704: lwc1        $f6, 0x5570($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80803708: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080370C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803710: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803714: lwc1        $f6, 0x562C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x80803718: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080371C: lwc1        $f10, 0x5630($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x80803720: add.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f10.fl;
    // 0x80803724: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803728: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x8080372C: j           L_8080374C
    // 0x80803730: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_8080374C;
    // 0x80803730: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803734:
    // 0x80803734: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803738: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x8080373C: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803740: j           L_8080339C
    // 0x80803744: nop

        goto L_8080339C;
    // 0x80803744: nop

L_80803748:
    // 0x80803748: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_8080374C:
    // 0x8080374C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803750: lwc1        $f0, 0x5620($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5620);
    // 0x80803754: div.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80803758: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080375C: lwc1        $f6, 0x563C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X563C);
    // 0x80803760: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803764: lwc1        $f2, 0x5604($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5604);
    // 0x80803768: c.ule.s     $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f28.fl <= ctx->f2.fl;
    // 0x8080376C: nop

    // 0x80803770: bc1t        L_80803788
    if (c1cs) {
        // 0x80803774: nop
    
            goto L_80803788;
    }
    // 0x80803774: nop

    // 0x80803778: mov.s       $f4, $f28
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 28);
    ctx->f4.fl = ctx->f28.fl;
    // 0x8080377C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803780: lwc1        $f2, 0x55AC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x80803784: add.s       $f28, $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f2.fl;
L_80803788:
    // 0x80803788: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x8080378C: nop

    // 0x80803790: bc1f        L_8080379C
    if (!c1cs) {
        // 0x80803794: nop
    
            goto L_8080379C;
    }
    // 0x80803794: nop

    // 0x80803798: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_8080379C:
    // 0x8080379C: swc1        $f26, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f26.u32l;
    // 0x808037A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037A4: lwc1        $f0, 0x55C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x808037A8: c.ult.s     $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f6.fl < ctx->f0.fl;
    // 0x808037AC: nop

    // 0x808037B0: bc1f        L_808037BC
    if (!c1cs) {
        // 0x808037B4: nop
    
            goto L_808037BC;
    }
    // 0x808037B4: nop

    // 0x808037B8: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_808037BC:
    // 0x808037BC: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x808037C0: swc1        $f16, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->f16.u32l;
    // 0x808037C4: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x808037C8: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x808037CC: bne         $at, $zero, L_808038D8
    if (ctx->r1 != 0) {
        // 0x808037D0: mov.s       $f26, $f10
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
            goto L_808038D8;
    }
    // 0x808037D0: mov.s       $f26, $f10
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
    // 0x808037D4: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x808037D8: nop

    // 0x808037DC: c.olt.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x808037E0: nop

    // 0x808037E4: bc1t        L_808037F4
    if (c1cs) {
        // 0x808037E8: nop
    
            goto L_808037F4;
    }
    // 0x808037E8: nop

    // 0x808037EC: j           L_808037F8
    // 0x808037F0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_808037F8;
    // 0x808037F0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_808037F4:
    // 0x808037F4: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_808037F8:
    // 0x808037F8: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x808037FC: nop

    // 0x80803800: bc1f        L_80803884
    if (!c1cs) {
        // 0x80803804: nop
    
            goto L_80803884;
    }
    // 0x80803804: nop

    // 0x80803808: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x8080380C: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803810: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803814: lwc1        $f4, 0x55A4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x80803818: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080381C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803820: lwc1        $f6, 0x554C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x80803824: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803828: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080382C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803830: lwc1        $f6, 0x5570($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80803834: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803838: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080383C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803840: lwc1        $f6, 0x55EC($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X55EC);
    // 0x80803844: lwc1        $f14, 0x562C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x80803848: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080384C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803850: lwc1        $f18, 0x5630($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x80803854: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x80803858: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080385C: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80803860: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803864: c.ult.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803868: nop

    // 0x8080386C: bc1f        L_808038D8
    if (!c1cs) {
        // 0x80803870: sub.s       $f26, $f6, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_808038D8;
    }
    // 0x80803870: sub.s       $f26, $f6, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803874: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803878: lwc1        $f0, 0x558C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x8080387C: j           L_808038D8
    // 0x80803880: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
        goto L_808038D8;
    // 0x80803880: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
L_80803884:
    // 0x80803884: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803888: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080388C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803890: lwc1        $f4, 0x55A4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x80803894: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803898: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080389C: lwc1        $f6, 0x554C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x808038A0: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808038A4: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808038A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038AC: lwc1        $f6, 0x5570($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x808038B0: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808038B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038B8: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808038BC: lwc1        $f6, 0x562C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X562C);
    // 0x808038C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038C4: lwc1        $f12, 0x5630($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5630);
    // 0x808038C8: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x808038CC: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808038D0: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x808038D4: mul.s       $f26, $f0, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f26.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808038D8:
    // 0x808038D8: swc1        $f30, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f30.u32l;
    // 0x808038DC: swc1        $f20, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f20.u32l;
    // 0x808038E0: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x808038E4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808038E8: lwc1        $f30, 0x5918($v0)
    ctx->f30.u32l = MEM_W(ctx->r2, 0X5918);
    // 0x808038EC: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808038F0: sub.s       $f14, $f0, $f30
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f14.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x808038F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038F8: lwc1        $f22, 0x5614($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5614);
    // 0x808038FC: div.s       $f4, $f14, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f14.fl, ctx->f22.fl);
    // 0x80803900: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803904: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803908: lwc1        $f24, 0x5800($v1)
    ctx->f24.u32l = MEM_W(ctx->r3, 0X5800);
    // 0x8080390C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803910: lwc1        $f16, 0x5628($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80803914: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803918: sub.s       $f0, $f16, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f16.fl - ctx->f24.fl;
    // 0x8080391C: mfc1        $a3, $f2
    ctx->r7 = (int32_t)ctx->f2.u32l;
    // 0x80803920: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803924: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803928: lwc1        $f6, 0x5620($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5620);
    // 0x8080392C: lwc1        $f20, 0x591C($a0)
    ctx->f20.u32l = MEM_W(ctx->r4, 0X591C);
    // 0x80803930: lwc1        $f18, 0x5804($a1)
    ctx->f18.u32l = MEM_W(ctx->r5, 0X5804);
    // 0x80803934: mtc1        $a3, $f2
    ctx->f2.u32l = ctx->r7;
    // 0x80803938: nop

    // 0x8080393C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803940: div.s       $f6, $f26, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = DIV_S(ctx->f26.fl, ctx->f6.fl);
    // 0x80803944: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803948: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080394C: lwc1        $f12, 0x557C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X557C);
    // 0x80803950: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803954: nop

    // 0x80803958: bc1f        L_80803970
    if (!c1cs) {
        // 0x8080395C: add.s       $f28, $f28, $f6
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_80803970;
    }
    // 0x8080395C: add.s       $f28, $f28, $f6
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x80803960: addiu       $at, $a3, -0x1
    ctx->r1 = ADD32(ctx->r7, -0X1);
    // 0x80803964: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803968: nop

    // 0x8080396C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803970:
    // 0x80803970: mul.s       $f6, $f0, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803974: sub.s       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x80803978: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x8080397C: lwc1        $f26, 0x55AC($a2)
    ctx->f26.u32l = MEM_W(ctx->r6, 0X55AC);
    // 0x80803980: c.ule.s     $f28, $f12
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f28.fl <= ctx->f12.fl;
    // 0x80803984: nop

    // 0x80803988: bc1f        L_80803994
    if (!c1cs) {
        // 0x8080398C: sub.s       $f0, $f0, $f20
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
            goto L_80803994;
    }
    // 0x8080398C: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80803990: mov.s       $f12, $f28
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 28);
    ctx->f12.fl = ctx->f28.fl;
L_80803994:
    // 0x80803994: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803998: mul.s       $f28, $f4, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x8080399C: add.s       $f4, $f6, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f6.fl + ctx->f24.fl;
    // 0x808039A0: swc1        $f4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f4.u32l;
    // 0x808039A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039A8: lwc1        $f4, 0x5590($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x808039AC: c.ult.s     $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f12.fl < ctx->f4.fl;
    // 0x808039B0: nop

    // 0x808039B4: bc1f        L_808039C0
    if (!c1cs) {
        // 0x808039B8: mul.s       $f2, $f2, $f26
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
            goto L_808039C0;
    }
    // 0x808039B8: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x808039BC: mov.s       $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    ctx->f12.fl = ctx->f4.fl;
L_808039C0:
    // 0x808039C0: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808039C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039C8: lwc1        $f4, 0x5920($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5920);
    // 0x808039CC: sub.s       $f6, $f12, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f4.fl;
    // 0x808039D0: mul.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f8.fl);
    // 0x808039D4: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x808039D8: add.s       $f24, $f6, $f4
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f24.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x808039DC: add.s       $f6, $f28, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f6.fl = ctx->f28.fl + ctx->f18.fl;
    // 0x808039E0: add.s       $f28, $f0, $f20
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f28.fl = ctx->f0.fl + ctx->f20.fl;
    // 0x808039E4: lui         $a3, 0x8080
    ctx->r7 = S32(0X8080 << 16);
    // 0x808039E8: lwc1        $f0, 0x5934($a3)
    ctx->f0.u32l = MEM_W(ctx->r7, 0X5934);
    // 0x808039EC: mul.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808039F0: sub.s       $f20, $f0, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f0.fl - ctx->f4.fl;
    // 0x808039F4: swc1        $f20, 0x5934($a3)
    MEM_W(0X5934, ctx->r7) = ctx->f20.u32l;
    // 0x808039F8: swc1        $f28, 0x591C($a0)
    MEM_W(0X591C, ctx->r4) = ctx->f28.u32l;
    // 0x808039FC: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803A00: swc1        $f0, 0x5800($v1)
    MEM_W(0X5800, ctx->r3) = ctx->f0.u32l;
    // 0x80803A04: swc1        $f6, 0x5804($a1)
    MEM_W(0X5804, ctx->r5) = ctx->f6.u32l;
    // 0x80803A08: c.olt.s     $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f2.fl < ctx->f10.fl;
    // 0x80803A0C: nop

    // 0x80803A10: bc1t        L_80803A20
    if (c1cs) {
        // 0x80803A14: swc1        $f24, 0x5920($at)
        MEM_W(0X5920, ctx->r1) = ctx->f24.u32l;
            goto L_80803A20;
    }
    // 0x80803A14: swc1        $f24, 0x5920($at)
    MEM_W(0X5920, ctx->r1) = ctx->f24.u32l;
    // 0x80803A18: j           L_80803A24
    // 0x80803A1C: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
        goto L_80803A24;
    // 0x80803A1C: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803A20:
    // 0x80803A20: add.s       $f0, $f2, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f22.fl;
L_80803A24:
    // 0x80803A24: lwc1        $f14, 0x5604($a2)
    ctx->f14.u32l = MEM_W(ctx->r6, 0X5604);
    // 0x80803A28: c.olt.s     $f2, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f2.fl < ctx->f22.fl;
    // 0x80803A2C: nop

    // 0x80803A30: bc1t        L_80803A3C
    if (c1cs) {
        // 0x80803A34: nop
    
            goto L_80803A3C;
    }
    // 0x80803A34: nop

    // 0x80803A38: add.s       $f0, $f2, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f26.fl;
L_80803A3C:
    // 0x80803A3C: c.ule.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80803A40: nop

    // 0x80803A44: bc1t        L_80803A50
    if (c1cs) {
        // 0x80803A48: nop
    
            goto L_80803A50;
    }
    // 0x80803A48: nop

    // 0x80803A4C: add.s       $f0, $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f26.fl;
L_80803A50:
    // 0x80803A50: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803A54: add.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f30.fl;
    // 0x80803A58: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803A5C: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803A60: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803A64: nop

    // 0x80803A68: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803A6C: nop

    // 0x80803A70: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803A74: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803A78: nop

    // 0x80803A7C: bc1f        L_80803A94
    if (!c1cs) {
        // 0x80803A80: nop
    
            goto L_80803A94;
    }
    // 0x80803A80: nop

    // 0x80803A84: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803A88: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803A8C: nop

    // 0x80803A90: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803A94:
    // 0x80803A94: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803A98: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803A9C: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803AA0: nop

    // 0x80803AA4: bc1t        L_80803AB4
    if (c1cs) {
        // 0x80803AA8: nop
    
            goto L_80803AB4;
    }
    // 0x80803AA8: nop

    // 0x80803AAC: j           L_80803AB8
    // 0x80803AB0: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803AB8;
    // 0x80803AB0: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803AB4:
    // 0x80803AB4: add.s       $f8, $f0, $f22
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f22.fl;
L_80803AB8:
    // 0x80803AB8: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803ABC: nop

    // 0x80803AC0: bc1t        L_80803ACC
    if (c1cs) {
        // 0x80803AC4: nop
    
            goto L_80803ACC;
    }
    // 0x80803AC4: nop

    // 0x80803AC8: add.s       $f8, $f0, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f26.fl;
L_80803ACC:
    // 0x80803ACC: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803AD0: sub.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f8.fl;
    // 0x80803AD4: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803AD8: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803ADC: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803AE0: nop

    // 0x80803AE4: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803AE8: nop

    // 0x80803AEC: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803AF0: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803AF4: nop

    // 0x80803AF8: bc1f        L_80803B10
    if (!c1cs) {
        // 0x80803AFC: nop
    
            goto L_80803B10;
    }
    // 0x80803AFC: nop

    // 0x80803B00: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803B04: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803B08: nop

    // 0x80803B0C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803B10:
    // 0x80803B10: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803B14: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803B18: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803B1C: nop

    // 0x80803B20: bc1t        L_80803B30
    if (c1cs) {
        // 0x80803B24: swc1        $f8, 0x5918($v0)
        MEM_W(0X5918, ctx->r2) = ctx->f8.u32l;
            goto L_80803B30;
    }
    // 0x80803B24: swc1        $f8, 0x5918($v0)
    MEM_W(0X5918, ctx->r2) = ctx->f8.u32l;
    // 0x80803B28: j           L_80803B34
    // 0x80803B2C: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
        goto L_80803B34;
    // 0x80803B2C: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
L_80803B30:
    // 0x80803B30: add.s       $f18, $f0, $f22
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f22.fl;
L_80803B34:
    // 0x80803B34: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803B38: nop

    // 0x80803B3C: bc1t        L_80803B48
    if (c1cs) {
        // 0x80803B40: nop
    
            goto L_80803B48;
    }
    // 0x80803B40: nop

    // 0x80803B44: add.s       $f18, $f0, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f26.fl;
L_80803B48:
    // 0x80803B48: c.ule.s     $f18, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f18.fl <= ctx->f14.fl;
    // 0x80803B4C: nop

    // 0x80803B50: bc1f        L_80803B9C
    if (!c1cs) {
        // 0x80803B54: nop
    
            goto L_80803B9C;
    }
    // 0x80803B54: nop

    // 0x80803B58: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803B5C: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803B60: nop

    // 0x80803B64: bc1f        L_80803BB4
    if (!c1cs) {
        // 0x80803B68: nop
    
            goto L_80803BB4;
    }
    // 0x80803B68: nop

L_80803B6C:
    // 0x80803B6C: neg.s       $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = -ctx->f18.fl;
    // 0x80803B70: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803B74: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803B78: nop

    // 0x80803B7C: bc1t        L_80803BC8
    if (c1cs) {
        // 0x80803B80: nop
    
            goto L_80803BC8;
    }
    // 0x80803B80: nop

L_80803B84:
    // 0x80803B84: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803B88: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803B8C: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803B90: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803B94: j           L_80803CCC
    // 0x80803B98: nop

        goto L_80803CCC;
    // 0x80803B98: nop

L_80803B9C:
    // 0x80803B9C: add.s       $f18, $f18, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f26.fl;
    // 0x80803BA0: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803BA4: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803BA8: nop

    // 0x80803BAC: bc1t        L_80803B6C
    if (c1cs) {
        // 0x80803BB0: nop
    
            goto L_80803B6C;
    }
    // 0x80803BB0: nop

L_80803BB4:
    // 0x80803BB4: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803BB8: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803BBC: nop

    // 0x80803BC0: bc1f        L_80803B84
    if (!c1cs) {
        // 0x80803BC4: nop
    
            goto L_80803B84;
    }
    // 0x80803BC4: nop

L_80803BC8:
    // 0x80803BC8: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
    // 0x80803BCC: sub.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f28.fl;
    // 0x80803BD0: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803BD4: nop

    // 0x80803BD8: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803BDC: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803BE0: bc1f        L_80803BEC
    if (!c1cs) {
        // 0x80803BE4: nop
    
            goto L_80803BEC;
    }
    // 0x80803BE4: nop

    // 0x80803BE8: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803BEC:
    // 0x80803BEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BF0: lwc1        $f2, 0x5628($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80803BF4: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803BF8: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803BFC: bc1f        L_80803CB8
    if (!c1cs) {
        // 0x80803C00: nop
    
            goto L_80803CB8;
    }
    // 0x80803C00: nop

    // 0x80803C04: sub.s       $f0, $f12, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f12.fl - ctx->f24.fl;
    // 0x80803C08: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803C0C: nop

    // 0x80803C10: bc1f        L_80803C1C
    if (!c1cs) {
        // 0x80803C14: nop
    
            goto L_80803C1C;
    }
    // 0x80803C14: nop

    // 0x80803C18: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803C1C:
    // 0x80803C1C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C20: lwc1        $f2, 0x5628($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80803C24: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803C28: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803C2C: bc1f        L_80803CC8
    if (!c1cs) {
        // 0x80803C30: nop
    
            goto L_80803CC8;
    }
    // 0x80803C30: nop

    // 0x80803C34: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803C38: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80803C3C: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803C40: nop

    // 0x80803C44: bc1f        L_80803C50
    if (!c1cs) {
        // 0x80803C48: nop
    
            goto L_80803C50;
    }
    // 0x80803C48: nop

    // 0x80803C4C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803C50:
    // 0x80803C50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C54: lwc1        $f2, 0x5580($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5580);
    // 0x80803C58: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803C5C: nop

    // 0x80803C60: bc1f        L_80804CCC
    if (!c1cs) {
        // 0x80803C64: nop
    
            goto L_80804CCC;
    }
    // 0x80803C64: nop

    // 0x80803C68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C6C: lwc1        $f0, 0x5628($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80803C70: c.ult.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80803C74: nop

    // 0x80803C78: bc1f        L_80804CD8
    if (!c1cs) {
        // 0x80803C7C: nop
    
            goto L_80804CD8;
    }
    // 0x80803C7C: nop

    // 0x80803C80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C84: lwc1        $f0, 0x55CC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55CC);
    // 0x80803C88: c.ole.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl <= ctx->f0.fl;
    // 0x80803C8C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803C90: bc1t        L_80803CCC
    if (c1cs) {
        // 0x80803C94: nop
    
            goto L_80803CCC;
    }
    // 0x80803C94: nop

    // 0x80803C98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C9C: sb          $zero, 0x5914($at)
    MEM_B(0X5914, ctx->r1) = 0;
L_80803CA0:
    // 0x80803CA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CA4: sb          $zero, 0x5924($at)
    MEM_B(0X5924, ctx->r1) = 0;
    // 0x80803CA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CAC: lwc1        $f22, 0x5628($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80803CB0: j           L_80804C3C
    // 0x80803CB4: nop

        goto L_80804C3C;
    // 0x80803CB4: nop

L_80803CB8:
    // 0x80803CB8: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803CBC: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803CC0: j           L_80803CCC
    // 0x80803CC4: nop

        goto L_80803CCC;
    // 0x80803CC4: nop

L_80803CC8:
    // 0x80803CC8: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
L_80803CCC:
    // 0x80803CCC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CD0: lwc1        $f0, 0x5574($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5574);
    // 0x80803CD4: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x80803CD8: mul.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80803CDC: mul.s       $f0, $f0, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f24.fl);
    // 0x80803CE0: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803CE4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CE8: lwc1        $f10, 0x5614($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5614);
    // 0x80803CEC: div.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = DIV_S(ctx->f0.fl, ctx->f10.fl);
    // 0x80803CF0: trunc.w.s   $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    ctx->f4.u32l = TRUNC_W_S(ctx->f8.fl);
    // 0x80803CF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CF8: lwc1        $f12, 0x55AC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x80803CFC: mfc1        $v0, $f4
    ctx->r2 = (int32_t)ctx->f4.u32l;
    // 0x80803D00: nop

    // 0x80803D04: mtc1        $v0, $f4
    ctx->f4.u32l = ctx->r2;
    // 0x80803D08: nop

    // 0x80803D0C: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
    // 0x80803D10: c.olt.s     $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f8.fl < ctx->f4.fl;
    // 0x80803D14: nop

    // 0x80803D18: bc1f        L_80803D30
    if (!c1cs) {
        // 0x80803D1C: mtc1        $zero, $f6
        ctx->f6.u32l = 0;
            goto L_80803D30;
    }
    // 0x80803D1C: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803D20: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803D24: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x80803D28: nop

    // 0x80803D2C: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
L_80803D30:
    // 0x80803D30: mul.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x80803D34: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80803D38: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803D3C: nop

    // 0x80803D40: bc1t        L_80803D50
    if (c1cs) {
        // 0x80803D44: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803D50;
    }
    // 0x80803D44: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803D48: j           L_80803D54
    // 0x80803D4C: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803D54;
    // 0x80803D4C: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803D50:
    // 0x80803D50: add.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f10.fl;
L_80803D54:
    // 0x80803D54: lbu         $v0, 0x5930($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X5930);
    // 0x80803D58: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803D5C: nop

    // 0x80803D60: bc1t        L_80803D6C
    if (c1cs) {
        // 0x80803D64: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80803D6C;
    }
    // 0x80803D64: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803D68: add.s       $f8, $f0, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f12.fl;
L_80803D6C:
    // 0x80803D6C: swc1        $f8, 0x5918($v1)
    MEM_W(0X5918, ctx->r3) = ctx->f8.u32l;
    // 0x80803D70: beq         $v0, $zero, L_80803EB0
    if (ctx->r2 == 0) {
        // 0x80803D74: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80803EB0;
    }
    // 0x80803D74: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x80803D78: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D7C: lwc1        $f0, 0x592C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X592C);
    // 0x80803D80: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x80803D84: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x80803D88: nop

    // 0x80803D8C: c.olt.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl < ctx->f14.fl;
    // 0x80803D90: nop

    // 0x80803D94: bc1f        L_80803DA0
    if (!c1cs) {
        // 0x80803D98: nop
    
            goto L_80803DA0;
    }
    // 0x80803D98: nop

    // 0x80803D9C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803DA0:
    // 0x80803DA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DA4: lwc1        $f4, 0x55B0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55B0);
    // 0x80803DA8: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80803DAC: nop

    // 0x80803DB0: bc1f        L_80803EB0
    if (!c1cs) {
        // 0x80803DB4: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80803EB0;
    }
    // 0x80803DB4: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x80803DB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DBC: lwc1        $f0, 0x5568($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x80803DC0: mul.s       $f0, $f24, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f0.fl);
    // 0x80803DC4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DC8: lwc1        $f10, 0x5928($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5928);
    // 0x80803DCC: c.ole.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80803DD0: nop

    // 0x80803DD4: bc1t        L_80803E68
    if (c1cs) {
        // 0x80803DD8: sub.s       $f12, $f18, $f10
        CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
            goto L_80803E68;
    }
    // 0x80803DD8: sub.s       $f12, $f18, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
    // 0x80803DDC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DE0: lwc1        $f4, 0x55E8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55E8);
    // 0x80803DE4: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80803DE8: nop

    // 0x80803DEC: bc1t        L_80803E00
    if (c1cs) {
        // 0x80803DF0: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803E00;
    }
    // 0x80803DF0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803DF4: lwc1        $f14, 0x5628($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x80803DF8: j           L_80803E68
    // 0x80803DFC: nop

        goto L_80803E68;
    // 0x80803DFC: nop

L_80803E00:
    // 0x80803E00: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E04: lwc1        $f4, 0x5588($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x80803E08: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803E0C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E10: lwc1        $f4, 0x55A8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80803E14: div.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803E18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E1C: lwc1        $f14, 0x5560($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80803E20: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80803E24: lwc1        $f16, 0x5628($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x80803E28: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80803E2C: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80803E30: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80803E34: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E38: lwc1        $f14, 0x5594($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x80803E3C: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80803E40: mul.s       $f4, $f14, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f14.fl, ctx->f4.fl);
    // 0x80803E44: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80803E48: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803E4C: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x80803E50: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E54: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E58: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E5C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E60: div.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80803E64: sub.s       $f14, $f16, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = ctx->f16.fl - ctx->f0.fl;
L_80803E68:
    // 0x80803E68: mul.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803E6C: add.s       $f0, $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f10.fl;
    // 0x80803E70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E74: lwc1        $f4, 0x55B0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55B0);
    // 0x80803E78: add.s       $f10, $f18, $f4
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f10.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80803E7C: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x80803E80: nop

    // 0x80803E84: bc1f        L_80803E90
    if (!c1cs) {
        // 0x80803E88: nop
    
            goto L_80803E90;
    }
    // 0x80803E88: nop

    // 0x80803E8C: mov.s       $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    ctx->f10.fl = ctx->f0.fl;
L_80803E90:
    // 0x80803E90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E94: lwc1        $f4, 0x55D8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80803E98: add.s       $f2, $f18, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80803E9C: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803EA0: nop

    // 0x80803EA4: bc1t        L_80803EB0
    if (c1cs) {
        // 0x80803EA8: nop
    
            goto L_80803EB0;
    }
    // 0x80803EA8: nop

    // 0x80803EAC: mov.s       $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    ctx->f2.fl = ctx->f10.fl;
L_80803EB0:
    // 0x80803EB0: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803EB4: sub.s       $f12, $f8, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80803EB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803EBC: lwc1        $f10, 0x5614($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5614);
    // 0x80803EC0: div.s       $f4, $f12, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80803EC4: trunc.w.s   $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803EC8: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
    // 0x80803ECC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803ED0: mtc1        $v0, $f0
    ctx->f0.u32l = ctx->r2;
    // 0x80803ED4: nop

    // 0x80803ED8: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
    // 0x80803EDC: lwc1        $f8, 0x55AC($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x80803EE0: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803EE4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803EE8: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803EEC: c.olt.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl < ctx->f0.fl;
    // 0x80803EF0: nop

    // 0x80803EF4: bc1f        L_80803F0C
    if (!c1cs) {
        // 0x80803EF8: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80803F0C;
    }
    // 0x80803EF8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80803EFC: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803F00: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x80803F04: nop

    // 0x80803F08: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
L_80803F0C:
    // 0x80803F0C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803F10: swc1        $f18, 0x592C($a2)
    MEM_W(0X592C, ctx->r6) = ctx->f18.u32l;
    // 0x80803F14: swc1        $f2, 0x5928($a0)
    MEM_W(0X5928, ctx->r4) = ctx->f2.u32l;
    // 0x80803F18: sb          $a1, 0x5930($v1)
    MEM_B(0X5930, ctx->r3) = ctx->r5;
    // 0x80803F1C: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803F20: add.s       $f0, $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f12.fl;
    // 0x80803F24: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803F28: nop

    // 0x80803F2C: bc1t        L_80803F3C
    if (c1cs) {
        // 0x80803F30: swc1        $f2, 0x40($sp)
        MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
            goto L_80803F3C;
    }
    // 0x80803F30: swc1        $f2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
    // 0x80803F34: j           L_80803F40
    // 0x80803F38: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
        goto L_80803F40;
    // 0x80803F38: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
L_80803F3C:
    // 0x80803F3C: add.s       $f4, $f0, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f10.fl;
L_80803F40:
    // 0x80803F40: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803F44: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803F48: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803F4C: lwc1        $f16, 0x5604($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5604);
    // 0x80803F50: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803F54: nop

    // 0x80803F58: bc1t        L_80803F64
    if (c1cs) {
        // 0x80803F5C: lui         $a2, 0x8080
        ctx->r6 = S32(0X8080 << 16);
            goto L_80803F64;
    }
    // 0x80803F5C: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803F60: add.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f8.fl;
L_80803F64:
    // 0x80803F64: lwc1        $f10, 0x556C($a2)
    ctx->f10.u32l = MEM_W(ctx->r6, 0X556C);
    // 0x80803F68: lwc1        $f14, 0x5558($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X5558);
    // 0x80803F6C: lwc1        $f12, 0x55EC($a1)
    ctx->f12.u32l = MEM_W(ctx->r5, 0X55EC);
    // 0x80803F70: lwc1        $f18, 0x5620($v1)
    ctx->f18.u32l = MEM_W(ctx->r3, 0X5620);
    // 0x80803F74: c.ule.s     $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f4.fl <= ctx->f16.fl;
    // 0x80803F78: nop

    // 0x80803F7C: bc1t        L_80803F88
    if (c1cs) {
        // 0x80803F80: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803F88;
    }
    // 0x80803F80: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803F84: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
L_80803F88:
    // 0x80803F88: lwc1        $f0, 0x5550($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5550);
    // 0x80803F8C: mul.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f18.fl);
    // 0x80803F90: add.s       $f8, $f4, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803F94: add.s       $f14, $f8, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803F98: div.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f14.fl, ctx->f10.fl);
    // 0x80803F9C: trunc.w.s   $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    ctx->f10.u32l = TRUNC_W_S(ctx->f14.fl);
    // 0x80803FA0: mfc1        $v0, $f10
    ctx->r2 = (int32_t)ctx->f10.u32l;
    // 0x80803FA4: nop

    // 0x80803FA8: mtc1        $v0, $f10
    ctx->f10.u32l = ctx->r2;
    // 0x80803FAC: nop

    // 0x80803FB0: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
    // 0x80803FB4: c.olt.s     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f14.fl < ctx->f10.fl;
    // 0x80803FB8: nop

    // 0x80803FBC: bc1f        L_80803FD4
    if (!c1cs) {
        // 0x80803FC0: nop
    
            goto L_80803FD4;
    }
    // 0x80803FC0: nop

    // 0x80803FC4: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803FC8: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80803FCC: nop

    // 0x80803FD0: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
L_80803FD4:
    // 0x80803FD4: mul.s       $f0, $f10, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f10.fl, ctx->f0.fl);
    // 0x80803FD8: add.s       $f10, $f0, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803FDC: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80803FE0: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80803FE4: bc1t        L_80804004
    if (c1cs) {
        // 0x80803FE8: swc1        $f6, 0x30($sp)
        MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
            goto L_80804004;
    }
    // 0x80803FE8: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803FEC: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803FF0: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80803FF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FF8: lwc1        $f0, 0x5558($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80803FFC: j           L_8080403C
    // 0x80804000: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_8080403C;
    // 0x80804000: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80804004:
    // 0x80804004: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804008: lwc1        $f0, 0x5634($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5634);
    // 0x8080400C: c.ult.s     $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f10.fl < ctx->f0.fl;
    // 0x80804010: nop

    // 0x80804014: bc1f        L_80804034
    if (!c1cs) {
        // 0x80804018: nop
    
            goto L_80804034;
    }
    // 0x80804018: nop

    // 0x8080401C: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80804020: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80804024: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804028: lwc1        $f0, 0x558C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x8080402C: j           L_8080403C
    // 0x80804030: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_8080403C;
    // 0x80804030: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80804034:
    // 0x80804034: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80804038: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
L_8080403C:
    // 0x8080403C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804040: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804044: lwc1        $f0, 0x5558($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80804048: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x8080404C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804050: lwc1        $f8, 0x556C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X556C);
    // 0x80804054: div.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804058: trunc.w.s   $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x8080405C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804060: lwc1        $f12, 0x5554($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80804064: mul.s       $f14, $f10, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804068: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x8080406C: div.s       $f8, $f14, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804070: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804074: lwc1        $f12, 0x5628($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80804078: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080407C: lwc1        $f16, 0x55C8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x80804080: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804084: add.s       $f18, $f8, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f8.fl + ctx->f12.fl;
    // 0x80804088: mtc1        $v1, $f26
    ctx->f26.u32l = ctx->r3;
    // 0x8080408C: nop

    // 0x80804090: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804094: lwc1        $f8, 0x5624($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5624);
    // 0x80804098: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080409C: lwc1        $f20, 0x55F8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X55F8);
    // 0x808040A0: div.s       $f20, $f14, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = DIV_S(ctx->f14.fl, ctx->f20.fl);
    // 0x808040A4: div.s       $f22, $f14, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f22.fl = DIV_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808040A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040AC: lwc1        $f30, 0x5550($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5550);
    // 0x808040B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040B4: lwc1        $f24, 0x55EC($at)
    ctx->f24.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x808040B8: c.olt.s     $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f0.fl < ctx->f26.fl;
    // 0x808040BC: nop

    // 0x808040C0: bc1t        L_808040D4
    if (c1cs) {
        // 0x808040C4: div.s       $f28, $f14, $f8
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
            goto L_808040D4;
    }
    // 0x808040C4: div.s       $f28, $f14, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
    // 0x808040C8: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808040CC: j           L_808040E8
    // 0x808040D0: nop

        goto L_808040E8;
    // 0x808040D0: nop

L_808040D4:
    // 0x808040D4: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x808040D8: mtc1        $at, $f26
    ctx->f26.u32l = ctx->r1;
    // 0x808040DC: nop

    // 0x808040E0: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x808040E4: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
L_808040E8:
    // 0x808040E8: mul.s       $f14, $f2, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808040EC: lwc1        $f16, 0x5594($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5594);
    // 0x808040F0: lwc1        $f0, 0x44($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808040F4: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x808040F8: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808040FC: lwc1        $f2, 0x40($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804100: sub.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f2.fl;
    // 0x80804104: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x80804108: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080410C: lwc1        $f8, 0x38($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80804110: sub.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80804114: mul.s       $f26, $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f26.fl = MUL_S(ctx->f26.fl, ctx->f30.fl);
    // 0x80804118: add.s       $f4, $f26, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f26.fl + ctx->f4.fl;
    // 0x8080411C: mul.s       $f18, $f28, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f28.fl, ctx->f18.fl);
    // 0x80804120: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804124: mul.s       $f18, $f22, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f22.fl, ctx->f18.fl);
    // 0x80804128: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x8080412C: mul.s       $f18, $f20, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f20.fl, ctx->f18.fl);
    // 0x80804130: add.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804134: c.ole.s     $f4, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f4.fl <= ctx->f24.fl;
    // 0x80804138: nop

    // 0x8080413C: bc1t        L_80804160
    if (c1cs) {
        // 0x80804140: mul.s       $f10, $f10, $f12
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
            goto L_80804160;
    }
    // 0x80804140: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804144: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804148: lwc1        $f12, 0x5558($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x8080414C: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804150: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804154: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804158: j           L_80804198
    // 0x8080415C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_80804198;
    // 0x8080415C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804160:
    // 0x80804160: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804164: lwc1        $f12, 0x5634($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5634);
    // 0x80804168: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x8080416C: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804170: bc1f        L_80804190
    if (!c1cs) {
        // 0x80804174: nop
    
            goto L_80804190;
    }
    // 0x80804174: nop

    // 0x80804178: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080417C: lwc1        $f12, 0x558C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x80804180: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804184: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804188: j           L_80804198
    // 0x8080418C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_80804198;
    // 0x8080418C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804190:
    // 0x80804190: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804194: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
L_80804198:
    // 0x80804198: mul.s       $f12, $f14, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x8080419C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041A0: lwc1        $f14, 0x5624($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5624);
    // 0x808041A4: mul.s       $f16, $f4, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x808041A8: div.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808041AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041B0: lwc1        $f18, 0x5554($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x808041B4: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808041B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041BC: lwc1        $f20, 0x5628($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x808041C0: add.s       $f18, $f18, $f20
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f20.fl;
    // 0x808041C4: mul.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f18.fl);
    // 0x808041C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041CC: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x808041D0: lwc1        $f18, 0x55C8($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x808041D4: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808041D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041DC: lwc1        $f22, 0x55F8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55F8);
    // 0x808041E0: mul.s       $f14, $f18, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f18.fl, ctx->f14.fl);
    // 0x808041E4: mul.s       $f18, $f6, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f18.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x808041E8: div.s       $f16, $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f16.fl = DIV_S(ctx->f16.fl, ctx->f22.fl);
    // 0x808041EC: mul.s       $f22, $f0, $f10
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f10.fl);
    // 0x808041F0: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808041F4: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x808041F8: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808041FC: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804200: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80804204: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804208: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x8080420C: mul.s       $f14, $f0, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804210: mul.s       $f4, $f6, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804214: add.s       $f6, $f22, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f22.fl + ctx->f4.fl;
    // 0x80804218: mul.s       $f4, $f6, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x8080421C: add.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f14.fl;
    // 0x80804220: c.ule.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804224: nop

    // 0x80804228: bc1f        L_80804238
    if (!c1cs) {
        // 0x8080422C: mul.s       $f10, $f8, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
            goto L_80804238;
    }
    // 0x8080422C: mul.s       $f10, $f8, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804230: j           L_8080423C
    // 0x80804234: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
        goto L_8080423C;
    // 0x80804234: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
L_80804238:
    // 0x80804238: sqrt.s      $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = sqrtf(ctx->f4.fl);
L_8080423C:
    // 0x8080423C: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804240: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804244: mul.s       $f14, $f4, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804248: add.s       $f10, $f14, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x8080424C: c.ule.s     $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f10.fl <= ctx->f2.fl;
    // 0x80804250: nop

    // 0x80804254: bc1f        L_80804264
    if (!c1cs) {
        // 0x80804258: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804264;
    }
    // 0x80804258: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080425C: j           L_80804268
    // 0x80804260: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
        goto L_80804268;
    // 0x80804260: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
L_80804264:
    // 0x80804264: sqrt.s      $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = sqrtf(ctx->f10.fl);
L_80804268:
    // 0x80804268: c.ole.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x8080426C: nop

    // 0x80804270: bc1t        L_808042B4
    if (c1cs) {
        // 0x80804274: lwc1        $f14, 0x5934($v0)
        ctx->f14.u32l = MEM_W(ctx->r2, 0X5934);
            goto L_808042B4;
    }
    // 0x80804274: lwc1        $f14, 0x5934($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5934);
    // 0x80804278: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x8080427C: nop

    // 0x80804280: c.ole.s     $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f14.fl <= ctx->f2.fl;
    // 0x80804284: nop

    // 0x80804288: bc1t        L_808042B4
    if (c1cs) {
        // 0x8080428C: nop
    
            goto L_808042B4;
    }
    // 0x8080428C: nop

    // 0x80804290: c.olt.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x80804294: nop

    // 0x80804298: bc1t        L_808042A4
    if (c1cs) {
        // 0x8080429C: mov.s       $f2, $f12
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
            goto L_808042A4;
    }
    // 0x8080429C: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
    // 0x808042A0: mov.s       $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    ctx->f2.fl = ctx->f14.fl;
L_808042A4:
    // 0x808042A4: sub.s       $f14, $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f14.fl - ctx->f2.fl;
    // 0x808042A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042AC: swc1        $f14, 0x5934($at)
    MEM_W(0X5934, ctx->r1) = ctx->f14.u32l;
    // 0x808042B0: sub.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f2.fl;
L_808042B4:
    // 0x808042B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042B8: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x808042BC: nop

    // 0x808042C0: c.ult.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl < ctx->f8.fl;
    // 0x808042C4: nop

    // 0x808042C8: bc1f        L_80804310
    if (!c1cs) {
        // 0x808042CC: lwc1        $f2, 0x5800($at)
        ctx->f2.u32l = MEM_W(ctx->r1, 0X5800);
            goto L_80804310;
    }
    // 0x808042CC: lwc1        $f2, 0x5800($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5800);
    // 0x808042D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042D4: lwc1        $f16, 0x5628($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x808042D8: c.ole.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl <= ctx->f16.fl;
    // 0x808042DC: nop

    // 0x808042E0: bc1t        L_80804310
    if (c1cs) {
        // 0x808042E4: nop
    
            goto L_80804310;
    }
    // 0x808042E4: nop

    // 0x808042E8: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x808042EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042F0: lwc1        $f18, 0x55B8($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55B8);
    // 0x808042F4: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808042F8: c.ule.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl <= ctx->f18.fl;
    // 0x808042FC: nop

    // 0x80804300: bc1f        L_8080435C
    if (!c1cs) {
        // 0x80804304: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_8080435C;
    }
    // 0x80804304: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x80804308: j           L_8080435C
    // 0x8080430C: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
        goto L_8080435C;
    // 0x8080430C: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_80804310:
    // 0x80804310: c.ole.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl <= ctx->f8.fl;
    // 0x80804314: nop

    // 0x80804318: bc1t        L_80804378
    if (c1cs) {
        // 0x8080431C: nop
    
            goto L_80804378;
    }
    // 0x8080431C: nop

    // 0x80804320: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804324: lwc1        $f16, 0x5628($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80804328: c.ult.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl < ctx->f16.fl;
    // 0x8080432C: nop

    // 0x80804330: bc1f        L_80804378
    if (!c1cs) {
        // 0x80804334: nop
    
            goto L_80804378;
    }
    // 0x80804334: nop

    // 0x80804338: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x8080433C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804340: lwc1        $f18, 0x55B8($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55B8);
    // 0x80804344: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804348: c.olt.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl < ctx->f18.fl;
    // 0x8080434C: nop

    // 0x80804350: bc1t        L_8080435C
    if (c1cs) {
        // 0x80804354: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_8080435C;
    }
    // 0x80804354: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x80804358: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_8080435C:
    // 0x8080435C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804360: lwc1        $f18, 0x55B8($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55B8);
    // 0x80804364: mul.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804368: add.s       $f2, $f18, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f2.fl;
    // 0x8080436C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804370: swc1        $f2, 0x5800($at)
    MEM_W(0X5800, ctx->r1) = ctx->f2.u32l;
    // 0x80804374: sub.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f16.fl;
L_80804378:
    // 0x80804378: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080437C: lwc1        $f16, 0x591C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x80804380: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804384: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804388: lwc1        $f30, 0x560C($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X560C);
    // 0x8080438C: c.ult.s     $f12, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f12.fl < ctx->f30.fl;
    // 0x80804390: nop

    // 0x80804394: bc1f        L_808043B8
    if (!c1cs) {
        // 0x80804398: swc1        $f8, 0x38($sp)
        MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
            goto L_808043B8;
    }
    // 0x80804398: swc1        $f8, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
    // 0x8080439C: sub.s       $f12, $f30, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f30.fl - ctx->f12.fl;
    // 0x808043A0: add.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x808043A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043A8: swc1        $f12, 0x5934($at)
    MEM_W(0X5934, ctx->r1) = ctx->f12.u32l;
    // 0x808043AC: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808043B0: j           L_80804440
    // 0x808043B4: nop

        goto L_80804440;
    // 0x808043B4: nop

L_808043B8:
    // 0x808043B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043BC: lwc1        $f14, 0x563C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X563C);
    // 0x808043C0: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808043C4: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808043C8: bc1t        L_8080443C
    if (c1cs) {
        // 0x808043CC: nop
    
            goto L_8080443C;
    }
    // 0x808043CC: nop

    // 0x808043D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043D4: lwc1        $f14, 0x561C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X561C);
    // 0x808043D8: add.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f14.fl;
    // 0x808043DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043E0: lwc1        $f14, 0x55B8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55B8);
    // 0x808043E4: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808043E8: add.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f2.fl;
    // 0x808043EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043F0: lwc1        $f2, 0x5578($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x808043F4: c.ule.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x808043F8: nop

    // 0x808043FC: bc1f        L_80804408
    if (!c1cs) {
        // 0x80804400: nop
    
            goto L_80804408;
    }
    // 0x80804400: nop

    // 0x80804404: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804408:
    // 0x80804408: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080440C: lwc1        $f12, 0x5560($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80804410: c.ult.s     $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f2.fl < ctx->f12.fl;
    // 0x80804414: nop

    // 0x80804418: bc1f        L_80804424
    if (!c1cs) {
        // 0x8080441C: nop
    
            goto L_80804424;
    }
    // 0x8080441C: nop

    // 0x80804420: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804424:
    // 0x80804424: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804428: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080442C: swc1        $f2, 0x5800($v0)
    MEM_W(0X5800, ctx->r2) = ctx->f2.u32l;
    // 0x80804430: lwc1        $f30, 0x563C($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X563C);
    // 0x80804434: j           L_80804440
    // 0x80804438: nop

        goto L_80804440;
    // 0x80804438: nop

L_8080443C:
    // 0x8080443C: mov.s       $f30, $f12
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    ctx->f30.fl = ctx->f12.fl;
L_80804440:
    // 0x80804440: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804444: swc1        $f30, 0x591C($at)
    MEM_W(0X591C, ctx->r1) = ctx->f30.u32l;
    // 0x80804448: add.s       $f26, $f24, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f24.fl + ctx->f0.fl;
    // 0x8080444C: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804450: add.s       $f24, $f16, $f8
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f24.fl = ctx->f16.fl + ctx->f8.fl;
    // 0x80804454: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804458: lwc1        $f8, 0x5628($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x8080445C: c.ole.s     $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f4.fl <= ctx->f8.fl;
    // 0x80804460: nop

    // 0x80804464: bc1t        L_808046BC
    if (c1cs) {
        // 0x80804468: add.s       $f22, $f28, $f6
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_808046BC;
    }
    // 0x80804468: add.s       $f22, $f28, $f6
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x8080446C: c.ole.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80804470: nop

    // 0x80804474: bc1t        L_808046BC
    if (c1cs) {
        // 0x80804478: nop
    
            goto L_808046BC;
    }
    // 0x80804478: nop

    // 0x8080447C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804480: lwc1        $f8, 0x5620($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5620);
    // 0x80804484: mul.s       $f8, $f30, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f30.fl, ctx->f8.fl);
    // 0x80804488: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080448C: lwc1        $f14, 0x55EC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x80804490: add.s       $f12, $f8, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80804494: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804498: lwc1        $f16, 0x5558($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x8080449C: add.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x808044A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044A4: lwc1        $f18, 0x556C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X556C);
    // 0x808044A8: div.s       $f20, $f16, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f20.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808044AC: trunc.w.s   $f16, $f20
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    ctx->f16.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x808044B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044B4: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x808044B8: lwc1        $f16, 0x5550($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5550);
    // 0x808044BC: mtc1        $v0, $f18
    ctx->f18.u32l = ctx->r2;
    // 0x808044C0: nop

    // 0x808044C4: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
    // 0x808044C8: c.olt.s     $f20, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f20.fl < ctx->f18.fl;
    // 0x808044CC: nop

    // 0x808044D0: bc1f        L_808044E8
    if (!c1cs) {
        // 0x808044D4: nop
    
            goto L_808044E8;
    }
    // 0x808044D4: nop

    // 0x808044D8: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x808044DC: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x808044E0: nop

    // 0x808044E4: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
L_808044E8:
    // 0x808044E8: mul.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f18.fl, ctx->f16.fl);
    // 0x808044EC: add.s       $f12, $f16, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f12.fl;
    // 0x808044F0: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808044F4: nop

    // 0x808044F8: bc1t        L_80804510
    if (c1cs) {
        // 0x808044FC: nop
    
            goto L_80804510;
    }
    // 0x808044FC: nop

    // 0x80804500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804504: lwc1        $f14, 0x5558($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80804508: j           L_80804534
    // 0x8080450C: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
        goto L_80804534;
    // 0x8080450C: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804510:
    // 0x80804510: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804514: lwc1        $f14, 0x5634($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5634);
    // 0x80804518: c.ult.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x8080451C: nop

    // 0x80804520: bc1f        L_80804534
    if (!c1cs) {
        // 0x80804524: nop
    
            goto L_80804534;
    }
    // 0x80804524: nop

    // 0x80804528: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080452C: lwc1        $f14, 0x558C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x80804530: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804534:
    // 0x80804534: mul.s       $f2, $f10, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f10.fl, ctx->f2.fl);
    // 0x80804538: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080453C: lwc1        $f10, 0x5624($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5624);
    // 0x80804540: mul.s       $f18, $f12, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804544: div.s       $f14, $f18, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x80804548: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080454C: lwc1        $f10, 0x5554($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80804550: div.s       $f16, $f18, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x80804554: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804558: lwc1        $f10, 0x5628($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x8080455C: add.s       $f16, $f16, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f10.fl;
    // 0x80804560: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804564: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804568: lwc1        $f16, 0x5558($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x8080456C: add.s       $f16, $f8, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f8.fl + ctx->f16.fl;
    // 0x80804570: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804574: lwc1        $f20, 0x556C($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X556C);
    // 0x80804578: div.s       $f26, $f16, $f20
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f26.fl = DIV_S(ctx->f16.fl, ctx->f20.fl);
    // 0x8080457C: add.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x80804580: trunc.w.s   $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.u32l = TRUNC_W_S(ctx->f26.fl);
    // 0x80804584: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x80804588: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080458C: lwc1        $f16, 0x55C8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x80804590: div.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f16.fl);
    // 0x80804594: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804598: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080459C: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808045A0: mtc1        $v0, $f24
    ctx->f24.u32l = ctx->r2;
    // 0x808045A4: nop

    // 0x808045A8: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
    // 0x808045AC: lwc1        $f20, 0x5550($v1)
    ctx->f20.u32l = MEM_W(ctx->r3, 0X5550);
    // 0x808045B0: lwc1        $f22, 0x55F8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55F8);
    // 0x808045B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045B8: div.s       $f22, $f18, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = DIV_S(ctx->f18.fl, ctx->f22.fl);
    // 0x808045BC: lwc1        $f18, 0x55EC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x808045C0: c.olt.s     $f26, $f24
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f26.fl < ctx->f24.fl;
    // 0x808045C4: nop

    // 0x808045C8: bc1f        L_808045E0
    if (!c1cs) {
        // 0x808045CC: div.s       $f16, $f6, $f4
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
            goto L_808045E0;
    }
    // 0x808045CC: div.s       $f16, $f6, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
    // 0x808045D0: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x808045D4: mtc1        $at, $f24
    ctx->f24.u32l = ctx->r1;
    // 0x808045D8: nop

    // 0x808045DC: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
L_808045E0:
    // 0x808045E0: mul.s       $f6, $f24, $f20
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f6.fl = MUL_S(ctx->f24.fl, ctx->f20.fl);
    // 0x808045E4: add.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f8.fl;
    // 0x808045E8: add.s       $f8, $f14, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x808045EC: mul.s       $f8, $f22, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f22.fl, ctx->f8.fl);
    // 0x808045F0: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x808045F4: mul.s       $f8, $f12, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f12.fl, ctx->f8.fl);
    // 0x808045F8: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808045FC: c.ole.s     $f6, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f6.fl <= ctx->f18.fl;
    // 0x80804600: nop

    // 0x80804604: bc1t        L_80804620
    if (c1cs) {
        // 0x80804608: mul.s       $f10, $f16, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
            goto L_80804620;
    }
    // 0x80804608: mul.s       $f10, $f16, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
    // 0x8080460C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804610: lwc1        $f12, 0x5558($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80804614: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804618: j           L_80804644
    // 0x8080461C: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
        goto L_80804644;
    // 0x8080461C: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804620:
    // 0x80804620: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804624: lwc1        $f12, 0x5634($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5634);
    // 0x80804628: c.ult.s     $f6, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f6.fl < ctx->f12.fl;
    // 0x8080462C: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804630: bc1f        L_80804644
    if (!c1cs) {
        // 0x80804634: nop
    
            goto L_80804644;
    }
    // 0x80804634: nop

    // 0x80804638: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080463C: lwc1        $f12, 0x558C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x80804640: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804644:
    // 0x80804644: add.s       $f22, $f10, $f28
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f22.fl = ctx->f10.fl + ctx->f28.fl;
    // 0x80804648: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080464C: lwc1        $f10, 0x5624($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5624);
    // 0x80804650: mul.s       $f12, $f6, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f12.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804654: div.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804658: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080465C: lwc1        $f14, 0x5554($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80804660: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804664: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804668: lwc1        $f16, 0x5628($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x8080466C: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804670: mul.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804674: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x80804678: div.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080467C: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804680: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804684: lwc1        $f4, 0x55C8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x80804688: div.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f4.fl);
    // 0x8080468C: mul.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f10.fl);
    // 0x80804690: add.s       $f26, $f0, $f18
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f26.fl = ctx->f0.fl + ctx->f18.fl;
    // 0x80804694: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804698: lwc1        $f0, 0x55F8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55F8);
    // 0x8080469C: div.s       $f0, $f12, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f0.fl);
    // 0x808046A0: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x808046A4: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808046A8: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x808046AC: mul.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f6.fl, ctx->f0.fl);
    // 0x808046B0: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808046B4: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808046B8: add.s       $f24, $f0, $f16
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f24.fl = ctx->f0.fl + ctx->f16.fl;
L_808046BC:
    // 0x808046BC: swc1        $f30, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f30.u32l;
    // 0x808046C0: swc1        $f28, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f28.u32l;
    // 0x808046C4: swc1        $f16, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f16.u32l;
    // 0x808046C8: lwc1        $f20, 0x44($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808046CC: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x808046D0: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x808046D4: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x808046D8: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x808046DC: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x808046E0: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x808046E4: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x808046E8: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x808046EC: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x808046F0: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x808046F4: ori         $s1, $at, 0x20
    ctx->r17 = ctx->r1 | 0X20;
    // 0x808046F8: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x808046FC: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804700: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804704: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    // 0x80804708: jal         0x80000000
    // 0x8080470C: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    func_800FAB50(rdram, ctx);
        goto after_7;
    // 0x8080470C: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    after_7:
    // 0x80804710: beq         $v0, $zero, L_8080478C
    if (ctx->r2 == 0) {
        // 0x80804714: nop
    
            goto L_8080478C;
    }
    // 0x80804714: nop

    // 0x80804718: mov.s       $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    ctx->f0.fl = ctx->f28.fl;
    // 0x8080471C: lwc1        $f2, 0x68($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X68);
    // 0x80804720: swc1        $f2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f2.u32l;
    // 0x80804724: lwc1        $f28, 0x64($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804728: lwc1        $f2, 0x60($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X60);
    // 0x8080472C: swc1        $f2, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f2.u32l;
    // 0x80804730: swc1        $f0, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f0.u32l;
    // 0x80804734: swc1        $f30, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f30.u32l;
    // 0x80804738: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x8080473C: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804740: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804744: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x80804748: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x8080474C: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804750: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804754: lui         $at, 0x4140
    ctx->r1 = S32(0X4140 << 16);
    // 0x80804758: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x8080475C: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804760: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804764: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804768: jal         0x80000000
    // 0x8080476C: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    func_800FAB50(rdram, ctx);
        goto after_8;
    // 0x8080476C: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    after_8:
    // 0x80804770: bne         $v0, $zero, L_8080479C
    if (ctx->r2 != 0) {
        // 0x80804774: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080479C;
    }
    // 0x80804774: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804778: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x8080477C: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804780: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804784: j           L_8080479C
    // 0x80804788: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
        goto L_8080479C;
    // 0x80804788: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_8080478C:
    // 0x8080478C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804790: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804794: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804798: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_8080479C:
    // 0x8080479C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808047A0: sub.s       $f2, $f24, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f24.fl - ctx->f16.fl;
    // 0x808047A4: mul.s       $f4, $f2, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x808047A8: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808047AC: sub.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f22.fl - ctx->f0.fl;
    // 0x808047B0: mul.s       $f6, $f0, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808047B4: add.s       $f6, $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x808047B8: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808047BC: sub.s       $f4, $f26, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f26.fl - ctx->f24.fl;
    // 0x808047C0: mul.s       $f8, $f4, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f8.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x808047C4: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x808047C8: lwc1        $f26, 0x38($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X38);
    // 0x808047CC: c.ule.s     $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f6.fl <= ctx->f26.fl;
    // 0x808047D0: lwc1        $f30, 0x3C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808047D4: bc1t        L_808047E0
    if (c1cs) {
        // 0x808047D8: nop
    
            goto L_808047E0;
    }
    // 0x808047D8: nop

    // 0x808047DC: sqrt.s      $f26, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = sqrtf(ctx->f6.fl);
L_808047E0:
    // 0x808047E0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808047E4: lwc1        $f22, 0x5628($v0)
    ctx->f22.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x808047E8: c.ule.s     $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f26.fl <= ctx->f22.fl;
    // 0x808047EC: nop

    // 0x808047F0: bc1t        L_80804810
    if (c1cs) {
        // 0x808047F4: nop
    
            goto L_80804810;
    }
    // 0x808047F4: nop

    // 0x808047F8: beq         $v1, $zero, L_8080482C
    if (ctx->r3 == 0) {
        // 0x808047FC: nop
    
            goto L_8080482C;
    }
    // 0x808047FC: nop

    // 0x80804800: lwc1        $f10, 0x5628($v0)
    ctx->f10.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x80804804: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804808: j           L_80804894
    // 0x8080480C: nop

        goto L_80804894;
    // 0x8080480C: nop

L_80804810:
    // 0x80804810: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804814: lui         $v0, 0x3F80
    ctx->r2 = S32(0X3F80 << 16);
    // 0x80804818: sw          $v0, 0x5804($at)
    MEM_W(0X5804, ctx->r1) = ctx->r2;
    // 0x8080481C: lwc1        $f24, 0x30($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804820: lwc1        $f20, 0x2C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80804824: j           L_80804AC0
    // 0x80804828: nop

        goto L_80804AC0;
    // 0x80804828: nop

L_8080482C:
    // 0x8080482C: sub.s       $f6, $f28, $f16
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f6.fl = ctx->f28.fl - ctx->f16.fl;
    // 0x80804830: mul.s       $f6, $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804834: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804838: lwc1        $f8, 0x2C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080483C: sub.s       $f8, $f8, $f20
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f20.fl;
    // 0x80804840: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804844: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804848: lwc1        $f8, 0x30($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X30);
    // 0x8080484C: sub.s       $f8, $f8, $f24
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f24.fl;
    // 0x80804850: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804854: add.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804858: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x8080485C: nop

    // 0x80804860: c.ule.s     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f8.fl <= ctx->f6.fl;
    // 0x80804864: nop

    // 0x80804868: bc1t        L_80804874
    if (c1cs) {
        // 0x8080486C: nop
    
            goto L_80804874;
    }
    // 0x8080486C: nop

    // 0x80804870: sqrt.s      $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = sqrtf(ctx->f8.fl);
L_80804874:
    // 0x80804874: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804878: div.s       $f6, $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f6.fl = DIV_S(ctx->f6.fl, ctx->f26.fl);
    // 0x8080487C: lwc1        $f10, 0x5628($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80804880: c.ule.s     $f6, $f10
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f6.fl <= ctx->f10.fl;
    // 0x80804884: nop

    // 0x80804888: bc1f        L_80804894
    if (!c1cs) {
        // 0x8080488C: nop
    
            goto L_80804894;
    }
    // 0x8080488C: nop

    // 0x80804890: mov.s       $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    ctx->f10.fl = ctx->f6.fl;
L_80804894:
    // 0x80804894: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804898: lwc1        $f6, 0x5804($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5804);
    // 0x8080489C: c.ult.s     $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f10.fl < ctx->f6.fl;
    // 0x808048A0: nop

    // 0x808048A4: bc1f        L_808048F8
    if (!c1cs) {
        // 0x808048A8: sub.s       $f8, $f10, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
            goto L_808048F8;
    }
    // 0x808048A8: sub.s       $f8, $f10, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
    // 0x808048AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048B0: lwc1        $f12, 0x5610($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5610);
    // 0x808048B4: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x808048B8: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808048BC: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x808048C0: nop

    // 0x808048C4: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808048C8: nop

    // 0x808048CC: bc1t        L_808049B0
    if (c1cs) {
        // 0x808048D0: nop
    
            goto L_808049B0;
    }
    // 0x808048D0: nop

    // 0x808048D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048D8: lwc1        $f14, 0x55E8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55E8);
    // 0x808048DC: c.ule.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808048E0: nop

    // 0x808048E4: bc1t        L_80804944
    if (c1cs) {
        // 0x808048E8: nop
    
            goto L_80804944;
    }
    // 0x808048E8: nop

    // 0x808048EC: lwc1        $f14, 0x5628($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x808048F0: j           L_808049B0
    // 0x808048F4: nop

        goto L_808049B0;
    // 0x808048F4: nop

L_808048F8:
    // 0x808048F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048FC: lwc1        $f10, 0x55A8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80804900: lwc1        $f12, 0x34($sp)
    ctx->f12.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804904: mul.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804908: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x8080490C: nop

    // 0x80804910: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80804914: nop

    // 0x80804918: bc1t        L_80804A4C
    if (c1cs) {
        // 0x8080491C: nop
    
            goto L_80804A4C;
    }
    // 0x8080491C: nop

    // 0x80804920: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804924: lwc1        $f12, 0x55E8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55E8);
    // 0x80804928: c.ule.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x8080492C: nop

    // 0x80804930: bc1t        L_808049E0
    if (c1cs) {
        // 0x80804934: nop
    
            goto L_808049E0;
    }
    // 0x80804934: nop

    // 0x80804938: lwc1        $f12, 0x5628($v0)
    ctx->f12.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x8080493C: j           L_80804A4C
    // 0x80804940: nop

        goto L_80804A4C;
    // 0x80804940: nop

L_80804944:
    // 0x80804944: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804948: lwc1        $f14, 0x5588($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x8080494C: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804950: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804954: lwc1        $f14, 0x55A8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80804958: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x8080495C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804960: lwc1        $f16, 0x5560($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80804964: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80804968: lwc1        $f18, 0x5628($v0)
    ctx->f18.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x8080496C: add.s       $f16, $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f18.fl;
    // 0x80804970: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804974: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804978: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080497C: lwc1        $f16, 0x5594($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x80804980: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80804984: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804988: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x8080498C: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804990: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804994: add.s       $f12, $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f18.fl;
    // 0x80804998: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x8080499C: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808049A0: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808049A4: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808049A8: div.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f18.fl, ctx->f12.fl);
    // 0x808049AC: sub.s       $f14, $f18, $f12
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f14.fl = ctx->f18.fl - ctx->f12.fl;
L_808049B0:
    // 0x808049B0: mul.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f14.fl);
    // 0x808049B4: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x808049B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049BC: lwc1        $f8, 0x5584($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5584);
    // 0x808049C0: div.s       $f8, $f8, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = DIV_S(ctx->f8.fl, ctx->f26.fl);
    // 0x808049C4: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x808049C8: c.ule.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl <= ctx->f8.fl;
    // 0x808049CC: nop

    // 0x808049D0: bc1t        L_80804A54
    if (c1cs) {
        // 0x808049D4: nop
    
            goto L_80804A54;
    }
    // 0x808049D4: nop

    // 0x808049D8: j           L_80804A54
    // 0x808049DC: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
        goto L_80804A54;
    // 0x808049DC: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_808049E0:
    // 0x808049E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049E4: lwc1        $f12, 0x5588($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x808049E8: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808049EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049F0: lwc1        $f12, 0x55A8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x808049F4: div.s       $f12, $f10, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808049F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049FC: lwc1        $f14, 0x5560($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80804A00: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804A04: lwc1        $f16, 0x5628($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5628);
    // 0x80804A08: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804A0C: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804A10: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804A14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A18: lwc1        $f14, 0x5594($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x80804A1C: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804A20: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804A24: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804A28: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804A2C: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x80804A30: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804A34: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804A38: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804A3C: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804A40: div.s       $f10, $f16, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f16.fl, ctx->f10.fl);
    // 0x80804A44: sub.s       $f12, $f16, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f16.fl - ctx->f10.fl;
    // 0x80804A48: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
L_80804A4C:
    // 0x80804A4C: mul.s       $f8, $f8, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f12.fl);
    // 0x80804A50: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
L_80804A54:
    // 0x80804A54: mul.s       $f8, $f26, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f26.fl, ctx->f6.fl);
    // 0x80804A58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A5C: lwc1        $f10, 0x5598($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80804A60: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804A64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A68: lwc1        $f10, 0x55F0($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55F0);
    // 0x80804A6C: div.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f10.fl);
    // 0x80804A70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A74: lwc1        $f8, 0x5628($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80804A78: c.ule.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80804A7C: nop

    // 0x80804A80: bc1f        L_80804A8C
    if (!c1cs) {
        // 0x80804A84: nop
    
            goto L_80804A8C;
    }
    // 0x80804A84: nop

    // 0x80804A88: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_80804A8C:
    // 0x80804A8C: mul.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
    // 0x80804A90: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80804A94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A98: c.olt.s     $f10, $f22
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f10.fl < ctx->f22.fl;
    // 0x80804A9C: nop

    // 0x80804AA0: bc1t        L_80804AAC
    if (c1cs) {
        // 0x80804AA4: swc1        $f6, 0x5804($at)
        MEM_W(0X5804, ctx->r1) = ctx->f6.u32l;
            goto L_80804AAC;
    }
    // 0x80804AA4: swc1        $f6, 0x5804($at)
    MEM_W(0X5804, ctx->r1) = ctx->f6.u32l;
    // 0x80804AA8: mov.s       $f22, $f8
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    ctx->f22.fl = ctx->f8.fl;
L_80804AAC:
    // 0x80804AAC: add.s       $f24, $f4, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = ctx->f4.fl + ctx->f24.fl;
    // 0x80804AB0: mul.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f6.fl);
    // 0x80804AB4: add.s       $f28, $f2, $f16
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f28.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80804AB8: mul.s       $f0, $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f6.fl);
    // 0x80804ABC: add.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f20.fl;
L_80804AC0:
    // 0x80804AC0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AC4: lwc1        $f0, 0x55BC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55BC);
    // 0x80804AC8: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804ACC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AD0: swc1        $f20, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f20.u32l;
    // 0x80804AD4: swc1        $f24, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f24.u32l;
    // 0x80804AD8: swc1        $f20, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f20.u32l;
    // 0x80804ADC: swc1        $f24, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f24.u32l;
    // 0x80804AE0: swc1        $f0, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f0.u32l;
    // 0x80804AE4: lwc1        $f0, 0x5638($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5638);
    // 0x80804AE8: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804AEC: swc1        $f0, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f0.u32l;
    // 0x80804AF0: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804AF4: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804AF8: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804AFC: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80804B00: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804B04: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804B08: ori         $a3, $at, 0x20
    ctx->r7 = ctx->r1 | 0X20;
    // 0x80804B0C: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804B10: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804B14: jal         0x80000000
    // 0x80804B18: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    func_800FAB50(rdram, ctx);
        goto after_9;
    // 0x80804B18: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    after_9:
    // 0x80804B1C: beq         $v0, $zero, L_80804B3C
    if (ctx->r2 == 0) {
        // 0x80804B20: nop
    
            goto L_80804B3C;
    }
    // 0x80804B20: nop

    // 0x80804B24: lwc1        $f0, 0x64($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804B28: c.ole.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl <= ctx->f28.fl;
    // 0x80804B2C: nop

    // 0x80804B30: bc1t        L_80804B3C
    if (c1cs) {
        // 0x80804B34: nop
    
            goto L_80804B3C;
    }
    // 0x80804B34: nop

    // 0x80804B38: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80804B3C:
    // 0x80804B3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B40: lwc1        $f0, 0x5920($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5920);
    // 0x80804B44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B48: lwc1        $f4, 0x5934($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5934);
    // 0x80804B4C: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x80804B50: nop

    // 0x80804B54: c.ole.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804B58: nop

    // 0x80804B5C: bc1t        L_80804BA4
    if (c1cs) {
        // 0x80804B60: sub.s       $f0, $f0, $f30
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
            goto L_80804BA4;
    }
    // 0x80804B60: sub.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80804B64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B68: lwc1        $f6, 0x55E0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x80804B6C: sub.s       $f8, $f6, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80804B70: c.olt.s     $f8, $f2
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f8.fl < ctx->f2.fl;
    // 0x80804B74: nop

    // 0x80804B78: bc1t        L_80804B84
    if (c1cs) {
        // 0x80804B7C: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_80804B84;
    }
    // 0x80804B7C: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80804B80: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804B84:
    // 0x80804B84: c.ole.s     $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f4.fl <= ctx->f6.fl;
    // 0x80804B88: nop

    // 0x80804B8C: bc1t        L_80804BA0
    if (c1cs) {
        // 0x80804B90: nop
    
            goto L_80804BA0;
    }
    // 0x80804B90: nop

    // 0x80804B94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B98: swc1        $f6, 0x5934($at)
    MEM_W(0X5934, ctx->r1) = ctx->f6.u32l;
    // 0x80804B9C: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
L_80804BA0:
    // 0x80804BA0: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_80804BA4:
    // 0x80804BA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BA8: lwc1        $f4, 0x5614($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5614);
    // 0x80804BAC: div.s       $f6, $f0, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804BB0: trunc.w.s   $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.u32l = TRUNC_W_S(ctx->f6.fl);
    // 0x80804BB4: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x80804BB8: nop

    // 0x80804BBC: mtc1        $v1, $f8
    ctx->f8.u32l = ctx->r3;
    // 0x80804BC0: nop

    // 0x80804BC4: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
    // 0x80804BC8: swc1        $f24, 0x8($s2)
    MEM_W(0X8, ctx->r18) = ctx->f24.u32l;
    // 0x80804BCC: swc1        $f28, 0x4($s2)
    MEM_W(0X4, ctx->r18) = ctx->f28.u32l;
    // 0x80804BD0: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80804BD4: c.olt.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl < ctx->f8.fl;
    // 0x80804BD8: nop

    // 0x80804BDC: bc1f        L_80804BF4
    if (!c1cs) {
        // 0x80804BE0: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804BF4;
    }
    // 0x80804BE0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804BE4: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804BE8: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x80804BEC: nop

    // 0x80804BF0: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
L_80804BF4:
    // 0x80804BF4: lwc1        $f6, 0x55AC($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X55AC);
    // 0x80804BF8: mul.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f6.fl);
    // 0x80804BFC: add.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f0.fl;
    // 0x80804C00: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804C04: nop

    // 0x80804C08: bc1t        L_80804C18
    if (c1cs) {
        // 0x80804C0C: nop
    
            goto L_80804C18;
    }
    // 0x80804C0C: nop

    // 0x80804C10: j           L_80804C1C
    // 0x80804C14: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
        goto L_80804C1C;
    // 0x80804C14: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_80804C18:
    // 0x80804C18: add.s       $f2, $f0, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f4.fl;
L_80804C1C:
    // 0x80804C1C: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80804C20: nop

    // 0x80804C24: bc1t        L_80804C30
    if (c1cs) {
        // 0x80804C28: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804C30;
    }
    // 0x80804C28: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804C2C: add.s       $f2, $f0, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f6.fl;
L_80804C30:
    // 0x80804C30: swc1        $f2, 0x18($s2)
    MEM_W(0X18, ctx->r18) = ctx->f2.u32l;
    // 0x80804C34: lwc1        $f0, 0x5918($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5918);
    // 0x80804C38: swc1        $f0, 0x1C($s2)
    MEM_W(0X1C, ctx->r18) = ctx->f0.u32l;
L_80804C3C:
    // 0x80804C3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C40: swc1        $f22, 0x5810($at)
    MEM_W(0X5810, ctx->r1) = ctx->f22.u32l;
L_80804C44:
    // 0x80804C44: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804C48: addiu       $s1, $sp, 0x6C
    ctx->r17 = ADD32(ctx->r29, 0X6C);
    // 0x80804C4C: addiu       $s2, $sp, 0x60
    ctx->r18 = ADD32(ctx->r29, 0X60);
    // 0x80804C50: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804C54: jal         0x80000000
    // 0x80804C58: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA8B4(rdram, ctx);
        goto after_10;
    // 0x80804C58: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_10:
    // 0x80804C5C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80804C60: jal         0x80000000
    // 0x80804C64: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_800E1A58(rdram, ctx);
        goto after_11;
    // 0x80804C64: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_11:
    // 0x80804C68: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804C6C: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804C70: jal         0x80000000
    // 0x80804C74: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA628(rdram, ctx);
        goto after_12;
    // 0x80804C74: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_12:
    // 0x80804C78: lw          $a0, 0xC($s0)
    ctx->r4 = MEM_W(ctx->r16, 0XC);
    // 0x80804C7C: beq         $a0, $zero, L_80804C8C
    if (ctx->r4 == 0) {
        // 0x80804C80: nop
    
            goto L_80804C8C;
    }
    // 0x80804C80: nop

    // 0x80804C84: jal         0x80000000
    // 0x80804C88: nop

    func_801151C4(rdram, ctx);
        goto after_13;
    // 0x80804C88: nop

    after_13:
L_80804C8C:
    // 0x80804C8C: lw          $s0, 0x78($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X78);
    // 0x80804C90: lw          $s1, 0x7C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X7C);
    // 0x80804C94: lw          $s2, 0x80($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X80);
    // 0x80804C98: lw          $s3, 0x84($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X84);
    // 0x80804C9C: lw          $s4, 0x88($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X88);
    // 0x80804CA0: lw          $s5, 0x8C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X8C);
    // 0x80804CA4: lw          $s6, 0x90($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X90);
    // 0x80804CA8: lw          $ra, 0x94($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X94);
    // 0x80804CAC: ldc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X98);
    // 0x80804CB0: ldc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0XA0);
    // 0x80804CB4: ldc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0XA8);
    // 0x80804CB8: ldc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0XB0);
    // 0x80804CBC: ldc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0XB8);
    // 0x80804CC0: ldc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0XC0);
    // 0x80804CC4: jr          $ra
    // 0x80804CC8: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
    return;
    // 0x80804CC8: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
L_80804CCC:
    // 0x80804CCC: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804CD0: j           L_80803CCC
    // 0x80804CD4: nop

        goto L_80803CCC;
    // 0x80804CD4: nop

L_80804CD8:
    // 0x80804CD8: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804CDC: j           L_80803CCC
    // 0x80804CE0: nop

        goto L_80803CCC;
    // 0x80804CE0: nop

L_80804CE4:
    // 0x80804CE4: beq         $a2, $zero, L_80802F10
    if (ctx->r6 == 0) {
        // 0x80804CE8: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802F10;
    }
    // 0x80804CE8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80804CEC: addiu       $at, $zero, 0x101
    ctx->r1 = ADD32(0, 0X101);
    // 0x80804CF0: beq         $a2, $at, L_80802F10
    if (ctx->r6 == ctx->r1) {
        // 0x80804CF4: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802F10;
    }
    // 0x80804CF4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80804CF8:
    // 0x80804CF8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80804CFC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80804D00: j           L_80802F10
    // 0x80804D04: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
        goto L_80802F10;
    // 0x80804D04: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
;}
RECOMP_FUNC void func_80092258(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804D08: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80804D0C: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80804D10: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804D14: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80804D18: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80804D1C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80804D20: lw          $v0, 0x50($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X50);
    // 0x80804D24: lbu         $at, 0x88($v0)
    ctx->r1 = MEM_BU(ctx->r2, 0X88);
    // 0x80804D28: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80804D2C: bne         $at, $zero, L_80804D38
    if (ctx->r1 != 0) {
        // 0x80804D30: addiu       $v1, $zero, 0x14
        ctx->r3 = ADD32(0, 0X14);
            goto L_80804D38;
    }
    // 0x80804D30: addiu       $v1, $zero, 0x14
    ctx->r3 = ADD32(0, 0X14);
    // 0x80804D34: addiu       $v1, $zero, 0x8C
    ctx->r3 = ADD32(0, 0X8C);
L_80804D38:
    // 0x80804D38: addu        $at, $v0, $v1
    ctx->r1 = ADD32(ctx->r2, ctx->r3);
    // 0x80804D3C: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80804D40: mtc1        $at, $f20
    ctx->f20.u32l = ctx->r1;
    // 0x80804D44: nop

    // 0x80804D48: cvt.s.w     $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    ctx->f20.fl = CVT_S_W(ctx->f20.u32l);
    // 0x80804D4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804D50: jal         0x80000000
    // 0x80804D54: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    func_8009AD78(rdram, ctx);
        goto after_0;
    // 0x80804D54: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    after_0:
    // 0x80804D58: beq         $v0, $zero, L_80804DA4
    if (ctx->r2 == 0) {
        // 0x80804D5C: nop
    
            goto L_80804DA4;
    }
    // 0x80804D5C: nop

    // 0x80804D60: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804D64: jal         0x80000000
    // 0x80804D68: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80093DF4(rdram, ctx);
        goto after_1;
    // 0x80804D68: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
    // 0x80804D6C: beq         $v0, $zero, L_80804D94
    if (ctx->r2 == 0) {
        // 0x80804D70: nop
    
            goto L_80804D94;
    }
    // 0x80804D70: nop

    // 0x80804D74: jal         0x80000000
    // 0x80804D78: nop

    func_800A89F8(rdram, ctx);
        goto after_2;
    // 0x80804D78: nop

    after_2:
    // 0x80804D7C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80804D80: jal         0x80000000
    // 0x80804D84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_3;
    // 0x80804D84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80804D88: xor         $at, $v0, $s1
    ctx->r1 = ctx->r2 ^ ctx->r17;
    // 0x80804D8C: j           L_80804D98
    // 0x80804D90: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_80804D98;
    // 0x80804D90: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
L_80804D94:
    // 0x80804D94: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80804D98:
    // 0x80804D98: jal         0x80000000
    // 0x80804D9C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bainvisible_entrypoint_2(rdram, ctx);
        goto after_4;
    // 0x80804D9C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80804DA0: mul.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
L_80804DA4:
    // 0x80804DA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DA8: lwc1        $f0, 0x55C0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55C0);
    // 0x80804DAC: c.olt.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80804DB0: nop

    // 0x80804DB4: bc1t        L_80804DD4
    if (c1cs) {
        // 0x80804DB8: nop
    
            goto L_80804DD4;
    }
    // 0x80804DB8: nop

    // 0x80804DBC: sub.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80804DC0: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804DC4: mfc1        $at, $f0
    ctx->r1 = (int32_t)ctx->f0.u32l;
    // 0x80804DC8: lui         $v0, 0x8000
    ctx->r2 = S32(0X8000 << 16);
    // 0x80804DCC: j           L_80804DDC
    // 0x80804DD0: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
        goto L_80804DDC;
    // 0x80804DD0: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
L_80804DD4:
    // 0x80804DD4: trunc.w.s   $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804DD8: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80804DDC:
    // 0x80804DDC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DE0: lwc1        $f0, 0x5810($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5810);
    // 0x80804DE4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DE8: lwc1        $f2, 0x5628($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5628);
    // 0x80804DEC: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804DF0: nop

    // 0x80804DF4: bc1f        L_80804E28
    if (!c1cs) {
        // 0x80804DF8: andi        $v0, $v0, 0xFF
        ctx->r2 = ctx->r2 & 0XFF;
            goto L_80804E28;
    }
    // 0x80804DF8: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80804DFC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E00: lw          $at, 0x580C($at)
    ctx->r1 = MEM_W(ctx->r1, 0X580C);
    // 0x80804E04: lw          $v1, 0x184($s0)
    ctx->r3 = MEM_W(ctx->r16, 0X184);
    // 0x80804E08: bne         $v1, $at, L_80804E28
    if (ctx->r3 != ctx->r1) {
        // 0x80804E0C: nop
    
            goto L_80804E28;
    }
    // 0x80804E0C: nop

    // 0x80804E10: mtc1        $v0, $f2
    ctx->f2.u32l = ctx->r2;
    // 0x80804E14: nop

    // 0x80804E18: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80804E1C: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80804E20: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804E24: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80804E28:
    // 0x80804E28: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80804E2C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80804E30: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80804E34: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x80804E38: jr          $ra
    // 0x80804E3C: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80804E3C: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_80015178(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804E40: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80804E44: sw          $a0, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r4;
    // 0x80804E48: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E4C: jr          $ra
    // 0x80804E50: sw          $a0, 0x5820($at)
    MEM_W(0X5820, ctx->r1) = ctx->r4;
    return;
    // 0x80804E50: sw          $a0, 0x5820($at)
    MEM_W(0X5820, ctx->r1) = ctx->r4;
;}
RECOMP_FUNC void tooie_game_tick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801A60: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80801A64: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80801A68: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80801A6C: jal         0x808011B8
    // 0x80801A70: nop

    tooie_analog_camera_frame(rdram, ctx);
        goto after_0;
    // 0x80801A70: nop

    after_0:
    // 0x80801A74: jal         0x80801000
    // 0x80801A78: nop

    tooie_aim_controls_frame(rdram, ctx);
        goto after_1;
    // 0x80801A78: nop

    after_1:
    // 0x80801A7C: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801A80: lhu         $v0, -0x64C0($at)
    ctx->r2 = MEM_HU(ctx->r1, -0X64C0);
    // 0x80801A84: andi        $at, $v0, 0x1000
    ctx->r1 = ctx->r2 & 0X1000;
    // 0x80801A88: beq         $at, $zero, L_80801AB8
    if (ctx->r1 == 0) {
        // 0x80801A8C: nop
    
            goto L_80801AB8;
    }
    // 0x80801A8C: nop

    // 0x80801A90: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801A94: lbu         $at, 0x5940($v1)
    ctx->r1 = MEM_BU(ctx->r3, 0X5940);
    // 0x80801A98: andi        $at, $at, 0x10
    ctx->r1 = ctx->r1 & 0X10;
    // 0x80801A9C: bne         $at, $zero, L_80801AB8
    if (ctx->r1 != 0) {
        // 0x80801AA0: nop
    
            goto L_80801AB8;
    }
    // 0x80801AA0: nop

    // 0x80801AA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801AA8: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80801AAC: sw          $a0, 0x5944($at)
    MEM_W(0X5944, ctx->r1) = ctx->r4;
    // 0x80801AB0: j           L_80801B24
    // 0x80801AB4: sh          $v0, 0x5940($v1)
    MEM_H(0X5940, ctx->r3) = ctx->r2;
        goto L_80801B24;
    // 0x80801AB4: sh          $v0, 0x5940($v1)
    MEM_H(0X5940, ctx->r3) = ctx->r2;
L_80801AB8:
    // 0x80801AB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801ABC: sh          $v0, 0x5940($at)
    MEM_H(0X5940, ctx->r1) = ctx->r2;
    // 0x80801AC0: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801AC4: lw          $v0, 0x5944($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X5944);
    // 0x80801AC8: beq         $v0, $zero, L_80801B24
    if (ctx->r2 == 0) {
        // 0x80801ACC: nop
    
            goto L_80801B24;
    }
    // 0x80801ACC: nop

    // 0x80801AD0: addiu       $at, $v0, 0x1
    ctx->r1 = ADD32(ctx->r2, 0X1);
    // 0x80801AD4: sw          $at, 0x5944($v1)
    MEM_W(0X5944, ctx->r3) = ctx->r1;
    // 0x80801AD8: slti        $at, $v0, 0x2
    ctx->r1 = SIGNED(ctx->r2) < 0X2 ? 1 : 0;
    // 0x80801ADC: bne         $at, $zero, L_80801B24
    if (ctx->r1 != 0) {
        // 0x80801AE0: nop
    
            goto L_80801B24;
    }
    // 0x80801AE0: nop

    // 0x80801AE4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801AE8: sw          $zero, 0x5944($at)
    MEM_W(0X5944, ctx->r1) = 0;
    // 0x80801AEC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801AF0: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80801AF4: addiu       $v0, $zero, 0x18B
    ctx->r2 = ADD32(0, 0X18B);
    // 0x80801AF8: bne         $at, $v0, L_80801B24
    if (ctx->r1 != ctx->r2) {
        // 0x80801AFC: nop
    
            goto L_80801B24;
    }
    // 0x80801AFC: nop

    // 0x80801B00: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B04: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801B08: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801B0C: bne         $at, $zero, L_80801B24
    if (ctx->r1 != 0) {
        // 0x80801B10: nop
    
            goto L_80801B24;
    }
    // 0x80801B10: nop

    // 0x80801B14: addiu       $a0, $zero, 0x158
    ctx->r4 = ADD32(0, 0X158);
    // 0x80801B18: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801B1C: jal         0x80000000
    // 0x80801B20: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_2;
    // 0x80801B20: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_2:
L_80801B24:
    // 0x80801B24: jal         0x8F000004
    // 0x80801B28: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801B28: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_3:
    // 0x80801B2C: blez        $v0, L_80801C10
    if (SIGNED(ctx->r2) <= 0) {
        // 0x80801B30: nop
    
            goto L_80801C10;
    }
    // 0x80801B30: nop

    // 0x80801B34: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80801B38: jal         0x8F000008
    // 0x80801B3C: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option_clear(rdram, ctx);
        goto after_4;
    // 0x80801B3C: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_4:
    // 0x80801B40: sltiu       $at, $s0, 0x12
    ctx->r1 = ctx->r16 < 0X12 ? 1 : 0;
    // 0x80801B44: beq         $at, $zero, L_80801C10
    if (ctx->r1 == 0) {
        // 0x80801B48: nop
    
            goto L_80801C10;
    }
    // 0x80801B48: nop

    // 0x80801B4C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B50: ori         $v0, $at, 0x762C
    ctx->r2 = ctx->r1 | 0X762C;
    // 0x80801B54: lbu         $v0, 0x0($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X0);
    // 0x80801B58: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80801B5C: lhu         $a0, 0x2DC2($v1)
    ctx->r4 = MEM_HU(ctx->r3, 0X2DC2);
    // 0x80801B60: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801B64: lb          $v1, 0x0($at)
    ctx->r3 = MEM_B(ctx->r1, 0X0);
    // 0x80801B68: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x80801B6C: beq         $a0, $at, L_80801C10
    if (ctx->r4 == ctx->r1) {
        // 0x80801B70: nop
    
            goto L_80801C10;
    }
    // 0x80801B70: nop

    // 0x80801B74: beq         $a0, $zero, L_80801C10
    if (ctx->r4 == 0) {
        // 0x80801B78: nop
    
            goto L_80801C10;
    }
    // 0x80801B78: nop

    // 0x80801B7C: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x80801B80: beq         $a0, $at, L_80801C10
    if (ctx->r4 == ctx->r1) {
        // 0x80801B84: nop
    
            goto L_80801C10;
    }
    // 0x80801B84: nop

    // 0x80801B88: bltz        $v1, L_80801C10
    if (SIGNED(ctx->r3) < 0) {
        // 0x80801B8C: nop
    
            goto L_80801C10;
    }
    // 0x80801B8C: nop

    // 0x80801B90: slti        $at, $v1, 0x8
    ctx->r1 = SIGNED(ctx->r3) < 0X8 ? 1 : 0;
    // 0x80801B94: beq         $at, $zero, L_80801C10
    if (ctx->r1 == 0) {
        // 0x80801B98: nop
    
            goto L_80801C10;
    }
    // 0x80801B98: nop

    // 0x80801B9C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801BA0: ori         $at, $at, 0xB3F2
    ctx->r1 = ctx->r1 | 0XB3F2;
    // 0x80801BA4: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801BA8: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x80801BAC: beq         $at, $v1, L_80801C10
    if (ctx->r1 == ctx->r3) {
        // 0x80801BB0: nop
    
            goto L_80801C10;
    }
    // 0x80801BB0: nop

    // 0x80801BB4: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80801BB8: sltiu       $at, $v0, 0xF
    ctx->r1 = ctx->r2 < 0XF ? 1 : 0;
    // 0x80801BBC: bne         $at, $zero, L_80801C10
    if (ctx->r1 != 0) {
        // 0x80801BC0: nop
    
            goto L_80801C10;
    }
    // 0x80801BC0: nop

    // 0x80801BC4: sltiu       $at, $v0, 0x1C
    ctx->r1 = ctx->r2 < 0X1C ? 1 : 0;
    // 0x80801BC8: beq         $at, $zero, L_80801C10
    if (ctx->r1 == 0) {
        // 0x80801BCC: nop
    
            goto L_80801C10;
    }
    // 0x80801BCC: nop

    // 0x80801BD0: addiu       $at, $zero, 0x11
    ctx->r1 = ADD32(0, 0X11);
    // 0x80801BD4: beq         $v0, $at, L_80801C10
    if (ctx->r2 == ctx->r1) {
        // 0x80801BD8: nop
    
            goto L_80801C10;
    }
    // 0x80801BD8: nop

    // 0x80801BDC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801BE0: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801BE4: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801BE8: bne         $at, $zero, L_80801C10
    if (ctx->r1 != 0) {
        // 0x80801BEC: nop
    
            goto L_80801C10;
    }
    // 0x80801BEC: nop

    // 0x80801BF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801BF4: addiu       $at, $at, 0x57C0
    ctx->r1 = ADD32(ctx->r1, 0X57C0);
    // 0x80801BF8: sll         $v0, $s0, 1
    ctx->r2 = S32(ctx->r16 << 1);
    // 0x80801BFC: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801C00: lhu         $a0, -0x2($at)
    ctx->r4 = MEM_HU(ctx->r1, -0X2);
    // 0x80801C04: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801C08: jal         0x80000000
    // 0x80801C0C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_5;
    // 0x80801C0C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_5:
L_80801C10:
    // 0x80801C10: jal         0x80801250
    // 0x80801C14: nop

    tooie_cheats_tick(rdram, ctx);
        goto after_6;
    // 0x80801C14: nop

    after_6:
    // 0x80801C18: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801C1C: lbu         $v0, 0x7760($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801C20: beq         $v0, $zero, L_80801C58
    if (ctx->r2 == 0) {
        // 0x80801C24: nop
    
            goto L_80801C58;
    }
    // 0x80801C24: nop

    // 0x80801C28: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801C2C: lw          $v1, -0x389C($at)
    ctx->r3 = MEM_W(ctx->r1, -0X389C);
    // 0x80801C30: slti        $at, $v1, 0xF
    ctx->r1 = SIGNED(ctx->r3) < 0XF ? 1 : 0;
    // 0x80801C34: bne         $at, $zero, L_80801C40
    if (ctx->r1 != 0) {
        // 0x80801C38: nop
    
            goto L_80801C40;
    }
    // 0x80801C38: nop

    // 0x80801C3C: addiu       $v1, $zero, 0xF
    ctx->r3 = ADD32(0, 0XF);
L_80801C40:
    // 0x80801C40: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80801C44: slt         $at, $at, $v1
    ctx->r1 = SIGNED(ctx->r1) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x80801C48: bne         $at, $zero, L_80801C70
    if (ctx->r1 != 0) {
        // 0x80801C4C: nop
    
            goto L_80801C70;
    }
    // 0x80801C4C: nop

    // 0x80801C50: j           L_80801C70
    // 0x80801C54: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
        goto L_80801C70;
    // 0x80801C54: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80801C58:
    // 0x80801C58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C5C: lbu         $at, 0x5948($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5948);
    // 0x80801C60: beq         $at, $zero, L_80801C84
    if (ctx->r1 == 0) {
        // 0x80801C64: nop
    
            goto L_80801C84;
    }
    // 0x80801C64: nop

    // 0x80801C68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C6C: lw          $v1, 0x5820($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5820);
L_80801C70:
    // 0x80801C70: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801C74: sw          $v1, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r3;
    // 0x80801C78: sltu        $at, $zero, $v0
    ctx->r1 = 0 < ctx->r2 ? 1 : 0;
    // 0x80801C7C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801C80: sb          $at, 0x5948($v0)
    MEM_B(0X5948, ctx->r2) = ctx->r1;
L_80801C84:
    // 0x80801C84: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80801C88: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80801C8C: jr          $ra
    // 0x80801C90: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80801C90: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8009E5C8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804E54: beq         $a1, $zero, L_80804FF8
    if (ctx->r5 == 0) {
        // 0x80804E58: nop
    
            goto L_80804FF8;
    }
    // 0x80804E58: nop

    // 0x80804E5C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80804E60: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804E64: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80804E68: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80804E6C: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80804E70: lw          $at, 0x120($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X120);
    // 0x80804E74: sw          $a1, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r5;
    // 0x80804E78: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804E7C: jal         0x80000000
    // 0x80804E80: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_0;
    // 0x80804E80: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80804E84: beq         $v0, $zero, L_80804EA8
    if (ctx->r2 == 0) {
        // 0x80804E88: nop
    
            goto L_80804EA8;
    }
    // 0x80804E88: nop

    // 0x80804E8C: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804E90: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804E94: jal         0x80000000
    // 0x80804E98: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_1;
    // 0x80804E98: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80804E9C: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80804EA0: jalr        $t9
    // 0x80804EA4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_2;
    // 0x80804EA4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
L_80804EA8:
    // 0x80804EA8: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804EAC: lw          $v0, 0x4($at)
    ctx->r2 = MEM_W(ctx->r1, 0X4);
    // 0x80804EB0: sw          $v0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r2;
    // 0x80804EB4: lw          $v0, 0x8($at)
    ctx->r2 = MEM_W(ctx->r1, 0X8);
    // 0x80804EB8: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
    // 0x80804EBC: sw          $zero, 0x8($at)
    MEM_W(0X8, ctx->r1) = 0;
    // 0x80804EC0: jal         0x8F000004
    // 0x80804EC4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80804EC4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x80804EC8: bne         $v0, $zero, L_80804F04
    if (ctx->r2 != 0) {
        // 0x80804ECC: nop
    
            goto L_80804F04;
    }
    // 0x80804ECC: nop

    // 0x80804ED0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804ED4: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x80804ED8: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804EDC: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
    // 0x80804EE0: beq         $at, $zero, L_80804F04
    if (ctx->r1 == 0) {
        // 0x80804EE4: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80804F04;
    }
    // 0x80804EE4: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
L_80804EE8:
    // 0x80804EE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EEC: sw          $s1, 0x5954($at)
    MEM_W(0X5954, ctx->r1) = ctx->r17;
    // 0x80804EF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EF4: sw          $v1, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r3;
    // 0x80804EF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EFC: j           L_80804FB0
    // 0x80804F00: sb          $a0, 0x5958($at)
    MEM_B(0X5958, ctx->r1) = ctx->r4;
        goto L_80804FB0;
    // 0x80804F00: sb          $a0, 0x5958($at)
    MEM_B(0X5958, ctx->r1) = ctx->r4;
L_80804F04:
    // 0x80804F04: beq         $v0, $zero, L_80804FB0
    if (ctx->r2 == 0) {
        // 0x80804F08: nop
    
            goto L_80804FB0;
    }
    // 0x80804F08: nop

    // 0x80804F0C: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804F10: lw          $s2, 0x0($at)
    ctx->r18 = MEM_W(ctx->r1, 0X0);
    // 0x80804F14: lw          $s1, 0x4($at)
    ctx->r17 = MEM_W(ctx->r1, 0X4);
    // 0x80804F18: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804F1C: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804F20: jal         0x80000000
    // 0x80804F24: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_4;
    // 0x80804F24: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_4:
    // 0x80804F28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F2C: lw          $a0, 0x5950($at)
    ctx->r4 = MEM_W(ctx->r1, 0X5950);
    // 0x80804F30: bne         $a0, $s0, L_80804F60
    if (ctx->r4 != ctx->r16) {
        // 0x80804F34: nop
    
            goto L_80804F60;
    }
    // 0x80804F34: nop

    // 0x80804F38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F3C: lw          $at, 0x5954($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5954);
    // 0x80804F40: bne         $at, $s2, L_80804F68
    if (ctx->r1 != ctx->r18) {
        // 0x80804F44: nop
    
            goto L_80804F68;
    }
    // 0x80804F44: nop

    // 0x80804F48: beq         $v0, $zero, L_80804F68
    if (ctx->r2 == 0) {
        // 0x80804F4C: nop
    
            goto L_80804F68;
    }
    // 0x80804F4C: nop

    // 0x80804F50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F54: sw          $s1, 0x5954($at)
    MEM_W(0X5954, ctx->r1) = ctx->r17;
    // 0x80804F58: j           L_80804F88
    // 0x80804F5C: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_80804F88;
    // 0x80804F5C: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80804F60:
    // 0x80804F60: j           L_80804F88
    // 0x80804F64: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_80804F88;
    // 0x80804F64: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80804F68:
    // 0x80804F68: beq         $a0, $zero, L_80804F88
    if (ctx->r4 == 0) {
        // 0x80804F6C: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80804F88;
    }
    // 0x80804F6C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804F70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F74: sb          $zero, 0x5958($at)
    MEM_B(0X5958, ctx->r1) = 0;
    // 0x80804F78: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F7C: sw          $zero, 0x5954($at)
    MEM_W(0X5954, ctx->r1) = 0;
    // 0x80804F80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F84: sw          $zero, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = 0;
L_80804F88:
    // 0x80804F88: bne         $v1, $zero, L_80804FB0
    if (ctx->r3 != 0) {
        // 0x80804F8C: nop
    
            goto L_80804FB0;
    }
    // 0x80804F8C: nop

    // 0x80804F90: beq         $v0, $zero, L_80804FB0
    if (ctx->r2 == 0) {
        // 0x80804F94: nop
    
            goto L_80804FB0;
    }
    // 0x80804F94: nop

    // 0x80804F98: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804F9C: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80804FA0: jal         0x80000000
    // 0x80804FA4: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_5;
    // 0x80804FA4: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_5:
    // 0x80804FA8: beq         $v0, $zero, L_80805000
    if (ctx->r2 == 0) {
        // 0x80804FAC: nop
    
            goto L_80805000;
    }
    // 0x80804FAC: nop

L_80804FB0:
    // 0x80804FB0: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804FB4: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804FB8: jal         0x80000000
    // 0x80804FBC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_6;
    // 0x80804FBC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80804FC0: beq         $v0, $zero, L_80804FE4
    if (ctx->r2 == 0) {
        // 0x80804FC4: nop
    
            goto L_80804FE4;
    }
    // 0x80804FC4: nop

    // 0x80804FC8: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804FCC: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804FD0: jal         0x80000000
    // 0x80804FD4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_7;
    // 0x80804FD4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80804FD8: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80804FDC: jalr        $t9
    // 0x80804FE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_8;
    // 0x80804FE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
L_80804FE4:
    // 0x80804FE4: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80804FE8: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80804FEC: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80804FF0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80804FF4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
L_80804FF8:
    // 0x80804FF8: jr          $ra
    // 0x80804FFC: nop

    return;
    // 0x80804FFC: nop

L_80805000:
    // 0x80805000: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80805004: j           L_80804EE8
    // 0x80805008: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
        goto L_80804EE8;
    // 0x80805008: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
;}
RECOMP_FUNC void func_8009819C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080500C: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80805010: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80805014: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805018: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x8080501C: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80805020: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805024: lw          $at, 0xA4($a0)
    ctx->r1 = MEM_W(ctx->r4, 0XA4);
    // 0x80805028: lwc1        $f20, 0x8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X8);
    // 0x8080502C: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80805030: nop

    // 0x80805034: c.eq.s      $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x80805038: nop

    // 0x8080503C: bc1t        L_80805060
    if (c1cs) {
        // 0x80805040: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80805060;
    }
    // 0x80805040: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805044: jal         0x80000000
    // 0x80805048: nop

    func_800D8FF8(rdram, ctx);
        goto after_0;
    // 0x80805048: nop

    after_0:
    // 0x8080504C: sub.s       $f12, $f20, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80805050: jal         0x80000000
    // 0x80805054: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    func_800F0E00(rdram, ctx);
        goto after_1;
    // 0x80805054: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    after_1:
    // 0x80805058: lw          $at, 0xA4($s0)
    ctx->r1 = MEM_W(ctx->r16, 0XA4);
    // 0x8080505C: swc1        $f0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->f0.u32l;
L_80805060:
    // 0x80805060: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805064: addiu       $a1, $zero, 0x6
    ctx->r5 = ADD32(0, 0X6);
    // 0x80805068: jal         0x80000000
    // 0x8080506C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_80098140(rdram, ctx);
        goto after_2;
    // 0x8080506C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80805070: jal         0x8F000004
    // 0x80805074: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80805074: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x80805078: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080507C: bne         $v0, $zero, L_808050D4
    if (ctx->r2 != 0) {
        // 0x80805080: lw          $v1, 0x5950($at)
        ctx->r3 = MEM_W(ctx->r1, 0X5950);
            goto L_808050D4;
    }
    // 0x80805080: lw          $v1, 0x5950($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5950);
    // 0x80805084: beq         $v1, $zero, L_808050D4
    if (ctx->r3 == 0) {
        // 0x80805088: nop
    
            goto L_808050D4;
    }
    // 0x80805088: nop

L_8080508C:
    // 0x8080508C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805090: sw          $zero, 0x5954($at)
    MEM_W(0X5954, ctx->r1) = 0;
    // 0x80805094: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805098: sw          $zero, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = 0;
    // 0x8080509C: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
L_808050A0:
    // 0x808050A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050A4: sb          $s1, 0x5958($at)
    MEM_B(0X5958, ctx->r1) = ctx->r17;
L_808050A8:
    // 0x808050A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050AC: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x808050B0: jal         0x8F000030
    // 0x808050B4: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    tooie_trot_active(rdram, ctx);
        goto after_4;
    // 0x808050B4: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    after_4:
    // 0x808050B8: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808050BC: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x808050C0: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x808050C4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808050C8: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x808050CC: jr          $ra
    // 0x808050D0: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x808050D0: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
L_808050D4:
    // 0x808050D4: beq         $v0, $zero, L_808050A8
    if (ctx->r2 == 0) {
        // 0x808050D8: nop
    
            goto L_808050A8;
    }
    // 0x808050D8: nop

    // 0x808050DC: bne         $v1, $s0, L_808050A8
    if (ctx->r3 != ctx->r16) {
        // 0x808050E0: nop
    
            goto L_808050A8;
    }
    // 0x808050E0: nop

    // 0x808050E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050E8: lw          $at, 0x5954($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5954);
    // 0x808050EC: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x808050F0: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x808050F4: bne         $v0, $at, L_8080514C
    if (ctx->r2 != ctx->r1) {
        // 0x808050F8: nop
    
            goto L_8080514C;
    }
    // 0x808050F8: nop

    // 0x808050FC: addiu       $s2, $zero, 0x2
    ctx->r18 = ADD32(0, 0X2);
    // 0x80805100: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805104: jal         0x80000000
    // 0x80805108: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80091A58(rdram, ctx);
        goto after_5;
    // 0x80805108: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_5:
    // 0x8080510C: bne         $v0, $zero, L_808050A0
    if (ctx->r2 != 0) {
        // 0x80805110: addiu       $s1, $zero, 0x3
        ctx->r17 = ADD32(0, 0X3);
            goto L_808050A0;
    }
    // 0x80805110: addiu       $s1, $zero, 0x3
    ctx->r17 = ADD32(0, 0X3);
    // 0x80805114: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805118: lbu         $v0, 0x5958($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X5958);
    // 0x8080511C: beq         $v0, $s2, L_8080515C
    if (ctx->r2 == ctx->r18) {
        // 0x80805120: nop
    
            goto L_8080515C;
    }
    // 0x80805120: nop

    // 0x80805124: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80805128: bne         $v0, $at, L_808050A8
    if (ctx->r2 != ctx->r1) {
        // 0x8080512C: nop
    
            goto L_808050A8;
    }
    // 0x8080512C: nop

    // 0x80805130: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805134: jal         0x80000000
    // 0x80805138: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_6;
    // 0x80805138: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_6:
    // 0x8080513C: bne         $v0, $zero, L_808050A0
    if (ctx->r2 != 0) {
        // 0x80805140: addiu       $s1, $zero, 0x2
        ctx->r17 = ADD32(0, 0X2);
            goto L_808050A0;
    }
    // 0x80805140: addiu       $s1, $zero, 0x2
    ctx->r17 = ADD32(0, 0X2);
    // 0x80805144: j           L_808050A8
    // 0x80805148: nop

        goto L_808050A8;
    // 0x80805148: nop

L_8080514C:
    // 0x8080514C: bne         $v1, $zero, L_8080508C
    if (ctx->r3 != 0) {
        // 0x80805150: nop
    
            goto L_8080508C;
    }
    // 0x80805150: nop

    // 0x80805154: j           L_808050A8
    // 0x80805158: nop

        goto L_808050A8;
    // 0x80805158: nop

L_8080515C:
    // 0x8080515C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805160: jal         0x80000000
    // 0x80805164: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A58(rdram, ctx);
        goto after_7;
    // 0x80805164: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_7:
    // 0x80805168: bne         $v0, $zero, L_808050A0
    if (ctx->r2 != 0) {
        // 0x8080516C: nop
    
            goto L_808050A0;
    }
    // 0x8080516C: nop

    // 0x80805170: j           L_808050A8
    // 0x80805174: nop

        goto L_808050A8;
    // 0x80805174: nop

;}
RECOMP_FUNC void func_80800710_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805178: lw          $at, 0x164($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X164);
    // 0x8080517C: beq         $at, $zero, L_8080518C
    if (ctx->r1 == 0) {
        // 0x80805180: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_8080518C;
    }
    // 0x80805180: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80805184: jr          $ra
    // 0x80805188: nop

    return;
    // 0x80805188: nop

L_8080518C:
    // 0x8080518C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80805190: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80805194: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805198: jal         0x80000000
    // 0x8080519C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8008E39C(rdram, ctx);
        goto after_0;
    // 0x8080519C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x808051A0: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x808051A4: bne         $at, $zero, L_808051EC
    if (ctx->r1 != 0) {
        // 0x808051A8: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808051EC;
    }
    // 0x808051A8: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808051AC: jal         0x8F000004
    // 0x808051B0: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x808051B0: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_1:
    // 0x808051B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051B8: bne         $v0, $zero, L_808051FC
    if (ctx->r2 != 0) {
        // 0x808051BC: lw          $v1, 0x5950($at)
        ctx->r3 = MEM_W(ctx->r1, 0X5950);
            goto L_808051FC;
    }
    // 0x808051BC: lw          $v1, 0x5950($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5950);
    // 0x808051C0: beq         $v1, $zero, L_808051FC
    if (ctx->r3 == 0) {
        // 0x808051C4: nop
    
            goto L_808051FC;
    }
    // 0x808051C4: nop

L_808051C8:
    // 0x808051C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051CC: sb          $zero, 0x5958($at)
    MEM_B(0X5958, ctx->r1) = 0;
    // 0x808051D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051D4: sw          $zero, 0x5954($at)
    MEM_W(0X5954, ctx->r1) = 0;
    // 0x808051D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051DC: sw          $zero, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = 0;
L_808051E0:
    // 0x808051E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808051E4: jal         0x80000000
    // 0x808051E8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_2;
    // 0x808051E8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_2:
L_808051EC:
    // 0x808051EC: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808051F0: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x808051F4: jr          $ra
    // 0x808051F8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x808051F8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
L_808051FC:
    // 0x808051FC: beq         $v0, $zero, L_808051E0
    if (ctx->r2 == 0) {
        // 0x80805200: nop
    
            goto L_808051E0;
    }
    // 0x80805200: nop

    // 0x80805204: bne         $v1, $s0, L_808051E0
    if (ctx->r3 != ctx->r16) {
        // 0x80805208: nop
    
            goto L_808051E0;
    }
    // 0x80805208: nop

    // 0x8080520C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805210: lw          $at, 0x5954($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5954);
    // 0x80805214: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x80805218: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x8080521C: bne         $v0, $at, L_8080523C
    if (ctx->r2 != ctx->r1) {
        // 0x80805220: nop
    
            goto L_8080523C;
    }
    // 0x80805220: nop

    // 0x80805224: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805228: lbu         $at, 0x5958($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5958);
    // 0x8080522C: addiu       $v0, $zero, 0x3
    ctx->r2 = ADD32(0, 0X3);
    // 0x80805230: xor         $at, $at, $v0
    ctx->r1 = ctx->r1 ^ ctx->r2;
    // 0x80805234: j           L_808051EC
    // 0x80805238: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_808051EC;
    // 0x80805238: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
L_8080523C:
    // 0x8080523C: bne         $v1, $zero, L_808051C8
    if (ctx->r3 != 0) {
        // 0x80805240: nop
    
            goto L_808051C8;
    }
    // 0x80805240: nop

    // 0x80805244: j           L_808051E0
    // 0x80805248: nop

        goto L_808051E0;
    // 0x80805248: nop

;}
RECOMP_FUNC void func_800F86D8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080524C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805250: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805254: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805258: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080525C: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x80805260: lw          $s0, 0x5490($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X5490);
    // 0x80805264: beq         $s0, $zero, L_8080529C
    if (ctx->r16 == 0) {
        // 0x80805268: nop
    
            goto L_8080529C;
    }
    // 0x80805268: nop

    // 0x8080526C: jal         0x80000000
    // 0x80805270: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_0;
    // 0x80805270: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
    // 0x80805274: beq         $s0, $v0, L_80805294
    if (ctx->r16 == ctx->r2) {
        // 0x80805278: nop
    
            goto L_80805294;
    }
    // 0x80805278: nop

    // 0x8080527C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805280: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x80805284: bne         $at, $s0, L_80805294
    if (ctx->r1 != ctx->r16) {
        // 0x80805288: nop
    
            goto L_80805294;
    }
    // 0x80805288: nop

    // 0x8080528C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805290: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_80805294:
    // 0x80805294: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805298: sw          $v0, 0x5490($at)
    MEM_W(0X5490, ctx->r1) = ctx->r2;
L_8080529C:
    // 0x8080529C: addiu       $at, $s1, 0x5490
    ctx->r1 = ADD32(ctx->r17, 0X5490);
    // 0x808052A0: lw          $s0, 0x4($at)
    ctx->r16 = MEM_W(ctx->r1, 0X4);
    // 0x808052A4: beq         $s0, $zero, L_808052E0
    if (ctx->r16 == 0) {
        // 0x808052A8: nop
    
            goto L_808052E0;
    }
    // 0x808052A8: nop

    // 0x808052AC: jal         0x80000000
    // 0x808052B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_1;
    // 0x808052B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x808052B4: beq         $s0, $v0, L_808052D4
    if (ctx->r16 == ctx->r2) {
        // 0x808052B8: nop
    
            goto L_808052D4;
    }
    // 0x808052B8: nop

    // 0x808052BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052C0: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x808052C4: bne         $at, $s0, L_808052D4
    if (ctx->r1 != ctx->r16) {
        // 0x808052C8: nop
    
            goto L_808052D4;
    }
    // 0x808052C8: nop

    // 0x808052CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052D0: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_808052D4:
    // 0x808052D4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808052D8: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808052DC: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
L_808052E0:
    // 0x808052E0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808052E4: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x808052E8: lw          $s0, 0x8($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X8);
    // 0x808052EC: beq         $s0, $zero, L_80805328
    if (ctx->r16 == 0) {
        // 0x808052F0: nop
    
            goto L_80805328;
    }
    // 0x808052F0: nop

    // 0x808052F4: jal         0x80000000
    // 0x808052F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_2;
    // 0x808052F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x808052FC: beq         $s0, $v0, L_8080531C
    if (ctx->r16 == ctx->r2) {
        // 0x80805300: nop
    
            goto L_8080531C;
    }
    // 0x80805300: nop

    // 0x80805304: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805308: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x8080530C: bne         $at, $s0, L_8080531C
    if (ctx->r1 != ctx->r16) {
        // 0x80805310: nop
    
            goto L_8080531C;
    }
    // 0x80805310: nop

    // 0x80805314: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805318: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_8080531C:
    // 0x8080531C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805320: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805324: sw          $v0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r2;
L_80805328:
    // 0x80805328: lw          $s0, 0xC($s1)
    ctx->r16 = MEM_W(ctx->r17, 0XC);
    // 0x8080532C: beq         $s0, $zero, L_80805368
    if (ctx->r16 == 0) {
        // 0x80805330: nop
    
            goto L_80805368;
    }
    // 0x80805330: nop

    // 0x80805334: jal         0x80000000
    // 0x80805338: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_3;
    // 0x80805338: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x8080533C: beq         $s0, $v0, L_8080535C
    if (ctx->r16 == ctx->r2) {
        // 0x80805340: nop
    
            goto L_8080535C;
    }
    // 0x80805340: nop

    // 0x80805344: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805348: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x8080534C: bne         $at, $s0, L_8080535C
    if (ctx->r1 != ctx->r16) {
        // 0x80805350: nop
    
            goto L_8080535C;
    }
    // 0x80805350: nop

    // 0x80805354: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805358: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_8080535C:
    // 0x8080535C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805360: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805364: sw          $v0, 0xC($at)
    MEM_W(0XC, ctx->r1) = ctx->r2;
L_80805368:
    // 0x80805368: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080536C: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805370: lw          $s0, 0x10($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X10);
    // 0x80805374: beq         $s0, $zero, L_808053B0
    if (ctx->r16 == 0) {
        // 0x80805378: nop
    
            goto L_808053B0;
    }
    // 0x80805378: nop

    // 0x8080537C: jal         0x80000000
    // 0x80805380: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_4;
    // 0x80805380: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80805384: beq         $s0, $v0, L_808053A4
    if (ctx->r16 == ctx->r2) {
        // 0x80805388: nop
    
            goto L_808053A4;
    }
    // 0x80805388: nop

    // 0x8080538C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805390: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x80805394: bne         $at, $s0, L_808053A4
    if (ctx->r1 != ctx->r16) {
        // 0x80805398: nop
    
            goto L_808053A4;
    }
    // 0x80805398: nop

    // 0x8080539C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053A0: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_808053A4:
    // 0x808053A4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053A8: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808053AC: sw          $v0, 0x10($at)
    MEM_W(0X10, ctx->r1) = ctx->r2;
L_808053B0:
    // 0x808053B0: lw          $s0, 0x14($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X14);
    // 0x808053B4: beq         $s0, $zero, L_808053F0
    if (ctx->r16 == 0) {
        // 0x808053B8: nop
    
            goto L_808053F0;
    }
    // 0x808053B8: nop

    // 0x808053BC: jal         0x80000000
    // 0x808053C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_5;
    // 0x808053C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x808053C4: beq         $s0, $v0, L_808053E4
    if (ctx->r16 == ctx->r2) {
        // 0x808053C8: nop
    
            goto L_808053E4;
    }
    // 0x808053C8: nop

    // 0x808053CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053D0: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x808053D4: bne         $at, $s0, L_808053E4
    if (ctx->r1 != ctx->r16) {
        // 0x808053D8: nop
    
            goto L_808053E4;
    }
    // 0x808053D8: nop

    // 0x808053DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053E0: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_808053E4:
    // 0x808053E4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053E8: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808053EC: sw          $v0, 0x14($at)
    MEM_W(0X14, ctx->r1) = ctx->r2;
L_808053F0:
    // 0x808053F0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053F4: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x808053F8: lw          $s0, 0x18($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X18);
    // 0x808053FC: beq         $s0, $zero, L_80805438
    if (ctx->r16 == 0) {
        // 0x80805400: nop
    
            goto L_80805438;
    }
    // 0x80805400: nop

    // 0x80805404: jal         0x80000000
    // 0x80805408: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_6;
    // 0x80805408: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x8080540C: beq         $s0, $v0, L_8080542C
    if (ctx->r16 == ctx->r2) {
        // 0x80805410: nop
    
            goto L_8080542C;
    }
    // 0x80805410: nop

    // 0x80805414: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805418: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x8080541C: bne         $at, $s0, L_8080542C
    if (ctx->r1 != ctx->r16) {
        // 0x80805420: nop
    
            goto L_8080542C;
    }
    // 0x80805420: nop

    // 0x80805424: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805428: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_8080542C:
    // 0x8080542C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805430: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805434: sw          $v0, 0x18($at)
    MEM_W(0X18, ctx->r1) = ctx->r2;
L_80805438:
    // 0x80805438: lw          $s0, 0x1C($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X1C);
    // 0x8080543C: beq         $s0, $zero, L_80805478
    if (ctx->r16 == 0) {
        // 0x80805440: nop
    
            goto L_80805478;
    }
    // 0x80805440: nop

    // 0x80805444: jal         0x80000000
    // 0x80805448: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_7;
    // 0x80805448: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x8080544C: beq         $s0, $v0, L_8080546C
    if (ctx->r16 == ctx->r2) {
        // 0x80805450: nop
    
            goto L_8080546C;
    }
    // 0x80805450: nop

    // 0x80805454: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805458: lw          $at, 0x5950($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5950);
    // 0x8080545C: bne         $at, $s0, L_8080546C
    if (ctx->r1 != ctx->r16) {
        // 0x80805460: nop
    
            goto L_8080546C;
    }
    // 0x80805460: nop

    // 0x80805464: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805468: sw          $v0, 0x5950($at)
    MEM_W(0X5950, ctx->r1) = ctx->r2;
L_8080546C:
    // 0x8080546C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805470: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805474: sw          $v0, 0x1C($at)
    MEM_W(0X1C, ctx->r1) = ctx->r2;
L_80805478:
    // 0x80805478: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080547C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805480: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805484: jr          $ra
    // 0x80805488: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805488: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_808000DC_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080548C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805490: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805494: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805498: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080549C: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x808054A0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x808054A4: jal         0x8F000004
    // 0x808054A8: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x808054A8: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x808054AC: bne         $v0, $zero, L_808054D8
    if (ctx->r2 != 0) {
        // 0x808054B0: nop
    
            goto L_808054D8;
    }
    // 0x808054B0: nop

    // 0x808054B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808054B8: addiu       $at, $at, 0x57EC
    ctx->r1 = ADD32(ctx->r1, 0X57EC);
    // 0x808054BC: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x808054C0: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x808054C4: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x808054C8: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x808054CC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808054D0: jal         0x80000000
    // 0x808054D4: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x808054D4: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_808054D8:
    // 0x808054D8: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808054DC: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808054E0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808054E4: jr          $ra
    // 0x808054E8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808054E8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_80800020_bsblongleg(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808054EC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808054F0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808054F4: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808054F8: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808054FC: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805500: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805504: jal         0x8F000004
    // 0x80805508: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80805508: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x8080550C: bne         $v0, $zero, L_80805538
    if (ctx->r2 != 0) {
        // 0x80805510: nop
    
            goto L_80805538;
    }
    // 0x80805510: nop

    // 0x80805514: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805518: addiu       $at, $at, 0x57E4
    ctx->r1 = ADD32(ctx->r1, 0X57E4);
    // 0x8080551C: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805520: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805524: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80805528: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x8080552C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805530: jal         0x80000000
    // 0x80805534: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805534: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_80805538:
    // 0x80805538: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080553C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805540: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805544: jr          $ra
    // 0x80805548: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805548: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void tooie_text_timer_advanced(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801CA0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801CA4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80801CA8: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80801CAC: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80801CB0: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80801CB4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80801CB8: jal         0x8F000004
    // 0x80801CBC: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801CBC: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    after_0:
    // 0x80801CC0: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80801CC4: beq         $v0, $at, L_80801D08
    if (ctx->r2 == ctx->r1) {
        // 0x80801CC8: nop
    
            goto L_80801D08;
    }
    // 0x80801CC8: nop

    // 0x80801CCC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80801CD0: beq         $v0, $at, L_80801CF0
    if (ctx->r2 == ctx->r1) {
        // 0x80801CD4: mtc1        $s1, $f0
        ctx->f0.u32l = ctx->r17;
            goto L_80801CF0;
    }
    // 0x80801CD4: mtc1        $s1, $f0
    ctx->f0.u32l = ctx->r17;
    // 0x80801CD8: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80801CDC: bne         $v0, $at, L_80801D1C
    if (ctx->r2 != ctx->r1) {
        // 0x80801CE0: nop
    
            goto L_80801D1C;
    }
    // 0x80801CE0: nop

    // 0x80801CE4: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801CE8: j           L_80801D18
    // 0x80801CEC: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
        goto L_80801D18;
    // 0x80801CEC: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80801CF0:
    // 0x80801CF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801CF4: lwc1        $f2, 0x55A8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80801CF8: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801CFC: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801D00: j           L_80801D18
    // 0x80801D04: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_80801D18;
    // 0x80801D04: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_80801D08:
    // 0x80801D08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801D0C: lwc1        $f0, 0x55F4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55F4);
    // 0x80801D10: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801D14: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80801D18:
    // 0x80801D18: swc1        $f0, 0x1D4($s0)
    MEM_W(0X1D4, ctx->r16) = ctx->f0.u32l;
L_80801D1C:
    // 0x80801D1C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80801D20: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80801D24: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80801D28: jr          $ra
    // 0x80801D2C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80801D2C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
