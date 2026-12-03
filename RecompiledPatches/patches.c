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
RECOMP_FUNC void flag_get_raw_000008C4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808018C4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x808018C8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x808018CC: sltiu       $at, $a0, 0x20
    ctx->r1 = ctx->r4 < 0X20 ? 1 : 0;
    // 0x808018D0: beq         $at, $zero, L_808018EC
    if (ctx->r1 == 0) {
        // 0x808018D4: nop
    
            goto L_808018EC;
    }
    // 0x808018D4: nop

    // 0x808018D8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808018DC: lw          $at, -0x4670($at)
    ctx->r1 = MEM_W(ctx->r1, -0X4670);
    // 0x808018E0: srlv        $at, $at, $a0
    ctx->r1 = S32(U32(ctx->r1) >> (ctx->r4 & 31));
    // 0x808018E4: j           L_808019C8
    // 0x808018E8: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
        goto L_808019C8;
    // 0x808018E8: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
L_808018EC:
    // 0x808018EC: addiu       $at, $a0, -0x29
    ctx->r1 = ADD32(ctx->r4, -0X29);
    // 0x808018F0: sltiu       $at, $at, 0x57C
    ctx->r1 = ctx->r1 < 0X57C ? 1 : 0;
    // 0x808018F4: beq         $at, $zero, L_80801918
    if (ctx->r1 == 0) {
        // 0x808018F8: nop
    
            goto L_80801918;
    }
    // 0x808018F8: nop

    // 0x808018FC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801900: lw          $at, -0x3890($at)
    ctx->r1 = MEM_W(ctx->r1, -0X3890);
    // 0x80801904: addiu       $a1, $a0, -0x28
    ctx->r5 = ADD32(ctx->r4, -0X28);
    // 0x80801908: jal         0x80000000
    // 0x8080190C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_0;
    // 0x8080190C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_0:
    // 0x80801910: j           L_808019C8
    // 0x80801914: nop

        goto L_808019C8;
    // 0x80801914: nop

L_80801918:
    // 0x80801918: addiu       $at, $a0, -0x641
    ctx->r1 = ADD32(ctx->r4, -0X641);
    // 0x8080191C: sltiu       $at, $at, 0xAC
    ctx->r1 = ctx->r1 < 0XAC ? 1 : 0;
    // 0x80801920: beq         $at, $zero, L_80801948
    if (ctx->r1 == 0) {
        // 0x80801924: nop
    
            goto L_80801948;
    }
    // 0x80801924: nop

    // 0x80801928: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080192C: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x80801930: lw          $at, 0x4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X4);
    // 0x80801934: addiu       $a1, $a0, -0x640
    ctx->r5 = ADD32(ctx->r4, -0X640);
    // 0x80801938: jal         0x80000000
    // 0x8080193C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_1;
    // 0x8080193C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_1:
    // 0x80801940: j           L_808019C8
    // 0x80801944: nop

        goto L_808019C8;
    // 0x80801944: nop

L_80801948:
    // 0x80801948: addiu       $at, $a0, -0x9C5
    ctx->r1 = ADD32(ctx->r4, -0X9C5);
    // 0x8080194C: sltiu       $at, $at, 0xFF
    ctx->r1 = ctx->r1 < 0XFF ? 1 : 0;
    // 0x80801950: beq         $at, $zero, L_80801978
    if (ctx->r1 == 0) {
        // 0x80801954: nop
    
            goto L_80801978;
    }
    // 0x80801954: nop

    // 0x80801958: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080195C: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x80801960: lw          $at, 0x8($at)
    ctx->r1 = MEM_W(ctx->r1, 0X8);
    // 0x80801964: addiu       $a1, $a0, -0x9C4
    ctx->r5 = ADD32(ctx->r4, -0X9C4);
    // 0x80801968: jal         0x80000000
    // 0x8080196C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_2;
    // 0x8080196C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_2:
    // 0x80801970: j           L_808019C8
    // 0x80801974: nop

        goto L_808019C8;
    // 0x80801974: nop

L_80801978:
    // 0x80801978: addiu       $at, $a0, -0xBB9
    ctx->r1 = ADD32(ctx->r4, -0XBB9);
    // 0x8080197C: sltiu       $at, $at, 0x5D
    ctx->r1 = ctx->r1 < 0X5D ? 1 : 0;
    // 0x80801980: beq         $at, $zero, L_808019A4
    if (ctx->r1 == 0) {
        // 0x80801984: nop
    
            goto L_808019A4;
    }
    // 0x80801984: nop

    // 0x80801988: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080198C: addiu       $at, $at, -0x3880
    ctx->r1 = ADD32(ctx->r1, -0X3880);
    // 0x80801990: addiu       $a1, $a0, -0xBB8
    ctx->r5 = ADD32(ctx->r4, -0XBB8);
    // 0x80801994: jal         0x80000000
    // 0x80801998: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_3;
    // 0x80801998: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_3:
    // 0x8080199C: j           L_808019C8
    // 0x808019A0: nop

        goto L_808019C8;
    // 0x808019A0: nop

L_808019A4:
    // 0x808019A4: addiu       $at, $a0, -0xD49
    ctx->r1 = ADD32(ctx->r4, -0XD49);
    // 0x808019A8: sltiu       $at, $at, 0x2C
    ctx->r1 = ctx->r1 < 0X2C ? 1 : 0;
    // 0x808019AC: beq         $at, $zero, L_808019C8
    if (ctx->r1 == 0) {
        // 0x808019B0: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808019C8;
    }
    // 0x808019B0: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808019B4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808019B8: addiu       $at, $at, -0x3874
    ctx->r1 = ADD32(ctx->r1, -0X3874);
    // 0x808019BC: addiu       $a1, $a0, -0xD48
    ctx->r5 = ADD32(ctx->r4, -0XD48);
    // 0x808019C0: jal         0x80000000
    // 0x808019C4: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_4;
    // 0x808019C4: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_4:
L_808019C8:
    // 0x808019C8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x808019CC: jr          $ra
    // 0x808019D0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x808019D0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_808000B4_baeggaim(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801CE0: addiu       $sp, $sp, -0x80
    ctx->r29 = ADD32(ctx->r29, -0X80);
    // 0x80801CE4: sdc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X78, ctx->r29);
    // 0x80801CE8: sdc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X70, ctx->r29);
    // 0x80801CEC: sdc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X68, ctx->r29);
    // 0x80801CF0: sdc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X60, ctx->r29);
    // 0x80801CF4: sdc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X58, ctx->r29);
    // 0x80801CF8: sdc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X50, ctx->r29);
    // 0x80801CFC: sw          $ra, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r31;
    // 0x80801D00: sw          $s5, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->r21;
    // 0x80801D04: sw          $s4, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r20;
    // 0x80801D08: sw          $s3, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r19;
    // 0x80801D0C: sw          $s2, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r18;
    // 0x80801D10: sw          $s1, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r17;
    // 0x80801D14: sw          $s0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r16;
    // 0x80801D18: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80801D1C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80801D20: lw          $at, 0x68($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X68);
    // 0x80801D24: lbu         $s5, 0x9($at)
    ctx->r21 = MEM_BU(ctx->r1, 0X9);
    // 0x80801D28: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x80801D2C: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x80801D30: addiu       $s2, $a1, 0x4
    ctx->r18 = ADD32(ctx->r5, 0X4);
    // 0x80801D34: jal         0x80000000
    // 0x80801D38: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    _baeggcursor_entrypoint_3(rdram, ctx);
        goto after_0;
    // 0x80801D38: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_0:
    // 0x80801D3C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801D40: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801D44: bne         $at, $zero, L_80801E0C
    if (ctx->r1 != 0) {
        // 0x80801D48: nop
    
            goto L_80801E0C;
    }
    // 0x80801D48: nop

    // 0x80801D4C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801D50: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80801D54: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80801D58: beq         $at, $zero, L_80801E0C
    if (ctx->r1 == 0) {
        // 0x80801D5C: nop
    
            goto L_80801E0C;
    }
    // 0x80801D5C: nop

    // 0x80801D60: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80801D64: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80801D68: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80801D6C: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801D70: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80801D74: bne         $at, $s0, L_80801E0C
    if (ctx->r1 != ctx->r16) {
        // 0x80801D78: nop
    
            goto L_80801E0C;
    }
    // 0x80801D78: nop

    // 0x80801D7C: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80801D80: jal         0x8F000028
    // 0x80801D84: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_gyro(rdram, ctx);
        goto after_1;
    // 0x80801D84: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_1:
    // 0x80801D88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801D8C: jal         0x80000000
    // 0x80801D90: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    func_80095738(rdram, ctx);
        goto after_2;
    // 0x80801D90: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    after_2:
    // 0x80801D94: beq         $v0, $zero, L_80801EC4
    if (ctx->r2 == 0) {
        // 0x80801D98: or          $s3, $v0, $zero
        ctx->r19 = ctx->r2 | 0;
            goto L_80801EC4;
    }
    // 0x80801D98: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
L_80801D9C:
    // 0x80801D9C: jal         0x8F000004
    // 0x80801DA0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801DA0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_3:
    // 0x80801DA4: or          $s4, $v0, $zero
    ctx->r20 = ctx->r2 | 0;
    // 0x80801DA8: jal         0x80000000
    // 0x80801DAC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_4;
    // 0x80801DAC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80801DB0: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80801DB4: jal         0x80000000
    // 0x80801DB8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_5;
    // 0x80801DB8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80801DBC: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80801DC0: addiu       $a0, $sp, 0x28
    ctx->r4 = ADD32(ctx->r29, 0X28);
    // 0x80801DC4: jal         0x80801050
    // 0x80801DC8: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    tooie_aim_stick(rdram, ctx);
        goto after_6;
    // 0x80801DC8: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_6:
    // 0x80801DCC: beq         $v0, $zero, L_80801EE4
    if (ctx->r2 == 0) {
        // 0x80801DD0: nop
    
            goto L_80801EE4;
    }
    // 0x80801DD0: nop

    // 0x80801DD4: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80801DD8: lwc1        $f28, 0x28($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80801DDC: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80801DE0: nop

    // 0x80801DE4: bc1f        L_80801DF0
    if (!c1cs) {
        // 0x80801DE8: nop
    
            goto L_80801DF0;
    }
    // 0x80801DE8: nop

    // 0x80801DEC: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_80801DF0:
    // 0x80801DF0: lwc1        $f24, 0x24($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80801DF4: c.eq.s      $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x80801DF8: nop

    // 0x80801DFC: bc1f        L_80801EEC
    if (!c1cs) {
        // 0x80801E00: nop
    
            goto L_80801EEC;
    }
    // 0x80801E00: nop

    // 0x80801E04: j           L_80801EEC
    // 0x80801E08: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
        goto L_80801EEC;
    // 0x80801E08: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_80801E0C:
    // 0x80801E0C: jal         0x80000000
    // 0x80801E10: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_7;
    // 0x80801E10: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80801E14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E18: lwc1        $f2, 0x58B0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58B0);
    // 0x80801E1C: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801E20: add.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80801E24: jal         0x80000000
    // 0x80801E28: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x80801E28: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80801E2C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E30: lwc1        $f2, 0x5950($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5950);
    // 0x80801E34: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801E38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E3C: lwc1        $f4, 0x5908($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5908);
    // 0x80801E40: add.s       $f22, $f0, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f22.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80801E44: add.s       $f14, $f20, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = ctx->f20.fl + ctx->f4.fl;
    // 0x80801E48: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x80801E4C: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x80801E50: jal         0x80000000
    // 0x80801E54: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_9;
    // 0x80801E54: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_9:
    // 0x80801E58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E5C: lwc1        $f2, 0x5924($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5924);
    // 0x80801E60: add.s       $f14, $f22, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f22.fl + ctx->f2.fl;
    // 0x80801E64: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x80801E68: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x80801E6C: jal         0x80000000
    // 0x80801E70: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_10;
    // 0x80801E70: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_10:
    // 0x80801E74: swc1        $f0, 0x4($s1)
    MEM_W(0X4, ctx->r17) = ctx->f0.u32l;
    // 0x80801E78: mfc1        $a2, $f0
    ctx->r6 = (int32_t)ctx->f0.u32l;
    // 0x80801E7C: lw          $a1, 0x0($s1)
    ctx->r5 = MEM_W(ctx->r17, 0X0);
    // 0x80801E80: jal         0x80000000
    // 0x80801E84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_11;
    // 0x80801E84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
L_80801E88:
    // 0x80801E88: lw          $s0, 0x34($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X34);
    // 0x80801E8C: lw          $s1, 0x38($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X38);
    // 0x80801E90: lw          $s2, 0x3C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X3C);
    // 0x80801E94: lw          $s3, 0x40($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X40);
    // 0x80801E98: lw          $s4, 0x44($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X44);
    // 0x80801E9C: lw          $s5, 0x48($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X48);
    // 0x80801EA0: lw          $ra, 0x4C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X4C);
    // 0x80801EA4: ldc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X50);
    // 0x80801EA8: ldc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X58);
    // 0x80801EAC: ldc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X60);
    // 0x80801EB0: ldc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X68);
    // 0x80801EB4: ldc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X70);
    // 0x80801EB8: ldc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X78);
    // 0x80801EBC: jr          $ra
    // 0x80801EC0: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
    return;
    // 0x80801EC0: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
L_80801EC4:
    // 0x80801EC4: jal         0x80000000
    // 0x80801EC8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_1(rdram, ctx);
        goto after_12;
    // 0x80801EC8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x80801ECC: beq         $v0, $zero, L_80801D9C
    if (ctx->r2 == 0) {
        // 0x80801ED0: nop
    
            goto L_80801D9C;
    }
    // 0x80801ED0: nop

    // 0x80801ED4: mtc1        $zero, $f28
    ctx->f28.u32l = 0;
    // 0x80801ED8: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x80801EDC: j           L_80801F18
    // 0x80801EE0: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
        goto L_80801F18;
    // 0x80801EE0: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
L_80801EE4:
    // 0x80801EE4: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
    // 0x80801EE8: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_80801EEC:
    // 0x80801EEC: andi        $at, $s4, 0x2
    ctx->r1 = ctx->r20 & 0X2;
    // 0x80801EF0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80801EF4: bne         $at, $zero, L_80801F00
    if (ctx->r1 != 0) {
        // 0x80801EF8: nop
    
            goto L_80801F00;
    }
    // 0x80801EF8: nop

    // 0x80801EFC: neg.s       $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = -ctx->f24.fl;
L_80801F00:
    // 0x80801F00: andi        $at, $s4, 0x1
    ctx->r1 = ctx->r20 & 0X1;
    // 0x80801F04: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80801F08: bne         $at, $zero, L_80801F14
    if (ctx->r1 != 0) {
        // 0x80801F0C: nop
    
            goto L_80801F14;
    }
    // 0x80801F0C: nop

    // 0x80801F10: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80801F14:
    // 0x80801F14: sltiu       $s4, $s3, 0x1
    ctx->r20 = ctx->r19 < 0X1 ? 1 : 0;
L_80801F18:
    // 0x80801F18: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80801F1C: beq         $s5, $at, L_80801F40
    if (ctx->r21 == ctx->r1) {
        // 0x80801F20: nop
    
            goto L_80801F40;
    }
    // 0x80801F20: nop

    // 0x80801F24: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x80801F28: beq         $s5, $at, L_80801F40
    if (ctx->r21 == ctx->r1) {
        // 0x80801F2C: nop
    
            goto L_80801F40;
    }
    // 0x80801F2C: nop

    // 0x80801F30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F34: sw          $zero, 0x5B80($at)
    MEM_W(0X5B80, ctx->r1) = 0;
    // 0x80801F38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F3C: sw          $zero, 0x5B84($at)
    MEM_W(0X5B84, ctx->r1) = 0;
L_80801F40:
    // 0x80801F40: jal         0x80000000
    // 0x80801F44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_13;
    // 0x80801F44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_13:
    // 0x80801F48: jal         0x80000000
    // 0x80801F4C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800A8984(rdram, ctx);
        goto after_14;
    // 0x80801F4C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_14:
    // 0x80801F50: beq         $v0, $zero, L_80801F64
    if (ctx->r2 == 0) {
        // 0x80801F54: nop
    
            goto L_80801F64;
    }
    // 0x80801F54: nop

    // 0x80801F58: lwc1        $f0, 0xF4($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0XF4);
    // 0x80801F5C: j           L_80801F68
    // 0x80801F60: nop

        goto L_80801F68;
    // 0x80801F60: nop

L_80801F64:
    // 0x80801F64: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_80801F68:
    // 0x80801F68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F6C: lwc1        $f4, 0x58B8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58B8);
    // 0x80801F70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F74: lwc1        $f2, 0x58F0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58F0);
    // 0x80801F78: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80801F7C: nop

    // 0x80801F80: bc1t        L_80801F90
    if (c1cs) {
        // 0x80801F84: nop
    
            goto L_80801F90;
    }
    // 0x80801F84: nop

    // 0x80801F88: j           L_80801FA8
    // 0x80801F8C: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
        goto L_80801FA8;
    // 0x80801F8C: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80801F90:
    // 0x80801F90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F94: lwc1        $f4, 0x58B0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58B0);
    // 0x80801F98: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80801F9C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FA0: lwc1        $f6, 0x5974($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5974);
    // 0x80801FA4: mul.s       $f26, $f4, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
L_80801FA8:
    // 0x80801FA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FAC: lwc1        $f4, 0x5954($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5954);
    // 0x80801FB0: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80801FB4: nop

    // 0x80801FB8: bc1f        L_80801FC4
    if (!c1cs) {
        // 0x80801FBC: nop
    
            goto L_80801FC4;
    }
    // 0x80801FBC: nop

    // 0x80801FC0: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80801FC4:
    // 0x80801FC4: jal         0x80000000
    // 0x80801FC8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_15;
    // 0x80801FC8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80801FCC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FD0: lwc1        $f2, 0x5918($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5918);
    // 0x80801FD4: jal         0x80000000
    // 0x80801FD8: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    func_800D8FF8(rdram, ctx);
        goto after_16;
    // 0x80801FD8: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    after_16:
    // 0x80801FDC: mul.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f20.fl, ctx->f0.fl);
    // 0x80801FE0: beq         $s4, $zero, L_80802138
    if (ctx->r20 == 0) {
        // 0x80801FE4: mul.s       $f22, $f0, $f26
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
            goto L_80802138;
    }
    // 0x80801FE4: mul.s       $f22, $f0, $f26
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
    // 0x80801FE8: lwc1        $f2, 0x1C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80801FEC: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
    // 0x80801FF0: nop

    // 0x80801FF4: c.ueq.s     $f28, $f30
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f28.fl == ctx->f30.fl;
    // 0x80801FF8: nop

    // 0x80801FFC: bc1f        L_8080203C
    if (!c1cs) {
        // 0x80802000: lwc1        $f20, 0x20($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
            goto L_8080203C;
    }
    // 0x80802000: lwc1        $f20, 0x20($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80802004: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802008: nop

    // 0x8080200C: c.ueq.s     $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x80802010: nop

    // 0x80802014: bc1f        L_8080203C
    if (!c1cs) {
        // 0x80802018: nop
    
            goto L_8080203C;
    }
    // 0x80802018: nop

    // 0x8080201C: c.ueq.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x80802020: nop

    // 0x80802024: bc1f        L_8080203C
    if (!c1cs) {
        // 0x80802028: nop
    
            goto L_8080203C;
    }
    // 0x80802028: nop

    // 0x8080202C: c.eq.s      $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x80802030: nop

    // 0x80802034: bc1t        L_808020DC
    if (c1cs) {
        // 0x80802038: nop
    
            goto L_808020DC;
    }
    // 0x80802038: nop

L_8080203C:
    // 0x8080203C: swc1        $f2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f2.u32l;
    // 0x80802040: swc1        $f22, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f22.u32l;
    // 0x80802044: jal         0x80000000
    // 0x80802048: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_17;
    // 0x80802048: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
    // 0x8080204C: jal         0x80000000
    // 0x80802050: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_18;
    // 0x80802050: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    after_18:
    // 0x80802054: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802058: jal         0x80000000
    // 0x8080205C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_19;
    // 0x8080205C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_19:
    // 0x80802060: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
    // 0x80802064: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x80802068: jal         0x80000000
    // 0x8080206C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_20;
    // 0x8080206C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_20:
    // 0x80802070: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802074: lwc1        $f0, 0x5918($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5918);
    // 0x80802078: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x8080207C: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80802080: mul.s       $f22, $f0, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80802084: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x80802088: lwc1        $f2, 0x2C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080208C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802090: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80802094: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x80802098: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080209C: jal         0x80000000
    // 0x808020A0: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_21;
    // 0x808020A0: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_21:
    // 0x808020A4: bne         $v0, $zero, L_808020C8
    if (ctx->r2 != 0) {
        // 0x808020A8: nop
    
            goto L_808020C8;
    }
    // 0x808020A8: nop

    // 0x808020AC: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x808020B0: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x808020B4: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x808020B8: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x808020BC: jal         0x80000000
    // 0x808020C0: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_22;
    // 0x808020C0: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    after_22:
    // 0x808020C4: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_808020C8:
    // 0x808020C8: sw          $zero, 0x30($sp)
    MEM_W(0X30, ctx->r29) = 0;
    // 0x808020CC: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x808020D0: jal         0x80000000
    // 0x808020D4: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_23;
    // 0x808020D4: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    after_23:
    // 0x808020D8: lwc1        $f22, 0x18($sp)
    ctx->f22.u32l = MEM_W(ctx->r29, 0X18);
L_808020DC:
    // 0x808020DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020E0: sw          $zero, 0x5B80($at)
    MEM_W(0X5B80, ctx->r1) = 0;
    // 0x808020E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808020E8: jal         0x80000000
    // 0x808020EC: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_24;
    // 0x808020EC: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_24:
    // 0x808020F0: beq         $v0, $zero, L_8080212C
    if (ctx->r2 == 0) {
        // 0x808020F4: nop
    
            goto L_8080212C;
    }
    // 0x808020F4: nop

    // 0x808020F8: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808020FC: beq         $s5, $at, L_80802110
    if (ctx->r21 == ctx->r1) {
        // 0x80802100: nop
    
            goto L_80802110;
    }
    // 0x80802100: nop

    // 0x80802104: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802108: bne         $s5, $at, L_8080217C
    if (ctx->r21 != ctx->r1) {
        // 0x8080210C: nop
    
            goto L_8080217C;
    }
    // 0x8080210C: nop

L_80802110:
    // 0x80802110: lwc1        $f0, 0x1C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80802114: mul.s       $f0, $f26, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f26.fl, ctx->f0.fl);
    // 0x80802118: mul.s       $f2, $f24, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x8080211C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802120: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802124: lwc1        $f2, 0x5B84($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5B84);
    // 0x80802128: add.s       $f30, $f2, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f2.fl + ctx->f0.fl;
L_8080212C:
    // 0x8080212C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802130: j           L_8080217C
    // 0x80802134: swc1        $f30, 0x5B84($at)
    MEM_W(0X5B84, ctx->r1) = ctx->f30.u32l;
        goto L_8080217C;
    // 0x80802134: swc1        $f30, 0x5B84($at)
    MEM_W(0X5B84, ctx->r1) = ctx->f30.u32l;
L_80802138:
    // 0x80802138: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x8080213C: beq         $s5, $at, L_80802150
    if (ctx->r21 == ctx->r1) {
        // 0x80802140: nop
    
            goto L_80802150;
    }
    // 0x80802140: nop

    // 0x80802144: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802148: bne         $s5, $at, L_8080217C
    if (ctx->r21 != ctx->r1) {
        // 0x8080214C: nop
    
            goto L_8080217C;
    }
    // 0x8080214C: nop

L_80802150:
    // 0x80802150: beq         $s3, $zero, L_80802188
    if (ctx->r19 == 0) {
        // 0x80802154: nop
    
            goto L_80802188;
    }
    // 0x80802154: nop

    // 0x80802158: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x8080215C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802160: lwc1        $f2, 0x5B84($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5B84);
    // 0x80802164: add.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802168: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x8080216C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802170: lwc1        $f4, 0x5B80($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5B80);
    // 0x80802174: j           L_80802238
    // 0x80802178: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
        goto L_80802238;
    // 0x80802178: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_8080217C:
    // 0x8080217C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802180: j           L_80802260
    // 0x80802184: lwc1        $f0, 0x5B80($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5B80);
        goto L_80802260;
    // 0x80802184: lwc1        $f0, 0x5B80($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5B80);
L_80802188:
    // 0x80802188: jal         0x80000000
    // 0x8080218C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_25;
    // 0x8080218C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_25:
    // 0x80802190: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80802194: nop

    // 0x80802198: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x8080219C: nop

    // 0x808021A0: bc1f        L_808021AC
    if (!c1cs) {
        // 0x808021A4: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_808021AC;
    }
    // 0x808021A4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808021A8: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
L_808021AC:
    // 0x808021AC: jal         0x80000000
    // 0x808021B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_26;
    // 0x808021B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_26:
    // 0x808021B4: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x808021B8: nop

    // 0x808021BC: bc1f        L_808021C8
    if (!c1cs) {
        // 0x808021C0: nop
    
            goto L_808021C8;
    }
    // 0x808021C0: nop

    // 0x808021C4: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_808021C8:
    // 0x808021C8: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x808021CC: nop

    // 0x808021D0: bc1f        L_808021DC
    if (!c1cs) {
        // 0x808021D4: nop
    
            goto L_808021DC;
    }
    // 0x808021D4: nop

    // 0x808021D8: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_808021DC:
    // 0x808021DC: jal         0x80000000
    // 0x808021E0: nop

    func_800D8FF8(rdram, ctx);
        goto after_27;
    // 0x808021E0: nop

    after_27:
    // 0x808021E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021E8: lwc1        $f2, 0x597C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x808021EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021F0: lwc1        $f4, 0x594C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X594C);
    // 0x808021F4: mul.s       $f4, $f20, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f20.fl, ctx->f4.fl);
    // 0x808021F8: mul.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f4.fl, ctx->f0.fl);
    // 0x808021FC: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802200: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80802204: nop

    // 0x80802208: bc1f        L_80802214
    if (!c1cs) {
        // 0x8080220C: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80802214;
    }
    // 0x8080220C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802210: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_80802214:
    // 0x80802214: lwc1        $f4, 0x5B84($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X5B84);
    // 0x80802218: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x8080221C: nop

    // 0x80802220: bc1t        L_8080222C
    if (c1cs) {
        // 0x80802224: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_8080222C;
    }
    // 0x80802224: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802228: mov.s       $f22, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    ctx->f22.fl = ctx->f2.fl;
L_8080222C:
    // 0x8080222C: mul.s       $f2, $f4, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f22.fl);
    // 0x80802230: lwc1        $f0, 0x5B80($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5B80);
    // 0x80802234: mul.s       $f0, $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
L_80802238:
    // 0x80802238: lwc1        $f4, 0x20($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X20);
    // 0x8080223C: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x80802240: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80802244: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802248: swc1        $f0, 0x5B80($at)
    MEM_W(0X5B80, ctx->r1) = ctx->f0.u32l;
    // 0x8080224C: lwc1        $f4, 0x1C($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80802250: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x80802254: sub.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f2.fl - ctx->f4.fl;
    // 0x80802258: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080225C: swc1        $f2, 0x5B84($at)
    MEM_W(0X5B84, ctx->r1) = ctx->f2.u32l;
L_80802260:
    // 0x80802260: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802264: lwc1        $f2, 0x5930($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5930);
    // 0x80802268: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080226C: nop

    // 0x80802270: bc1t        L_80802290
    if (c1cs) {
        // 0x80802274: nop
    
            goto L_80802290;
    }
    // 0x80802274: nop

    // 0x80802278: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080227C: lwc1        $f2, 0x58B0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58B0);
    // 0x80802280: c.ole.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80802284: nop

    // 0x80802288: bc1t        L_8080229C
    if (c1cs) {
        // 0x8080228C: nop
    
            goto L_8080229C;
    }
    // 0x8080228C: nop

L_80802290:
    // 0x80802290: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802294: swc1        $f2, 0x5B80($at)
    MEM_W(0X5B80, ctx->r1) = ctx->f2.u32l;
    // 0x80802298: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080229C:
    // 0x8080229C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022A0: lwc1        $f4, 0x5938($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5938);
    // 0x808022A4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808022A8: lwc1        $f2, 0x5B84($v0)
    ctx->f2.u32l = MEM_W(ctx->r2, 0X5B84);
    // 0x808022AC: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x808022B0: nop

    // 0x808022B4: bc1t        L_808022D4
    if (c1cs) {
        // 0x808022B8: nop
    
            goto L_808022D4;
    }
    // 0x808022B8: nop

    // 0x808022BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022C0: lwc1        $f4, 0x5950($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5950);
    // 0x808022C4: c.ole.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl <= ctx->f4.fl;
    // 0x808022C8: nop

    // 0x808022CC: bc1t        L_808022DC
    if (c1cs) {
        // 0x808022D0: nop
    
            goto L_808022DC;
    }
    // 0x808022D0: nop

L_808022D4:
    // 0x808022D4: swc1        $f4, 0x5B84($v0)
    MEM_W(0X5B84, ctx->r2) = ctx->f4.u32l;
    // 0x808022D8: mov.s       $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.fl = ctx->f4.fl;
L_808022DC:
    // 0x808022DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022E0: lwc1        $f4, 0x58B0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58B0);
    // 0x808022E4: add.s       $f20, $f2, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x808022E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022EC: lwc1        $f2, 0x5928($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5928);
    // 0x808022F0: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808022F4: beq         $s5, $at, L_80802308
    if (ctx->r21 == ctx->r1) {
        // 0x808022F8: add.s       $f14, $f0, $f2
        CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
            goto L_80802308;
    }
    // 0x808022F8: add.s       $f14, $f0, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808022FC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802300: bne         $s5, $at, L_80802310
    if (ctx->r21 != ctx->r1) {
        // 0x80802304: nop
    
            goto L_80802310;
    }
    // 0x80802304: nop

L_80802308:
    // 0x80802308: j           L_8080233C
    // 0x8080230C: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
        goto L_8080233C;
    // 0x8080230C: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
L_80802310:
    // 0x80802310: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x80802314: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x80802318: jal         0x80000000
    // 0x8080231C: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_28;
    // 0x8080231C: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_28:
    // 0x80802320: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x80802324: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x80802328: mov.s       $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    ctx->f14.fl = ctx->f20.fl;
    // 0x8080232C: jal         0x80000000
    // 0x80802330: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_29;
    // 0x80802330: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_29:
    // 0x80802334: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802338: lwc1        $f14, 0x0($s1)
    ctx->f14.u32l = MEM_W(ctx->r17, 0X0);
L_8080233C:
    // 0x8080233C: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80802340: mfc1        $a1, $f14
    ctx->r5 = (int32_t)ctx->f14.u32l;
    // 0x80802344: nop

    // 0x80802348: mfc1        $a2, $f20
    ctx->r6 = (int32_t)ctx->f20.u32l;
    // 0x8080234C: nop

    // 0x80802350: jal         0x80000000
    // 0x80802354: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_30;
    // 0x80802354: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_30:
    // 0x80802358: j           L_80801E88
    // 0x8080235C: nop

        goto L_80801E88;
    // 0x8080235C: nop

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
    // 0x80801094: sb          $v0, 0x5B90($at)
    MEM_B(0X5B90, ctx->r1) = ctx->r2;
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
    // 0x80802360: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x80802364: sdc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X58, ctx->r29);
    // 0x80802368: sdc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X50, ctx->r29);
    // 0x8080236C: sdc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X48, ctx->r29);
    // 0x80802370: sdc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X40, ctx->r29);
    // 0x80802374: sdc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X38, ctx->r29);
    // 0x80802378: sdc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X30, ctx->r29);
    // 0x8080237C: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x80802380: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x80802384: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x80802388: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x8080238C: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x80802390: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80802394: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80802398: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8080239C: lw          $s3, 0x188($a0)
    ctx->r19 = MEM_W(ctx->r4, 0X188);
    // 0x808023A0: addiu       $a3, $s3, 0x11C
    ctx->r7 = ADD32(ctx->r19, 0X11C);
    // 0x808023A4: addiu       $a1, $zero, 0xA
    ctx->r5 = ADD32(0, 0XA);
    // 0x808023A8: jal         0x80000000
    // 0x808023AC: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_0;
    // 0x808023AC: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    after_0:
    // 0x808023B0: addiu       $a3, $s3, 0x124
    ctx->r7 = ADD32(ctx->r19, 0X124);
    // 0x808023B4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808023B8: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    // 0x808023BC: jal         0x80000000
    // 0x808023C0: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_1;
    // 0x808023C0: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    after_1:
    // 0x808023C4: addiu       $s2, $zero, 0x0
    ctx->r18 = ADD32(0, 0X0);
    // 0x808023C8: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x808023CC: beq         $s1, $at, L_8080249C
    if (ctx->r17 == ctx->r1) {
        // 0x808023D0: mtc1        $zero, $f22
        ctx->f22.u32l = 0;
            goto L_8080249C;
    }
    // 0x808023D0: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x808023D4: lw          $s4, 0x118($s3)
    ctx->r20 = MEM_W(ctx->r19, 0X118);
    // 0x808023D8: lwc1        $f30, 0x124($s3)
    ctx->f30.u32l = MEM_W(ctx->r19, 0X124);
    // 0x808023DC: lwc1        $f28, 0x11C($s3)
    ctx->f28.u32l = MEM_W(ctx->r19, 0X11C);
    // 0x808023E0: beq         $s1, $zero, L_80802420
    if (ctx->r17 == 0) {
        // 0x808023E4: nop
    
            goto L_80802420;
    }
    // 0x808023E4: nop

    // 0x808023E8: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x808023EC: bne         $s1, $at, L_808026F4
    if (ctx->r17 != ctx->r1) {
        // 0x808023F0: nop
    
            goto L_808026F4;
    }
    // 0x808023F0: nop

    // 0x808023F4: sltiu       $at, $s4, 0x1
    ctx->r1 = ctx->r20 < 0X1 ? 1 : 0;
    // 0x808023F8: bne         $at, $zero, L_80802404
    if (ctx->r1 != 0) {
        // 0x808023FC: nop
    
            goto L_80802404;
    }
    // 0x808023FC: nop

    // 0x80802400: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
L_80802404:
    // 0x80802404: jal         0x80000000
    // 0x80802408: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_2;
    // 0x80802408: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x8080240C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802410: jal         0x80000000
    // 0x80802414: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_3;
    // 0x80802414: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80802418: j           L_808025E0
    // 0x8080241C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
        goto L_808025E0;
    // 0x8080241C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_80802420:
    // 0x80802420: jal         0x80000000
    // 0x80802424: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A3274(rdram, ctx);
        goto after_4;
    // 0x80802424: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80802428: addiu       $at, $zero, 0x9
    ctx->r1 = ADD32(0, 0X9);
    // 0x8080242C: xor         $at, $v0, $at
    ctx->r1 = ctx->r2 ^ ctx->r1;
    // 0x80802430: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802434: lui         $v0, 0x8012
    ctx->r2 = S32(0X8012 << 16);
    // 0x80802438: lbu         $v0, 0x7760($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X7760);
    // 0x8080243C: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x80802440: and         $s2, $at, $v0
    ctx->r18 = ctx->r1 & ctx->r2;
    // 0x80802444: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802448: bne         $s2, $at, L_808024B0
    if (ctx->r18 != ctx->r1) {
        // 0x8080244C: nop
    
            goto L_808024B0;
    }
    // 0x8080244C: nop

    // 0x80802450: bne         $s4, $zero, L_808024B0
    if (ctx->r20 != 0) {
        // 0x80802454: nop
    
            goto L_808024B0;
    }
    // 0x80802454: nop

    // 0x80802458: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x8080245C: jal         0x80801050
    // 0x80802460: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_aim_stick(rdram, ctx);
        goto after_5;
    // 0x80802460: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_5:
    // 0x80802464: jal         0x8F000004
    // 0x80802468: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    tooie_option(rdram, ctx);
        goto after_6;
    // 0x80802468: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    after_6:
    // 0x8080246C: beq         $v0, $zero, L_808024FC
    if (ctx->r2 == 0) {
        // 0x80802470: nop
    
            goto L_808024FC;
    }
    // 0x80802470: nop

    // 0x80802474: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802478: add.s       $f24, $f28, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f24.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x8080247C: jal         0x80000000
    // 0x80802480: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_7;
    // 0x80802480: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80802484: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802488: jal         0x80000000
    // 0x8080248C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_8;
    // 0x8080248C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80802490: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x80802494: j           L_8080255C
    // 0x80802498: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
        goto L_8080255C;
    // 0x80802498: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
L_8080249C:
    // 0x8080249C: mov.s       $f20, $f22
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 22);
    ctx->f20.fl = ctx->f22.fl;
    // 0x808024A0: mov.s       $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    ctx->f26.fl = ctx->f22.fl;
    // 0x808024A4: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
    // 0x808024A8: j           L_808025E0
    // 0x808024AC: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
        goto L_808025E0;
    // 0x808024AC: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_808024B0:
    // 0x808024B0: beq         $s4, $zero, L_808024D8
    if (ctx->r20 == 0) {
        // 0x808024B4: nop
    
            goto L_808024D8;
    }
    // 0x808024B4: nop

    // 0x808024B8: jal         0x80000000
    // 0x808024BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x808024BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x808024C0: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808024C4: jal         0x80000000
    // 0x808024C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_10;
    // 0x808024C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_10:
    // 0x808024CC: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x808024D0: j           L_808025E0
    // 0x808024D4: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_808025E0;
    // 0x808024D4: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_808024D8:
    // 0x808024D8: jal         0x80000000
    // 0x808024DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_11;
    // 0x808024DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x808024E0: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808024E4: jal         0x80000000
    // 0x808024E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_12;
    // 0x808024E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x808024EC: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808024F0: mov.s       $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    ctx->f26.fl = ctx->f30.fl;
    // 0x808024F4: j           L_808025E0
    // 0x808024F8: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_808025E0;
    // 0x808024F8: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_808024FC:
    // 0x808024FC: jal         0x8F000004
    // 0x80802500: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80802500: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_13:
    // 0x80802504: or          $s2, $v0, $zero
    ctx->r18 = ctx->r2 | 0;
    // 0x80802508: jal         0x80000000
    // 0x8080250C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_14;
    // 0x8080250C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_14:
    // 0x80802510: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x80802514: jal         0x80000000
    // 0x80802518: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_15;
    // 0x80802518: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080251C: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802520: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x80802524: add.s       $f2, $f30, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80802528: andi        $at, $s2, 0x2
    ctx->r1 = ctx->r18 & 0X2;
    // 0x8080252C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802530: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802534: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802538: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x8080253C: bne         $at, $zero, L_80802548
    if (ctx->r1 != 0) {
        // 0x80802540: sb          $v1, 0x5B88($v0)
        MEM_B(0X5B88, ctx->r2) = ctx->r3;
            goto L_80802548;
    }
    // 0x80802540: sb          $v1, 0x5B88($v0)
    MEM_B(0X5B88, ctx->r2) = ctx->r3;
    // 0x80802544: neg.s       $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = -ctx->f2.fl;
L_80802548:
    // 0x80802548: andi        $at, $s2, 0x1
    ctx->r1 = ctx->r18 & 0X1;
    // 0x8080254C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802550: bne         $at, $zero, L_8080255C
    if (ctx->r1 != 0) {
        // 0x80802554: add.s       $f0, $f28, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_8080255C;
    }
    // 0x80802554: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80802558: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_8080255C:
    // 0x8080255C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802560: lwc1        $f28, 0x595C($at)
    ctx->f28.u32l = MEM_W(ctx->r1, 0X595C);
    // 0x80802564: c.olt.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl < ctx->f28.fl;
    // 0x80802568: nop

    // 0x8080256C: bc1t        L_80802578
    if (c1cs) {
        // 0x80802570: mov.s       $f20, $f28
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
            goto L_80802578;
    }
    // 0x80802570: mov.s       $f20, $f28
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
    // 0x80802574: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_80802578:
    // 0x80802578: c.olt.s     $f2, $f28
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f2.fl < ctx->f28.fl;
    // 0x8080257C: nop

    // 0x80802580: bc1t        L_8080258C
    if (c1cs) {
        // 0x80802584: mov.s       $f26, $f28
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
            goto L_8080258C;
    }
    // 0x80802584: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80802588: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_8080258C:
    // 0x8080258C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802590: lwc1        $f0, 0x597C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80802594: c.ole.s     $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f26.fl <= ctx->f0.fl;
    // 0x80802598: nop

    // 0x8080259C: bc1f        L_8080272C
    if (!c1cs) {
        // 0x808025A0: nop
    
            goto L_8080272C;
    }
    // 0x808025A0: nop

    // 0x808025A4: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x808025A8: nop

    // 0x808025AC: bc1f        L_8080273C
    if (!c1cs) {
        // 0x808025B0: nop
    
            goto L_8080273C;
    }
    // 0x808025B0: nop

L_808025B4:
    // 0x808025B4: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x808025B8: nop

    // 0x808025BC: bc1f        L_8080274C
    if (!c1cs) {
        // 0x808025C0: nop
    
            goto L_8080274C;
    }
    // 0x808025C0: nop

L_808025C4:
    // 0x808025C4: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x808025C8: nop

    // 0x808025CC: bc1t        L_808025D8
    if (c1cs) {
        // 0x808025D0: nop
    
            goto L_808025D8;
    }
    // 0x808025D0: nop

L_808025D4:
    // 0x808025D4: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_808025D8:
    // 0x808025D8: addiu       $s2, $zero, 0x1
    ctx->r18 = ADD32(0, 0X1);
    // 0x808025DC: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_808025E0:
    // 0x808025E0: addiu       $a0, $s3, 0x12C
    ctx->r4 = ADD32(ctx->r19, 0X12C);
    // 0x808025E4: jal         0x80000000
    // 0x808025E8: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_16;
    // 0x808025E8: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    after_16:
    // 0x808025EC: addiu       $a0, $s3, 0x148
    ctx->r4 = ADD32(ctx->r19, 0X148);
    // 0x808025F0: jal         0x80000000
    // 0x808025F4: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_17;
    // 0x808025F4: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    after_17:
    // 0x808025F8: addiu       $a0, $s3, 0x164
    ctx->r4 = ADD32(ctx->r19, 0X164);
    // 0x808025FC: jal         0x80000000
    // 0x80802600: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_18;
    // 0x80802600: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    after_18:
    // 0x80802604: addiu       $a0, $s3, 0x180
    ctx->r4 = ADD32(ctx->r19, 0X180);
    // 0x80802608: jal         0x80000000
    // 0x8080260C: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_19;
    // 0x8080260C: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    after_19:
    // 0x80802610: bne         $s1, $zero, L_808026F4
    if (ctx->r17 != 0) {
        // 0x80802614: nop
    
            goto L_808026F4;
    }
    // 0x80802614: nop

    // 0x80802618: beq         $s2, $zero, L_808026F4
    if (ctx->r18 == 0) {
        // 0x8080261C: nop
    
            goto L_808026F4;
    }
    // 0x8080261C: nop

    // 0x80802620: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x80802624: jal         0x8F000028
    // 0x80802628: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_gyro(rdram, ctx);
        goto after_20;
    // 0x80802628: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_20:
    // 0x8080262C: jal         0x8F000004
    // 0x80802630: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    tooie_option(rdram, ctx);
        goto after_21;
    // 0x80802630: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    after_21:
    // 0x80802634: beq         $v0, $zero, L_80802640
    if (ctx->r2 == 0) {
        // 0x80802638: nop
    
            goto L_80802640;
    }
    // 0x80802638: nop

    // 0x8080263C: sw          $zero, 0x10($s3)
    MEM_W(0X10, ctx->r19) = 0;
L_80802640:
    // 0x80802640: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x80802644: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802648: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x8080264C: nop

    // 0x80802650: bc1t        L_80802688
    if (c1cs) {
        // 0x80802654: nop
    
            goto L_80802688;
    }
    // 0x80802654: nop

    // 0x80802658: jal         0x80000000
    // 0x8080265C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C984(rdram, ctx);
        goto after_22;
    // 0x8080265C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_22:
    // 0x80802660: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802664: jal         0x80000000
    // 0x80802668: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    func_800136E4(rdram, ctx);
        goto after_23;
    // 0x80802668: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    after_23:
    // 0x8080266C: mfc1        $s1, $f0
    ctx->r17 = (int32_t)ctx->f0.u32l;
    // 0x80802670: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802674: jal         0x80000000
    // 0x80802678: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C914(rdram, ctx);
        goto after_24;
    // 0x80802678: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_24:
    // 0x8080267C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802680: jal         0x80000000
    // 0x80802684: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C944(rdram, ctx);
        goto after_25;
    // 0x80802684: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_25:
L_80802688:
    // 0x80802688: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x8080268C: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802690: nop

    // 0x80802694: bc1t        L_808026F4
    if (c1cs) {
        // 0x80802698: nop
    
            goto L_808026F4;
    }
    // 0x80802698: nop

    // 0x8080269C: lwc1        $f2, 0x25C($s3)
    ctx->f2.u32l = MEM_W(ctx->r19, 0X25C);
    // 0x808026A0: lwc1        $f4, 0x1EC($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1EC);
    // 0x808026A4: add.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl + ctx->f2.fl;
    // 0x808026A8: lwc1        $f4, 0x20C($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X20C);
    // 0x808026AC: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
    // 0x808026B0: lwc1        $f4, 0x1E8($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1E8);
    // 0x808026B4: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x808026B8: nop

    // 0x808026BC: bc1f        L_808026C8
    if (!c1cs) {
        // 0x808026C0: mov.s       $f8, $f4
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
            goto L_808026C8;
    }
    // 0x808026C0: mov.s       $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
    // 0x808026C4: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_808026C8:
    // 0x808026C8: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808026CC: nop

    // 0x808026D0: bc1t        L_808026DC
    if (c1cs) {
        // 0x808026D4: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_808026DC;
    }
    // 0x808026D4: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x808026D8: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_808026DC:
    // 0x808026DC: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x808026E0: nop

    // 0x808026E4: bc1t        L_808026F0
    if (c1cs) {
        // 0x808026E8: nop
    
            goto L_808026F0;
    }
    // 0x808026E8: nop

    // 0x808026EC: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_808026F0:
    // 0x808026F0: swc1        $f6, 0x20C($s3)
    MEM_W(0X20C, ctx->r19) = ctx->f6.u32l;
L_808026F4:
    // 0x808026F4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x808026F8: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x808026FC: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80802700: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x80802704: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x80802708: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x8080270C: ldc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X30);
    // 0x80802710: ldc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X38);
    // 0x80802714: ldc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X40);
    // 0x80802718: ldc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X48);
    // 0x8080271C: ldc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X50);
    // 0x80802720: ldc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X58);
    // 0x80802724: jr          $ra
    // 0x80802728: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    return;
    // 0x80802728: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
L_8080272C:
    // 0x8080272C: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802730: nop

    // 0x80802734: bc1t        L_808025B4
    if (c1cs) {
        // 0x80802738: mov.s       $f26, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
            goto L_808025B4;
    }
    // 0x80802738: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_8080273C:
    // 0x8080273C: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802740: nop

    // 0x80802744: bc1t        L_808025C4
    if (c1cs) {
        // 0x80802748: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_808025C4;
    }
    // 0x80802748: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_8080274C:
    // 0x8080274C: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80802750: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80802754: nop

    // 0x80802758: bc1t        L_808025D8
    if (c1cs) {
        // 0x8080275C: nop
    
            goto L_808025D8;
    }
    // 0x8080275C: nop

    // 0x80802760: j           L_808025D4
    // 0x80802764: nop

        goto L_808025D4;
    // 0x80802764: nop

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
    // 0x80801014: lbu         $s0, 0x5B88($at)
    ctx->r16 = MEM_BU(ctx->r1, 0X5B88);
    // 0x80801018: sb          $zero, 0x5B88($at)
    MEM_B(0X5B88, ctx->r1) = 0;
    // 0x8080101C: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801020: lw          $at, 0x5B8C($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X5B8C);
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
    // 0x80801034: sw          $s0, 0x5B8C($s1)
    MEM_W(0X5B8C, ctx->r17) = ctx->r16;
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
    // 0x808011CC: lbu         $at, 0x5B90($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5B90);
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
    // 0x808011DC: lw          $at, 0x5C60($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5C60);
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
    // 0x80801208: sb          $zero, 0x5B90($at)
    MEM_B(0X5B90, ctx->r1) = 0;
    // 0x8080120C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801210: sw          $zero, 0x5C60($at)
    MEM_W(0X5C60, ctx->r1) = 0;
    // 0x80801214: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801218: lw          $at, 0x5B94($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X5B94);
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
    // 0x8080122C: sw          $s0, 0x5B94($s1)
    MEM_W(0X5B94, ctx->r17) = ctx->r16;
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
    // 0x80802768: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x8080276C: sdc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X28, ctx->r29);
    // 0x80802770: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x80802774: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x80802778: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x8080277C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80802780: jal         0x80000000
    // 0x80802784: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x80802784: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    after_0:
    // 0x80802788: lw          $s2, 0x38($s1)
    ctx->r18 = MEM_W(ctx->r17, 0X38);
    // 0x8080278C: lbu         $at, 0x5($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X5);
    // 0x80802790: beq         $at, $zero, L_808027C0
    if (ctx->r1 == 0) {
        // 0x80802794: nop
    
            goto L_808027C0;
    }
    // 0x80802794: nop

    // 0x80802798: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8080279C: jal         0x80000000
    // 0x808027A0: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_1;
    // 0x808027A0: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
L_808027A4:
    // 0x808027A4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x808027A8: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x808027AC: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x808027B0: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x808027B4: ldc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X28);
    // 0x808027B8: jr          $ra
    // 0x808027BC: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    return;
    // 0x808027BC: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
L_808027C0:
    // 0x808027C0: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x808027C4: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x808027C8: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x808027CC: jal         0x80000000
    // 0x808027D0: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    func_800A4D40(rdram, ctx);
        goto after_2;
    // 0x808027D0: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    after_2:
    // 0x808027D4: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x808027D8: beq         $at, $zero, L_808027A4
    if (ctx->r1 == 0) {
        // 0x808027DC: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808027A4;
    }
    // 0x808027DC: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808027E0: jal         0x80000000
    // 0x808027E4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_8009CC68(rdram, ctx);
        goto after_3;
    // 0x808027E4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_3:
    // 0x808027E8: beq         $v0, $zero, L_808027F8
    if (ctx->r2 == 0) {
        // 0x808027EC: nop
    
            goto L_808027F8;
    }
    // 0x808027EC: nop

    // 0x808027F0: j           L_808027A4
    // 0x808027F4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_808027A4;
    // 0x808027F4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_808027F8:
    // 0x808027F8: lw          $a0, 0x184($s1)
    ctx->r4 = MEM_W(ctx->r17, 0X184);
    // 0x808027FC: jal         0x80000000
    // 0x80802800: nop

    func_800F65D0(rdram, ctx);
        goto after_4;
    // 0x80802800: nop

    after_4:
    // 0x80802804: beq         $v0, $zero, L_80802844
    if (ctx->r2 == 0) {
        // 0x80802808: nop
    
            goto L_80802844;
    }
    // 0x80802808: nop

    // 0x8080280C: lbu         $at, 0x3B($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X3B);
    // 0x80802810: bne         $at, $zero, L_808027A4
    if (ctx->r1 != 0) {
        // 0x80802814: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808027A4;
    }
    // 0x80802814: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802818: jal         0x80000000
    // 0x8080281C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B4C(rdram, ctx);
        goto after_5;
    // 0x8080281C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_5:
    // 0x80802820: beq         $v0, $zero, L_8080284C
    if (ctx->r2 == 0) {
        // 0x80802824: nop
    
            goto L_8080284C;
    }
    // 0x80802824: nop

    // 0x80802828: jal         0x808019E0
    // 0x8080282C: nop

    tooie_free_camera_snap(rdram, ctx);
        goto after_6;
    // 0x8080282C: nop

    after_6:
    // 0x80802830: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802834: jal         0x80000000
    // 0x80802838: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_7;
    // 0x80802838: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_7:
    // 0x8080283C: j           L_808027A4
    // 0x80802840: nop

        goto L_808027A4;
    // 0x80802840: nop

L_80802844:
    // 0x80802844: j           L_808027A4
    // 0x80802848: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_808027A4;
    // 0x80802848: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_8080284C:
    // 0x8080284C: jal         0x8F000004
    // 0x80802850: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_8;
    // 0x80802850: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_8:
    // 0x80802854: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802858: bne         $v0, $at, L_80802910
    if (ctx->r2 != ctx->r1) {
        // 0x8080285C: nop
    
            goto L_80802910;
    }
    // 0x8080285C: nop

    // 0x80802860: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x80802864: jal         0x8080111C
    // 0x80802868: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    analog_stick_0000011C(rdram, ctx);
        goto after_9;
    // 0x80802868: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_9:
    // 0x8080286C: beq         $v0, $zero, L_80802910
    if (ctx->r2 == 0) {
        // 0x80802870: nop
    
            goto L_80802910;
    }
    // 0x80802870: nop

    // 0x80802874: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802878: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x8080287C: nop

    // 0x80802880: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802884: nop

    // 0x80802888: bc1t        L_80802910
    if (c1cs) {
        // 0x8080288C: nop
    
            goto L_80802910;
    }
    // 0x8080288C: nop

    // 0x80802890: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802894: addiu       $at, $at, 0x47A0
    ctx->r1 = ADD32(ctx->r1, 0X47A0);
    // 0x80802898: lw          $v0, 0x6C($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X6C);
    // 0x8080289C: sll         $v0, $v0, 4
    ctx->r2 = S32(ctx->r2 << 4);
    // 0x808028A0: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x808028A4: lhu         $at, 0xC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0XC);
    // 0x808028A8: beq         $at, $zero, L_80802910
    if (ctx->r1 == 0) {
        // 0x808028AC: nop
    
            goto L_80802910;
    }
    // 0x808028AC: nop

    // 0x808028B0: jal         0x8F000004
    // 0x808028B4: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x808028B4: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_10:
    // 0x808028B8: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x808028BC: beq         $at, $zero, L_808028CC
    if (ctx->r1 == 0) {
        // 0x808028C0: lwc1        $f0, 0x14($sp)
        ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
            goto L_808028CC;
    }
    // 0x808028C0: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808028C4: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x808028C8: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
L_808028CC:
    // 0x808028CC: c.ult.s     $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl < ctx->f20.fl;
    // 0x808028D0: nop

    // 0x808028D4: bc1t        L_808028E0
    if (c1cs) {
        // 0x808028D8: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_808028E0;
    }
    // 0x808028D8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x808028DC: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
L_808028E0:
    // 0x808028E0: jal         0x80000000
    // 0x808028E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80114D98(rdram, ctx);
        goto after_11;
    // 0x808028E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x808028E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808028EC: lwc1        $f0, 0x58F4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58F4);
    // 0x808028F0: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808028F4: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808028F8: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x808028FC: nop

    // 0x80802900: jal         0x80000000
    // 0x80802904: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_801111D0(rdram, ctx);
        goto after_12;
    // 0x80802904: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x80802908: j           L_808027A4
    // 0x8080290C: nop

        goto L_808027A4;
    // 0x8080290C: nop

L_80802910:
    // 0x80802910: jal         0x8F000004
    // 0x80802914: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80802914: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_13:
    // 0x80802918: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x8080291C: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802920: sltu        $at, $zero, $at
    ctx->r1 = 0 < ctx->r1 ? 1 : 0;
    // 0x80802924: andi        $v0, $v0, 0x1
    ctx->r2 = ctx->r2 & 0X1;
    // 0x80802928: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x8080292C: or          $s2, $v0, $at
    ctx->r18 = ctx->r2 | ctx->r1;
    // 0x80802930: jal         0x80000000
    // 0x80802934: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B70(rdram, ctx);
        goto after_14;
    // 0x80802934: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_14:
    // 0x80802938: beq         $v0, $zero, L_80802954
    if (ctx->r2 == 0) {
        // 0x8080293C: nop
    
            goto L_80802954;
    }
    // 0x8080293C: nop

    // 0x80802940: xori        $a1, $s2, 0x1
    ctx->r5 = ctx->r18 ^ 0X1;
    // 0x80802944: jal         0x80000000
    // 0x80802948: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80110EFC(rdram, ctx);
        goto after_15;
    // 0x80802948: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080294C: j           L_808027A4
    // 0x80802950: nop

        goto L_808027A4;
    // 0x80802950: nop

L_80802954:
    // 0x80802954: jal         0x80000000
    // 0x80802958: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B94(rdram, ctx);
        goto after_16;
    // 0x80802958: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_16:
    // 0x8080295C: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802960: beq         $at, $zero, L_808027A4
    if (ctx->r1 == 0) {
        // 0x80802964: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808027A4;
    }
    // 0x80802964: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802968: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080296C: jal         0x80000000
    // 0x80802970: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_80110EFC(rdram, ctx);
        goto after_17;
    // 0x80802970: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_17:
    // 0x80802974: j           L_808027A4
    // 0x80802978: nop

        goto L_808027A4;
    // 0x80802978: nop

;}
RECOMP_FUNC void tooie_free_camera_snap(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808019E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019E4: lbu         $at, 0x5C64($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C64);
    // 0x808019E8: beq         $at, $zero, L_808019FC
    if (ctx->r1 == 0) {
        // 0x808019EC: nop
    
            goto L_808019FC;
    }
    // 0x808019EC: nop

    // 0x808019F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019F4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808019F8: sb          $v0, 0x5C74($at)
    MEM_B(0X5C74, ctx->r1) = ctx->r2;
L_808019FC:
    // 0x808019FC: jr          $ra
    // 0x80801A00: nop

    return;
    // 0x80801A00: nop

;}
RECOMP_FUNC void func_808002A4_bafpctrl(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080297C: addiu       $sp, $sp, -0x70
    ctx->r29 = ADD32(ctx->r29, -0X70);
    // 0x80802980: sdc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X68, ctx->r29);
    // 0x80802984: sdc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X60, ctx->r29);
    // 0x80802988: sdc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X58, ctx->r29);
    // 0x8080298C: sdc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X50, ctx->r29);
    // 0x80802990: sdc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X48, ctx->r29);
    // 0x80802994: sdc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X40, ctx->r29);
    // 0x80802998: sw          $ra, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r31;
    // 0x8080299C: sw          $s2, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r18;
    // 0x808029A0: sw          $s1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r17;
    // 0x808029A4: sw          $s0, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r16;
    // 0x808029A8: jal         0x80000000
    // 0x808029AC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x808029AC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x808029B0: jal         0x80000000
    // 0x808029B4: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_10(rdram, ctx);
        goto after_1;
    // 0x808029B4: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x808029B8: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808029BC: bne         $v0, $at, L_80802BE4
    if (ctx->r2 != ctx->r1) {
        // 0x808029C0: nop
    
            goto L_80802BE4;
    }
    // 0x808029C0: nop

    // 0x808029C4: jal         0x80000000
    // 0x808029C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_2;
    // 0x808029C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x808029CC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x808029D0: jal         0x80000000
    // 0x808029D4: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_3;
    // 0x808029D4: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_3:
    // 0x808029D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808029DC: jal         0x80000000
    // 0x808029E0: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    func_80095738(rdram, ctx);
        goto after_4;
    // 0x808029E0: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    after_4:
    // 0x808029E4: bne         $v0, $zero, L_80802BB0
    if (ctx->r2 != 0) {
        // 0x808029E8: nop
    
            goto L_80802BB0;
    }
    // 0x808029E8: nop

    // 0x808029EC: jal         0x80000000
    // 0x808029F0: nop

    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x808029F0: nop

    after_5:
    // 0x808029F4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808029F8: jal         0x80000000
    // 0x808029FC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    bafpctrl_entrypoint_3(rdram, ctx);
        goto after_6;
    // 0x808029FC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80802A00: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802A04: jal         0x8F000004
    // 0x80802A08: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_7;
    // 0x80802A08: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_7:
    // 0x80802A0C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802A10: jal         0x80000000
    // 0x80802A14: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x80802A14: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80802A18: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x80802A1C: jal         0x80000000
    // 0x80802A20: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x80802A20: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x80802A24: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x80802A28: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x80802A2C: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x80802A30: jal         0x8F000004
    // 0x80802A34: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80802A34: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_10:
    // 0x80802A38: beq         $v0, $zero, L_80802AA0
    if (ctx->r2 == 0) {
        // 0x80802A3C: nop
    
            goto L_80802AA0;
    }
    // 0x80802A3C: nop

    // 0x80802A40: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802A44: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802A48: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x80802A4C: bne         $at, $zero, L_80802A94
    if (ctx->r1 != 0) {
        // 0x80802A50: nop
    
            goto L_80802A94;
    }
    // 0x80802A50: nop

    // 0x80802A54: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80802A58: jal         0x8F000020
    // 0x80802A5C: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_right_stick(rdram, ctx);
        goto after_11;
    // 0x80802A5C: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_11:
    // 0x80802A60: lwc1        $f28, 0x20($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80802A64: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802A68: nop

    // 0x80802A6C: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80802A70: nop

    // 0x80802A74: bc1t        L_80802AAC
    if (c1cs) {
        // 0x80802A78: lwc1        $f30, 0x1C($sp)
        ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
            goto L_80802AAC;
    }
    // 0x80802A78: lwc1        $f30, 0x1C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
L_80802A7C:
    // 0x80802A7C: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802A80: nop

    // 0x80802A84: bc1f        L_80802AC4
    if (!c1cs) {
        // 0x80802A88: nop
    
            goto L_80802AC4;
    }
    // 0x80802A88: nop

    // 0x80802A8C: j           L_80802AC4
    // 0x80802A90: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
        goto L_80802AC4;
    // 0x80802A90: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
L_80802A94:
    // 0x80802A94: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802A98: j           L_80802AC4
    // 0x80802A9C: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802AC4;
    // 0x80802A9C: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802AA0:
    // 0x80802AA0: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802AA4: j           L_80802AC4
    // 0x80802AA8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802AC4;
    // 0x80802AA8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802AAC:
    // 0x80802AAC: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802AB0: nop

    // 0x80802AB4: bc1f        L_80802A7C
    if (!c1cs) {
        // 0x80802AB8: mov.s       $f28, $f26
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
            goto L_80802A7C;
    }
    // 0x80802AB8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80802ABC: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802AC0: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802AC4:
    // 0x80802AC4: lui         $s2, 0x8080
    ctx->r18 = S32(0X8080 << 16);
    // 0x80802AC8: jal         0x8F000004
    // 0x80802ACC: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_12;
    // 0x80802ACC: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_12:
    // 0x80802AD0: beq         $v0, $zero, L_80802AE4
    if (ctx->r2 == 0) {
        // 0x80802AD4: nop
    
            goto L_80802AE4;
    }
    // 0x80802AD4: nop

    // 0x80802AD8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802ADC: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802AE0: sb          $v0, 0x5B90($at)
    MEM_B(0X5B90, ctx->r1) = ctx->r2;
L_80802AE4:
    // 0x80802AE4: lwc1        $f0, 0x5918($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X5918);
    // 0x80802AE8: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80802AEC: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802AF0: beq         $at, $zero, L_80802AFC
    if (ctx->r1 == 0) {
        // 0x80802AF4: nop
    
            goto L_80802AFC;
    }
    // 0x80802AF4: nop

    // 0x80802AF8: neg.s       $f30, $f30
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f30.fl); 
    ctx->f30.fl = -ctx->f30.fl;
L_80802AFC:
    // 0x80802AFC: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80802B00: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802B04: beq         $at, $zero, L_80802B10
    if (ctx->r1 == 0) {
        // 0x80802B08: mul.s       $f0, $f22, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
            goto L_80802B10;
    }
    // 0x80802B08: mul.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
    // 0x80802B0C: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80802B10:
    // 0x80802B10: mul.s       $f2, $f0, $f30
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f30.fl);
    // 0x80802B14: mul.s       $f2, $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f20.fl);
    // 0x80802B18: lwc1        $f4, 0x24($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802B1C: add.s       $f12, $f2, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x80802B20: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802B24: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802B28: mul.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f28.fl);
    // 0x80802B2C: mul.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
    // 0x80802B30: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802B34: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802B38: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
    // 0x80802B3C: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802B40: bne         $at, $zero, L_80802BA4
    if (ctx->r1 != 0) {
        // 0x80802B44: nop
    
            goto L_80802BA4;
    }
    // 0x80802B44: nop

    // 0x80802B48: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802B4C: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802B50: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80802B54: beq         $at, $zero, L_80802BA4
    if (ctx->r1 == 0) {
        // 0x80802B58: nop
    
            goto L_80802BA4;
    }
    // 0x80802B58: nop

    // 0x80802B5C: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80802B60: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80802B64: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80802B68: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80802B6C: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80802B70: bne         $at, $s0, L_80802BA4
    if (ctx->r1 != ctx->r16) {
        // 0x80802B74: nop
    
            goto L_80802BA4;
    }
    // 0x80802B74: nop

    // 0x80802B78: addiu       $a0, $sp, 0x18
    ctx->r4 = ADD32(ctx->r29, 0X18);
    // 0x80802B7C: jal         0x8F000028
    // 0x80802B80: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    tooie_gyro(rdram, ctx);
        goto after_13;
    // 0x80802B80: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    after_13:
    // 0x80802B84: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802B88: lwc1        $f2, 0x24($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802B8C: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80802B90: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802B94: lwc1        $f0, 0x18($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X18);
    // 0x80802B98: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802B9C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802BA0: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80802BA4:
    // 0x80802BA4: jal         0x80000000
    // 0x80802BA8: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_14;
    // 0x80802BA8: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    after_14:
    // 0x80802BAC: swc1        $f0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f0.u32l;
L_80802BB0:
    // 0x80802BB0: jal         0x80000000
    // 0x80802BB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_15;
    // 0x80802BB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80802BB8: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802BBC: jal         0x80000000
    // 0x80802BC0: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_16;
    // 0x80802BC0: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_16:
    // 0x80802BC4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802BC8: lwc1        $f0, 0x5958($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5958);
    // 0x80802BCC: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802BD0: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80802BD4: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x80802BD8: nop

    // 0x80802BDC: jal         0x80000000
    // 0x80802BE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C914(rdram, ctx);
        goto after_17;
    // 0x80802BE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
L_80802BE4:
    // 0x80802BE4: lw          $s0, 0x30($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X30);
    // 0x80802BE8: lw          $s1, 0x34($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X34);
    // 0x80802BEC: lw          $s2, 0x38($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X38);
    // 0x80802BF0: lw          $ra, 0x3C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X3C);
    // 0x80802BF4: ldc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X40);
    // 0x80802BF8: ldc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X48);
    // 0x80802BFC: ldc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X50);
    // 0x80802C00: ldc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X58);
    // 0x80802C04: ldc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X60);
    // 0x80802C08: ldc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X68);
    // 0x80802C0C: jr          $ra
    // 0x80802C10: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
    return;
    // 0x80802C10: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
;}
RECOMP_FUNC void func_800CA314(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802C14: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802C18: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802C1C: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80802C20: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802C24: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80802C28: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802C2C: jal         0x80000000
    // 0x80802C30: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    aligned4_memcpy(rdram, ctx);
        goto after_0;
    // 0x80802C30: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    after_0:
    // 0x80802C34: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802C38: lw          $at, 0x5BA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5BA0);
    // 0x80802C3C: bne         $at, $s0, L_80802C54
    if (ctx->r1 != ctx->r16) {
        // 0x80802C40: nop
    
            goto L_80802C54;
    }
    // 0x80802C40: nop

    // 0x80802C44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802C48: lw          $at, 0x5BA4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5BA4);
    // 0x80802C4C: beq         $at, $s1, L_80802C64
    if (ctx->r1 == ctx->r17) {
        // 0x80802C50: nop
    
            goto L_80802C64;
    }
    // 0x80802C50: nop

L_80802C54:
    // 0x80802C54: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802C58: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802C5C: jal         0x8F000034
    // 0x80802C60: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80802C60: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
L_80802C64:
    // 0x80802C64: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802C68: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802C6C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802C70: jr          $ra
    // 0x80802C74: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80802C74: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800CA334(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802C78: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80802C7C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80802C80: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80802C84: jal         0x80000000
    // 0x80802C88: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    func_8001ACCC(rdram, ctx);
        goto after_0;
    // 0x80802C88: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    after_0:
    // 0x80802C8C: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80802C90: jal         0x80802CBC
    // 0x80802C94: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800CA440(rdram, ctx);
        goto after_1;
    // 0x80802C94: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x80802C98: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802C9C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802CA0: jal         0x8F000034
    // 0x80802CA4: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_2;
    // 0x80802CA4: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80802CA8: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
    // 0x80802CAC: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80802CB0: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80802CB4: jr          $ra
    // 0x80802CB8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80802CB8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_800CA440(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802CBC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802CC0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802CC4: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80802CC8: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802CCC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802CD0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802CD4: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80802CD8: jal         0x80000000
    // 0x80802CDC: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    func_800CA5F8(rdram, ctx);
        goto after_0;
    // 0x80802CDC: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    after_0:
    // 0x80802CE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802CE4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802CE8: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80802CEC: jal         0x80000000
    // 0x80802CF0: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    func_800CA688(rdram, ctx);
        goto after_1;
    // 0x80802CF0: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    after_1:
    // 0x80802CF4: lui         $at, 0x461C
    ctx->r1 = S32(0X461C << 16);
    // 0x80802CF8: ori         $a2, $at, 0x4000
    ctx->r6 = ctx->r1 | 0X4000;
    // 0x80802CFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802D00: jal         0x80000000
    // 0x80802D04: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    func_800CA6C0(rdram, ctx);
        goto after_2;
    // 0x80802D04: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    after_2:
    // 0x80802D08: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802D0C: jal         0x80000000
    // 0x80802D10: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    func_800CA6F0(rdram, ctx);
        goto after_3;
    // 0x80802D10: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    after_3:
    // 0x80802D14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D18: lwc1        $f12, 0x58D0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58D0);
    // 0x80802D1C: lui         $at, 0x4220
    ctx->r1 = S32(0X4220 << 16);
    // 0x80802D20: jal         0x80000000
    // 0x80802D24: sw          $at, 0xE4($s0)
    MEM_W(0XE4, ctx->r16) = ctx->r1;
    func_800139F8(rdram, ctx);
        goto after_4;
    // 0x80802D24: sw          $at, 0xE4($s0)
    MEM_W(0XE4, ctx->r16) = ctx->r1;
    after_4:
    // 0x80802D28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D2C: lwc1        $f2, 0x597C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80802D30: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802D34: div.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80802D38: swc1        $f0, 0xF4($s0)
    MEM_W(0XF4, ctx->r16) = ctx->f0.u32l;
    // 0x80802D3C: lwc1        $f0, 0x5970($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5970);
    // 0x80802D40: swc1        $f0, 0xE8($s0)
    MEM_W(0XE8, ctx->r16) = ctx->f0.u32l;
    // 0x80802D44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802D48: jal         0x80000000
    // 0x80802D4C: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    func_800CA218(rdram, ctx);
        goto after_5;
    // 0x80802D4C: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    after_5:
    // 0x80802D50: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802D54: jal         0x80000000
    // 0x80802D58: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    func_800CA2A8(rdram, ctx);
        goto after_6;
    // 0x80802D58: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    after_6:
    // 0x80802D5C: jal         0x80000000
    // 0x80802D60: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800CAF34(rdram, ctx);
        goto after_7;
    // 0x80802D60: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80802D64: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802D68: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802D6C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802D70: jal         0x8F000034
    // 0x80802D74: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_8;
    // 0x80802D74: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_8:
    // 0x80802D78: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x80802D7C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802D80: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802D84: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802D88: jr          $ra
    // 0x80802D8C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80802D8C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800CA364(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802D90: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80802D94: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80802D98: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80802D9C: jal         0x80000000
    // 0x80802DA0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8001B084(rdram, ctx);
        goto after_0;
    // 0x80802DA0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80802DA4: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80802DA8: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802DAC: jal         0x8F000034
    // 0x80802DB0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80802DB0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
    // 0x80802DB4: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80802DB8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80802DBC: jr          $ra
    // 0x80802DC0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80802DC0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_800CA384(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802DC4: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802DC8: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802DCC: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80802DD0: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802DD4: jal         0x80000000
    // 0x80802DD8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    defrag(rdram, ctx);
        goto after_0;
    // 0x80802DD8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80802DDC: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802DE0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    // 0x80802DE4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802DE8: jal         0x8F000034
    // 0x80802DEC: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80802DEC: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    after_1:
    // 0x80802DF0: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x80802DF4: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802DF8: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802DFC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802E00: jr          $ra
    // 0x80802E04: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80802E04: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800E41CC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802E08: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802E0C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802E10: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80802E14: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802E18: jal         0x80000000
    // 0x80802E1C: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    func_8001ACCC(rdram, ctx);
        goto after_0;
    // 0x80802E1C: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    after_0:
    // 0x80802E20: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80802E24: jal         0x80802CBC
    // 0x80802E28: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800CA440(rdram, ctx);
        goto after_1;
    // 0x80802E28: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x80802E2C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802E30: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802E34: jal         0x8F000034
    // 0x80802E38: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_2;
    // 0x80802E38: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80802E3C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802E40: sw          $s0, -0x2AFC($at)
    MEM_W(-0X2AFC, ctx->r1) = ctx->r16;
    // 0x80802E44: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802E48: lw          $s1, -0x2B00($at)
    ctx->r17 = MEM_W(ctx->r1, -0X2B00);
    // 0x80802E4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802E50: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80802E54: jal         0x80000000
    // 0x80802E58: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    aligned4_memcpy(rdram, ctx);
        goto after_3;
    // 0x80802E58: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    after_3:
    // 0x80802E5C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802E60: lw          $at, 0x5BA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5BA0);
    // 0x80802E64: bne         $at, $s0, L_80802E7C
    if (ctx->r1 != ctx->r16) {
        // 0x80802E68: nop
    
            goto L_80802E7C;
    }
    // 0x80802E68: nop

    // 0x80802E6C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802E70: lw          $at, 0x5BA4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5BA4);
    // 0x80802E74: beq         $at, $s1, L_80802E8C
    if (ctx->r1 == ctx->r17) {
        // 0x80802E78: nop
    
            goto L_80802E8C;
    }
    // 0x80802E78: nop

L_80802E7C:
    // 0x80802E7C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802E80: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802E84: jal         0x8F000034
    // 0x80802E88: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_4;
    // 0x80802E88: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_4:
L_80802E8C:
    // 0x80802E8C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802E90: lw          $at, -0x2B00($at)
    ctx->r1 = MEM_W(ctx->r1, -0X2B00);
    // 0x80802E94: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802E98: sw          $at, 0x5BA0($v0)
    MEM_W(0X5BA0, ctx->r2) = ctx->r1;
    // 0x80802E9C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802EA0: lw          $at, -0x2AFC($at)
    ctx->r1 = MEM_W(ctx->r1, -0X2AFC);
    // 0x80802EA4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802EA8: sw          $at, 0x5BA4($v0)
    MEM_W(0X5BA4, ctx->r2) = ctx->r1;
    // 0x80802EAC: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802EB0: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802EB4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802EB8: jr          $ra
    // 0x80802EBC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80802EBC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800E4208(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802EC0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802EC4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802EC8: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80802ECC: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802ED0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802ED4: lw          $s1, -0x2AFC($at)
    ctx->r17 = MEM_W(ctx->r1, -0X2AFC);
    // 0x80802ED8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802EDC: lw          $s0, -0x2B00($at)
    ctx->r16 = MEM_W(ctx->r1, -0X2B00);
    // 0x80802EE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802EE4: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80802EE8: jal         0x80000000
    // 0x80802EEC: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    aligned4_memcpy(rdram, ctx);
        goto after_0;
    // 0x80802EEC: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    after_0:
    // 0x80802EF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802EF4: lw          $at, 0x5BA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5BA0);
    // 0x80802EF8: bne         $at, $s0, L_80802F10
    if (ctx->r1 != ctx->r16) {
        // 0x80802EFC: nop
    
            goto L_80802F10;
    }
    // 0x80802EFC: nop

    // 0x80802F00: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F04: lw          $at, 0x5BA4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5BA4);
    // 0x80802F08: beq         $at, $s1, L_80802F20
    if (ctx->r1 == ctx->r17) {
        // 0x80802F0C: nop
    
            goto L_80802F20;
    }
    // 0x80802F0C: nop

L_80802F10:
    // 0x80802F10: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802F14: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802F18: jal         0x8F000034
    // 0x80802F1C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80802F1C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
L_80802F20:
    // 0x80802F20: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x80802F24: lw          $s0, -0x2AFC($s1)
    ctx->r16 = MEM_W(ctx->r17, -0X2AFC);
    // 0x80802F28: jal         0x80000000
    // 0x80802F2C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8001B084(rdram, ctx);
        goto after_2;
    // 0x80802F2C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x80802F30: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80802F34: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80802F38: jal         0x8F000034
    // 0x80802F3C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_3;
    // 0x80802F3C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_3:
    // 0x80802F40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F44: sw          $zero, 0x5BA0($at)
    MEM_W(0X5BA0, ctx->r1) = 0;
    // 0x80802F48: sw          $zero, -0x2AFC($s1)
    MEM_W(-0X2AFC, ctx->r17) = 0;
    // 0x80802F4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F50: sw          $zero, 0x5BA4($at)
    MEM_W(0X5BA4, ctx->r1) = 0;
    // 0x80802F54: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802F58: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802F5C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802F60: jr          $ra
    // 0x80802F64: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80802F64: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_8010FD08(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802F68: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802F6C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802F70: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80802F74: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802F78: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802F7C: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802F80: jal         0x80803008
    // 0x80802F84: sb          $at, 0x19($a0)
    MEM_B(0X19, ctx->r4) = ctx->r1;
    func_8010FC38(rdram, ctx);
        goto after_0;
    // 0x80802F84: sb          $at, 0x19($a0)
    MEM_B(0X19, ctx->r4) = ctx->r1;
    after_0:
    // 0x80802F88: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802F8C: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x80802F90: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802F94: jal         0x8F000034
    // 0x80802F98: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80802F98: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
    // 0x80802F9C: sb          $zero, 0x19($s0)
    MEM_B(0X19, ctx->r16) = 0;
    // 0x80802FA0: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x80802FA4: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802FA8: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802FAC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802FB0: jr          $ra
    // 0x80802FB4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80802FB4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_8010FC38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803008: addiu       $sp, $sp, -0xC8
    ctx->r29 = ADD32(ctx->r29, -0XC8);
    // 0x8080300C: sdc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0XC0, ctx->r29);
    // 0x80803010: sdc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0XB8, ctx->r29);
    // 0x80803014: sdc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0XB0, ctx->r29);
    // 0x80803018: sdc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0XA8, ctx->r29);
    // 0x8080301C: sdc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0XA0, ctx->r29);
    // 0x80803020: sdc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X98, ctx->r29);
    // 0x80803024: sw          $ra, 0x94($sp)
    MEM_W(0X94, ctx->r29) = ctx->r31;
    // 0x80803028: sw          $s6, 0x90($sp)
    MEM_W(0X90, ctx->r29) = ctx->r22;
    // 0x8080302C: sw          $s5, 0x8C($sp)
    MEM_W(0X8C, ctx->r29) = ctx->r21;
    // 0x80803030: sw          $s4, 0x88($sp)
    MEM_W(0X88, ctx->r29) = ctx->r20;
    // 0x80803034: sw          $s3, 0x84($sp)
    MEM_W(0X84, ctx->r29) = ctx->r19;
    // 0x80803038: sw          $s2, 0x80($sp)
    MEM_W(0X80, ctx->r29) = ctx->r18;
    // 0x8080303C: sw          $s1, 0x7C($sp)
    MEM_W(0X7C, ctx->r29) = ctx->r17;
    // 0x80803040: sw          $s0, 0x78($sp)
    MEM_W(0X78, ctx->r29) = ctx->r16;
    // 0x80803044: lhu         $v0, 0x16($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X16);
    // 0x80803048: lbu         $at, 0x18($a0)
    ctx->r1 = MEM_BU(ctx->r4, 0X18);
    // 0x8080304C: bne         $at, $zero, L_80803060
    if (ctx->r1 != 0) {
        // 0x80803050: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80803060;
    }
    // 0x80803050: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80803054: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80803058: beq         $at, $zero, L_808030B8
    if (ctx->r1 == 0) {
        // 0x8080305C: nop
    
            goto L_808030B8;
    }
    // 0x8080305C: nop

L_80803060:
    // 0x80803060: addiu       $at, $zero, 0x8
    ctx->r1 = ADD32(0, 0X8);
    // 0x80803064: beq         $v0, $at, L_808030AC
    if (ctx->r2 == ctx->r1) {
        // 0x80803068: nop
    
            goto L_808030AC;
    }
    // 0x80803068: nop

    // 0x8080306C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80803070: beq         $v0, $at, L_80803098
    if (ctx->r2 == ctx->r1) {
        // 0x80803074: nop
    
            goto L_80803098;
    }
    // 0x80803074: nop

    // 0x80803078: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8080307C: bne         $v0, $at, L_808030B8
    if (ctx->r2 != ctx->r1) {
        // 0x80803080: nop
    
            goto L_808030B8;
    }
    // 0x80803080: nop

    // 0x80803084: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80803088: jal         0x80000000
    // 0x8080308C: nop

    func_80110588(rdram, ctx);
        goto after_0;
    // 0x8080308C: nop

    after_0:
    // 0x80803090: j           L_808030B8
    // 0x80803094: nop

        goto L_808030B8;
    // 0x80803094: nop

L_80803098:
    // 0x80803098: lw          $a0, 0x8($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X8);
    // 0x8080309C: jal         0x80000000
    // 0x808030A0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncfixposrot_entrypoint_6(rdram, ctx);
        goto after_1;
    // 0x808030A0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
    // 0x808030A4: j           L_808030B8
    // 0x808030A8: nop

        goto L_808030B8;
    // 0x808030A8: nop

L_808030AC:
    // 0x808030AC: lh          $a0, 0x14($s0)
    ctx->r4 = MEM_H(ctx->r16, 0X14);
    // 0x808030B0: jal         0x80000000
    // 0x808030B4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncpod_entrypoint_14(rdram, ctx);
        goto after_2;
    // 0x808030B4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
L_808030B8:
    // 0x808030B8: lbu         $at, 0x18($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X18);
    // 0x808030BC: bne         $at, $zero, L_808030CC
    if (ctx->r1 != 0) {
        // 0x808030C0: addiu       $s4, $zero, 0x1
        ctx->r20 = ADD32(0, 0X1);
            goto L_808030CC;
    }
    // 0x808030C0: addiu       $s4, $zero, 0x1
    ctx->r20 = ADD32(0, 0X1);
    // 0x808030C4: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x808030C8: sltu        $s4, $zero, $at
    ctx->r20 = 0 < ctx->r1 ? 1 : 0;
L_808030CC:
    // 0x808030CC: lhu         $s5, 0x16($s0)
    ctx->r21 = MEM_HU(ctx->r16, 0X16);
    // 0x808030D0: lw          $s3, 0x4($s0)
    ctx->r19 = MEM_W(ctx->r16, 0X4);
    // 0x808030D4: lw          $s2, 0x0($s0)
    ctx->r18 = MEM_W(ctx->r16, 0X0);
    // 0x808030D8: lw          $s6, 0x1C($s0)
    ctx->r22 = MEM_W(ctx->r16, 0X1C);
    // 0x808030DC: jal         0x8F000004
    // 0x808030E0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x808030E0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_3:
    // 0x808030E4: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x808030E8: jal         0x8F000004
    // 0x808030EC: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_4;
    // 0x808030EC: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_4:
    // 0x808030F0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808030F4: sw          $zero, 0x50($sp)
    MEM_W(0X50, ctx->r29) = 0;
    // 0x808030F8: lw          $a0, 0x54DC($at)
    ctx->r4 = MEM_W(ctx->r1, 0X54DC);
    // 0x808030FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803100: lw          $v1, 0x5B5C($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5B5C);
    // 0x80803104: sltiu       $at, $s6, 0x8
    ctx->r1 = ctx->r22 < 0X8 ? 1 : 0;
    // 0x80803108: beq         $at, $zero, L_80803284
    if (ctx->r1 == 0) {
        // 0x8080310C: sw          $zero, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = 0;
            goto L_80803284;
    }
    // 0x8080310C: sw          $zero, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = 0;
    // 0x80803110: bne         $s6, $a0, L_80803284
    if (ctx->r22 != ctx->r4) {
        // 0x80803114: nop
    
            goto L_80803284;
    }
    // 0x80803114: nop

    // 0x80803118: beq         $s6, $v1, L_80803144
    if (ctx->r22 == ctx->r3) {
        // 0x8080311C: nop
    
            goto L_80803144;
    }
    // 0x8080311C: nop

    // 0x80803120: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803124: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803128: sb          $zero, 0x5C74($v1)
    MEM_B(0X5C74, ctx->r3) = 0;
    // 0x8080312C: sb          $zero, 0x5C64($at)
    MEM_B(0X5C64, ctx->r1) = 0;
    // 0x80803130: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803134: sw          $s6, 0x5B5C($at)
    MEM_W(0X5B5C, ctx->r1) = ctx->r22;
    // 0x80803138: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080313C: lui         $v1, 0x3F80
    ctx->r3 = S32(0X3F80 << 16);
    // 0x80803140: sw          $v1, 0x5B60($at)
    MEM_W(0X5B60, ctx->r1) = ctx->r3;
L_80803144:
    // 0x80803144: sll         $at, $s6, 2
    ctx->r1 = S32(ctx->r22 << 2);
    // 0x80803148: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x8080314C: addiu       $v1, $v1, 0x5490
    ctx->r3 = ADD32(ctx->r3, 0X5490);
    // 0x80803150: addu        $at, $v1, $at
    ctx->r1 = ADD32(ctx->r3, ctx->r1);
    // 0x80803154: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80803158: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x8080315C: bgez        $a2, L_8080317C
    if (SIGNED(ctx->r6) >= 0) {
        // 0x80803160: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080317C;
    }
    // 0x80803160: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803164: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80803168: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8080316C: sltu        $at, $at, $a2
    ctx->r1 = ctx->r1 < ctx->r6 ? 1 : 0;
    // 0x80803170: bne         $at, $zero, L_8080317C
    if (ctx->r1 != 0) {
        // 0x80803174: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080317C;
    }
    // 0x80803174: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803178: lw          $v1, 0xE4($a2)
    ctx->r3 = MEM_W(ctx->r6, 0XE4);
L_8080317C:
    // 0x8080317C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80803180: xor         $at, $s1, $a1
    ctx->r1 = ctx->r17 ^ ctx->r5;
    // 0x80803184: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80803188: and         $at, $at, $s4
    ctx->r1 = ctx->r1 & ctx->r20;
    // 0x8080318C: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x80803190: bne         $at, $a3, L_808032A4
    if (ctx->r1 != ctx->r7) {
        // 0x80803194: nop
    
            goto L_808032A4;
    }
    // 0x80803194: nop

    // 0x80803198: andi        $at, $s5, 0xFFFF
    ctx->r1 = ctx->r21 & 0XFFFF;
    // 0x8080319C: bne         $at, $a1, L_8080329C
    if (ctx->r1 != ctx->r5) {
        // 0x808031A0: nop
    
            goto L_8080329C;
    }
    // 0x808031A0: nop

    // 0x808031A4: bgez        $s2, L_808032B4
    if (SIGNED(ctx->r18) >= 0) {
        // 0x808031A8: nop
    
            goto L_808032B4;
    }
    // 0x808031A8: nop

    // 0x808031AC: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x808031B0: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x808031B4: sltu        $at, $at, $s2
    ctx->r1 = ctx->r1 < ctx->r18 ? 1 : 0;
    // 0x808031B8: bne         $at, $zero, L_808032AC
    if (ctx->r1 != 0) {
        // 0x808031BC: nop
    
            goto L_808032AC;
    }
    // 0x808031BC: nop

    // 0x808031C0: bgez        $s3, L_808032C4
    if (SIGNED(ctx->r19) >= 0) {
        // 0x808031C4: nop
    
            goto L_808032C4;
    }
    // 0x808031C4: nop

    // 0x808031C8: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x808031CC: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x808031D0: sltu        $at, $at, $s3
    ctx->r1 = ctx->r1 < ctx->r19 ? 1 : 0;
    // 0x808031D4: bne         $at, $zero, L_808032BC
    if (ctx->r1 != 0) {
        // 0x808031D8: nop
    
            goto L_808032BC;
    }
    // 0x808031D8: nop

    // 0x808031DC: bgez        $v1, L_808032CC
    if (SIGNED(ctx->r3) >= 0) {
        // 0x808031E0: nop
    
            goto L_808032CC;
    }
    // 0x808031E0: nop

    // 0x808031E4: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x808031E8: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x808031EC: sltu        $at, $at, $v1
    ctx->r1 = ctx->r1 < ctx->r3 ? 1 : 0;
    // 0x808031F0: bne         $at, $zero, L_808032D0
    if (ctx->r1 != 0) {
        // 0x808031F4: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_808032D0;
    }
    // 0x808031F4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x808031F8: lw          $a0, 0x120($a2)
    ctx->r4 = MEM_W(ctx->r6, 0X120);
    // 0x808031FC: bgez        $a0, L_8080321C
    if (SIGNED(ctx->r4) >= 0) {
        // 0x80803200: addiu       $a2, $zero, 0x0
        ctx->r6 = ADD32(0, 0X0);
            goto L_8080321C;
    }
    // 0x80803200: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80803204: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80803208: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8080320C: sltu        $at, $at, $a0
    ctx->r1 = ctx->r1 < ctx->r4 ? 1 : 0;
    // 0x80803210: bne         $at, $zero, L_8080321C
    if (ctx->r1 != 0) {
        // 0x80803214: nop
    
            goto L_8080321C;
    }
    // 0x80803214: nop

    // 0x80803218: lw          $a2, 0x4($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X4);
L_8080321C:
    // 0x8080321C: lbu         $at, 0x71($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X71);
    // 0x80803220: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80803224: bne         $at, $zero, L_808032D0
    if (ctx->r1 != 0) {
        // 0x80803228: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_808032D0;
    }
    // 0x80803228: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x8080322C: lbu         $at, 0x72($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X72);
    // 0x80803230: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80803234: bne         $at, $zero, L_80803264
    if (ctx->r1 != 0) {
        // 0x80803238: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80803264;
    }
    // 0x80803238: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x8080323C: addiu       $a0, $a2, -0x41
    ctx->r4 = ADD32(ctx->r6, -0X41);
    // 0x80803240: sltiu       $at, $a0, 0x5A
    ctx->r1 = ctx->r4 < 0X5A ? 1 : 0;
    // 0x80803244: beq         $at, $zero, L_80805038
    if (ctx->r1 == 0) {
        // 0x80803248: nop
    
            goto L_80805038;
    }
    // 0x80803248: nop

    // 0x8080324C: sll         $at, $a0, 2
    ctx->r1 = S32(ctx->r4 << 2);
    // 0x80803250: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803254: addu        $at, $at, $a0
    gpr jr_addend_8080325C = ctx->r1;
    ctx->r1 = ADD32(ctx->r1, ctx->r4);
    // 0x80803258: lw          $at, 0x59AC($at)
    ctx->r1 = ADD32(ctx->r1, 0X59AC);
    // 0x8080325C: jr          $at
    // 0x80803260: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    switch (jr_addend_8080325C >> 2) {
        case 0: goto L_80803264; break;
        case 1: goto L_8080504C; break;
        case 2: goto L_8080504C; break;
        case 3: goto L_8080504C; break;
        case 4: goto L_8080504C; break;
        case 5: goto L_8080504C; break;
        case 6: goto L_8080504C; break;
        case 7: goto L_8080504C; break;
        case 8: goto L_8080504C; break;
        case 9: goto L_8080504C; break;
        case 10: goto L_8080504C; break;
        case 11: goto L_8080504C; break;
        case 12: goto L_8080504C; break;
        case 13: goto L_8080504C; break;
        case 14: goto L_8080504C; break;
        case 15: goto L_8080504C; break;
        case 16: goto L_8080504C; break;
        case 17: goto L_8080504C; break;
        case 18: goto L_8080504C; break;
        case 19: goto L_8080504C; break;
        case 20: goto L_8080504C; break;
        case 21: goto L_8080504C; break;
        case 22: goto L_8080504C; break;
        case 23: goto L_8080504C; break;
        case 24: goto L_8080504C; break;
        case 25: goto L_8080504C; break;
        case 26: goto L_8080504C; break;
        case 27: goto L_8080504C; break;
        case 28: goto L_80803264; break;
        case 29: goto L_8080504C; break;
        case 30: goto L_8080504C; break;
        case 31: goto L_8080504C; break;
        case 32: goto L_8080504C; break;
        case 33: goto L_8080504C; break;
        case 34: goto L_8080504C; break;
        case 35: goto L_8080504C; break;
        case 36: goto L_8080504C; break;
        case 37: goto L_8080504C; break;
        case 38: goto L_8080504C; break;
        case 39: goto L_8080504C; break;
        case 40: goto L_8080504C; break;
        case 41: goto L_8080504C; break;
        case 42: goto L_8080504C; break;
        case 43: goto L_8080504C; break;
        case 44: goto L_8080504C; break;
        case 45: goto L_8080504C; break;
        case 46: goto L_8080504C; break;
        case 47: goto L_8080504C; break;
        case 48: goto L_8080504C; break;
        case 49: goto L_8080504C; break;
        case 50: goto L_8080504C; break;
        case 51: goto L_8080504C; break;
        case 52: goto L_80803264; break;
        case 53: goto L_8080504C; break;
        case 54: goto L_8080504C; break;
        case 55: goto L_8080504C; break;
        case 56: goto L_8080504C; break;
        case 57: goto L_8080504C; break;
        case 58: goto L_8080504C; break;
        case 59: goto L_8080504C; break;
        case 60: goto L_8080504C; break;
        case 61: goto L_8080504C; break;
        case 62: goto L_8080504C; break;
        case 63: goto L_8080504C; break;
        case 64: goto L_8080504C; break;
        case 65: goto L_8080504C; break;
        case 66: goto L_8080504C; break;
        case 67: goto L_8080504C; break;
        case 68: goto L_8080504C; break;
        case 69: goto L_8080504C; break;
        case 70: goto L_8080504C; break;
        case 71: goto L_8080504C; break;
        case 72: goto L_8080504C; break;
        case 73: goto L_8080504C; break;
        case 74: goto L_8080504C; break;
        case 75: goto L_8080504C; break;
        case 76: goto L_8080504C; break;
        case 77: goto L_8080504C; break;
        case 78: goto L_80803264; break;
        case 79: goto L_8080504C; break;
        case 80: goto L_8080504C; break;
        case 81: goto L_80803264; break;
        case 82: goto L_80803264; break;
        case 83: goto L_8080504C; break;
        case 84: goto L_8080504C; break;
        case 85: goto L_8080504C; break;
        case 86: goto L_80803264; break;
        case 87: goto L_80803264; break;
        case 88: goto L_8080504C; break;
        case 89: goto L_80803264; break;
        default: switch_error(__func__, 0x8080325C, 0x808059AC);
    }
    // 0x80803260: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80803264:
    // 0x80803264: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803268: lhu         $at, 0x5B58($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5B58);
    // 0x8080326C: lui         $a2, 0x8013
    ctx->r6 = S32(0X8013 << 16);
    // 0x80803270: lhu         $a2, 0x2DC2($a2)
    ctx->r6 = MEM_HU(ctx->r6, 0X2DC2);
    // 0x80803274: beq         $a2, $at, L_808032E8
    if (ctx->r6 == ctx->r1) {
        // 0x80803278: nop
    
            goto L_808032E8;
    }
    // 0x80803278: nop

    // 0x8080327C: j           L_808032D0
    // 0x80803280: nop

        goto L_808032D0;
    // 0x80803280: nop

L_80803284:
    // 0x80803284: bne         $s6, $v1, L_80804F98
    if (ctx->r22 != ctx->r3) {
        // 0x80803288: nop
    
            goto L_80804F98;
    }
    // 0x80803288: nop

    // 0x8080328C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803290: lwc1        $f22, 0x597C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80803294: j           L_80804F90
    // 0x80803298: nop

        goto L_80804F90;
    // 0x80803298: nop

L_8080329C:
    // 0x8080329C: j           L_808032D0
    // 0x808032A0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_808032D0;
    // 0x808032A0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032A4:
    // 0x808032A4: j           L_808032D0
    // 0x808032A8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_808032D0;
    // 0x808032A8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032AC:
    // 0x808032AC: j           L_808032D0
    // 0x808032B0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_808032D0;
    // 0x808032B0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032B4:
    // 0x808032B4: j           L_808032D0
    // 0x808032B8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_808032D0;
    // 0x808032B8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032BC:
    // 0x808032BC: j           L_808032D0
    // 0x808032C0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_808032D0;
    // 0x808032C0: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032C4:
    // 0x808032C4: j           L_808032D0
    // 0x808032C8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_808032D0;
    // 0x808032C8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032CC:
    // 0x808032CC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808032D0:
    // 0x808032D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032D4: sb          $zero, 0x5C64($at)
    MEM_B(0X5C64, ctx->r1) = 0;
    // 0x808032D8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808032DC: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x808032E0: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808032E4: sh          $at, 0x5B58($a2)
    MEM_H(0X5B58, ctx->r6) = ctx->r1;
L_808032E8:
    // 0x808032E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032EC: lwc1        $f22, 0x597C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x808032F0: beq         $a1, $zero, L_80804F90
    if (ctx->r5 == 0) {
        // 0x808032F4: nop
    
            goto L_80804F90;
    }
    // 0x808032F4: nop

    // 0x808032F8: bne         $a0, $zero, L_80804F90
    if (ctx->r4 != 0) {
        // 0x808032FC: nop
    
            goto L_80804F90;
    }
    // 0x808032FC: nop

    // 0x80803300: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80803304: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803308: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x8080330C: sw          $v0, 0x5C60($at)
    MEM_W(0X5C60, ctx->r1) = ctx->r2;
    // 0x80803310: lwc1        $f22, 0x8($v1)
    ctx->f22.u32l = MEM_W(ctx->r3, 0X8);
    // 0x80803314: lwc1        $f26, 0x8($s2)
    ctx->f26.u32l = MEM_W(ctx->r18, 0X8);
    // 0x80803318: lwc1        $f30, 0x4($v1)
    ctx->f30.u32l = MEM_W(ctx->r3, 0X4);
    // 0x8080331C: lwc1        $f0, 0x1C($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X1C);
    // 0x80803320: swc1        $f0, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f0.u32l;
    // 0x80803324: lwc1        $f0, 0x4($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X4);
    // 0x80803328: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x8080332C: lwc1        $f0, 0x0($v1)
    ctx->f0.u32l = MEM_W(ctx->r3, 0X0);
    // 0x80803330: swc1        $f0, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->f0.u32l;
    // 0x80803334: lwc1        $f28, 0x18($s2)
    ctx->f28.u32l = MEM_W(ctx->r18, 0X18);
    // 0x80803338: lwc1        $f0, 0x0($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X0);
    // 0x8080333C: jal         0x80000000
    // 0x80803340: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x80803340: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    after_5:
    // 0x80803344: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80803348: addiu       $a0, $sp, 0x50
    ctx->r4 = ADD32(ctx->r29, 0X50);
    // 0x8080334C: jal         0x8F000020
    // 0x80803350: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    tooie_right_stick(rdram, ctx);
        goto after_6;
    // 0x80803350: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    after_6:
    // 0x80803354: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803358: lwc1        $f0, 0x5954($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5954);
    // 0x8080335C: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80803360: nop

    // 0x80803364: bc1f        L_80803370
    if (!c1cs) {
        // 0x80803368: nop
    
            goto L_80803370;
    }
    // 0x80803368: nop

    // 0x8080336C: mov.s       $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.fl = ctx->f20.fl;
L_80803370:
    // 0x80803370: mtc1        $zero, $f24
    ctx->f24.u32l = 0;
    // 0x80803374: nop

    // 0x80803378: c.olt.s     $f20, $f24
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f20.fl < ctx->f24.fl;
    // 0x8080337C: nop

    // 0x80803380: bc1t        L_8080338C
    if (c1cs) {
        // 0x80803384: nop
    
            goto L_8080338C;
    }
    // 0x80803384: nop

    // 0x80803388: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
L_8080338C:
    // 0x8080338C: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80803390: beq         $at, $zero, L_808033A4
    if (ctx->r1 == 0) {
        // 0x80803394: nop
    
            goto L_808033A4;
    }
    // 0x80803394: nop

    // 0x80803398: lwc1        $f0, 0x50($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X50);
    // 0x8080339C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x808033A0: swc1        $f0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->f0.u32l;
L_808033A4:
    // 0x808033A4: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x808033A8: beq         $at, $zero, L_808033B8
    if (ctx->r1 == 0) {
        // 0x808033AC: lwc1        $f20, 0x4C($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
            goto L_808033B8;
    }
    // 0x808033AC: lwc1        $f20, 0x4C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
    // 0x808033B0: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
    // 0x808033B4: swc1        $f20, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->f20.u32l;
L_808033B8:
    // 0x808033B8: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x808033BC: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808033C0: c.ueq.s     $f20, $f6
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f20.fl == ctx->f6.fl;
    // 0x808033C4: nop

    // 0x808033C8: bc1t        L_808033D4
    if (c1cs) {
        // 0x808033CC: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_808033D4;
    }
    // 0x808033CC: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808033D0: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808033D4:
    // 0x808033D4: lwc1        $f16, 0x50($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X50);
    // 0x808033D8: c.ueq.s     $f16, $f6
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f16.fl == ctx->f6.fl;
    // 0x808033DC: nop

    // 0x808033E0: bc1t        L_808033EC
    if (c1cs) {
        // 0x808033E4: nop
    
            goto L_808033EC;
    }
    // 0x808033E4: nop

    // 0x808033E8: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_808033EC:
    // 0x808033EC: or          $at, $v0, $v1
    ctx->r1 = ctx->r2 | ctx->r3;
    // 0x808033F0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808033F4: lbu         $v1, 0x5C64($v0)
    ctx->r3 = MEM_BU(ctx->r2, 0X5C64);
    // 0x808033F8: bne         $v1, $zero, L_80803760
    if (ctx->r3 != 0) {
        // 0x808033FC: andi        $v0, $at, 0x1
        ctx->r2 = ctx->r1 & 0X1;
            goto L_80803760;
    }
    // 0x808033FC: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
    // 0x80803400: beq         $v0, $zero, L_80803760
    if (ctx->r2 == 0) {
        // 0x80803404: nop
    
            goto L_80803760;
    }
    // 0x80803404: nop

    // 0x80803408: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x8080340C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803410: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80803414: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803418: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x8080341C: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80803420: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803424: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803428: nop

    // 0x8080342C: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x80803430: nop

    // 0x80803434: bc1f        L_80803444
    if (!c1cs) {
        // 0x80803438: nop
    
            goto L_80803444;
    }
    // 0x80803438: nop

    // 0x8080343C: j           L_80803448
    // 0x80803440: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
        goto L_80803448;
    // 0x80803440: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_80803444:
    // 0x80803444: sqrt.s      $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = sqrtf(ctx->f0.fl);
L_80803448:
    // 0x80803448: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x8080344C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803450: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80803454: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803458: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x8080345C: swc1        $f0, 0x5C68($a1)
    MEM_W(0X5C68, ctx->r5) = ctx->f0.u32l;
    // 0x80803460: sb          $a0, 0x5C64($at)
    MEM_B(0X5C64, ctx->r1) = ctx->r4;
    // 0x80803464: c.eq.s      $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f8.fl == ctx->f10.fl;
    // 0x80803468: nop

    // 0x8080346C: bc1f        L_80803478
    if (!c1cs) {
        // 0x80803470: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80803478;
    }
    // 0x80803470: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803474: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80803478:
    // 0x80803478: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080347C: lwc1        $f0, 0x596C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X596C);
    // 0x80803480: add.s       $f0, $f30, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803484: lwc1        $f2, 0x3C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803488: sub.s       $f4, $f2, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x8080348C: c.eq.s      $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f4.fl == ctx->f10.fl;
    // 0x80803490: nop

    // 0x80803494: bc1f        L_808034A0
    if (!c1cs) {
        // 0x80803498: nop
    
            goto L_808034A0;
    }
    // 0x80803498: nop

    // 0x8080349C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808034A0:
    // 0x808034A0: and         $v1, $a0, $v1
    ctx->r3 = ctx->r4 & ctx->r3;
    // 0x808034A4: bne         $v1, $zero, L_808035E4
    if (ctx->r3 != 0) {
        // 0x808034A8: nop
    
            goto L_808035E4;
    }
    // 0x808034A8: nop

    // 0x808034AC: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x808034B0: nop

    // 0x808034B4: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808034B8: nop

    // 0x808034BC: bc1t        L_80803530
    if (c1cs) {
        // 0x808034C0: nop
    
            goto L_80803530;
    }
    // 0x808034C0: nop

    // 0x808034C4: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x808034C8: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x808034CC: nop

    // 0x808034D0: bc1t        L_80803544
    if (c1cs) {
        // 0x808034D4: nop
    
            goto L_80803544;
    }
    // 0x808034D4: nop

L_808034D8:
    // 0x808034D8: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x808034DC: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808034E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034E4: lwc1        $f10, 0x58F8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x808034E8: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808034EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034F0: lwc1        $f12, 0x58A0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x808034F4: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x808034F8: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808034FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803500: lwc1        $f12, 0x58C4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x80803504: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x80803508: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080350C: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803510: lwc1        $f12, 0x5980($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x80803514: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803518: lwc1        $f14, 0x5984($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x8080351C: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x80803520: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803524: add.s       $f2, $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x80803528: j           L_808035E4
    // 0x8080352C: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_808035E4;
    // 0x8080352C: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803530:
    // 0x80803530: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803534: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803538: nop

    // 0x8080353C: bc1f        L_808034D8
    if (!c1cs) {
        // 0x80803540: nop
    
            goto L_808034D8;
    }
    // 0x80803540: nop

L_80803544:
    // 0x80803544: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x80803548: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x8080354C: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x80803550: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803554: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803558: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080355C: lwc1        $f10, 0x58F8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x80803560: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803564: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803568: lwc1        $f14, 0x58A0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x8080356C: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x80803570: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803574: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803578: lwc1        $f14, 0x58C4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x8080357C: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x80803580: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803584: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803588: lwc1        $f14, 0x5940($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X5940);
    // 0x8080358C: lwc1        $f16, 0x5980($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x80803590: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803594: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803598: lwc1        $f18, 0x5984($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x8080359C: add.s       $f10, $f10, $f18
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f18.fl;
    // 0x808035A0: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808035A4: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x808035A8: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808035AC: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808035B0: nop

    // 0x808035B4: bc1f        L_808035D8
    if (!c1cs) {
        // 0x808035B8: sub.s       $f10, $f14, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_808035D8;
    }
    // 0x808035B8: sub.s       $f10, $f14, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x808035BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035C0: lwc1        $f0, 0x58E0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x808035C4: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808035C8: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808035CC: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808035D0: j           L_808035E4
    // 0x808035D4: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
        goto L_808035E4;
    // 0x808035D4: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
L_808035D8:
    // 0x808035D8: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808035DC: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808035E0: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
L_808035E4:
    // 0x808035E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035E8: lwc1        $f0, 0x5974($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5974);
    // 0x808035EC: div.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = DIV_S(ctx->f10.fl, ctx->f0.fl);
    // 0x808035F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035F4: lwc1        $f0, 0x5990($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5990);
    // 0x808035F8: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x808035FC: nop

    // 0x80803600: bc1f        L_8080360C
    if (!c1cs) {
        // 0x80803604: nop
    
            goto L_8080360C;
    }
    // 0x80803604: nop

    // 0x80803608: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080360C:
    // 0x8080360C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803610: lwc1        $f2, 0x591C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x80803614: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803618: nop

    // 0x8080361C: bc1f        L_80803628
    if (!c1cs) {
        // 0x80803620: nop
    
            goto L_80803628;
    }
    // 0x80803620: nop

    // 0x80803624: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803628:
    // 0x80803628: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080362C: swc1        $f0, 0x5C6C($at)
    MEM_W(0X5C6C, ctx->r1) = ctx->f0.u32l;
    // 0x80803630: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803634: lwc1        $f0, 0x5958($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5958);
    // 0x80803638: c.ule.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x8080363C: nop

    // 0x80803640: bc1f        L_808036D8
    if (!c1cs) {
        // 0x80803644: nop
    
            goto L_808036D8;
    }
    // 0x80803644: nop

    // 0x80803648: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x8080364C: bne         $at, $zero, L_808036EC
    if (ctx->r1 != 0) {
        // 0x80803650: mov.s       $f10, $f28
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
            goto L_808036EC;
    }
    // 0x80803650: mov.s       $f10, $f28
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
L_80803654:
    // 0x80803654: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80803658: nop

    // 0x8080365C: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803660: nop

    // 0x80803664: bc1t        L_808037E4
    if (c1cs) {
        // 0x80803668: nop
    
            goto L_808037E4;
    }
    // 0x80803668: nop

    // 0x8080366C: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x80803670: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803674: nop

    // 0x80803678: bc1t        L_808037F8
    if (c1cs) {
        // 0x8080367C: nop
    
            goto L_808037F8;
    }
    // 0x8080367C: nop

L_80803680:
    // 0x80803680: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80803684: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803688: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080368C: lwc1        $f4, 0x58F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x80803690: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803694: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803698: lwc1        $f8, 0x58A0($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x8080369C: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808036A0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036A8: lwc1        $f8, 0x58C4($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x808036AC: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808036B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036B4: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036B8: lwc1        $f8, 0x5980($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x808036BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036C0: lwc1        $f12, 0x5984($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x808036C4: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x808036C8: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036CC: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x808036D0: j           L_808036F0
    // 0x808036D4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_808036F0;
    // 0x808036D4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808036D8:
    // 0x808036D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036DC: lwc1        $f0, 0x5900($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5900);
    // 0x808036E0: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x808036E4: beq         $at, $zero, L_80803654
    if (ctx->r1 == 0) {
        // 0x808036E8: add.s       $f10, $f28, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_80803654;
    }
    // 0x808036E8: add.s       $f10, $f28, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
L_808036EC:
    // 0x808036EC: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_808036F0:
    // 0x808036F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036F4: lwc1        $f2, 0x5974($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5974);
    // 0x808036F8: div.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808036FC: add.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f10.fl + ctx->f0.fl;
    // 0x80803700: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803704: lwc1        $f0, 0x58D0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58D0);
    // 0x80803708: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x8080370C: nop

    // 0x80803710: bc1f        L_8080371C
    if (!c1cs) {
        // 0x80803714: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_8080371C;
    }
    // 0x80803714: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803718: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080371C:
    // 0x8080371C: lwc1        $f2, 0x58E4($v1)
    ctx->f2.u32l = MEM_W(ctx->r3, 0X58E4);
    // 0x80803720: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803724: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803728: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080372C: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    // 0x80803730: sw          $a1, 0x5B50($a0)
    MEM_W(0X5B50, ctx->r4) = ctx->r5;
    // 0x80803734: sb          $zero, 0x5C80($v1)
    MEM_B(0X5C80, ctx->r3) = 0;
    // 0x80803738: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080373C: nop

    // 0x80803740: bc1f        L_8080374C
    if (!c1cs) {
        // 0x80803744: sw          $a1, 0x5B54($at)
        MEM_W(0X5B54, ctx->r1) = ctx->r5;
            goto L_8080374C;
    }
    // 0x80803744: sw          $a1, 0x5B54($at)
    MEM_W(0X5B54, ctx->r1) = ctx->r5;
    // 0x80803748: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080374C:
    // 0x8080374C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803750: swc1        $f0, 0x5C70($at)
    MEM_W(0X5C70, ctx->r1) = ctx->f0.u32l;
    // 0x80803754: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803758: sw          $zero, 0x5C84($at)
    MEM_W(0X5C84, ctx->r1) = 0;
    // 0x8080375C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803760:
    // 0x80803760: beq         $v0, $zero, L_80803774
    if (ctx->r2 == 0) {
        // 0x80803764: swc1        $f22, 0x44($sp)
        MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
            goto L_80803774;
    }
    // 0x80803764: swc1        $f22, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
    // 0x80803768: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080376C: j           L_808037C4
    // 0x80803770: sb          $zero, 0x5C74($at)
    MEM_B(0X5C74, ctx->r1) = 0;
        goto L_808037C4;
    // 0x80803770: sb          $zero, 0x5C74($at)
    MEM_B(0X5C74, ctx->r1) = 0;
L_80803774:
    // 0x80803774: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803778: lbu         $at, 0x5C74($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C74);
    // 0x8080377C: and         $at, $v1, $at
    ctx->r1 = ctx->r3 & ctx->r1;
    // 0x80803780: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80803784: bne         $at, $v0, L_808037C4
    if (ctx->r1 != ctx->r2) {
        // 0x80803788: nop
    
            goto L_808037C4;
    }
    // 0x80803788: nop

    // 0x8080378C: add.s       $f0, $f24, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f24.fl + ctx->f24.fl;
    // 0x80803790: c.ole.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803794: nop

    // 0x80803798: bc1t        L_808038F4
    if (c1cs) {
        // 0x8080379C: mov.s       $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
            goto L_808038F4;
    }
    // 0x8080379C: mov.s       $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
    // 0x808037A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037A4: lwc1        $f2, 0x593C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X593C);
    // 0x808037A8: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x808037AC: nop

    // 0x808037B0: bc1t        L_8080388C
    if (c1cs) {
        // 0x808037B4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_8080388C;
    }
    // 0x808037B4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808037B8: lwc1        $f8, 0x597C($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x808037BC: j           L_808038F4
    // 0x808037C0: nop

        goto L_808038F4;
    // 0x808037C0: nop

L_808037C4:
    // 0x808037C4: beq         $v1, $zero, L_80803FF4
    if (ctx->r3 == 0) {
        // 0x808037C8: nop
    
            goto L_80803FF4;
    }
    // 0x808037C8: nop

    // 0x808037CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037D0: lwc1        $f0, 0x596C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X596C);
    // 0x808037D4: add.s       $f18, $f30, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f18.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808037D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037DC: j           L_80804020
    // 0x808037E0: lwc1        $f8, 0x5C68($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5C68);
        goto L_80804020;
    // 0x808037E0: lwc1        $f8, 0x5C68($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5C68);
L_808037E4:
    // 0x808037E4: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x808037E8: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x808037EC: nop

    // 0x808037F0: bc1f        L_80803680
    if (!c1cs) {
        // 0x808037F4: nop
    
            goto L_80803680;
    }
    // 0x808037F4: nop

L_808037F8:
    // 0x808037F8: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x808037FC: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80803800: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x80803804: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803808: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080380C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803810: lwc1        $f8, 0x58F8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x80803814: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803818: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080381C: lwc1        $f14, 0x58A0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x80803820: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803824: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803828: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080382C: lwc1        $f14, 0x58C4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x80803830: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803834: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803838: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080383C: lwc1        $f14, 0x5940($v1)
    ctx->f14.u32l = MEM_W(ctx->r3, 0X5940);
    // 0x80803840: lwc1        $f16, 0x5980($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x80803844: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803848: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x8080384C: lwc1        $f18, 0x5984($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x80803850: add.s       $f8, $f8, $f18
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f18.fl;
    // 0x80803854: mul.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803858: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x8080385C: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803860: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803864: nop

    // 0x80803868: bc1f        L_80803A88
    if (!c1cs) {
        // 0x8080386C: sub.s       $f0, $f14, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_80803A88;
    }
    // 0x8080386C: sub.s       $f0, $f14, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x80803870: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803874: lwc1        $f2, 0x58E0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x80803878: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x8080387C: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803880: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803884: j           L_808036F0
    // 0x80803888: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_808036F0;
    // 0x80803888: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_8080388C:
    // 0x8080388C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803890: lwc1        $f2, 0x58DC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58DC);
    // 0x80803894: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803898: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080389C: lwc1        $f2, 0x58FC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58FC);
    // 0x808038A0: div.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808038A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038A8: lwc1        $f4, 0x58B4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58B4);
    // 0x808038AC: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808038B0: lwc1        $f8, 0x597C($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x808038B4: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808038B8: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808038BC: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x808038C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038C4: lwc1        $f4, 0x58E8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58E8);
    // 0x808038C8: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808038CC: mul.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x808038D0: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x808038D4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808038D8: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x808038DC: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808038E0: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808038E4: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808038E8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808038EC: div.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f0.fl);
    // 0x808038F0: sub.s       $f8, $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f0.fl;
L_808038F4:
    // 0x808038F4: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x808038F8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808038FC: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80803900: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803904: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x80803908: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x8080390C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803910: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803914: nop

    // 0x80803918: bc1f        L_80803928
    if (!c1cs) {
        // 0x8080391C: nop
    
            goto L_80803928;
    }
    // 0x8080391C: nop

    // 0x80803920: j           L_8080392C
    // 0x80803924: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
        goto L_8080392C;
    // 0x80803924: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
L_80803928:
    // 0x80803928: sqrt.s      $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = sqrtf(ctx->f0.fl);
L_8080392C:
    // 0x8080392C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80803930: c.eq.s      $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f14.fl == ctx->f6.fl;
    // 0x80803934: nop

    // 0x80803938: bc1f        L_80803944
    if (!c1cs) {
        // 0x8080393C: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80803944;
    }
    // 0x8080393C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803940: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803944:
    // 0x80803944: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803948: lwc1        $f0, 0x596C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X596C);
    // 0x8080394C: add.s       $f30, $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803950: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803954: sub.s       $f12, $f0, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80803958: c.eq.s      $f12, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f12.fl == ctx->f6.fl;
    // 0x8080395C: nop

    // 0x80803960: bc1f        L_8080396C
    if (!c1cs) {
        // 0x80803964: nop
    
            goto L_8080396C;
    }
    // 0x80803964: nop

    // 0x80803968: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8080396C:
    // 0x8080396C: and         $v0, $v1, $v0
    ctx->r2 = ctx->r3 & ctx->r2;
    // 0x80803970: bne         $v0, $zero, L_80803AA0
    if (ctx->r2 != 0) {
        // 0x80803974: nop
    
            goto L_80803AA0;
    }
    // 0x80803974: nop

    // 0x80803978: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x8080397C: nop

    // 0x80803980: c.olt.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x80803984: nop

    // 0x80803988: bc1t        L_80803998
    if (c1cs) {
        // 0x8080398C: nop
    
            goto L_80803998;
    }
    // 0x8080398C: nop

    // 0x80803990: j           L_8080399C
    // 0x80803994: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_8080399C;
    // 0x80803994: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80803998:
    // 0x80803998: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_8080399C:
    // 0x8080399C: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x808039A0: nop

    // 0x808039A4: bc1f        L_80803A30
    if (!c1cs) {
        // 0x808039A8: nop
    
            goto L_80803A30;
    }
    // 0x808039A8: nop

    // 0x808039AC: mov.s       $f22, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 16);
    ctx->f22.fl = ctx->f16.fl;
    // 0x808039B0: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808039B4: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808039B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039BC: lwc1        $f4, 0x58F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x808039C0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808039C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039C8: lwc1        $f6, 0x58A0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x808039CC: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808039D0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808039D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039D8: lwc1        $f6, 0x58C4($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x808039DC: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808039E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039E4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808039E8: lwc1        $f6, 0x5940($v1)
    ctx->f6.u32l = MEM_W(ctx->r3, 0X5940);
    // 0x808039EC: lwc1        $f16, 0x5980($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x808039F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039F4: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808039F8: lwc1        $f18, 0x5984($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x808039FC: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x80803A00: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803A04: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803A08: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803A0C: c.ult.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x80803A10: nop

    // 0x80803A14: bc1f        L_80803A9C
    if (!c1cs) {
        // 0x80803A18: sub.s       $f6, $f6, $f0
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_80803A9C;
    }
    // 0x80803A18: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803A1C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A20: lwc1        $f0, 0x58E0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x80803A24: add.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f0.fl;
    // 0x80803A28: j           L_80803AA0
    // 0x80803A2C: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
        goto L_80803AA0;
    // 0x80803A2C: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_80803A30:
    // 0x80803A30: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803A34: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803A38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A3C: lwc1        $f4, 0x58F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x80803A40: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803A44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A48: lwc1        $f6, 0x58A0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x80803A4C: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803A50: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803A54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A58: lwc1        $f6, 0x58C4($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x80803A5C: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803A60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A64: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803A68: lwc1        $f6, 0x5980($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x80803A6C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A70: lwc1        $f10, 0x5984($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x80803A74: add.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f10.fl;
    // 0x80803A78: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803A7C: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x80803A80: j           L_80803AA0
    // 0x80803A84: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803AA0;
    // 0x80803A84: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803A88:
    // 0x80803A88: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803A8C: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803A90: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803A94: j           L_808036F0
    // 0x80803A98: nop

        goto L_808036F0;
    // 0x80803A98: nop

L_80803A9C:
    // 0x80803A9C: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_80803AA0:
    // 0x80803AA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AA4: lwc1        $f0, 0x5974($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5974);
    // 0x80803AA8: div.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80803AAC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AB0: lwc1        $f6, 0x5990($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5990);
    // 0x80803AB4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AB8: lwc1        $f2, 0x5958($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5958);
    // 0x80803ABC: c.ule.s     $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f28.fl <= ctx->f2.fl;
    // 0x80803AC0: nop

    // 0x80803AC4: bc1t        L_80803ADC
    if (c1cs) {
        // 0x80803AC8: nop
    
            goto L_80803ADC;
    }
    // 0x80803AC8: nop

    // 0x80803ACC: mov.s       $f4, $f28
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 28);
    ctx->f4.fl = ctx->f28.fl;
    // 0x80803AD0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AD4: lwc1        $f2, 0x5900($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5900);
    // 0x80803AD8: add.s       $f28, $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f2.fl;
L_80803ADC:
    // 0x80803ADC: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803AE0: nop

    // 0x80803AE4: bc1f        L_80803AF0
    if (!c1cs) {
        // 0x80803AE8: nop
    
            goto L_80803AF0;
    }
    // 0x80803AE8: nop

    // 0x80803AEC: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_80803AF0:
    // 0x80803AF0: swc1        $f26, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f26.u32l;
    // 0x80803AF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AF8: lwc1        $f0, 0x591C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x80803AFC: c.ult.s     $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f6.fl < ctx->f0.fl;
    // 0x80803B00: nop

    // 0x80803B04: bc1f        L_80803B10
    if (!c1cs) {
        // 0x80803B08: nop
    
            goto L_80803B10;
    }
    // 0x80803B08: nop

    // 0x80803B0C: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_80803B10:
    // 0x80803B10: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803B14: swc1        $f16, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->f16.u32l;
    // 0x80803B18: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x80803B1C: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803B20: bne         $at, $zero, L_80803C2C
    if (ctx->r1 != 0) {
        // 0x80803B24: mov.s       $f26, $f10
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
            goto L_80803C2C;
    }
    // 0x80803B24: mov.s       $f26, $f10
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
    // 0x80803B28: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x80803B2C: nop

    // 0x80803B30: c.olt.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803B34: nop

    // 0x80803B38: bc1t        L_80803B48
    if (c1cs) {
        // 0x80803B3C: nop
    
            goto L_80803B48;
    }
    // 0x80803B3C: nop

    // 0x80803B40: j           L_80803B4C
    // 0x80803B44: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_80803B4C;
    // 0x80803B44: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80803B48:
    // 0x80803B48: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_80803B4C:
    // 0x80803B4C: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x80803B50: nop

    // 0x80803B54: bc1f        L_80803BD8
    if (!c1cs) {
        // 0x80803B58: nop
    
            goto L_80803BD8;
    }
    // 0x80803B58: nop

    // 0x80803B5C: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80803B60: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803B64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B68: lwc1        $f4, 0x58F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x80803B6C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803B70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B74: lwc1        $f6, 0x58A0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x80803B78: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803B7C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803B80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B84: lwc1        $f6, 0x58C4($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x80803B88: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803B8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B90: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803B94: lwc1        $f6, 0x5940($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X5940);
    // 0x80803B98: lwc1        $f14, 0x5980($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x80803B9C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BA0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803BA4: lwc1        $f18, 0x5984($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x80803BA8: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x80803BAC: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803BB0: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80803BB4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803BB8: c.ult.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803BBC: nop

    // 0x80803BC0: bc1f        L_80803C2C
    if (!c1cs) {
        // 0x80803BC4: sub.s       $f26, $f6, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_80803C2C;
    }
    // 0x80803BC4: sub.s       $f26, $f6, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803BC8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BCC: lwc1        $f0, 0x58E0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x80803BD0: j           L_80803C2C
    // 0x80803BD4: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
        goto L_80803C2C;
    // 0x80803BD4: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
L_80803BD8:
    // 0x80803BD8: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803BDC: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803BE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BE4: lwc1        $f4, 0x58F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58F8);
    // 0x80803BE8: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803BEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BF0: lwc1        $f6, 0x58A0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58A0);
    // 0x80803BF4: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803BF8: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803BFC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C00: lwc1        $f6, 0x58C4($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X58C4);
    // 0x80803C04: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803C08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C0C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803C10: lwc1        $f6, 0x5980($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5980);
    // 0x80803C14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C18: lwc1        $f12, 0x5984($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5984);
    // 0x80803C1C: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803C20: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803C24: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x80803C28: mul.s       $f26, $f0, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f26.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803C2C:
    // 0x80803C2C: swc1        $f30, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f30.u32l;
    // 0x80803C30: swc1        $f20, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f20.u32l;
    // 0x80803C34: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80803C38: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803C3C: lwc1        $f30, 0x5C68($v0)
    ctx->f30.u32l = MEM_W(ctx->r2, 0X5C68);
    // 0x80803C40: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803C44: sub.s       $f14, $f0, $f30
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f14.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80803C48: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C4C: lwc1        $f22, 0x5968($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5968);
    // 0x80803C50: div.s       $f4, $f14, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f14.fl, ctx->f22.fl);
    // 0x80803C54: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803C58: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803C5C: lwc1        $f24, 0x5B50($v1)
    ctx->f24.u32l = MEM_W(ctx->r3, 0X5B50);
    // 0x80803C60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C64: lwc1        $f16, 0x597C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80803C68: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803C6C: sub.s       $f0, $f16, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f16.fl - ctx->f24.fl;
    // 0x80803C70: mfc1        $a3, $f2
    ctx->r7 = (int32_t)ctx->f2.u32l;
    // 0x80803C74: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803C78: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C7C: lwc1        $f6, 0x5974($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5974);
    // 0x80803C80: lwc1        $f20, 0x5C6C($a0)
    ctx->f20.u32l = MEM_W(ctx->r4, 0X5C6C);
    // 0x80803C84: lwc1        $f18, 0x5B54($a1)
    ctx->f18.u32l = MEM_W(ctx->r5, 0X5B54);
    // 0x80803C88: mtc1        $a3, $f2
    ctx->f2.u32l = ctx->r7;
    // 0x80803C8C: nop

    // 0x80803C90: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803C94: div.s       $f6, $f26, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = DIV_S(ctx->f26.fl, ctx->f6.fl);
    // 0x80803C98: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803C9C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CA0: lwc1        $f12, 0x58D0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58D0);
    // 0x80803CA4: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803CA8: nop

    // 0x80803CAC: bc1f        L_80803CC4
    if (!c1cs) {
        // 0x80803CB0: add.s       $f28, $f28, $f6
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_80803CC4;
    }
    // 0x80803CB0: add.s       $f28, $f28, $f6
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x80803CB4: addiu       $at, $a3, -0x1
    ctx->r1 = ADD32(ctx->r7, -0X1);
    // 0x80803CB8: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803CBC: nop

    // 0x80803CC0: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803CC4:
    // 0x80803CC4: mul.s       $f6, $f0, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803CC8: sub.s       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x80803CCC: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803CD0: lwc1        $f26, 0x5900($a2)
    ctx->f26.u32l = MEM_W(ctx->r6, 0X5900);
    // 0x80803CD4: c.ule.s     $f28, $f12
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f28.fl <= ctx->f12.fl;
    // 0x80803CD8: nop

    // 0x80803CDC: bc1f        L_80803CE8
    if (!c1cs) {
        // 0x80803CE0: sub.s       $f0, $f0, $f20
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
            goto L_80803CE8;
    }
    // 0x80803CE0: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80803CE4: mov.s       $f12, $f28
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 28);
    ctx->f12.fl = ctx->f28.fl;
L_80803CE8:
    // 0x80803CE8: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803CEC: mul.s       $f28, $f4, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80803CF0: add.s       $f4, $f6, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f6.fl + ctx->f24.fl;
    // 0x80803CF4: swc1        $f4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f4.u32l;
    // 0x80803CF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CFC: lwc1        $f4, 0x58E4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58E4);
    // 0x80803D00: c.ult.s     $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f12.fl < ctx->f4.fl;
    // 0x80803D04: nop

    // 0x80803D08: bc1f        L_80803D14
    if (!c1cs) {
        // 0x80803D0C: mul.s       $f2, $f2, $f26
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
            goto L_80803D14;
    }
    // 0x80803D0C: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803D10: mov.s       $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    ctx->f12.fl = ctx->f4.fl;
L_80803D14:
    // 0x80803D14: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803D18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D1C: lwc1        $f4, 0x5C70($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5C70);
    // 0x80803D20: sub.s       $f6, $f12, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f4.fl;
    // 0x80803D24: mul.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f8.fl);
    // 0x80803D28: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80803D2C: add.s       $f24, $f6, $f4
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f24.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x80803D30: add.s       $f6, $f28, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f6.fl = ctx->f28.fl + ctx->f18.fl;
    // 0x80803D34: add.s       $f28, $f0, $f20
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f28.fl = ctx->f0.fl + ctx->f20.fl;
    // 0x80803D38: lui         $a3, 0x8080
    ctx->r7 = S32(0X8080 << 16);
    // 0x80803D3C: lwc1        $f0, 0x5C84($a3)
    ctx->f0.u32l = MEM_W(ctx->r7, 0X5C84);
    // 0x80803D40: mul.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803D44: sub.s       $f20, $f0, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f0.fl - ctx->f4.fl;
    // 0x80803D48: swc1        $f20, 0x5C84($a3)
    MEM_W(0X5C84, ctx->r7) = ctx->f20.u32l;
    // 0x80803D4C: swc1        $f28, 0x5C6C($a0)
    MEM_W(0X5C6C, ctx->r4) = ctx->f28.u32l;
    // 0x80803D50: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803D54: swc1        $f0, 0x5B50($v1)
    MEM_W(0X5B50, ctx->r3) = ctx->f0.u32l;
    // 0x80803D58: swc1        $f6, 0x5B54($a1)
    MEM_W(0X5B54, ctx->r5) = ctx->f6.u32l;
    // 0x80803D5C: c.olt.s     $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f2.fl < ctx->f10.fl;
    // 0x80803D60: nop

    // 0x80803D64: bc1t        L_80803D74
    if (c1cs) {
        // 0x80803D68: swc1        $f24, 0x5C70($at)
        MEM_W(0X5C70, ctx->r1) = ctx->f24.u32l;
            goto L_80803D74;
    }
    // 0x80803D68: swc1        $f24, 0x5C70($at)
    MEM_W(0X5C70, ctx->r1) = ctx->f24.u32l;
    // 0x80803D6C: j           L_80803D78
    // 0x80803D70: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
        goto L_80803D78;
    // 0x80803D70: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803D74:
    // 0x80803D74: add.s       $f0, $f2, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f22.fl;
L_80803D78:
    // 0x80803D78: lwc1        $f14, 0x5958($a2)
    ctx->f14.u32l = MEM_W(ctx->r6, 0X5958);
    // 0x80803D7C: c.olt.s     $f2, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f2.fl < ctx->f22.fl;
    // 0x80803D80: nop

    // 0x80803D84: bc1t        L_80803D90
    if (c1cs) {
        // 0x80803D88: nop
    
            goto L_80803D90;
    }
    // 0x80803D88: nop

    // 0x80803D8C: add.s       $f0, $f2, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f26.fl;
L_80803D90:
    // 0x80803D90: c.ule.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80803D94: nop

    // 0x80803D98: bc1t        L_80803DA4
    if (c1cs) {
        // 0x80803D9C: nop
    
            goto L_80803DA4;
    }
    // 0x80803D9C: nop

    // 0x80803DA0: add.s       $f0, $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f26.fl;
L_80803DA4:
    // 0x80803DA4: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803DA8: add.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f30.fl;
    // 0x80803DAC: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803DB0: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803DB4: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803DB8: nop

    // 0x80803DBC: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803DC0: nop

    // 0x80803DC4: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803DC8: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803DCC: nop

    // 0x80803DD0: bc1f        L_80803DE8
    if (!c1cs) {
        // 0x80803DD4: nop
    
            goto L_80803DE8;
    }
    // 0x80803DD4: nop

    // 0x80803DD8: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803DDC: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803DE0: nop

    // 0x80803DE4: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803DE8:
    // 0x80803DE8: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803DEC: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803DF0: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803DF4: nop

    // 0x80803DF8: bc1t        L_80803E08
    if (c1cs) {
        // 0x80803DFC: nop
    
            goto L_80803E08;
    }
    // 0x80803DFC: nop

    // 0x80803E00: j           L_80803E0C
    // 0x80803E04: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803E0C;
    // 0x80803E04: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803E08:
    // 0x80803E08: add.s       $f8, $f0, $f22
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f22.fl;
L_80803E0C:
    // 0x80803E0C: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803E10: nop

    // 0x80803E14: bc1t        L_80803E20
    if (c1cs) {
        // 0x80803E18: nop
    
            goto L_80803E20;
    }
    // 0x80803E18: nop

    // 0x80803E1C: add.s       $f8, $f0, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f26.fl;
L_80803E20:
    // 0x80803E20: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803E24: sub.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f8.fl;
    // 0x80803E28: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803E2C: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803E30: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803E34: nop

    // 0x80803E38: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803E3C: nop

    // 0x80803E40: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803E44: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803E48: nop

    // 0x80803E4C: bc1f        L_80803E64
    if (!c1cs) {
        // 0x80803E50: nop
    
            goto L_80803E64;
    }
    // 0x80803E50: nop

    // 0x80803E54: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803E58: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803E5C: nop

    // 0x80803E60: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803E64:
    // 0x80803E64: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803E68: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803E6C: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803E70: nop

    // 0x80803E74: bc1t        L_80803E84
    if (c1cs) {
        // 0x80803E78: swc1        $f8, 0x5C68($v0)
        MEM_W(0X5C68, ctx->r2) = ctx->f8.u32l;
            goto L_80803E84;
    }
    // 0x80803E78: swc1        $f8, 0x5C68($v0)
    MEM_W(0X5C68, ctx->r2) = ctx->f8.u32l;
    // 0x80803E7C: j           L_80803E88
    // 0x80803E80: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
        goto L_80803E88;
    // 0x80803E80: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
L_80803E84:
    // 0x80803E84: add.s       $f18, $f0, $f22
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f22.fl;
L_80803E88:
    // 0x80803E88: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803E8C: nop

    // 0x80803E90: bc1t        L_80803E9C
    if (c1cs) {
        // 0x80803E94: nop
    
            goto L_80803E9C;
    }
    // 0x80803E94: nop

    // 0x80803E98: add.s       $f18, $f0, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f26.fl;
L_80803E9C:
    // 0x80803E9C: c.ule.s     $f18, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f18.fl <= ctx->f14.fl;
    // 0x80803EA0: nop

    // 0x80803EA4: bc1f        L_80803EF0
    if (!c1cs) {
        // 0x80803EA8: nop
    
            goto L_80803EF0;
    }
    // 0x80803EA8: nop

    // 0x80803EAC: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803EB0: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803EB4: nop

    // 0x80803EB8: bc1f        L_80803F08
    if (!c1cs) {
        // 0x80803EBC: nop
    
            goto L_80803F08;
    }
    // 0x80803EBC: nop

L_80803EC0:
    // 0x80803EC0: neg.s       $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = -ctx->f18.fl;
    // 0x80803EC4: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803EC8: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803ECC: nop

    // 0x80803ED0: bc1t        L_80803F1C
    if (c1cs) {
        // 0x80803ED4: nop
    
            goto L_80803F1C;
    }
    // 0x80803ED4: nop

L_80803ED8:
    // 0x80803ED8: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803EDC: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803EE0: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803EE4: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803EE8: j           L_80804020
    // 0x80803EEC: nop

        goto L_80804020;
    // 0x80803EEC: nop

L_80803EF0:
    // 0x80803EF0: add.s       $f18, $f18, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f26.fl;
    // 0x80803EF4: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803EF8: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803EFC: nop

    // 0x80803F00: bc1t        L_80803EC0
    if (c1cs) {
        // 0x80803F04: nop
    
            goto L_80803EC0;
    }
    // 0x80803F04: nop

L_80803F08:
    // 0x80803F08: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803F0C: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803F10: nop

    // 0x80803F14: bc1f        L_80803ED8
    if (!c1cs) {
        // 0x80803F18: nop
    
            goto L_80803ED8;
    }
    // 0x80803F18: nop

L_80803F1C:
    // 0x80803F1C: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
    // 0x80803F20: sub.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f28.fl;
    // 0x80803F24: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803F28: nop

    // 0x80803F2C: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803F30: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803F34: bc1f        L_80803F40
    if (!c1cs) {
        // 0x80803F38: nop
    
            goto L_80803F40;
    }
    // 0x80803F38: nop

    // 0x80803F3C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803F40:
    // 0x80803F40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F44: lwc1        $f2, 0x597C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80803F48: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803F4C: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803F50: bc1f        L_8080400C
    if (!c1cs) {
        // 0x80803F54: nop
    
            goto L_8080400C;
    }
    // 0x80803F54: nop

    // 0x80803F58: sub.s       $f0, $f12, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f12.fl - ctx->f24.fl;
    // 0x80803F5C: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803F60: nop

    // 0x80803F64: bc1f        L_80803F70
    if (!c1cs) {
        // 0x80803F68: nop
    
            goto L_80803F70;
    }
    // 0x80803F68: nop

    // 0x80803F6C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803F70:
    // 0x80803F70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F74: lwc1        $f2, 0x597C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80803F78: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803F7C: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803F80: bc1f        L_8080401C
    if (!c1cs) {
        // 0x80803F84: nop
    
            goto L_8080401C;
    }
    // 0x80803F84: nop

    // 0x80803F88: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803F8C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80803F90: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803F94: nop

    // 0x80803F98: bc1f        L_80803FA4
    if (!c1cs) {
        // 0x80803F9C: nop
    
            goto L_80803FA4;
    }
    // 0x80803F9C: nop

    // 0x80803FA0: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803FA4:
    // 0x80803FA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FA8: lwc1        $f2, 0x58D4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58D4);
    // 0x80803FAC: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803FB0: nop

    // 0x80803FB4: bc1f        L_80805020
    if (!c1cs) {
        // 0x80803FB8: nop
    
            goto L_80805020;
    }
    // 0x80803FB8: nop

    // 0x80803FBC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FC0: lwc1        $f0, 0x597C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80803FC4: c.ult.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80803FC8: nop

    // 0x80803FCC: bc1f        L_8080502C
    if (!c1cs) {
        // 0x80803FD0: nop
    
            goto L_8080502C;
    }
    // 0x80803FD0: nop

    // 0x80803FD4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FD8: lwc1        $f0, 0x5920($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5920);
    // 0x80803FDC: c.ole.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl <= ctx->f0.fl;
    // 0x80803FE0: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803FE4: bc1t        L_80804020
    if (c1cs) {
        // 0x80803FE8: nop
    
            goto L_80804020;
    }
    // 0x80803FE8: nop

    // 0x80803FEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FF0: sb          $zero, 0x5C64($at)
    MEM_B(0X5C64, ctx->r1) = 0;
L_80803FF4:
    // 0x80803FF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FF8: sb          $zero, 0x5C74($at)
    MEM_B(0X5C74, ctx->r1) = 0;
    // 0x80803FFC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804000: lwc1        $f22, 0x597C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80804004: j           L_80804F90
    // 0x80804008: nop

        goto L_80804F90;
    // 0x80804008: nop

L_8080400C:
    // 0x8080400C: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804010: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804014: j           L_80804020
    // 0x80804018: nop

        goto L_80804020;
    // 0x80804018: nop

L_8080401C:
    // 0x8080401C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
L_80804020:
    // 0x80804020: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804024: lwc1        $f0, 0x58C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58C8);
    // 0x80804028: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x8080402C: mul.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80804030: mul.s       $f0, $f0, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f24.fl);
    // 0x80804034: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80804038: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080403C: lwc1        $f10, 0x5968($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5968);
    // 0x80804040: div.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = DIV_S(ctx->f0.fl, ctx->f10.fl);
    // 0x80804044: trunc.w.s   $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    ctx->f4.u32l = TRUNC_W_S(ctx->f8.fl);
    // 0x80804048: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080404C: lwc1        $f12, 0x5900($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5900);
    // 0x80804050: mfc1        $v0, $f4
    ctx->r2 = (int32_t)ctx->f4.u32l;
    // 0x80804054: nop

    // 0x80804058: mtc1        $v0, $f4
    ctx->f4.u32l = ctx->r2;
    // 0x8080405C: nop

    // 0x80804060: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
    // 0x80804064: c.olt.s     $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f8.fl < ctx->f4.fl;
    // 0x80804068: nop

    // 0x8080406C: bc1f        L_80804084
    if (!c1cs) {
        // 0x80804070: mtc1        $zero, $f6
        ctx->f6.u32l = 0;
            goto L_80804084;
    }
    // 0x80804070: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80804074: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804078: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x8080407C: nop

    // 0x80804080: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
L_80804084:
    // 0x80804084: mul.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x80804088: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x8080408C: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80804090: nop

    // 0x80804094: bc1t        L_808040A4
    if (c1cs) {
        // 0x80804098: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808040A4;
    }
    // 0x80804098: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080409C: j           L_808040A8
    // 0x808040A0: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_808040A8;
    // 0x808040A0: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_808040A4:
    // 0x808040A4: add.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f10.fl;
L_808040A8:
    // 0x808040A8: lbu         $v0, 0x5C80($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X5C80);
    // 0x808040AC: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x808040B0: nop

    // 0x808040B4: bc1t        L_808040C0
    if (c1cs) {
        // 0x808040B8: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_808040C0;
    }
    // 0x808040B8: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808040BC: add.s       $f8, $f0, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f12.fl;
L_808040C0:
    // 0x808040C0: swc1        $f8, 0x5C68($v1)
    MEM_W(0X5C68, ctx->r3) = ctx->f8.u32l;
    // 0x808040C4: beq         $v0, $zero, L_80804204
    if (ctx->r2 == 0) {
        // 0x808040C8: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80804204;
    }
    // 0x808040C8: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x808040CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040D0: lwc1        $f0, 0x5C7C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5C7C);
    // 0x808040D4: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x808040D8: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x808040DC: nop

    // 0x808040E0: c.olt.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl < ctx->f14.fl;
    // 0x808040E4: nop

    // 0x808040E8: bc1f        L_808040F4
    if (!c1cs) {
        // 0x808040EC: nop
    
            goto L_808040F4;
    }
    // 0x808040EC: nop

    // 0x808040F0: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_808040F4:
    // 0x808040F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040F8: lwc1        $f4, 0x5904($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5904);
    // 0x808040FC: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80804100: nop

    // 0x80804104: bc1f        L_80804204
    if (!c1cs) {
        // 0x80804108: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80804204;
    }
    // 0x80804108: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x8080410C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804110: lwc1        $f0, 0x58BC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58BC);
    // 0x80804114: mul.s       $f0, $f24, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f0.fl);
    // 0x80804118: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080411C: lwc1        $f10, 0x5C78($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5C78);
    // 0x80804120: c.ole.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80804124: nop

    // 0x80804128: bc1t        L_808041BC
    if (c1cs) {
        // 0x8080412C: sub.s       $f12, $f18, $f10
        CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
            goto L_808041BC;
    }
    // 0x8080412C: sub.s       $f12, $f18, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
    // 0x80804130: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804134: lwc1        $f4, 0x593C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X593C);
    // 0x80804138: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x8080413C: nop

    // 0x80804140: bc1t        L_80804154
    if (c1cs) {
        // 0x80804144: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804154;
    }
    // 0x80804144: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804148: lwc1        $f14, 0x597C($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x8080414C: j           L_808041BC
    // 0x80804150: nop

        goto L_808041BC;
    // 0x80804150: nop

L_80804154:
    // 0x80804154: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804158: lwc1        $f4, 0x58DC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58DC);
    // 0x8080415C: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804160: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804164: lwc1        $f4, 0x58FC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58FC);
    // 0x80804168: div.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080416C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804170: lwc1        $f14, 0x58B4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58B4);
    // 0x80804174: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80804178: lwc1        $f16, 0x597C($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x8080417C: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804180: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80804184: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80804188: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080418C: lwc1        $f14, 0x58E8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58E8);
    // 0x80804190: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80804194: mul.s       $f4, $f14, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f14.fl, ctx->f4.fl);
    // 0x80804198: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x8080419C: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808041A0: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x808041A4: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808041A8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808041AC: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808041B0: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808041B4: div.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f16.fl, ctx->f0.fl);
    // 0x808041B8: sub.s       $f14, $f16, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = ctx->f16.fl - ctx->f0.fl;
L_808041BC:
    // 0x808041BC: mul.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808041C0: add.s       $f0, $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f10.fl;
    // 0x808041C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041C8: lwc1        $f4, 0x5904($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5904);
    // 0x808041CC: add.s       $f10, $f18, $f4
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f10.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x808041D0: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x808041D4: nop

    // 0x808041D8: bc1f        L_808041E4
    if (!c1cs) {
        // 0x808041DC: nop
    
            goto L_808041E4;
    }
    // 0x808041DC: nop

    // 0x808041E0: mov.s       $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    ctx->f10.fl = ctx->f0.fl;
L_808041E4:
    // 0x808041E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041E8: lwc1        $f4, 0x592C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X592C);
    // 0x808041EC: add.s       $f2, $f18, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x808041F0: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808041F4: nop

    // 0x808041F8: bc1t        L_80804204
    if (c1cs) {
        // 0x808041FC: nop
    
            goto L_80804204;
    }
    // 0x808041FC: nop

    // 0x80804200: mov.s       $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    ctx->f2.fl = ctx->f10.fl;
L_80804204:
    // 0x80804204: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804208: sub.s       $f12, $f8, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x8080420C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804210: lwc1        $f10, 0x5968($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5968);
    // 0x80804214: div.s       $f4, $f12, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804218: trunc.w.s   $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x8080421C: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
    // 0x80804220: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804224: mtc1        $v0, $f0
    ctx->f0.u32l = ctx->r2;
    // 0x80804228: nop

    // 0x8080422C: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
    // 0x80804230: lwc1        $f8, 0x5900($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5900);
    // 0x80804234: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80804238: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080423C: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80804240: c.olt.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl < ctx->f0.fl;
    // 0x80804244: nop

    // 0x80804248: bc1f        L_80804260
    if (!c1cs) {
        // 0x8080424C: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80804260;
    }
    // 0x8080424C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80804250: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804254: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x80804258: nop

    // 0x8080425C: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
L_80804260:
    // 0x80804260: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804264: swc1        $f18, 0x5C7C($a2)
    MEM_W(0X5C7C, ctx->r6) = ctx->f18.u32l;
    // 0x80804268: swc1        $f2, 0x5C78($a0)
    MEM_W(0X5C78, ctx->r4) = ctx->f2.u32l;
    // 0x8080426C: sb          $a1, 0x5C80($v1)
    MEM_B(0X5C80, ctx->r3) = ctx->r5;
    // 0x80804270: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804274: add.s       $f0, $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f12.fl;
    // 0x80804278: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x8080427C: nop

    // 0x80804280: bc1t        L_80804290
    if (c1cs) {
        // 0x80804284: swc1        $f2, 0x40($sp)
        MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
            goto L_80804290;
    }
    // 0x80804284: swc1        $f2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
    // 0x80804288: j           L_80804294
    // 0x8080428C: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
        goto L_80804294;
    // 0x8080428C: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
L_80804290:
    // 0x80804290: add.s       $f4, $f0, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f10.fl;
L_80804294:
    // 0x80804294: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80804298: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080429C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808042A0: lwc1        $f16, 0x5958($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5958);
    // 0x808042A4: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x808042A8: nop

    // 0x808042AC: bc1t        L_808042B8
    if (c1cs) {
        // 0x808042B0: lui         $a2, 0x8080
        ctx->r6 = S32(0X8080 << 16);
            goto L_808042B8;
    }
    // 0x808042B0: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808042B4: add.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f8.fl;
L_808042B8:
    // 0x808042B8: lwc1        $f10, 0x58C0($a2)
    ctx->f10.u32l = MEM_W(ctx->r6, 0X58C0);
    // 0x808042BC: lwc1        $f14, 0x58AC($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X58AC);
    // 0x808042C0: lwc1        $f12, 0x5940($a1)
    ctx->f12.u32l = MEM_W(ctx->r5, 0X5940);
    // 0x808042C4: lwc1        $f18, 0x5974($v1)
    ctx->f18.u32l = MEM_W(ctx->r3, 0X5974);
    // 0x808042C8: c.ule.s     $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f4.fl <= ctx->f16.fl;
    // 0x808042CC: nop

    // 0x808042D0: bc1t        L_808042DC
    if (c1cs) {
        // 0x808042D4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808042DC;
    }
    // 0x808042D4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808042D8: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
L_808042DC:
    // 0x808042DC: lwc1        $f0, 0x58A4($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X58A4);
    // 0x808042E0: mul.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f18.fl);
    // 0x808042E4: add.s       $f8, $f4, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x808042E8: add.s       $f14, $f8, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x808042EC: div.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f14.fl, ctx->f10.fl);
    // 0x808042F0: trunc.w.s   $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    ctx->f10.u32l = TRUNC_W_S(ctx->f14.fl);
    // 0x808042F4: mfc1        $v0, $f10
    ctx->r2 = (int32_t)ctx->f10.u32l;
    // 0x808042F8: nop

    // 0x808042FC: mtc1        $v0, $f10
    ctx->f10.u32l = ctx->r2;
    // 0x80804300: nop

    // 0x80804304: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
    // 0x80804308: c.olt.s     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f14.fl < ctx->f10.fl;
    // 0x8080430C: nop

    // 0x80804310: bc1f        L_80804328
    if (!c1cs) {
        // 0x80804314: nop
    
            goto L_80804328;
    }
    // 0x80804314: nop

    // 0x80804318: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x8080431C: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80804320: nop

    // 0x80804324: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
L_80804328:
    // 0x80804328: mul.s       $f0, $f10, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f10.fl, ctx->f0.fl);
    // 0x8080432C: add.s       $f10, $f0, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80804330: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80804334: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80804338: bc1t        L_80804358
    if (c1cs) {
        // 0x8080433C: swc1        $f6, 0x30($sp)
        MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
            goto L_80804358;
    }
    // 0x8080433C: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80804340: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80804344: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80804348: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080434C: lwc1        $f0, 0x58AC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x80804350: j           L_80804390
    // 0x80804354: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80804390;
    // 0x80804354: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80804358:
    // 0x80804358: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080435C: lwc1        $f0, 0x5988($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5988);
    // 0x80804360: c.ult.s     $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f10.fl < ctx->f0.fl;
    // 0x80804364: nop

    // 0x80804368: bc1f        L_80804388
    if (!c1cs) {
        // 0x8080436C: nop
    
            goto L_80804388;
    }
    // 0x8080436C: nop

    // 0x80804370: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80804374: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80804378: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080437C: lwc1        $f0, 0x58E0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x80804380: j           L_80804390
    // 0x80804384: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80804390;
    // 0x80804384: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80804388:
    // 0x80804388: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x8080438C: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
L_80804390:
    // 0x80804390: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804394: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804398: lwc1        $f0, 0x58AC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x8080439C: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x808043A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043A4: lwc1        $f8, 0x58C0($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58C0);
    // 0x808043A8: div.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808043AC: trunc.w.s   $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x808043B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043B4: lwc1        $f12, 0x58A8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58A8);
    // 0x808043B8: mul.s       $f14, $f10, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808043BC: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x808043C0: div.s       $f8, $f14, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808043C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043C8: lwc1        $f12, 0x597C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x808043CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043D0: lwc1        $f16, 0x591C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x808043D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043D8: add.s       $f18, $f8, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f8.fl + ctx->f12.fl;
    // 0x808043DC: mtc1        $v1, $f26
    ctx->f26.u32l = ctx->r3;
    // 0x808043E0: nop

    // 0x808043E4: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x808043E8: lwc1        $f8, 0x5978($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5978);
    // 0x808043EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043F0: lwc1        $f20, 0x594C($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X594C);
    // 0x808043F4: div.s       $f20, $f14, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = DIV_S(ctx->f14.fl, ctx->f20.fl);
    // 0x808043F8: div.s       $f22, $f14, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f22.fl = DIV_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808043FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804400: lwc1        $f30, 0x58A4($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X58A4);
    // 0x80804404: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804408: lwc1        $f24, 0x5940($at)
    ctx->f24.u32l = MEM_W(ctx->r1, 0X5940);
    // 0x8080440C: c.olt.s     $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f0.fl < ctx->f26.fl;
    // 0x80804410: nop

    // 0x80804414: bc1t        L_80804428
    if (c1cs) {
        // 0x80804418: div.s       $f28, $f14, $f8
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
            goto L_80804428;
    }
    // 0x80804418: div.s       $f28, $f14, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
    // 0x8080441C: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80804420: j           L_8080443C
    // 0x80804424: nop

        goto L_8080443C;
    // 0x80804424: nop

L_80804428:
    // 0x80804428: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x8080442C: mtc1        $at, $f26
    ctx->f26.u32l = ctx->r1;
    // 0x80804430: nop

    // 0x80804434: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804438: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
L_8080443C:
    // 0x8080443C: mul.s       $f14, $f2, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80804440: lwc1        $f16, 0x58E8($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X58E8);
    // 0x80804444: lwc1        $f0, 0x44($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804448: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x8080444C: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804450: lwc1        $f2, 0x40($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804454: sub.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f2.fl;
    // 0x80804458: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x8080445C: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804460: lwc1        $f8, 0x38($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80804464: sub.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80804468: mul.s       $f26, $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f26.fl = MUL_S(ctx->f26.fl, ctx->f30.fl);
    // 0x8080446C: add.s       $f4, $f26, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f26.fl + ctx->f4.fl;
    // 0x80804470: mul.s       $f18, $f28, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f28.fl, ctx->f18.fl);
    // 0x80804474: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804478: mul.s       $f18, $f22, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f22.fl, ctx->f18.fl);
    // 0x8080447C: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804480: mul.s       $f18, $f20, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f20.fl, ctx->f18.fl);
    // 0x80804484: add.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804488: c.ole.s     $f4, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f4.fl <= ctx->f24.fl;
    // 0x8080448C: nop

    // 0x80804490: bc1t        L_808044B4
    if (c1cs) {
        // 0x80804494: mul.s       $f10, $f10, $f12
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
            goto L_808044B4;
    }
    // 0x80804494: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804498: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080449C: lwc1        $f12, 0x58AC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x808044A0: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808044A4: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808044A8: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808044AC: j           L_808044EC
    // 0x808044B0: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_808044EC;
    // 0x808044B0: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_808044B4:
    // 0x808044B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044B8: lwc1        $f12, 0x5988($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5988);
    // 0x808044BC: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808044C0: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808044C4: bc1f        L_808044E4
    if (!c1cs) {
        // 0x808044C8: nop
    
            goto L_808044E4;
    }
    // 0x808044C8: nop

    // 0x808044CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044D0: lwc1        $f12, 0x58E0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x808044D4: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808044D8: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808044DC: j           L_808044EC
    // 0x808044E0: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_808044EC;
    // 0x808044E0: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_808044E4:
    // 0x808044E4: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808044E8: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
L_808044EC:
    // 0x808044EC: mul.s       $f12, $f14, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808044F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044F4: lwc1        $f14, 0x5978($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5978);
    // 0x808044F8: mul.s       $f16, $f4, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x808044FC: div.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804504: lwc1        $f18, 0x58A8($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X58A8);
    // 0x80804508: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x8080450C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804510: lwc1        $f20, 0x597C($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80804514: add.s       $f18, $f18, $f20
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f20.fl;
    // 0x80804518: mul.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f18.fl);
    // 0x8080451C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804520: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804524: lwc1        $f18, 0x591C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x80804528: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x8080452C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804530: lwc1        $f22, 0x594C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X594C);
    // 0x80804534: mul.s       $f14, $f18, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f18.fl, ctx->f14.fl);
    // 0x80804538: mul.s       $f18, $f6, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f18.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x8080453C: div.s       $f16, $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f16.fl = DIV_S(ctx->f16.fl, ctx->f22.fl);
    // 0x80804540: mul.s       $f22, $f0, $f10
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f10.fl);
    // 0x80804544: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804548: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x8080454C: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804550: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804554: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80804558: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080455C: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x80804560: mul.s       $f14, $f0, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804564: mul.s       $f4, $f6, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804568: add.s       $f6, $f22, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f22.fl + ctx->f4.fl;
    // 0x8080456C: mul.s       $f4, $f6, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804570: add.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f14.fl;
    // 0x80804574: c.ule.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804578: nop

    // 0x8080457C: bc1f        L_8080458C
    if (!c1cs) {
        // 0x80804580: mul.s       $f10, $f8, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
            goto L_8080458C;
    }
    // 0x80804580: mul.s       $f10, $f8, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804584: j           L_80804590
    // 0x80804588: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
        goto L_80804590;
    // 0x80804588: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
L_8080458C:
    // 0x8080458C: sqrt.s      $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = sqrtf(ctx->f4.fl);
L_80804590:
    // 0x80804590: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804594: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804598: mul.s       $f14, $f4, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x8080459C: add.s       $f10, $f14, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x808045A0: c.ule.s     $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f10.fl <= ctx->f2.fl;
    // 0x808045A4: nop

    // 0x808045A8: bc1f        L_808045B8
    if (!c1cs) {
        // 0x808045AC: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808045B8;
    }
    // 0x808045AC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808045B0: j           L_808045BC
    // 0x808045B4: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
        goto L_808045BC;
    // 0x808045B4: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
L_808045B8:
    // 0x808045B8: sqrt.s      $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = sqrtf(ctx->f10.fl);
L_808045BC:
    // 0x808045BC: c.ole.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x808045C0: nop

    // 0x808045C4: bc1t        L_80804608
    if (c1cs) {
        // 0x808045C8: lwc1        $f14, 0x5C84($v0)
        ctx->f14.u32l = MEM_W(ctx->r2, 0X5C84);
            goto L_80804608;
    }
    // 0x808045C8: lwc1        $f14, 0x5C84($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5C84);
    // 0x808045CC: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x808045D0: nop

    // 0x808045D4: c.ole.s     $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f14.fl <= ctx->f2.fl;
    // 0x808045D8: nop

    // 0x808045DC: bc1t        L_80804608
    if (c1cs) {
        // 0x808045E0: nop
    
            goto L_80804608;
    }
    // 0x808045E0: nop

    // 0x808045E4: c.olt.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x808045E8: nop

    // 0x808045EC: bc1t        L_808045F8
    if (c1cs) {
        // 0x808045F0: mov.s       $f2, $f12
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
            goto L_808045F8;
    }
    // 0x808045F0: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
    // 0x808045F4: mov.s       $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    ctx->f2.fl = ctx->f14.fl;
L_808045F8:
    // 0x808045F8: sub.s       $f14, $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f14.fl - ctx->f2.fl;
    // 0x808045FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804600: swc1        $f14, 0x5C84($at)
    MEM_W(0X5C84, ctx->r1) = ctx->f14.u32l;
    // 0x80804604: sub.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f2.fl;
L_80804608:
    // 0x80804608: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080460C: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x80804610: nop

    // 0x80804614: c.ult.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl < ctx->f8.fl;
    // 0x80804618: nop

    // 0x8080461C: bc1f        L_80804664
    if (!c1cs) {
        // 0x80804620: lwc1        $f2, 0x5B50($at)
        ctx->f2.u32l = MEM_W(ctx->r1, 0X5B50);
            goto L_80804664;
    }
    // 0x80804620: lwc1        $f2, 0x5B50($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5B50);
    // 0x80804624: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804628: lwc1        $f16, 0x597C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x8080462C: c.ole.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl <= ctx->f16.fl;
    // 0x80804630: nop

    // 0x80804634: bc1t        L_80804664
    if (c1cs) {
        // 0x80804638: nop
    
            goto L_80804664;
    }
    // 0x80804638: nop

    // 0x8080463C: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x80804640: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804644: lwc1        $f18, 0x590C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X590C);
    // 0x80804648: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x8080464C: c.ule.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl <= ctx->f18.fl;
    // 0x80804650: nop

    // 0x80804654: bc1f        L_808046B0
    if (!c1cs) {
        // 0x80804658: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_808046B0;
    }
    // 0x80804658: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x8080465C: j           L_808046B0
    // 0x80804660: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
        goto L_808046B0;
    // 0x80804660: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_80804664:
    // 0x80804664: c.ole.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl <= ctx->f8.fl;
    // 0x80804668: nop

    // 0x8080466C: bc1t        L_808046CC
    if (c1cs) {
        // 0x80804670: nop
    
            goto L_808046CC;
    }
    // 0x80804670: nop

    // 0x80804674: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804678: lwc1        $f16, 0x597C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x8080467C: c.ult.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl < ctx->f16.fl;
    // 0x80804680: nop

    // 0x80804684: bc1f        L_808046CC
    if (!c1cs) {
        // 0x80804688: nop
    
            goto L_808046CC;
    }
    // 0x80804688: nop

    // 0x8080468C: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x80804690: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804694: lwc1        $f18, 0x590C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X590C);
    // 0x80804698: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x8080469C: c.olt.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl < ctx->f18.fl;
    // 0x808046A0: nop

    // 0x808046A4: bc1t        L_808046B0
    if (c1cs) {
        // 0x808046A8: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_808046B0;
    }
    // 0x808046A8: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x808046AC: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_808046B0:
    // 0x808046B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046B4: lwc1        $f18, 0x590C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X590C);
    // 0x808046B8: mul.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808046BC: add.s       $f2, $f18, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f2.fl;
    // 0x808046C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046C4: swc1        $f2, 0x5B50($at)
    MEM_W(0X5B50, ctx->r1) = ctx->f2.u32l;
    // 0x808046C8: sub.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f16.fl;
L_808046CC:
    // 0x808046CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046D0: lwc1        $f16, 0x5C6C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5C6C);
    // 0x808046D4: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x808046D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046DC: lwc1        $f30, 0x5960($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5960);
    // 0x808046E0: c.ult.s     $f12, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f12.fl < ctx->f30.fl;
    // 0x808046E4: nop

    // 0x808046E8: bc1f        L_8080470C
    if (!c1cs) {
        // 0x808046EC: swc1        $f8, 0x38($sp)
        MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
            goto L_8080470C;
    }
    // 0x808046EC: swc1        $f8, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
    // 0x808046F0: sub.s       $f12, $f30, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f30.fl - ctx->f12.fl;
    // 0x808046F4: add.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x808046F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046FC: swc1        $f12, 0x5C84($at)
    MEM_W(0X5C84, ctx->r1) = ctx->f12.u32l;
    // 0x80804700: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804704: j           L_80804794
    // 0x80804708: nop

        goto L_80804794;
    // 0x80804708: nop

L_8080470C:
    // 0x8080470C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804710: lwc1        $f14, 0x5990($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5990);
    // 0x80804714: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804718: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x8080471C: bc1t        L_80804790
    if (c1cs) {
        // 0x80804720: nop
    
            goto L_80804790;
    }
    // 0x80804720: nop

    // 0x80804724: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804728: lwc1        $f14, 0x5970($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5970);
    // 0x8080472C: add.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f14.fl;
    // 0x80804730: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804734: lwc1        $f14, 0x590C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X590C);
    // 0x80804738: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x8080473C: add.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f2.fl;
    // 0x80804740: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804744: lwc1        $f2, 0x58CC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58CC);
    // 0x80804748: c.ule.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x8080474C: nop

    // 0x80804750: bc1f        L_8080475C
    if (!c1cs) {
        // 0x80804754: nop
    
            goto L_8080475C;
    }
    // 0x80804754: nop

    // 0x80804758: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_8080475C:
    // 0x8080475C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804760: lwc1        $f12, 0x58B4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58B4);
    // 0x80804764: c.ult.s     $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f2.fl < ctx->f12.fl;
    // 0x80804768: nop

    // 0x8080476C: bc1f        L_80804778
    if (!c1cs) {
        // 0x80804770: nop
    
            goto L_80804778;
    }
    // 0x80804770: nop

    // 0x80804774: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804778:
    // 0x80804778: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080477C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804780: swc1        $f2, 0x5B50($v0)
    MEM_W(0X5B50, ctx->r2) = ctx->f2.u32l;
    // 0x80804784: lwc1        $f30, 0x5990($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5990);
    // 0x80804788: j           L_80804794
    // 0x8080478C: nop

        goto L_80804794;
    // 0x8080478C: nop

L_80804790:
    // 0x80804790: mov.s       $f30, $f12
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    ctx->f30.fl = ctx->f12.fl;
L_80804794:
    // 0x80804794: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804798: swc1        $f30, 0x5C6C($at)
    MEM_W(0X5C6C, ctx->r1) = ctx->f30.u32l;
    // 0x8080479C: add.s       $f26, $f24, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f24.fl + ctx->f0.fl;
    // 0x808047A0: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808047A4: add.s       $f24, $f16, $f8
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f24.fl = ctx->f16.fl + ctx->f8.fl;
    // 0x808047A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047AC: lwc1        $f8, 0x597C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x808047B0: c.ole.s     $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f4.fl <= ctx->f8.fl;
    // 0x808047B4: nop

    // 0x808047B8: bc1t        L_80804A10
    if (c1cs) {
        // 0x808047BC: add.s       $f22, $f28, $f6
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_80804A10;
    }
    // 0x808047BC: add.s       $f22, $f28, $f6
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x808047C0: c.ole.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x808047C4: nop

    // 0x808047C8: bc1t        L_80804A10
    if (c1cs) {
        // 0x808047CC: nop
    
            goto L_80804A10;
    }
    // 0x808047CC: nop

    // 0x808047D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047D4: lwc1        $f8, 0x5974($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5974);
    // 0x808047D8: mul.s       $f8, $f30, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f30.fl, ctx->f8.fl);
    // 0x808047DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047E0: lwc1        $f14, 0x5940($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5940);
    // 0x808047E4: add.s       $f12, $f8, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x808047E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047EC: lwc1        $f16, 0x58AC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x808047F0: add.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x808047F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047F8: lwc1        $f18, 0x58C0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X58C0);
    // 0x808047FC: div.s       $f20, $f16, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f20.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804800: trunc.w.s   $f16, $f20
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    ctx->f16.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804804: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804808: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x8080480C: lwc1        $f16, 0x58A4($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X58A4);
    // 0x80804810: mtc1        $v0, $f18
    ctx->f18.u32l = ctx->r2;
    // 0x80804814: nop

    // 0x80804818: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
    // 0x8080481C: c.olt.s     $f20, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f20.fl < ctx->f18.fl;
    // 0x80804820: nop

    // 0x80804824: bc1f        L_8080483C
    if (!c1cs) {
        // 0x80804828: nop
    
            goto L_8080483C;
    }
    // 0x80804828: nop

    // 0x8080482C: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804830: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80804834: nop

    // 0x80804838: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
L_8080483C:
    // 0x8080483C: mul.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f18.fl, ctx->f16.fl);
    // 0x80804840: add.s       $f12, $f16, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f12.fl;
    // 0x80804844: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804848: nop

    // 0x8080484C: bc1t        L_80804864
    if (c1cs) {
        // 0x80804850: nop
    
            goto L_80804864;
    }
    // 0x80804850: nop

    // 0x80804854: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804858: lwc1        $f14, 0x58AC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x8080485C: j           L_80804888
    // 0x80804860: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
        goto L_80804888;
    // 0x80804860: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804864:
    // 0x80804864: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804868: lwc1        $f14, 0x5988($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5988);
    // 0x8080486C: c.ult.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x80804870: nop

    // 0x80804874: bc1f        L_80804888
    if (!c1cs) {
        // 0x80804878: nop
    
            goto L_80804888;
    }
    // 0x80804878: nop

    // 0x8080487C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804880: lwc1        $f14, 0x58E0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x80804884: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804888:
    // 0x80804888: mul.s       $f2, $f10, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f10.fl, ctx->f2.fl);
    // 0x8080488C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804890: lwc1        $f10, 0x5978($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5978);
    // 0x80804894: mul.s       $f18, $f12, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804898: div.s       $f14, $f18, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x8080489C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048A0: lwc1        $f10, 0x58A8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X58A8);
    // 0x808048A4: div.s       $f16, $f18, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x808048A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048AC: lwc1        $f10, 0x597C($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x808048B0: add.s       $f16, $f16, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f10.fl;
    // 0x808048B4: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808048B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048BC: lwc1        $f16, 0x58AC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x808048C0: add.s       $f16, $f8, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f8.fl + ctx->f16.fl;
    // 0x808048C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048C8: lwc1        $f20, 0x58C0($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X58C0);
    // 0x808048CC: div.s       $f26, $f16, $f20
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f26.fl = DIV_S(ctx->f16.fl, ctx->f20.fl);
    // 0x808048D0: add.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x808048D4: trunc.w.s   $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.u32l = TRUNC_W_S(ctx->f26.fl);
    // 0x808048D8: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x808048DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048E0: lwc1        $f16, 0x591C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x808048E4: div.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f16.fl);
    // 0x808048E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048EC: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808048F0: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808048F4: mtc1        $v0, $f24
    ctx->f24.u32l = ctx->r2;
    // 0x808048F8: nop

    // 0x808048FC: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
    // 0x80804900: lwc1        $f20, 0x58A4($v1)
    ctx->f20.u32l = MEM_W(ctx->r3, 0X58A4);
    // 0x80804904: lwc1        $f22, 0x594C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X594C);
    // 0x80804908: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080490C: div.s       $f22, $f18, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = DIV_S(ctx->f18.fl, ctx->f22.fl);
    // 0x80804910: lwc1        $f18, 0x5940($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5940);
    // 0x80804914: c.olt.s     $f26, $f24
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f26.fl < ctx->f24.fl;
    // 0x80804918: nop

    // 0x8080491C: bc1f        L_80804934
    if (!c1cs) {
        // 0x80804920: div.s       $f16, $f6, $f4
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
            goto L_80804934;
    }
    // 0x80804920: div.s       $f16, $f6, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804924: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804928: mtc1        $at, $f24
    ctx->f24.u32l = ctx->r1;
    // 0x8080492C: nop

    // 0x80804930: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
L_80804934:
    // 0x80804934: mul.s       $f6, $f24, $f20
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f6.fl = MUL_S(ctx->f24.fl, ctx->f20.fl);
    // 0x80804938: add.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f8.fl;
    // 0x8080493C: add.s       $f8, $f14, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x80804940: mul.s       $f8, $f22, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f22.fl, ctx->f8.fl);
    // 0x80804944: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804948: mul.s       $f8, $f12, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f12.fl, ctx->f8.fl);
    // 0x8080494C: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80804950: c.ole.s     $f6, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f6.fl <= ctx->f18.fl;
    // 0x80804954: nop

    // 0x80804958: bc1t        L_80804974
    if (c1cs) {
        // 0x8080495C: mul.s       $f10, $f16, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
            goto L_80804974;
    }
    // 0x8080495C: mul.s       $f10, $f16, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
    // 0x80804960: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804964: lwc1        $f12, 0x58AC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58AC);
    // 0x80804968: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080496C: j           L_80804998
    // 0x80804970: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
        goto L_80804998;
    // 0x80804970: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804974:
    // 0x80804974: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804978: lwc1        $f12, 0x5988($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5988);
    // 0x8080497C: c.ult.s     $f6, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f6.fl < ctx->f12.fl;
    // 0x80804980: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804984: bc1f        L_80804998
    if (!c1cs) {
        // 0x80804988: nop
    
            goto L_80804998;
    }
    // 0x80804988: nop

    // 0x8080498C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804990: lwc1        $f12, 0x58E0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58E0);
    // 0x80804994: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804998:
    // 0x80804998: add.s       $f22, $f10, $f28
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f22.fl = ctx->f10.fl + ctx->f28.fl;
    // 0x8080499C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049A0: lwc1        $f10, 0x5978($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5978);
    // 0x808049A4: mul.s       $f12, $f6, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f12.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x808049A8: div.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x808049AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049B0: lwc1        $f14, 0x58A8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58A8);
    // 0x808049B4: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808049B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049BC: lwc1        $f16, 0x597C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x808049C0: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x808049C4: mul.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x808049C8: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x808049CC: div.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808049D0: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808049D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049D8: lwc1        $f4, 0x591C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X591C);
    // 0x808049DC: div.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f4.fl);
    // 0x808049E0: mul.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f10.fl);
    // 0x808049E4: add.s       $f26, $f0, $f18
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f26.fl = ctx->f0.fl + ctx->f18.fl;
    // 0x808049E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049EC: lwc1        $f0, 0x594C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X594C);
    // 0x808049F0: div.s       $f0, $f12, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f0.fl);
    // 0x808049F4: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x808049F8: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808049FC: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x80804A00: mul.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80804A04: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80804A08: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804A0C: add.s       $f24, $f0, $f16
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f24.fl = ctx->f0.fl + ctx->f16.fl;
L_80804A10:
    // 0x80804A10: swc1        $f30, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f30.u32l;
    // 0x80804A14: swc1        $f28, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f28.u32l;
    // 0x80804A18: swc1        $f16, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f16.u32l;
    // 0x80804A1C: lwc1        $f20, 0x44($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804A20: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x80804A24: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804A28: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804A2C: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x80804A30: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804A34: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804A38: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804A3C: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80804A40: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804A44: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804A48: ori         $s1, $at, 0x20
    ctx->r17 = ctx->r1 | 0X20;
    // 0x80804A4C: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804A50: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804A54: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804A58: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    // 0x80804A5C: jal         0x80000000
    // 0x80804A60: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    func_800FAB50(rdram, ctx);
        goto after_7;
    // 0x80804A60: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    after_7:
    // 0x80804A64: beq         $v0, $zero, L_80804AE0
    if (ctx->r2 == 0) {
        // 0x80804A68: nop
    
            goto L_80804AE0;
    }
    // 0x80804A68: nop

    // 0x80804A6C: mov.s       $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    ctx->f0.fl = ctx->f28.fl;
    // 0x80804A70: lwc1        $f2, 0x68($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X68);
    // 0x80804A74: swc1        $f2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f2.u32l;
    // 0x80804A78: lwc1        $f28, 0x64($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804A7C: lwc1        $f2, 0x60($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X60);
    // 0x80804A80: swc1        $f2, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f2.u32l;
    // 0x80804A84: swc1        $f0, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f0.u32l;
    // 0x80804A88: swc1        $f30, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f30.u32l;
    // 0x80804A8C: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x80804A90: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804A94: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804A98: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x80804A9C: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804AA0: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804AA4: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804AA8: lui         $at, 0x4140
    ctx->r1 = S32(0X4140 << 16);
    // 0x80804AAC: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804AB0: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804AB4: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804AB8: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804ABC: jal         0x80000000
    // 0x80804AC0: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    func_800FAB50(rdram, ctx);
        goto after_8;
    // 0x80804AC0: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    after_8:
    // 0x80804AC4: bne         $v0, $zero, L_80804AF0
    if (ctx->r2 != 0) {
        // 0x80804AC8: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80804AF0;
    }
    // 0x80804AC8: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804ACC: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804AD0: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804AD4: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804AD8: j           L_80804AF0
    // 0x80804ADC: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
        goto L_80804AF0;
    // 0x80804ADC: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_80804AE0:
    // 0x80804AE0: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804AE4: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804AE8: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804AEC: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_80804AF0:
    // 0x80804AF0: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804AF4: sub.s       $f2, $f24, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f24.fl - ctx->f16.fl;
    // 0x80804AF8: mul.s       $f4, $f2, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80804AFC: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804B00: sub.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f22.fl - ctx->f0.fl;
    // 0x80804B04: mul.s       $f6, $f0, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804B08: add.s       $f6, $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x80804B0C: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804B10: sub.s       $f4, $f26, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f26.fl - ctx->f24.fl;
    // 0x80804B14: mul.s       $f8, $f4, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f8.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804B18: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804B1C: lwc1        $f26, 0x38($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80804B20: c.ule.s     $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f6.fl <= ctx->f26.fl;
    // 0x80804B24: lwc1        $f30, 0x3C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804B28: bc1t        L_80804B34
    if (c1cs) {
        // 0x80804B2C: nop
    
            goto L_80804B34;
    }
    // 0x80804B2C: nop

    // 0x80804B30: sqrt.s      $f26, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = sqrtf(ctx->f6.fl);
L_80804B34:
    // 0x80804B34: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804B38: lwc1        $f22, 0x597C($v0)
    ctx->f22.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x80804B3C: c.ule.s     $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f26.fl <= ctx->f22.fl;
    // 0x80804B40: nop

    // 0x80804B44: bc1t        L_80804B64
    if (c1cs) {
        // 0x80804B48: nop
    
            goto L_80804B64;
    }
    // 0x80804B48: nop

    // 0x80804B4C: beq         $v1, $zero, L_80804B80
    if (ctx->r3 == 0) {
        // 0x80804B50: nop
    
            goto L_80804B80;
    }
    // 0x80804B50: nop

    // 0x80804B54: lwc1        $f10, 0x597C($v0)
    ctx->f10.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x80804B58: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804B5C: j           L_80804BE8
    // 0x80804B60: nop

        goto L_80804BE8;
    // 0x80804B60: nop

L_80804B64:
    // 0x80804B64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B68: lui         $v0, 0x3F80
    ctx->r2 = S32(0X3F80 << 16);
    // 0x80804B6C: sw          $v0, 0x5B54($at)
    MEM_W(0X5B54, ctx->r1) = ctx->r2;
    // 0x80804B70: lwc1        $f24, 0x30($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804B74: lwc1        $f20, 0x2C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80804B78: j           L_80804E14
    // 0x80804B7C: nop

        goto L_80804E14;
    // 0x80804B7C: nop

L_80804B80:
    // 0x80804B80: sub.s       $f6, $f28, $f16
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f6.fl = ctx->f28.fl - ctx->f16.fl;
    // 0x80804B84: mul.s       $f6, $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804B88: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804B8C: lwc1        $f8, 0x2C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80804B90: sub.s       $f8, $f8, $f20
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f20.fl;
    // 0x80804B94: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804B98: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804B9C: lwc1        $f8, 0x30($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804BA0: sub.s       $f8, $f8, $f24
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f24.fl;
    // 0x80804BA4: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804BA8: add.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804BAC: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80804BB0: nop

    // 0x80804BB4: c.ule.s     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f8.fl <= ctx->f6.fl;
    // 0x80804BB8: nop

    // 0x80804BBC: bc1t        L_80804BC8
    if (c1cs) {
        // 0x80804BC0: nop
    
            goto L_80804BC8;
    }
    // 0x80804BC0: nop

    // 0x80804BC4: sqrt.s      $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = sqrtf(ctx->f8.fl);
L_80804BC8:
    // 0x80804BC8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BCC: div.s       $f6, $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f6.fl = DIV_S(ctx->f6.fl, ctx->f26.fl);
    // 0x80804BD0: lwc1        $f10, 0x597C($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80804BD4: c.ule.s     $f6, $f10
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f6.fl <= ctx->f10.fl;
    // 0x80804BD8: nop

    // 0x80804BDC: bc1f        L_80804BE8
    if (!c1cs) {
        // 0x80804BE0: nop
    
            goto L_80804BE8;
    }
    // 0x80804BE0: nop

    // 0x80804BE4: mov.s       $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    ctx->f10.fl = ctx->f6.fl;
L_80804BE8:
    // 0x80804BE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BEC: lwc1        $f6, 0x5B54($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5B54);
    // 0x80804BF0: c.ult.s     $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f10.fl < ctx->f6.fl;
    // 0x80804BF4: nop

    // 0x80804BF8: bc1f        L_80804C4C
    if (!c1cs) {
        // 0x80804BFC: sub.s       $f8, $f10, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
            goto L_80804C4C;
    }
    // 0x80804BFC: sub.s       $f8, $f10, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
    // 0x80804C00: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C04: lwc1        $f12, 0x5964($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5964);
    // 0x80804C08: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804C0C: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804C10: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x80804C14: nop

    // 0x80804C18: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804C1C: nop

    // 0x80804C20: bc1t        L_80804D04
    if (c1cs) {
        // 0x80804C24: nop
    
            goto L_80804D04;
    }
    // 0x80804C24: nop

    // 0x80804C28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C2C: lwc1        $f14, 0x593C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X593C);
    // 0x80804C30: c.ule.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804C34: nop

    // 0x80804C38: bc1t        L_80804C98
    if (c1cs) {
        // 0x80804C3C: nop
    
            goto L_80804C98;
    }
    // 0x80804C3C: nop

    // 0x80804C40: lwc1        $f14, 0x597C($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x80804C44: j           L_80804D04
    // 0x80804C48: nop

        goto L_80804D04;
    // 0x80804C48: nop

L_80804C4C:
    // 0x80804C4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C50: lwc1        $f10, 0x58FC($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X58FC);
    // 0x80804C54: lwc1        $f12, 0x34($sp)
    ctx->f12.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804C58: mul.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804C5C: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80804C60: nop

    // 0x80804C64: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80804C68: nop

    // 0x80804C6C: bc1t        L_80804DA0
    if (c1cs) {
        // 0x80804C70: nop
    
            goto L_80804DA0;
    }
    // 0x80804C70: nop

    // 0x80804C74: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C78: lwc1        $f12, 0x593C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X593C);
    // 0x80804C7C: c.ule.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80804C80: nop

    // 0x80804C84: bc1t        L_80804D34
    if (c1cs) {
        // 0x80804C88: nop
    
            goto L_80804D34;
    }
    // 0x80804C88: nop

    // 0x80804C8C: lwc1        $f12, 0x597C($v0)
    ctx->f12.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x80804C90: j           L_80804DA0
    // 0x80804C94: nop

        goto L_80804DA0;
    // 0x80804C94: nop

L_80804C98:
    // 0x80804C98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C9C: lwc1        $f14, 0x58DC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58DC);
    // 0x80804CA0: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804CA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804CA8: lwc1        $f14, 0x58FC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58FC);
    // 0x80804CAC: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804CB0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804CB4: lwc1        $f16, 0x58B4($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X58B4);
    // 0x80804CB8: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80804CBC: lwc1        $f18, 0x597C($v0)
    ctx->f18.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x80804CC0: add.s       $f16, $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f18.fl;
    // 0x80804CC4: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804CC8: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804CCC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804CD0: lwc1        $f16, 0x58E8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X58E8);
    // 0x80804CD4: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80804CD8: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804CDC: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804CE0: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804CE4: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804CE8: add.s       $f12, $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f18.fl;
    // 0x80804CEC: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804CF0: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804CF4: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804CF8: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804CFC: div.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f18.fl, ctx->f12.fl);
    // 0x80804D00: sub.s       $f14, $f18, $f12
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f14.fl = ctx->f18.fl - ctx->f12.fl;
L_80804D04:
    // 0x80804D04: mul.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f14.fl);
    // 0x80804D08: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804D0C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D10: lwc1        $f8, 0x58D8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58D8);
    // 0x80804D14: div.s       $f8, $f8, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = DIV_S(ctx->f8.fl, ctx->f26.fl);
    // 0x80804D18: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804D1C: c.ule.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl <= ctx->f8.fl;
    // 0x80804D20: nop

    // 0x80804D24: bc1t        L_80804DA8
    if (c1cs) {
        // 0x80804D28: nop
    
            goto L_80804DA8;
    }
    // 0x80804D28: nop

    // 0x80804D2C: j           L_80804DA8
    // 0x80804D30: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
        goto L_80804DA8;
    // 0x80804D30: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804D34:
    // 0x80804D34: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D38: lwc1        $f12, 0x58DC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58DC);
    // 0x80804D3C: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804D40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D44: lwc1        $f12, 0x58FC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X58FC);
    // 0x80804D48: div.s       $f12, $f10, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804D4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D50: lwc1        $f14, 0x58B4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58B4);
    // 0x80804D54: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804D58: lwc1        $f16, 0x597C($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X597C);
    // 0x80804D5C: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804D60: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804D64: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804D68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D6C: lwc1        $f14, 0x58E8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X58E8);
    // 0x80804D70: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804D74: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804D78: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804D7C: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804D80: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x80804D84: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804D88: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804D8C: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804D90: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804D94: div.s       $f10, $f16, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f16.fl, ctx->f10.fl);
    // 0x80804D98: sub.s       $f12, $f16, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f16.fl - ctx->f10.fl;
    // 0x80804D9C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
L_80804DA0:
    // 0x80804DA0: mul.s       $f8, $f8, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f12.fl);
    // 0x80804DA4: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
L_80804DA8:
    // 0x80804DA8: mul.s       $f8, $f26, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f26.fl, ctx->f6.fl);
    // 0x80804DAC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DB0: lwc1        $f10, 0x58EC($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X58EC);
    // 0x80804DB4: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804DB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DBC: lwc1        $f10, 0x5944($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5944);
    // 0x80804DC0: div.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f10.fl);
    // 0x80804DC4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DC8: lwc1        $f8, 0x597C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80804DCC: c.ule.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80804DD0: nop

    // 0x80804DD4: bc1f        L_80804DE0
    if (!c1cs) {
        // 0x80804DD8: nop
    
            goto L_80804DE0;
    }
    // 0x80804DD8: nop

    // 0x80804DDC: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_80804DE0:
    // 0x80804DE0: mul.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
    // 0x80804DE4: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80804DE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DEC: c.olt.s     $f10, $f22
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f10.fl < ctx->f22.fl;
    // 0x80804DF0: nop

    // 0x80804DF4: bc1t        L_80804E00
    if (c1cs) {
        // 0x80804DF8: swc1        $f6, 0x5B54($at)
        MEM_W(0X5B54, ctx->r1) = ctx->f6.u32l;
            goto L_80804E00;
    }
    // 0x80804DF8: swc1        $f6, 0x5B54($at)
    MEM_W(0X5B54, ctx->r1) = ctx->f6.u32l;
    // 0x80804DFC: mov.s       $f22, $f8
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    ctx->f22.fl = ctx->f8.fl;
L_80804E00:
    // 0x80804E00: add.s       $f24, $f4, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = ctx->f4.fl + ctx->f24.fl;
    // 0x80804E04: mul.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f6.fl);
    // 0x80804E08: add.s       $f28, $f2, $f16
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f28.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80804E0C: mul.s       $f0, $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f6.fl);
    // 0x80804E10: add.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f20.fl;
L_80804E14:
    // 0x80804E14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E18: lwc1        $f0, 0x5910($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5910);
    // 0x80804E1C: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804E20: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E24: swc1        $f20, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f20.u32l;
    // 0x80804E28: swc1        $f24, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f24.u32l;
    // 0x80804E2C: swc1        $f20, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f20.u32l;
    // 0x80804E30: swc1        $f24, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f24.u32l;
    // 0x80804E34: swc1        $f0, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f0.u32l;
    // 0x80804E38: lwc1        $f0, 0x598C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X598C);
    // 0x80804E3C: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804E40: swc1        $f0, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f0.u32l;
    // 0x80804E44: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804E48: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804E4C: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804E50: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80804E54: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804E58: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804E5C: ori         $a3, $at, 0x20
    ctx->r7 = ctx->r1 | 0X20;
    // 0x80804E60: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804E64: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804E68: jal         0x80000000
    // 0x80804E6C: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    func_800FAB50(rdram, ctx);
        goto after_9;
    // 0x80804E6C: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    after_9:
    // 0x80804E70: beq         $v0, $zero, L_80804E90
    if (ctx->r2 == 0) {
        // 0x80804E74: nop
    
            goto L_80804E90;
    }
    // 0x80804E74: nop

    // 0x80804E78: lwc1        $f0, 0x64($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804E7C: c.ole.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl <= ctx->f28.fl;
    // 0x80804E80: nop

    // 0x80804E84: bc1t        L_80804E90
    if (c1cs) {
        // 0x80804E88: nop
    
            goto L_80804E90;
    }
    // 0x80804E88: nop

    // 0x80804E8C: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80804E90:
    // 0x80804E90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E94: lwc1        $f0, 0x5C70($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5C70);
    // 0x80804E98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E9C: lwc1        $f4, 0x5C84($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5C84);
    // 0x80804EA0: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x80804EA4: nop

    // 0x80804EA8: c.ole.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804EAC: nop

    // 0x80804EB0: bc1t        L_80804EF8
    if (c1cs) {
        // 0x80804EB4: sub.s       $f0, $f0, $f30
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
            goto L_80804EF8;
    }
    // 0x80804EB4: sub.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80804EB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EBC: lwc1        $f6, 0x5934($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5934);
    // 0x80804EC0: sub.s       $f8, $f6, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80804EC4: c.olt.s     $f8, $f2
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f8.fl < ctx->f2.fl;
    // 0x80804EC8: nop

    // 0x80804ECC: bc1t        L_80804ED8
    if (c1cs) {
        // 0x80804ED0: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_80804ED8;
    }
    // 0x80804ED0: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80804ED4: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804ED8:
    // 0x80804ED8: c.ole.s     $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f4.fl <= ctx->f6.fl;
    // 0x80804EDC: nop

    // 0x80804EE0: bc1t        L_80804EF4
    if (c1cs) {
        // 0x80804EE4: nop
    
            goto L_80804EF4;
    }
    // 0x80804EE4: nop

    // 0x80804EE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EEC: swc1        $f6, 0x5C84($at)
    MEM_W(0X5C84, ctx->r1) = ctx->f6.u32l;
    // 0x80804EF0: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
L_80804EF4:
    // 0x80804EF4: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_80804EF8:
    // 0x80804EF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EFC: lwc1        $f4, 0x5968($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5968);
    // 0x80804F00: div.s       $f6, $f0, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804F04: trunc.w.s   $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.u32l = TRUNC_W_S(ctx->f6.fl);
    // 0x80804F08: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x80804F0C: nop

    // 0x80804F10: mtc1        $v1, $f8
    ctx->f8.u32l = ctx->r3;
    // 0x80804F14: nop

    // 0x80804F18: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
    // 0x80804F1C: swc1        $f24, 0x8($s2)
    MEM_W(0X8, ctx->r18) = ctx->f24.u32l;
    // 0x80804F20: swc1        $f28, 0x4($s2)
    MEM_W(0X4, ctx->r18) = ctx->f28.u32l;
    // 0x80804F24: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80804F28: c.olt.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl < ctx->f8.fl;
    // 0x80804F2C: nop

    // 0x80804F30: bc1f        L_80804F48
    if (!c1cs) {
        // 0x80804F34: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804F48;
    }
    // 0x80804F34: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804F38: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804F3C: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x80804F40: nop

    // 0x80804F44: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
L_80804F48:
    // 0x80804F48: lwc1        $f6, 0x5900($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X5900);
    // 0x80804F4C: mul.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f6.fl);
    // 0x80804F50: add.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f0.fl;
    // 0x80804F54: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804F58: nop

    // 0x80804F5C: bc1t        L_80804F6C
    if (c1cs) {
        // 0x80804F60: nop
    
            goto L_80804F6C;
    }
    // 0x80804F60: nop

    // 0x80804F64: j           L_80804F70
    // 0x80804F68: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
        goto L_80804F70;
    // 0x80804F68: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_80804F6C:
    // 0x80804F6C: add.s       $f2, $f0, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f4.fl;
L_80804F70:
    // 0x80804F70: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80804F74: nop

    // 0x80804F78: bc1t        L_80804F84
    if (c1cs) {
        // 0x80804F7C: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804F84;
    }
    // 0x80804F7C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804F80: add.s       $f2, $f0, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f6.fl;
L_80804F84:
    // 0x80804F84: swc1        $f2, 0x18($s2)
    MEM_W(0X18, ctx->r18) = ctx->f2.u32l;
    // 0x80804F88: lwc1        $f0, 0x5C68($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5C68);
    // 0x80804F8C: swc1        $f0, 0x1C($s2)
    MEM_W(0X1C, ctx->r18) = ctx->f0.u32l;
L_80804F90:
    // 0x80804F90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F94: swc1        $f22, 0x5B60($at)
    MEM_W(0X5B60, ctx->r1) = ctx->f22.u32l;
L_80804F98:
    // 0x80804F98: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804F9C: addiu       $s1, $sp, 0x6C
    ctx->r17 = ADD32(ctx->r29, 0X6C);
    // 0x80804FA0: addiu       $s2, $sp, 0x60
    ctx->r18 = ADD32(ctx->r29, 0X60);
    // 0x80804FA4: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804FA8: jal         0x80000000
    // 0x80804FAC: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA8B4(rdram, ctx);
        goto after_10;
    // 0x80804FAC: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_10:
    // 0x80804FB0: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80804FB4: jal         0x80000000
    // 0x80804FB8: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_800E1A58(rdram, ctx);
        goto after_11;
    // 0x80804FB8: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_11:
    // 0x80804FBC: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804FC0: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804FC4: jal         0x80000000
    // 0x80804FC8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA628(rdram, ctx);
        goto after_12;
    // 0x80804FC8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_12:
    // 0x80804FCC: lw          $a0, 0xC($s0)
    ctx->r4 = MEM_W(ctx->r16, 0XC);
    // 0x80804FD0: beq         $a0, $zero, L_80804FE0
    if (ctx->r4 == 0) {
        // 0x80804FD4: nop
    
            goto L_80804FE0;
    }
    // 0x80804FD4: nop

    // 0x80804FD8: jal         0x80000000
    // 0x80804FDC: nop

    func_801151C4(rdram, ctx);
        goto after_13;
    // 0x80804FDC: nop

    after_13:
L_80804FE0:
    // 0x80804FE0: lw          $s0, 0x78($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X78);
    // 0x80804FE4: lw          $s1, 0x7C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X7C);
    // 0x80804FE8: lw          $s2, 0x80($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X80);
    // 0x80804FEC: lw          $s3, 0x84($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X84);
    // 0x80804FF0: lw          $s4, 0x88($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X88);
    // 0x80804FF4: lw          $s5, 0x8C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X8C);
    // 0x80804FF8: lw          $s6, 0x90($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X90);
    // 0x80804FFC: lw          $ra, 0x94($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X94);
    // 0x80805000: ldc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X98);
    // 0x80805004: ldc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0XA0);
    // 0x80805008: ldc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0XA8);
    // 0x8080500C: ldc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0XB0);
    // 0x80805010: ldc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0XB8);
    // 0x80805014: ldc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0XC0);
    // 0x80805018: jr          $ra
    // 0x8080501C: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
    return;
    // 0x8080501C: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
L_80805020:
    // 0x80805020: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80805024: j           L_80804020
    // 0x80805028: nop

        goto L_80804020;
    // 0x80805028: nop

L_8080502C:
    // 0x8080502C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80805030: j           L_80804020
    // 0x80805034: nop

        goto L_80804020;
    // 0x80805034: nop

L_80805038:
    // 0x80805038: beq         $a2, $zero, L_80803264
    if (ctx->r6 == 0) {
        // 0x8080503C: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80803264;
    }
    // 0x8080503C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80805040: addiu       $at, $zero, 0x101
    ctx->r1 = ADD32(0, 0X101);
    // 0x80805044: beq         $a2, $at, L_80803264
    if (ctx->r6 == ctx->r1) {
        // 0x80805048: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80803264;
    }
    // 0x80805048: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_8080504C:
    // 0x8080504C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80805050: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80805054: j           L_80803264
    // 0x80805058: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
        goto L_80803264;
    // 0x80805058: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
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
    // 0x80801288: bne         $at, $v0, L_808016B4
    if (ctx->r1 != ctx->r2) {
        // 0x8080128C: nop
    
            goto L_808016B4;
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
    // 0x808012C4: sb          $a2, 0x5C3C($a1)
    MEM_B(0X5C3C, ctx->r5) = ctx->r6;
    // 0x808012C8: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808012CC: sh          $at, 0x5C18($a1)
    MEM_H(0X5C18, ctx->r5) = ctx->r1;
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
    // 0x808012F8: sb          $a1, 0x5C40($a0)
    MEM_B(0X5C40, ctx->r4) = ctx->r5;
    // 0x808012FC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801300: sh          $v1, 0x5C1C($a0)
    MEM_H(0X5C1C, ctx->r4) = ctx->r3;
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
    // 0x80801328: sb          $a2, 0x5C44($a1)
    MEM_B(0X5C44, ctx->r5) = ctx->r6;
    // 0x8080132C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801330: sh          $at, 0x5C20($a1)
    MEM_H(0X5C20, ctx->r5) = ctx->r1;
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
    // 0x8080135C: sb          $a1, 0x5C48($a0)
    MEM_B(0X5C48, ctx->r4) = ctx->r5;
    // 0x80801360: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801364: sh          $v1, 0x5C24($a0)
    MEM_H(0X5C24, ctx->r4) = ctx->r3;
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
    // 0x8080138C: sb          $a2, 0x5C4C($a1)
    MEM_B(0X5C4C, ctx->r5) = ctx->r6;
    // 0x80801390: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801394: sh          $at, 0x5C28($a1)
    MEM_H(0X5C28, ctx->r5) = ctx->r1;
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
    // 0x808013C0: sb          $a1, 0x5C50($a0)
    MEM_B(0X5C50, ctx->r4) = ctx->r5;
    // 0x808013C4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808013C8: sh          $v1, 0x5C2C($a0)
    MEM_H(0X5C2C, ctx->r4) = ctx->r3;
    // 0x808013CC: j           L_8080153C
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_8080153C;
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808013D4:
    // 0x808013D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808013D8: lbu         $at, 0x5C3C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C3C);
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
    // 0x80801400: lhu         $at, 0x5C18($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C18);
    // 0x80801404: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801408:
    // 0x80801408: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080140C: sb          $zero, 0x5C3C($at)
    MEM_B(0X5C3C, ctx->r1) = 0;
L_80801410:
    // 0x80801410: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801414: lbu         $at, 0x5C40($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C40);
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
    // 0x8080143C: lhu         $at, 0x5C1C($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C1C);
    // 0x80801440: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801444:
    // 0x80801444: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801448: sb          $zero, 0x5C40($at)
    MEM_B(0X5C40, ctx->r1) = 0;
L_8080144C:
    // 0x8080144C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801450: lbu         $at, 0x5C44($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C44);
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
    // 0x80801478: lhu         $at, 0x5C20($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C20);
    // 0x8080147C: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801480:
    // 0x80801480: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801484: sb          $zero, 0x5C44($at)
    MEM_B(0X5C44, ctx->r1) = 0;
L_80801488:
    // 0x80801488: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080148C: lbu         $at, 0x5C48($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C48);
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
    // 0x808014B4: lhu         $at, 0x5C24($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C24);
    // 0x808014B8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014BC:
    // 0x808014BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C0: sb          $zero, 0x5C48($at)
    MEM_B(0X5C48, ctx->r1) = 0;
L_808014C4:
    // 0x808014C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C8: lbu         $at, 0x5C4C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C4C);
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
    // 0x808014F0: lhu         $at, 0x5C28($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C28);
    // 0x808014F4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014F8:
    // 0x808014F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014FC: sb          $zero, 0x5C4C($at)
    MEM_B(0X5C4C, ctx->r1) = 0;
L_80801500:
    // 0x80801500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801504: lbu         $at, 0x5C50($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C50);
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
    // 0x8080152C: lhu         $at, 0x5C2C($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C2C);
    // 0x80801530: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801534:
    // 0x80801534: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801538: sb          $zero, 0x5C50($at)
    MEM_B(0X5C50, ctx->r1) = 0;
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
    // 0x80801570: sb          $a2, 0x5C54($a1)
    MEM_B(0X5C54, ctx->r5) = ctx->r6;
    // 0x80801574: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801578: sh          $at, 0x5C30($a1)
    MEM_H(0X5C30, ctx->r5) = ctx->r1;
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
    // 0x808015A4: sb          $a1, 0x5C58($a0)
    MEM_B(0X5C58, ctx->r4) = ctx->r5;
    // 0x808015A8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808015AC: sh          $v1, 0x5C34($a0)
    MEM_H(0X5C34, ctx->r4) = ctx->r3;
    // 0x808015B0: j           L_80801630
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_80801630;
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808015B8:
    // 0x808015B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015BC: lbu         $at, 0x5C54($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C54);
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
    // 0x808015E4: lhu         $at, 0x5C30($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C30);
    // 0x808015E8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808015EC:
    // 0x808015EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F0: sb          $zero, 0x5C54($at)
    MEM_B(0X5C54, ctx->r1) = 0;
L_808015F4:
    // 0x808015F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F8: lbu         $at, 0x5C58($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C58);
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
    // 0x80801620: lhu         $at, 0x5C34($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C34);
    // 0x80801624: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801628:
    // 0x80801628: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080162C: sb          $zero, 0x5C58($at)
    MEM_B(0X5C58, ctx->r1) = 0;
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
    // 0x80801664: sb          $a1, 0x5C5C($a0)
    MEM_B(0X5C5C, ctx->r4) = ctx->r5;
    // 0x80801668: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080166C: sh          $at, 0x5C38($a0)
    MEM_H(0X5C38, ctx->r4) = ctx->r1;
    // 0x80801670: j           L_808016B4
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
        goto L_808016B4;
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
L_80801678:
    // 0x80801678: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080167C: lbu         $at, 0x5C5C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C5C);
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
    // 0x808016A4: lhu         $at, 0x5C38($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5C38);
    // 0x808016A8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808016AC:
    // 0x808016AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016B0: sb          $zero, 0x5C5C($at)
    MEM_B(0X5C5C, ctx->r1) = 0;
L_808016B4:
    // 0x808016B4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808016B8: lhu         $v1, 0x2DC2($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x808016BC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808016C0: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x808016C4: lb          $v0, 0x0($at)
    ctx->r2 = MEM_B(ctx->r1, 0X0);
    // 0x808016C8: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x808016CC: beq         $v1, $at, L_80801898
    if (ctx->r3 == ctx->r1) {
        // 0x808016D0: nop
    
            goto L_80801898;
    }
    // 0x808016D0: nop

    // 0x808016D4: beq         $v1, $zero, L_80801898
    if (ctx->r3 == 0) {
        // 0x808016D8: nop
    
            goto L_80801898;
    }
    // 0x808016D8: nop

    // 0x808016DC: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x808016E0: beq         $v1, $at, L_80801898
    if (ctx->r3 == ctx->r1) {
        // 0x808016E4: nop
    
            goto L_80801898;
    }
    // 0x808016E4: nop

    // 0x808016E8: bltz        $v0, L_80801898
    if (SIGNED(ctx->r2) < 0) {
        // 0x808016EC: nop
    
            goto L_80801898;
    }
    // 0x808016EC: nop

    // 0x808016F0: slti        $at, $v0, 0x8
    ctx->r1 = SIGNED(ctx->r2) < 0X8 ? 1 : 0;
    // 0x808016F4: beq         $at, $zero, L_80801898
    if (ctx->r1 == 0) {
        // 0x808016F8: nop
    
            goto L_80801898;
    }
    // 0x808016F8: nop

    // 0x808016FC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801700: ori         $at, $at, 0xB3F2
    ctx->r1 = ctx->r1 | 0XB3F2;
    // 0x80801704: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801708: addiu       $v0, $zero, 0x2
    ctx->r2 = ADD32(0, 0X2);
    // 0x8080170C: beq         $at, $v0, L_80801898
    if (ctx->r1 == ctx->r2) {
        // 0x80801710: nop
    
            goto L_80801898;
    }
    // 0x80801710: nop

    // 0x80801714: jal         0x8F000004
    // 0x80801718: addiu       $a0, $zero, 0xD
    ctx->r4 = ADD32(0, 0XD);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801718: addiu       $a0, $zero, 0xD
    ctx->r4 = ADD32(0, 0XD);
    after_3:
    // 0x8080171C: beq         $v0, $zero, L_80801744
    if (ctx->r2 == 0) {
        // 0x80801720: nop
    
            goto L_80801744;
    }
    // 0x80801720: nop

    // 0x80801724: jal         0x80000000
    // 0x80801728: addiu       $a0, $zero, 0x53
    ctx->r4 = ADD32(0, 0X53);
    func_800D1A04(rdram, ctx);
        goto after_4;
    // 0x80801728: addiu       $a0, $zero, 0x53
    ctx->r4 = ADD32(0, 0X53);
    after_4:
    // 0x8080172C: bgtz        $v0, L_80801744
    if (SIGNED(ctx->r2) > 0) {
        // 0x80801730: nop
    
            goto L_80801744;
    }
    // 0x80801730: nop

    // 0x80801734: addiu       $a0, $zero, 0x53
    ctx->r4 = ADD32(0, 0X53);
    // 0x80801738: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x8080173C: jal         0x80000000
    // 0x80801740: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_800D1864(rdram, ctx);
        goto after_5;
    // 0x80801740: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_5:
L_80801744:
    // 0x80801744: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801748: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x8080174C: lb          $at, 0x0($at)
    ctx->r1 = MEM_B(ctx->r1, 0X0);
    // 0x80801750: sll         $s1, $at, 1
    ctx->r17 = S32(ctx->r1 << 1);
    // 0x80801754: addu        $v0, $s1, $at
    ctx->r2 = ADD32(ctx->r17, ctx->r1);
    // 0x80801758: sll         $at, $at, 3
    ctx->r1 = S32(ctx->r1 << 3);
    // 0x8080175C: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80801760: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801764: addiu       $v0, $v0, 0x5BB0
    ctx->r2 = ADD32(ctx->r2, 0X5BB0);
    // 0x80801768: addu        $s2, $v0, $at
    ctx->r18 = ADD32(ctx->r2, ctx->r1);
    // 0x8080176C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801770: addiu       $s3, $at, 0x5994
    ctx->r19 = ADD32(ctx->r1, 0X5994);
    // 0x80801774: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x80801778: j           L_80801790
    // 0x8080177C: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
        goto L_80801790;
    // 0x8080177C: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
L_80801780:
    // 0x80801780: sb          $s7, 0x0($s6)
    MEM_B(0X0, ctx->r22) = ctx->r23;
L_80801784:
    // 0x80801784: addiu       $s4, $s4, 0x1
    ctx->r20 = ADD32(ctx->r20, 0X1);
    // 0x80801788: beq         $s4, $s5, L_808017F4
    if (ctx->r20 == ctx->r21) {
        // 0x8080178C: addiu       $s3, $s3, 0x2
        ctx->r19 = ADD32(ctx->r19, 0X2);
            goto L_808017F4;
    }
    // 0x8080178C: addiu       $s3, $s3, 0x2
    ctx->r19 = ADD32(ctx->r19, 0X2);
L_80801790:
    // 0x80801790: addu        $s6, $s2, $s4
    ctx->r22 = ADD32(ctx->r18, ctx->r20);
    // 0x80801794: lh          $s0, 0x0($s3)
    ctx->r16 = MEM_H(ctx->r19, 0X0);
    // 0x80801798: jal         0x8F000004
    // 0x8080179C: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    tooie_option(rdram, ctx);
        goto after_6;
    // 0x8080179C: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    after_6:
    // 0x808017A0: beq         $v0, $zero, L_808017D0
    if (ctx->r2 == 0) {
        // 0x808017A4: nop
    
            goto L_808017D0;
    }
    // 0x808017A4: nop

    // 0x808017A8: jal         0x808018C4
    // 0x808017AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    flag_get_raw_000008C4(rdram, ctx);
        goto after_7;
    // 0x808017AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808017B0: bne         $v0, $zero, L_80801784
    if (ctx->r2 != 0) {
        // 0x808017B4: nop
    
            goto L_80801784;
    }
    // 0x808017B4: nop

    // 0x808017B8: addiu       $s7, $zero, 0x1
    ctx->r23 = ADD32(0, 0X1);
    // 0x808017BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808017C0: jal         0x80000000
    // 0x808017C4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_800DA3B8(rdram, ctx);
        goto after_8;
    // 0x808017C4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_8:
    // 0x808017C8: j           L_80801780
    // 0x808017CC: nop

        goto L_80801780;
    // 0x808017CC: nop

L_808017D0:
    // 0x808017D0: lbu         $at, 0x0($s6)
    ctx->r1 = MEM_BU(ctx->r22, 0X0);
    // 0x808017D4: beq         $at, $zero, L_80801784
    if (ctx->r1 == 0) {
        // 0x808017D8: nop
    
            goto L_80801784;
    }
    // 0x808017D8: nop

    // 0x808017DC: addiu       $s7, $zero, 0x0
    ctx->r23 = ADD32(0, 0X0);
    // 0x808017E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808017E4: jal         0x80000000
    // 0x808017E8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    func_800DA3B8(rdram, ctx);
        goto after_9;
    // 0x808017E8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    after_9:
    // 0x808017EC: j           L_80801780
    // 0x808017F0: nop

        goto L_80801780;
    // 0x808017F0: nop

L_808017F4:
    // 0x808017F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808017F8: addiu       $at, $at, 0x5C08
    ctx->r1 = ADD32(ctx->r1, 0X5C08);
    // 0x808017FC: addu        $s2, $at, $s1
    ctx->r18 = ADD32(ctx->r1, ctx->r17);
    // 0x80801800: jal         0x8F000004
    // 0x80801804: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80801804: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_10:
    // 0x80801808: beq         $v0, $zero, L_80801828
    if (ctx->r2 == 0) {
        // 0x8080180C: nop
    
            goto L_80801828;
    }
    // 0x8080180C: nop

    // 0x80801810: jal         0x808018C4
    // 0x80801814: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    flag_get_raw_000008C4(rdram, ctx);
        goto after_11;
    // 0x80801814: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    after_11:
    // 0x80801818: bne         $v0, $zero, L_80801844
    if (ctx->r2 != 0) {
        // 0x8080181C: nop
    
            goto L_80801844;
    }
    // 0x8080181C: nop

    // 0x80801820: j           L_80801834
    // 0x80801824: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801834;
    // 0x80801824: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_80801828:
    // 0x80801828: lbu         $at, 0x0($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X0);
    // 0x8080182C: beq         $at, $zero, L_80801844
    if (ctx->r1 == 0) {
        // 0x80801830: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801844;
    }
    // 0x80801830: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801834:
    // 0x80801834: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    // 0x80801838: jal         0x80000000
    // 0x8080183C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_12;
    // 0x8080183C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_12:
    // 0x80801840: sb          $s0, 0x0($s2)
    MEM_B(0X0, ctx->r18) = ctx->r16;
L_80801844:
    // 0x80801844: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801848: addiu       $at, $at, 0x5C08
    ctx->r1 = ADD32(ctx->r1, 0X5C08);
    // 0x8080184C: addu        $at, $at, $s1
    ctx->r1 = ADD32(ctx->r1, ctx->r17);
    // 0x80801850: addiu       $s1, $at, 0x1
    ctx->r17 = ADD32(ctx->r1, 0X1);
    // 0x80801854: jal         0x8F000004
    // 0x80801858: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80801858: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_13:
    // 0x8080185C: beq         $v0, $zero, L_8080187C
    if (ctx->r2 == 0) {
        // 0x80801860: nop
    
            goto L_8080187C;
    }
    // 0x80801860: nop

    // 0x80801864: jal         0x808018C4
    // 0x80801868: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    flag_get_raw_000008C4(rdram, ctx);
        goto after_14;
    // 0x80801868: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    after_14:
    // 0x8080186C: bne         $v0, $zero, L_80801898
    if (ctx->r2 != 0) {
        // 0x80801870: nop
    
            goto L_80801898;
    }
    // 0x80801870: nop

    // 0x80801874: j           L_80801888
    // 0x80801878: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801888;
    // 0x80801878: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_8080187C:
    // 0x8080187C: lbu         $at, 0x0($s1)
    ctx->r1 = MEM_BU(ctx->r17, 0X0);
    // 0x80801880: beq         $at, $zero, L_80801898
    if (ctx->r1 == 0) {
        // 0x80801884: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801898;
    }
    // 0x80801884: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801888:
    // 0x80801888: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    // 0x8080188C: jal         0x80000000
    // 0x80801890: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_15;
    // 0x80801890: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_15:
    // 0x80801894: sb          $s0, 0x0($s1)
    MEM_B(0X0, ctx->r17) = ctx->r16;
L_80801898:
    // 0x80801898: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080189C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808018A0: lw          $s2, 0x1C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X1C);
    // 0x808018A4: lw          $s3, 0x20($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X20);
    // 0x808018A8: lw          $s4, 0x24($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X24);
    // 0x808018AC: lw          $s5, 0x28($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X28);
    // 0x808018B0: lw          $s6, 0x2C($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X2C);
    // 0x808018B4: lw          $s7, 0x30($sp)
    ctx->r23 = MEM_W(ctx->r29, 0X30);
    // 0x808018B8: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x808018BC: jr          $ra
    // 0x808018C0: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    return;
    // 0x808018C0: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_800DA298(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802FB8: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80802FBC: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80802FC0: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80802FC4: addiu       $at, $a0, -0xED
    ctx->r1 = ADD32(ctx->r4, -0XED);
    // 0x80802FC8: sltiu       $at, $at, 0x3C
    ctx->r1 = ctx->r1 < 0X3C ? 1 : 0;
    // 0x80802FCC: beq         $at, $zero, L_80802FF0
    if (ctx->r1 == 0) {
        // 0x80802FD0: nop
    
            goto L_80802FF0;
    }
    // 0x80802FD0: nop

    // 0x80802FD4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802FD8: jal         0x8F000004
    // 0x80802FDC: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80802FDC: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    after_0:
    // 0x80802FE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802FE4: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802FE8: bne         $at, $zero, L_80802FF8
    if (ctx->r1 != 0) {
        // 0x80802FEC: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_80802FF8;
    }
    // 0x80802FEC: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80802FF0:
    // 0x80802FF0: jal         0x808018C4
    // 0x80802FF4: nop

    flag_get_raw_000008C4(rdram, ctx);
        goto after_1;
    // 0x80802FF4: nop

    after_1:
L_80802FF8:
    // 0x80802FF8: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80802FFC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80803000: jr          $ra
    // 0x80803004: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80803004: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_80092258(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080505C: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80805060: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80805064: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805068: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8080506C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80805070: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805074: lw          $v0, 0x50($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X50);
    // 0x80805078: lbu         $at, 0x88($v0)
    ctx->r1 = MEM_BU(ctx->r2, 0X88);
    // 0x8080507C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80805080: bne         $at, $zero, L_8080508C
    if (ctx->r1 != 0) {
        // 0x80805084: addiu       $v1, $zero, 0x14
        ctx->r3 = ADD32(0, 0X14);
            goto L_8080508C;
    }
    // 0x80805084: addiu       $v1, $zero, 0x14
    ctx->r3 = ADD32(0, 0X14);
    // 0x80805088: addiu       $v1, $zero, 0x8C
    ctx->r3 = ADD32(0, 0X8C);
L_8080508C:
    // 0x8080508C: addu        $at, $v0, $v1
    ctx->r1 = ADD32(ctx->r2, ctx->r3);
    // 0x80805090: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80805094: mtc1        $at, $f20
    ctx->f20.u32l = ctx->r1;
    // 0x80805098: nop

    // 0x8080509C: cvt.s.w     $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    ctx->f20.fl = CVT_S_W(ctx->f20.u32l);
    // 0x808050A0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808050A4: jal         0x80000000
    // 0x808050A8: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    func_8009AD78(rdram, ctx);
        goto after_0;
    // 0x808050A8: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    after_0:
    // 0x808050AC: beq         $v0, $zero, L_808050F8
    if (ctx->r2 == 0) {
        // 0x808050B0: nop
    
            goto L_808050F8;
    }
    // 0x808050B0: nop

    // 0x808050B4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808050B8: jal         0x80000000
    // 0x808050BC: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80093DF4(rdram, ctx);
        goto after_1;
    // 0x808050BC: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
    // 0x808050C0: beq         $v0, $zero, L_808050E8
    if (ctx->r2 == 0) {
        // 0x808050C4: nop
    
            goto L_808050E8;
    }
    // 0x808050C4: nop

    // 0x808050C8: jal         0x80000000
    // 0x808050CC: nop

    func_800A89F8(rdram, ctx);
        goto after_2;
    // 0x808050CC: nop

    after_2:
    // 0x808050D0: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x808050D4: jal         0x80000000
    // 0x808050D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_3;
    // 0x808050D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x808050DC: xor         $at, $v0, $s1
    ctx->r1 = ctx->r2 ^ ctx->r17;
    // 0x808050E0: j           L_808050EC
    // 0x808050E4: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_808050EC;
    // 0x808050E4: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
L_808050E8:
    // 0x808050E8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_808050EC:
    // 0x808050EC: jal         0x80000000
    // 0x808050F0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bainvisible_entrypoint_2(rdram, ctx);
        goto after_4;
    // 0x808050F0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x808050F4: mul.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
L_808050F8:
    // 0x808050F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050FC: lwc1        $f0, 0x5914($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5914);
    // 0x80805100: c.olt.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80805104: nop

    // 0x80805108: bc1t        L_80805128
    if (c1cs) {
        // 0x8080510C: nop
    
            goto L_80805128;
    }
    // 0x8080510C: nop

    // 0x80805110: sub.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80805114: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80805118: mfc1        $at, $f0
    ctx->r1 = (int32_t)ctx->f0.u32l;
    // 0x8080511C: lui         $v0, 0x8000
    ctx->r2 = S32(0X8000 << 16);
    // 0x80805120: j           L_80805130
    // 0x80805124: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
        goto L_80805130;
    // 0x80805124: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
L_80805128:
    // 0x80805128: trunc.w.s   $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x8080512C: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80805130:
    // 0x80805130: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805134: lwc1        $f0, 0x5B60($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5B60);
    // 0x80805138: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080513C: lwc1        $f2, 0x597C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X597C);
    // 0x80805140: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80805144: nop

    // 0x80805148: bc1f        L_8080517C
    if (!c1cs) {
        // 0x8080514C: andi        $v0, $v0, 0xFF
        ctx->r2 = ctx->r2 & 0XFF;
            goto L_8080517C;
    }
    // 0x8080514C: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80805150: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805154: lw          $at, 0x5B5C($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5B5C);
    // 0x80805158: lw          $v1, 0x184($s0)
    ctx->r3 = MEM_W(ctx->r16, 0X184);
    // 0x8080515C: bne         $v1, $at, L_8080517C
    if (ctx->r3 != ctx->r1) {
        // 0x80805160: nop
    
            goto L_8080517C;
    }
    // 0x80805160: nop

    // 0x80805164: mtc1        $v0, $f2
    ctx->f2.u32l = ctx->r2;
    // 0x80805168: nop

    // 0x8080516C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80805170: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80805174: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80805178: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_8080517C:
    // 0x8080517C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805180: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805184: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805188: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x8080518C: jr          $ra
    // 0x80805190: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80805190: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_80015178(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805194: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80805198: sw          $a0, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r4;
    // 0x8080519C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051A0: jr          $ra
    // 0x808051A4: sw          $a0, 0x5B70($at)
    MEM_W(0X5B70, ctx->r1) = ctx->r4;
    return;
    // 0x808051A4: sw          $a0, 0x5B70($at)
    MEM_W(0X5B70, ctx->r1) = ctx->r4;
;}
RECOMP_FUNC void tooie_game_tick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801A10: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80801A14: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80801A18: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80801A1C: jal         0x808011B8
    // 0x80801A20: nop

    tooie_analog_camera_frame(rdram, ctx);
        goto after_0;
    // 0x80801A20: nop

    after_0:
    // 0x80801A24: jal         0x80801000
    // 0x80801A28: nop

    tooie_aim_controls_frame(rdram, ctx);
        goto after_1;
    // 0x80801A28: nop

    after_1:
    // 0x80801A2C: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801A30: lhu         $v0, -0x64C0($at)
    ctx->r2 = MEM_HU(ctx->r1, -0X64C0);
    // 0x80801A34: andi        $at, $v0, 0x1000
    ctx->r1 = ctx->r2 & 0X1000;
    // 0x80801A38: beq         $at, $zero, L_80801A68
    if (ctx->r1 == 0) {
        // 0x80801A3C: nop
    
            goto L_80801A68;
    }
    // 0x80801A3C: nop

    // 0x80801A40: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801A44: lbu         $at, 0x5C90($v1)
    ctx->r1 = MEM_BU(ctx->r3, 0X5C90);
    // 0x80801A48: andi        $at, $at, 0x10
    ctx->r1 = ctx->r1 & 0X10;
    // 0x80801A4C: bne         $at, $zero, L_80801A68
    if (ctx->r1 != 0) {
        // 0x80801A50: nop
    
            goto L_80801A68;
    }
    // 0x80801A50: nop

    // 0x80801A54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A58: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80801A5C: sw          $a0, 0x5C94($at)
    MEM_W(0X5C94, ctx->r1) = ctx->r4;
    // 0x80801A60: j           L_80801AD4
    // 0x80801A64: sh          $v0, 0x5C90($v1)
    MEM_H(0X5C90, ctx->r3) = ctx->r2;
        goto L_80801AD4;
    // 0x80801A64: sh          $v0, 0x5C90($v1)
    MEM_H(0X5C90, ctx->r3) = ctx->r2;
L_80801A68:
    // 0x80801A68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A6C: sh          $v0, 0x5C90($at)
    MEM_H(0X5C90, ctx->r1) = ctx->r2;
    // 0x80801A70: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801A74: lw          $v0, 0x5C94($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X5C94);
    // 0x80801A78: beq         $v0, $zero, L_80801AD4
    if (ctx->r2 == 0) {
        // 0x80801A7C: nop
    
            goto L_80801AD4;
    }
    // 0x80801A7C: nop

    // 0x80801A80: addiu       $at, $v0, 0x1
    ctx->r1 = ADD32(ctx->r2, 0X1);
    // 0x80801A84: sw          $at, 0x5C94($v1)
    MEM_W(0X5C94, ctx->r3) = ctx->r1;
    // 0x80801A88: slti        $at, $v0, 0x2
    ctx->r1 = SIGNED(ctx->r2) < 0X2 ? 1 : 0;
    // 0x80801A8C: bne         $at, $zero, L_80801AD4
    if (ctx->r1 != 0) {
        // 0x80801A90: nop
    
            goto L_80801AD4;
    }
    // 0x80801A90: nop

    // 0x80801A94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A98: sw          $zero, 0x5C94($at)
    MEM_W(0X5C94, ctx->r1) = 0;
    // 0x80801A9C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801AA0: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80801AA4: addiu       $v0, $zero, 0x18B
    ctx->r2 = ADD32(0, 0X18B);
    // 0x80801AA8: bne         $at, $v0, L_80801AD4
    if (ctx->r1 != ctx->r2) {
        // 0x80801AAC: nop
    
            goto L_80801AD4;
    }
    // 0x80801AAC: nop

    // 0x80801AB0: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801AB4: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801AB8: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801ABC: bne         $at, $zero, L_80801AD4
    if (ctx->r1 != 0) {
        // 0x80801AC0: nop
    
            goto L_80801AD4;
    }
    // 0x80801AC0: nop

    // 0x80801AC4: addiu       $a0, $zero, 0x158
    ctx->r4 = ADD32(0, 0X158);
    // 0x80801AC8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801ACC: jal         0x80000000
    // 0x80801AD0: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_2;
    // 0x80801AD0: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_2:
L_80801AD4:
    // 0x80801AD4: jal         0x8F000004
    // 0x80801AD8: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801AD8: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_3:
    // 0x80801ADC: blez        $v0, L_80801BC0
    if (SIGNED(ctx->r2) <= 0) {
        // 0x80801AE0: nop
    
            goto L_80801BC0;
    }
    // 0x80801AE0: nop

    // 0x80801AE4: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80801AE8: jal         0x8F000008
    // 0x80801AEC: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option_clear(rdram, ctx);
        goto after_4;
    // 0x80801AEC: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_4:
    // 0x80801AF0: sltiu       $at, $s0, 0x12
    ctx->r1 = ctx->r16 < 0X12 ? 1 : 0;
    // 0x80801AF4: beq         $at, $zero, L_80801BC0
    if (ctx->r1 == 0) {
        // 0x80801AF8: nop
    
            goto L_80801BC0;
    }
    // 0x80801AF8: nop

    // 0x80801AFC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B00: ori         $v0, $at, 0x762C
    ctx->r2 = ctx->r1 | 0X762C;
    // 0x80801B04: lbu         $v0, 0x0($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X0);
    // 0x80801B08: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80801B0C: lhu         $a0, 0x2DC2($v1)
    ctx->r4 = MEM_HU(ctx->r3, 0X2DC2);
    // 0x80801B10: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801B14: lb          $v1, 0x0($at)
    ctx->r3 = MEM_B(ctx->r1, 0X0);
    // 0x80801B18: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x80801B1C: beq         $a0, $at, L_80801BC0
    if (ctx->r4 == ctx->r1) {
        // 0x80801B20: nop
    
            goto L_80801BC0;
    }
    // 0x80801B20: nop

    // 0x80801B24: beq         $a0, $zero, L_80801BC0
    if (ctx->r4 == 0) {
        // 0x80801B28: nop
    
            goto L_80801BC0;
    }
    // 0x80801B28: nop

    // 0x80801B2C: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x80801B30: beq         $a0, $at, L_80801BC0
    if (ctx->r4 == ctx->r1) {
        // 0x80801B34: nop
    
            goto L_80801BC0;
    }
    // 0x80801B34: nop

    // 0x80801B38: bltz        $v1, L_80801BC0
    if (SIGNED(ctx->r3) < 0) {
        // 0x80801B3C: nop
    
            goto L_80801BC0;
    }
    // 0x80801B3C: nop

    // 0x80801B40: slti        $at, $v1, 0x8
    ctx->r1 = SIGNED(ctx->r3) < 0X8 ? 1 : 0;
    // 0x80801B44: beq         $at, $zero, L_80801BC0
    if (ctx->r1 == 0) {
        // 0x80801B48: nop
    
            goto L_80801BC0;
    }
    // 0x80801B48: nop

    // 0x80801B4C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B50: ori         $at, $at, 0xB3F2
    ctx->r1 = ctx->r1 | 0XB3F2;
    // 0x80801B54: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801B58: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x80801B5C: beq         $at, $v1, L_80801BC0
    if (ctx->r1 == ctx->r3) {
        // 0x80801B60: nop
    
            goto L_80801BC0;
    }
    // 0x80801B60: nop

    // 0x80801B64: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80801B68: sltiu       $at, $v0, 0xF
    ctx->r1 = ctx->r2 < 0XF ? 1 : 0;
    // 0x80801B6C: bne         $at, $zero, L_80801BC0
    if (ctx->r1 != 0) {
        // 0x80801B70: nop
    
            goto L_80801BC0;
    }
    // 0x80801B70: nop

    // 0x80801B74: sltiu       $at, $v0, 0x1C
    ctx->r1 = ctx->r2 < 0X1C ? 1 : 0;
    // 0x80801B78: beq         $at, $zero, L_80801BC0
    if (ctx->r1 == 0) {
        // 0x80801B7C: nop
    
            goto L_80801BC0;
    }
    // 0x80801B7C: nop

    // 0x80801B80: addiu       $at, $zero, 0x11
    ctx->r1 = ADD32(0, 0X11);
    // 0x80801B84: beq         $v0, $at, L_80801BC0
    if (ctx->r2 == ctx->r1) {
        // 0x80801B88: nop
    
            goto L_80801BC0;
    }
    // 0x80801B88: nop

    // 0x80801B8C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B90: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801B94: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801B98: bne         $at, $zero, L_80801BC0
    if (ctx->r1 != 0) {
        // 0x80801B9C: nop
    
            goto L_80801BC0;
    }
    // 0x80801B9C: nop

    // 0x80801BA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801BA4: addiu       $at, $at, 0x5B14
    ctx->r1 = ADD32(ctx->r1, 0X5B14);
    // 0x80801BA8: sll         $v0, $s0, 1
    ctx->r2 = S32(ctx->r16 << 1);
    // 0x80801BAC: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801BB0: lhu         $a0, -0x2($at)
    ctx->r4 = MEM_HU(ctx->r1, -0X2);
    // 0x80801BB4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801BB8: jal         0x80000000
    // 0x80801BBC: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_5;
    // 0x80801BBC: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_5:
L_80801BC0:
    // 0x80801BC0: jal         0x80801250
    // 0x80801BC4: nop

    tooie_cheats_tick(rdram, ctx);
        goto after_6;
    // 0x80801BC4: nop

    after_6:
    // 0x80801BC8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801BCC: lbu         $v0, 0x7760($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801BD0: beq         $v0, $zero, L_80801C08
    if (ctx->r2 == 0) {
        // 0x80801BD4: nop
    
            goto L_80801C08;
    }
    // 0x80801BD4: nop

    // 0x80801BD8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801BDC: lw          $v1, -0x389C($at)
    ctx->r3 = MEM_W(ctx->r1, -0X389C);
    // 0x80801BE0: slti        $at, $v1, 0xF
    ctx->r1 = SIGNED(ctx->r3) < 0XF ? 1 : 0;
    // 0x80801BE4: bne         $at, $zero, L_80801BF0
    if (ctx->r1 != 0) {
        // 0x80801BE8: nop
    
            goto L_80801BF0;
    }
    // 0x80801BE8: nop

    // 0x80801BEC: addiu       $v1, $zero, 0xF
    ctx->r3 = ADD32(0, 0XF);
L_80801BF0:
    // 0x80801BF0: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80801BF4: slt         $at, $at, $v1
    ctx->r1 = SIGNED(ctx->r1) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x80801BF8: bne         $at, $zero, L_80801C20
    if (ctx->r1 != 0) {
        // 0x80801BFC: nop
    
            goto L_80801C20;
    }
    // 0x80801BFC: nop

    // 0x80801C00: j           L_80801C20
    // 0x80801C04: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
        goto L_80801C20;
    // 0x80801C04: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80801C08:
    // 0x80801C08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C0C: lbu         $at, 0x5C98($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5C98);
    // 0x80801C10: beq         $at, $zero, L_80801C34
    if (ctx->r1 == 0) {
        // 0x80801C14: nop
    
            goto L_80801C34;
    }
    // 0x80801C14: nop

    // 0x80801C18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C1C: lw          $v1, 0x5B70($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5B70);
L_80801C20:
    // 0x80801C20: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801C24: sw          $v1, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r3;
    // 0x80801C28: sltu        $at, $zero, $v0
    ctx->r1 = 0 < ctx->r2 ? 1 : 0;
    // 0x80801C2C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801C30: sb          $at, 0x5C98($v0)
    MEM_B(0X5C98, ctx->r2) = ctx->r1;
L_80801C34:
    // 0x80801C34: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80801C38: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80801C3C: jr          $ra
    // 0x80801C40: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80801C40: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8009E5C8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808051A8: beq         $a1, $zero, L_8080534C
    if (ctx->r5 == 0) {
        // 0x808051AC: nop
    
            goto L_8080534C;
    }
    // 0x808051AC: nop

    // 0x808051B0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808051B4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808051B8: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x808051BC: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x808051C0: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x808051C4: lw          $at, 0x120($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X120);
    // 0x808051C8: sw          $a1, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r5;
    // 0x808051CC: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x808051D0: jal         0x80000000
    // 0x808051D4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_0;
    // 0x808051D4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x808051D8: beq         $v0, $zero, L_808051FC
    if (ctx->r2 == 0) {
        // 0x808051DC: nop
    
            goto L_808051FC;
    }
    // 0x808051DC: nop

    // 0x808051E0: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x808051E4: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x808051E8: jal         0x80000000
    // 0x808051EC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_1;
    // 0x808051EC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x808051F0: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x808051F4: jalr        $t9
    // 0x808051F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_2;
    // 0x808051F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
L_808051FC:
    // 0x808051FC: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80805200: lw          $v0, 0x4($at)
    ctx->r2 = MEM_W(ctx->r1, 0X4);
    // 0x80805204: sw          $v0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r2;
    // 0x80805208: lw          $v0, 0x8($at)
    ctx->r2 = MEM_W(ctx->r1, 0X8);
    // 0x8080520C: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
    // 0x80805210: sw          $zero, 0x8($at)
    MEM_W(0X8, ctx->r1) = 0;
    // 0x80805214: jal         0x8F000004
    // 0x80805218: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80805218: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x8080521C: bne         $v0, $zero, L_80805258
    if (ctx->r2 != 0) {
        // 0x80805220: nop
    
            goto L_80805258;
    }
    // 0x80805220: nop

    // 0x80805224: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805228: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x8080522C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80805230: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
    // 0x80805234: beq         $at, $zero, L_80805258
    if (ctx->r1 == 0) {
        // 0x80805238: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80805258;
    }
    // 0x80805238: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
L_8080523C:
    // 0x8080523C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805240: sw          $s1, 0x5CA4($at)
    MEM_W(0X5CA4, ctx->r1) = ctx->r17;
    // 0x80805244: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805248: sw          $v1, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r3;
    // 0x8080524C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805250: j           L_80805304
    // 0x80805254: sb          $a0, 0x5CA8($at)
    MEM_B(0X5CA8, ctx->r1) = ctx->r4;
        goto L_80805304;
    // 0x80805254: sb          $a0, 0x5CA8($at)
    MEM_B(0X5CA8, ctx->r1) = ctx->r4;
L_80805258:
    // 0x80805258: beq         $v0, $zero, L_80805304
    if (ctx->r2 == 0) {
        // 0x8080525C: nop
    
            goto L_80805304;
    }
    // 0x8080525C: nop

    // 0x80805260: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80805264: lw          $s2, 0x0($at)
    ctx->r18 = MEM_W(ctx->r1, 0X0);
    // 0x80805268: lw          $s1, 0x4($at)
    ctx->r17 = MEM_W(ctx->r1, 0X4);
    // 0x8080526C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805270: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80805274: jal         0x80000000
    // 0x80805278: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_4;
    // 0x80805278: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_4:
    // 0x8080527C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805280: lw          $a0, 0x5CA0($at)
    ctx->r4 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805284: bne         $a0, $s0, L_808052B4
    if (ctx->r4 != ctx->r16) {
        // 0x80805288: nop
    
            goto L_808052B4;
    }
    // 0x80805288: nop

    // 0x8080528C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805290: lw          $at, 0x5CA4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA4);
    // 0x80805294: bne         $at, $s2, L_808052BC
    if (ctx->r1 != ctx->r18) {
        // 0x80805298: nop
    
            goto L_808052BC;
    }
    // 0x80805298: nop

    // 0x8080529C: beq         $v0, $zero, L_808052BC
    if (ctx->r2 == 0) {
        // 0x808052A0: nop
    
            goto L_808052BC;
    }
    // 0x808052A0: nop

    // 0x808052A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052A8: sw          $s1, 0x5CA4($at)
    MEM_W(0X5CA4, ctx->r1) = ctx->r17;
    // 0x808052AC: j           L_808052DC
    // 0x808052B0: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_808052DC;
    // 0x808052B0: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_808052B4:
    // 0x808052B4: j           L_808052DC
    // 0x808052B8: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_808052DC;
    // 0x808052B8: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_808052BC:
    // 0x808052BC: beq         $a0, $zero, L_808052DC
    if (ctx->r4 == 0) {
        // 0x808052C0: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_808052DC;
    }
    // 0x808052C0: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808052C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052C8: sb          $zero, 0x5CA8($at)
    MEM_B(0X5CA8, ctx->r1) = 0;
    // 0x808052CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052D0: sw          $zero, 0x5CA4($at)
    MEM_W(0X5CA4, ctx->r1) = 0;
    // 0x808052D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052D8: sw          $zero, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = 0;
L_808052DC:
    // 0x808052DC: bne         $v1, $zero, L_80805304
    if (ctx->r3 != 0) {
        // 0x808052E0: nop
    
            goto L_80805304;
    }
    // 0x808052E0: nop

    // 0x808052E4: beq         $v0, $zero, L_80805304
    if (ctx->r2 == 0) {
        // 0x808052E8: nop
    
            goto L_80805304;
    }
    // 0x808052E8: nop

    // 0x808052EC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808052F0: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x808052F4: jal         0x80000000
    // 0x808052F8: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_5;
    // 0x808052F8: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_5:
    // 0x808052FC: beq         $v0, $zero, L_80805354
    if (ctx->r2 == 0) {
        // 0x80805300: nop
    
            goto L_80805354;
    }
    // 0x80805300: nop

L_80805304:
    // 0x80805304: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80805308: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x8080530C: jal         0x80000000
    // 0x80805310: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_6;
    // 0x80805310: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80805314: beq         $v0, $zero, L_80805338
    if (ctx->r2 == 0) {
        // 0x80805318: nop
    
            goto L_80805338;
    }
    // 0x80805318: nop

    // 0x8080531C: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80805320: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80805324: jal         0x80000000
    // 0x80805328: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_7;
    // 0x80805328: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x8080532C: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80805330: jalr        $t9
    // 0x80805334: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_8;
    // 0x80805334: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
L_80805338:
    // 0x80805338: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x8080533C: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80805340: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80805344: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805348: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
L_8080534C:
    // 0x8080534C: jr          $ra
    // 0x80805350: nop

    return;
    // 0x80805350: nop

L_80805354:
    // 0x80805354: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80805358: j           L_8080523C
    // 0x8080535C: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
        goto L_8080523C;
    // 0x8080535C: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
;}
RECOMP_FUNC void func_8009819C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805360: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80805364: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80805368: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8080536C: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80805370: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80805374: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805378: lw          $at, 0xA4($a0)
    ctx->r1 = MEM_W(ctx->r4, 0XA4);
    // 0x8080537C: lwc1        $f20, 0x8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X8);
    // 0x80805380: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80805384: nop

    // 0x80805388: c.eq.s      $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x8080538C: nop

    // 0x80805390: bc1t        L_808053B4
    if (c1cs) {
        // 0x80805394: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_808053B4;
    }
    // 0x80805394: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805398: jal         0x80000000
    // 0x8080539C: nop

    func_800D8FF8(rdram, ctx);
        goto after_0;
    // 0x8080539C: nop

    after_0:
    // 0x808053A0: sub.s       $f12, $f20, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x808053A4: jal         0x80000000
    // 0x808053A8: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    func_800F0E00(rdram, ctx);
        goto after_1;
    // 0x808053A8: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    after_1:
    // 0x808053AC: lw          $at, 0xA4($s0)
    ctx->r1 = MEM_W(ctx->r16, 0XA4);
    // 0x808053B0: swc1        $f0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->f0.u32l;
L_808053B4:
    // 0x808053B4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808053B8: addiu       $a1, $zero, 0x6
    ctx->r5 = ADD32(0, 0X6);
    // 0x808053BC: jal         0x80000000
    // 0x808053C0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_80098140(rdram, ctx);
        goto after_2;
    // 0x808053C0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x808053C4: jal         0x8F000004
    // 0x808053C8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x808053C8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x808053CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053D0: bne         $v0, $zero, L_80805428
    if (ctx->r2 != 0) {
        // 0x808053D4: lw          $v1, 0x5CA0($at)
        ctx->r3 = MEM_W(ctx->r1, 0X5CA0);
            goto L_80805428;
    }
    // 0x808053D4: lw          $v1, 0x5CA0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5CA0);
    // 0x808053D8: beq         $v1, $zero, L_80805428
    if (ctx->r3 == 0) {
        // 0x808053DC: nop
    
            goto L_80805428;
    }
    // 0x808053DC: nop

L_808053E0:
    // 0x808053E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053E4: sw          $zero, 0x5CA4($at)
    MEM_W(0X5CA4, ctx->r1) = 0;
    // 0x808053E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053EC: sw          $zero, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = 0;
    // 0x808053F0: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
L_808053F4:
    // 0x808053F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053F8: sb          $s1, 0x5CA8($at)
    MEM_B(0X5CA8, ctx->r1) = ctx->r17;
L_808053FC:
    // 0x808053FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805400: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805404: jal         0x8F000030
    // 0x80805408: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    tooie_trot_active(rdram, ctx);
        goto after_4;
    // 0x80805408: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    after_4:
    // 0x8080540C: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80805410: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80805414: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80805418: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8080541C: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x80805420: jr          $ra
    // 0x80805424: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80805424: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
L_80805428:
    // 0x80805428: beq         $v0, $zero, L_808053FC
    if (ctx->r2 == 0) {
        // 0x8080542C: nop
    
            goto L_808053FC;
    }
    // 0x8080542C: nop

    // 0x80805430: bne         $v1, $s0, L_808053FC
    if (ctx->r3 != ctx->r16) {
        // 0x80805434: nop
    
            goto L_808053FC;
    }
    // 0x80805434: nop

    // 0x80805438: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080543C: lw          $at, 0x5CA4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA4);
    // 0x80805440: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x80805444: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x80805448: bne         $v0, $at, L_808054A0
    if (ctx->r2 != ctx->r1) {
        // 0x8080544C: nop
    
            goto L_808054A0;
    }
    // 0x8080544C: nop

    // 0x80805450: addiu       $s2, $zero, 0x2
    ctx->r18 = ADD32(0, 0X2);
    // 0x80805454: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805458: jal         0x80000000
    // 0x8080545C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80091A58(rdram, ctx);
        goto after_5;
    // 0x8080545C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_5:
    // 0x80805460: bne         $v0, $zero, L_808053F4
    if (ctx->r2 != 0) {
        // 0x80805464: addiu       $s1, $zero, 0x3
        ctx->r17 = ADD32(0, 0X3);
            goto L_808053F4;
    }
    // 0x80805464: addiu       $s1, $zero, 0x3
    ctx->r17 = ADD32(0, 0X3);
    // 0x80805468: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080546C: lbu         $v0, 0x5CA8($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X5CA8);
    // 0x80805470: beq         $v0, $s2, L_808054B0
    if (ctx->r2 == ctx->r18) {
        // 0x80805474: nop
    
            goto L_808054B0;
    }
    // 0x80805474: nop

    // 0x80805478: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8080547C: bne         $v0, $at, L_808053FC
    if (ctx->r2 != ctx->r1) {
        // 0x80805480: nop
    
            goto L_808053FC;
    }
    // 0x80805480: nop

    // 0x80805484: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805488: jal         0x80000000
    // 0x8080548C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_6;
    // 0x8080548C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_6:
    // 0x80805490: bne         $v0, $zero, L_808053F4
    if (ctx->r2 != 0) {
        // 0x80805494: addiu       $s1, $zero, 0x2
        ctx->r17 = ADD32(0, 0X2);
            goto L_808053F4;
    }
    // 0x80805494: addiu       $s1, $zero, 0x2
    ctx->r17 = ADD32(0, 0X2);
    // 0x80805498: j           L_808053FC
    // 0x8080549C: nop

        goto L_808053FC;
    // 0x8080549C: nop

L_808054A0:
    // 0x808054A0: bne         $v1, $zero, L_808053E0
    if (ctx->r3 != 0) {
        // 0x808054A4: nop
    
            goto L_808053E0;
    }
    // 0x808054A4: nop

    // 0x808054A8: j           L_808053FC
    // 0x808054AC: nop

        goto L_808053FC;
    // 0x808054AC: nop

L_808054B0:
    // 0x808054B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808054B4: jal         0x80000000
    // 0x808054B8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A58(rdram, ctx);
        goto after_7;
    // 0x808054B8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_7:
    // 0x808054BC: bne         $v0, $zero, L_808053F4
    if (ctx->r2 != 0) {
        // 0x808054C0: nop
    
            goto L_808053F4;
    }
    // 0x808054C0: nop

    // 0x808054C4: j           L_808053FC
    // 0x808054C8: nop

        goto L_808053FC;
    // 0x808054C8: nop

;}
RECOMP_FUNC void func_80800710_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808054CC: lw          $at, 0x164($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X164);
    // 0x808054D0: beq         $at, $zero, L_808054E0
    if (ctx->r1 == 0) {
        // 0x808054D4: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_808054E0;
    }
    // 0x808054D4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808054D8: jr          $ra
    // 0x808054DC: nop

    return;
    // 0x808054DC: nop

L_808054E0:
    // 0x808054E0: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x808054E4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x808054E8: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x808054EC: jal         0x80000000
    // 0x808054F0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8008E39C(rdram, ctx);
        goto after_0;
    // 0x808054F0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x808054F4: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x808054F8: bne         $at, $zero, L_80805540
    if (ctx->r1 != 0) {
        // 0x808054FC: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80805540;
    }
    // 0x808054FC: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80805500: jal         0x8F000004
    // 0x80805504: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x80805504: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_1:
    // 0x80805508: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080550C: bne         $v0, $zero, L_80805550
    if (ctx->r2 != 0) {
        // 0x80805510: lw          $v1, 0x5CA0($at)
        ctx->r3 = MEM_W(ctx->r1, 0X5CA0);
            goto L_80805550;
    }
    // 0x80805510: lw          $v1, 0x5CA0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805514: beq         $v1, $zero, L_80805550
    if (ctx->r3 == 0) {
        // 0x80805518: nop
    
            goto L_80805550;
    }
    // 0x80805518: nop

L_8080551C:
    // 0x8080551C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805520: sb          $zero, 0x5CA8($at)
    MEM_B(0X5CA8, ctx->r1) = 0;
    // 0x80805524: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805528: sw          $zero, 0x5CA4($at)
    MEM_W(0X5CA4, ctx->r1) = 0;
    // 0x8080552C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805530: sw          $zero, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = 0;
L_80805534:
    // 0x80805534: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805538: jal         0x80000000
    // 0x8080553C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_2;
    // 0x8080553C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_2:
L_80805540:
    // 0x80805540: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80805544: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80805548: jr          $ra
    // 0x8080554C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x8080554C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
L_80805550:
    // 0x80805550: beq         $v0, $zero, L_80805534
    if (ctx->r2 == 0) {
        // 0x80805554: nop
    
            goto L_80805534;
    }
    // 0x80805554: nop

    // 0x80805558: bne         $v1, $s0, L_80805534
    if (ctx->r3 != ctx->r16) {
        // 0x8080555C: nop
    
            goto L_80805534;
    }
    // 0x8080555C: nop

    // 0x80805560: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805564: lw          $at, 0x5CA4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA4);
    // 0x80805568: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x8080556C: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x80805570: bne         $v0, $at, L_80805590
    if (ctx->r2 != ctx->r1) {
        // 0x80805574: nop
    
            goto L_80805590;
    }
    // 0x80805574: nop

    // 0x80805578: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080557C: lbu         $at, 0x5CA8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5CA8);
    // 0x80805580: addiu       $v0, $zero, 0x3
    ctx->r2 = ADD32(0, 0X3);
    // 0x80805584: xor         $at, $at, $v0
    ctx->r1 = ctx->r1 ^ ctx->r2;
    // 0x80805588: j           L_80805540
    // 0x8080558C: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_80805540;
    // 0x8080558C: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
L_80805590:
    // 0x80805590: bne         $v1, $zero, L_8080551C
    if (ctx->r3 != 0) {
        // 0x80805594: nop
    
            goto L_8080551C;
    }
    // 0x80805594: nop

    // 0x80805598: j           L_80805534
    // 0x8080559C: nop

        goto L_80805534;
    // 0x8080559C: nop

;}
RECOMP_FUNC void func_800F86D8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808055A0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808055A4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808055A8: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808055AC: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808055B0: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x808055B4: lw          $s0, 0x5490($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X5490);
    // 0x808055B8: beq         $s0, $zero, L_808055F0
    if (ctx->r16 == 0) {
        // 0x808055BC: nop
    
            goto L_808055F0;
    }
    // 0x808055BC: nop

    // 0x808055C0: jal         0x80000000
    // 0x808055C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_0;
    // 0x808055C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
    // 0x808055C8: beq         $s0, $v0, L_808055E8
    if (ctx->r16 == ctx->r2) {
        // 0x808055CC: nop
    
            goto L_808055E8;
    }
    // 0x808055CC: nop

    // 0x808055D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808055D4: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x808055D8: bne         $at, $s0, L_808055E8
    if (ctx->r1 != ctx->r16) {
        // 0x808055DC: nop
    
            goto L_808055E8;
    }
    // 0x808055DC: nop

    // 0x808055E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808055E4: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_808055E8:
    // 0x808055E8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808055EC: sw          $v0, 0x5490($at)
    MEM_W(0X5490, ctx->r1) = ctx->r2;
L_808055F0:
    // 0x808055F0: addiu       $at, $s1, 0x5490
    ctx->r1 = ADD32(ctx->r17, 0X5490);
    // 0x808055F4: lw          $s0, 0x4($at)
    ctx->r16 = MEM_W(ctx->r1, 0X4);
    // 0x808055F8: beq         $s0, $zero, L_80805634
    if (ctx->r16 == 0) {
        // 0x808055FC: nop
    
            goto L_80805634;
    }
    // 0x808055FC: nop

    // 0x80805600: jal         0x80000000
    // 0x80805604: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_1;
    // 0x80805604: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80805608: beq         $s0, $v0, L_80805628
    if (ctx->r16 == ctx->r2) {
        // 0x8080560C: nop
    
            goto L_80805628;
    }
    // 0x8080560C: nop

    // 0x80805610: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805614: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805618: bne         $at, $s0, L_80805628
    if (ctx->r1 != ctx->r16) {
        // 0x8080561C: nop
    
            goto L_80805628;
    }
    // 0x8080561C: nop

    // 0x80805620: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805624: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_80805628:
    // 0x80805628: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080562C: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805630: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
L_80805634:
    // 0x80805634: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805638: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x8080563C: lw          $s0, 0x8($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X8);
    // 0x80805640: beq         $s0, $zero, L_8080567C
    if (ctx->r16 == 0) {
        // 0x80805644: nop
    
            goto L_8080567C;
    }
    // 0x80805644: nop

    // 0x80805648: jal         0x80000000
    // 0x8080564C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_2;
    // 0x8080564C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x80805650: beq         $s0, $v0, L_80805670
    if (ctx->r16 == ctx->r2) {
        // 0x80805654: nop
    
            goto L_80805670;
    }
    // 0x80805654: nop

    // 0x80805658: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080565C: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805660: bne         $at, $s0, L_80805670
    if (ctx->r1 != ctx->r16) {
        // 0x80805664: nop
    
            goto L_80805670;
    }
    // 0x80805664: nop

    // 0x80805668: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080566C: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_80805670:
    // 0x80805670: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805674: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805678: sw          $v0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r2;
L_8080567C:
    // 0x8080567C: lw          $s0, 0xC($s1)
    ctx->r16 = MEM_W(ctx->r17, 0XC);
    // 0x80805680: beq         $s0, $zero, L_808056BC
    if (ctx->r16 == 0) {
        // 0x80805684: nop
    
            goto L_808056BC;
    }
    // 0x80805684: nop

    // 0x80805688: jal         0x80000000
    // 0x8080568C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_3;
    // 0x8080568C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80805690: beq         $s0, $v0, L_808056B0
    if (ctx->r16 == ctx->r2) {
        // 0x80805694: nop
    
            goto L_808056B0;
    }
    // 0x80805694: nop

    // 0x80805698: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080569C: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x808056A0: bne         $at, $s0, L_808056B0
    if (ctx->r1 != ctx->r16) {
        // 0x808056A4: nop
    
            goto L_808056B0;
    }
    // 0x808056A4: nop

    // 0x808056A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808056AC: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_808056B0:
    // 0x808056B0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808056B4: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808056B8: sw          $v0, 0xC($at)
    MEM_W(0XC, ctx->r1) = ctx->r2;
L_808056BC:
    // 0x808056BC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808056C0: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x808056C4: lw          $s0, 0x10($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X10);
    // 0x808056C8: beq         $s0, $zero, L_80805704
    if (ctx->r16 == 0) {
        // 0x808056CC: nop
    
            goto L_80805704;
    }
    // 0x808056CC: nop

    // 0x808056D0: jal         0x80000000
    // 0x808056D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_4;
    // 0x808056D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x808056D8: beq         $s0, $v0, L_808056F8
    if (ctx->r16 == ctx->r2) {
        // 0x808056DC: nop
    
            goto L_808056F8;
    }
    // 0x808056DC: nop

    // 0x808056E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808056E4: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x808056E8: bne         $at, $s0, L_808056F8
    if (ctx->r1 != ctx->r16) {
        // 0x808056EC: nop
    
            goto L_808056F8;
    }
    // 0x808056EC: nop

    // 0x808056F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808056F4: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_808056F8:
    // 0x808056F8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808056FC: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805700: sw          $v0, 0x10($at)
    MEM_W(0X10, ctx->r1) = ctx->r2;
L_80805704:
    // 0x80805704: lw          $s0, 0x14($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X14);
    // 0x80805708: beq         $s0, $zero, L_80805744
    if (ctx->r16 == 0) {
        // 0x8080570C: nop
    
            goto L_80805744;
    }
    // 0x8080570C: nop

    // 0x80805710: jal         0x80000000
    // 0x80805714: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_5;
    // 0x80805714: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80805718: beq         $s0, $v0, L_80805738
    if (ctx->r16 == ctx->r2) {
        // 0x8080571C: nop
    
            goto L_80805738;
    }
    // 0x8080571C: nop

    // 0x80805720: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805724: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805728: bne         $at, $s0, L_80805738
    if (ctx->r1 != ctx->r16) {
        // 0x8080572C: nop
    
            goto L_80805738;
    }
    // 0x8080572C: nop

    // 0x80805730: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805734: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_80805738:
    // 0x80805738: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080573C: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805740: sw          $v0, 0x14($at)
    MEM_W(0X14, ctx->r1) = ctx->r2;
L_80805744:
    // 0x80805744: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805748: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x8080574C: lw          $s0, 0x18($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X18);
    // 0x80805750: beq         $s0, $zero, L_8080578C
    if (ctx->r16 == 0) {
        // 0x80805754: nop
    
            goto L_8080578C;
    }
    // 0x80805754: nop

    // 0x80805758: jal         0x80000000
    // 0x8080575C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_6;
    // 0x8080575C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80805760: beq         $s0, $v0, L_80805780
    if (ctx->r16 == ctx->r2) {
        // 0x80805764: nop
    
            goto L_80805780;
    }
    // 0x80805764: nop

    // 0x80805768: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080576C: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x80805770: bne         $at, $s0, L_80805780
    if (ctx->r1 != ctx->r16) {
        // 0x80805774: nop
    
            goto L_80805780;
    }
    // 0x80805774: nop

    // 0x80805778: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080577C: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_80805780:
    // 0x80805780: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805784: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805788: sw          $v0, 0x18($at)
    MEM_W(0X18, ctx->r1) = ctx->r2;
L_8080578C:
    // 0x8080578C: lw          $s0, 0x1C($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X1C);
    // 0x80805790: beq         $s0, $zero, L_808057CC
    if (ctx->r16 == 0) {
        // 0x80805794: nop
    
            goto L_808057CC;
    }
    // 0x80805794: nop

    // 0x80805798: jal         0x80000000
    // 0x8080579C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_7;
    // 0x8080579C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808057A0: beq         $s0, $v0, L_808057C0
    if (ctx->r16 == ctx->r2) {
        // 0x808057A4: nop
    
            goto L_808057C0;
    }
    // 0x808057A4: nop

    // 0x808057A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808057AC: lw          $at, 0x5CA0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5CA0);
    // 0x808057B0: bne         $at, $s0, L_808057C0
    if (ctx->r1 != ctx->r16) {
        // 0x808057B4: nop
    
            goto L_808057C0;
    }
    // 0x808057B4: nop

    // 0x808057B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808057BC: sw          $v0, 0x5CA0($at)
    MEM_W(0X5CA0, ctx->r1) = ctx->r2;
L_808057C0:
    // 0x808057C0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808057C4: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808057C8: sw          $v0, 0x1C($at)
    MEM_W(0X1C, ctx->r1) = ctx->r2;
L_808057CC:
    // 0x808057CC: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808057D0: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808057D4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808057D8: jr          $ra
    // 0x808057DC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808057DC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_808000DC_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808057E0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808057E4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808057E8: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808057EC: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808057F0: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x808057F4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x808057F8: jal         0x8F000004
    // 0x808057FC: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x808057FC: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x80805800: bne         $v0, $zero, L_8080582C
    if (ctx->r2 != 0) {
        // 0x80805804: nop
    
            goto L_8080582C;
    }
    // 0x80805804: nop

    // 0x80805808: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080580C: addiu       $at, $at, 0x5B40
    ctx->r1 = ADD32(ctx->r1, 0X5B40);
    // 0x80805810: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805814: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805818: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x8080581C: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80805820: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805824: jal         0x80000000
    // 0x80805828: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805828: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_8080582C:
    // 0x8080582C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805830: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805834: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805838: jr          $ra
    // 0x8080583C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x8080583C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_80800020_bsblongleg(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805840: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805844: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805848: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8080584C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80805850: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805854: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805858: jal         0x8F000004
    // 0x8080585C: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x8080585C: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x80805860: bne         $v0, $zero, L_8080588C
    if (ctx->r2 != 0) {
        // 0x80805864: nop
    
            goto L_8080588C;
    }
    // 0x80805864: nop

    // 0x80805868: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080586C: addiu       $at, $at, 0x5B38
    ctx->r1 = ADD32(ctx->r1, 0X5B38);
    // 0x80805870: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805874: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805878: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x8080587C: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80805880: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805884: jal         0x80000000
    // 0x80805888: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805888: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_8080588C:
    // 0x8080588C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805890: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805894: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805898: jr          $ra
    // 0x8080589C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x8080589C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void tooie_text_timer_advanced(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801C50: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801C54: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80801C58: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80801C5C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80801C60: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80801C64: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80801C68: jal         0x8F000004
    // 0x80801C6C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801C6C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    after_0:
    // 0x80801C70: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80801C74: beq         $v0, $at, L_80801CB8
    if (ctx->r2 == ctx->r1) {
        // 0x80801C78: nop
    
            goto L_80801CB8;
    }
    // 0x80801C78: nop

    // 0x80801C7C: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80801C80: beq         $v0, $at, L_80801CA0
    if (ctx->r2 == ctx->r1) {
        // 0x80801C84: mtc1        $s1, $f0
        ctx->f0.u32l = ctx->r17;
            goto L_80801CA0;
    }
    // 0x80801C84: mtc1        $s1, $f0
    ctx->f0.u32l = ctx->r17;
    // 0x80801C88: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80801C8C: bne         $v0, $at, L_80801CCC
    if (ctx->r2 != ctx->r1) {
        // 0x80801C90: nop
    
            goto L_80801CCC;
    }
    // 0x80801C90: nop

    // 0x80801C94: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801C98: j           L_80801CC8
    // 0x80801C9C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
        goto L_80801CC8;
    // 0x80801C9C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80801CA0:
    // 0x80801CA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801CA4: lwc1        $f2, 0x58FC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X58FC);
    // 0x80801CA8: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801CAC: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801CB0: j           L_80801CC8
    // 0x80801CB4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_80801CC8;
    // 0x80801CB4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_80801CB8:
    // 0x80801CB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801CBC: lwc1        $f0, 0x5948($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5948);
    // 0x80801CC0: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801CC4: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80801CC8:
    // 0x80801CC8: swc1        $f0, 0x1D4($s0)
    MEM_W(0X1D4, ctx->r16) = ctx->f0.u32l;
L_80801CCC:
    // 0x80801CCC: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80801CD0: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80801CD4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80801CD8: jr          $ra
    // 0x80801CDC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80801CDC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
