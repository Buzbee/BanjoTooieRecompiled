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
    // 0x80801E18: lwc1        $f2, 0x550C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X550C);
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
    // 0x80801E30: lwc1        $f2, 0x55AC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x80801E34: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801E38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E3C: lwc1        $f4, 0x5564($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5564);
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
    // 0x80801E5C: lwc1        $f2, 0x5580($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5580);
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
    // 0x80801F34: sw          $zero, 0x57E0($at)
    MEM_W(0X57E0, ctx->r1) = 0;
    // 0x80801F38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F3C: sw          $zero, 0x57E4($at)
    MEM_W(0X57E4, ctx->r1) = 0;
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
    // 0x80801F6C: lwc1        $f4, 0x5514($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x80801F70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F74: lwc1        $f2, 0x554C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X554C);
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
    // 0x80801F94: lwc1        $f4, 0x550C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X550C);
    // 0x80801F98: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80801F9C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FA0: lwc1        $f6, 0x55D0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x80801FA4: mul.s       $f26, $f4, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
L_80801FA8:
    // 0x80801FA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801FAC: lwc1        $f4, 0x55B0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55B0);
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
    // 0x80801FD0: lwc1        $f2, 0x5574($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5574);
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
    // 0x80802074: lwc1        $f0, 0x5574($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5574);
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
    // 0x808020E0: sw          $zero, 0x57E0($at)
    MEM_W(0X57E0, ctx->r1) = 0;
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
    // 0x80802124: lwc1        $f2, 0x57E4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X57E4);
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
    // 0x80802134: swc1        $f30, 0x57E4($at)
    MEM_W(0X57E4, ctx->r1) = ctx->f30.u32l;
        goto L_8080217C;
    // 0x80802134: swc1        $f30, 0x57E4($at)
    MEM_W(0X57E4, ctx->r1) = ctx->f30.u32l;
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
    // 0x80802160: lwc1        $f2, 0x57E4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X57E4);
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
    // 0x80802170: lwc1        $f4, 0x57E0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X57E0);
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
    // 0x80802184: lwc1        $f0, 0x57E0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X57E0);
        goto L_80802260;
    // 0x80802184: lwc1        $f0, 0x57E0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X57E0);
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
    // 0x808021E8: lwc1        $f2, 0x55D8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x808021EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021F0: lwc1        $f4, 0x55A8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55A8);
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
    // 0x80802214: lwc1        $f4, 0x57E4($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X57E4);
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
    // 0x80802230: lwc1        $f0, 0x57E0($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X57E0);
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
    // 0x80802248: swc1        $f0, 0x57E0($at)
    MEM_W(0X57E0, ctx->r1) = ctx->f0.u32l;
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
    // 0x8080225C: swc1        $f2, 0x57E4($at)
    MEM_W(0X57E4, ctx->r1) = ctx->f2.u32l;
L_80802260:
    // 0x80802260: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802264: lwc1        $f2, 0x558C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X558C);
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
    // 0x8080227C: lwc1        $f2, 0x550C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X550C);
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
    // 0x80802294: swc1        $f2, 0x57E0($at)
    MEM_W(0X57E0, ctx->r1) = ctx->f2.u32l;
    // 0x80802298: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080229C:
    // 0x8080229C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022A0: lwc1        $f4, 0x5594($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x808022A4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808022A8: lwc1        $f2, 0x57E4($v0)
    ctx->f2.u32l = MEM_W(ctx->r2, 0X57E4);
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
    // 0x808022C0: lwc1        $f4, 0x55AC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55AC);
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
    // 0x808022D4: swc1        $f4, 0x57E4($v0)
    MEM_W(0X57E4, ctx->r2) = ctx->f4.u32l;
    // 0x808022D8: mov.s       $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.fl = ctx->f4.fl;
L_808022DC:
    // 0x808022DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022E0: lwc1        $f4, 0x550C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X550C);
    // 0x808022E4: add.s       $f20, $f2, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x808022E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022EC: lwc1        $f2, 0x5584($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5584);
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
    // 0x80801094: sb          $v0, 0x57F0($at)
    MEM_B(0X57F0, ctx->r1) = ctx->r2;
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
        // 0x80802540: sb          $v1, 0x57E8($v0)
        MEM_B(0X57E8, ctx->r2) = ctx->r3;
            goto L_80802548;
    }
    // 0x80802540: sb          $v1, 0x57E8($v0)
    MEM_B(0X57E8, ctx->r2) = ctx->r3;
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
    // 0x80802560: lwc1        $f28, 0x55B8($at)
    ctx->f28.u32l = MEM_W(ctx->r1, 0X55B8);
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
    // 0x80802590: lwc1        $f0, 0x55D8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55D8);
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
    // 0x80801014: lbu         $s0, 0x57E8($at)
    ctx->r16 = MEM_BU(ctx->r1, 0X57E8);
    // 0x80801018: sb          $zero, 0x57E8($at)
    MEM_B(0X57E8, ctx->r1) = 0;
    // 0x8080101C: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801020: lw          $at, 0x57EC($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X57EC);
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
    // 0x80801034: sw          $s0, 0x57EC($s1)
    MEM_W(0X57EC, ctx->r17) = ctx->r16;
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
    // 0x808011CC: lbu         $at, 0x57F0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X57F0);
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
    // 0x808011DC: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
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
    // 0x80801208: sb          $zero, 0x57F0($at)
    MEM_B(0X57F0, ctx->r1) = 0;
    // 0x8080120C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801210: sw          $zero, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = 0;
    // 0x80801214: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801218: lw          $at, 0x57F4($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X57F4);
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
    // 0x8080122C: sw          $s0, 0x57F4($s1)
    MEM_W(0X57F4, ctx->r17) = ctx->r16;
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
    // 0x808028EC: lwc1        $f0, 0x5550($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5550);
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
    // 0x808019E4: lbu         $at, 0x58B4($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58B4);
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
    // 0x808019F8: sb          $v0, 0x58C4($at)
    MEM_B(0X58C4, ctx->r1) = ctx->r2;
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
    // 0x80802AE0: sb          $v0, 0x57F0($at)
    MEM_B(0X57F0, ctx->r1) = ctx->r2;
L_80802AE4:
    // 0x80802AE4: lwc1        $f0, 0x5574($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X5574);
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
    // 0x80802BC8: lwc1        $f0, 0x55B4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55B4);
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
    // 0x808012C4: sb          $a2, 0x588C($a1)
    MEM_B(0X588C, ctx->r5) = ctx->r6;
    // 0x808012C8: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808012CC: sh          $at, 0x5868($a1)
    MEM_H(0X5868, ctx->r5) = ctx->r1;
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
    // 0x808012F8: sb          $a1, 0x5890($a0)
    MEM_B(0X5890, ctx->r4) = ctx->r5;
    // 0x808012FC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801300: sh          $v1, 0x586C($a0)
    MEM_H(0X586C, ctx->r4) = ctx->r3;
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
    // 0x80801328: sb          $a2, 0x5894($a1)
    MEM_B(0X5894, ctx->r5) = ctx->r6;
    // 0x8080132C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801330: sh          $at, 0x5870($a1)
    MEM_H(0X5870, ctx->r5) = ctx->r1;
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
    // 0x8080135C: sb          $a1, 0x5898($a0)
    MEM_B(0X5898, ctx->r4) = ctx->r5;
    // 0x80801360: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801364: sh          $v1, 0x5874($a0)
    MEM_H(0X5874, ctx->r4) = ctx->r3;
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
    // 0x8080138C: sb          $a2, 0x589C($a1)
    MEM_B(0X589C, ctx->r5) = ctx->r6;
    // 0x80801390: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801394: sh          $at, 0x5878($a1)
    MEM_H(0X5878, ctx->r5) = ctx->r1;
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
    // 0x808013C0: sb          $a1, 0x58A0($a0)
    MEM_B(0X58A0, ctx->r4) = ctx->r5;
    // 0x808013C4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808013C8: sh          $v1, 0x587C($a0)
    MEM_H(0X587C, ctx->r4) = ctx->r3;
    // 0x808013CC: j           L_8080153C
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_8080153C;
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808013D4:
    // 0x808013D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808013D8: lbu         $at, 0x588C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X588C);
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
    // 0x80801400: lhu         $at, 0x5868($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5868);
    // 0x80801404: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801408:
    // 0x80801408: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080140C: sb          $zero, 0x588C($at)
    MEM_B(0X588C, ctx->r1) = 0;
L_80801410:
    // 0x80801410: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801414: lbu         $at, 0x5890($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5890);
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
    // 0x8080143C: lhu         $at, 0x586C($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X586C);
    // 0x80801440: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801444:
    // 0x80801444: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801448: sb          $zero, 0x5890($at)
    MEM_B(0X5890, ctx->r1) = 0;
L_8080144C:
    // 0x8080144C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801450: lbu         $at, 0x5894($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5894);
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
    // 0x80801478: lhu         $at, 0x5870($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5870);
    // 0x8080147C: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801480:
    // 0x80801480: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801484: sb          $zero, 0x5894($at)
    MEM_B(0X5894, ctx->r1) = 0;
L_80801488:
    // 0x80801488: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080148C: lbu         $at, 0x5898($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5898);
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
    // 0x808014B4: lhu         $at, 0x5874($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5874);
    // 0x808014B8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014BC:
    // 0x808014BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C0: sb          $zero, 0x5898($at)
    MEM_B(0X5898, ctx->r1) = 0;
L_808014C4:
    // 0x808014C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C8: lbu         $at, 0x589C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X589C);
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
    // 0x808014F0: lhu         $at, 0x5878($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5878);
    // 0x808014F4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014F8:
    // 0x808014F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014FC: sb          $zero, 0x589C($at)
    MEM_B(0X589C, ctx->r1) = 0;
L_80801500:
    // 0x80801500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801504: lbu         $at, 0x58A0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58A0);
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
    // 0x8080152C: lhu         $at, 0x587C($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X587C);
    // 0x80801530: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801534:
    // 0x80801534: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801538: sb          $zero, 0x58A0($at)
    MEM_B(0X58A0, ctx->r1) = 0;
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
    // 0x80801570: sb          $a2, 0x58A4($a1)
    MEM_B(0X58A4, ctx->r5) = ctx->r6;
    // 0x80801574: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801578: sh          $at, 0x5880($a1)
    MEM_H(0X5880, ctx->r5) = ctx->r1;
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
    // 0x808015A4: sb          $a1, 0x58A8($a0)
    MEM_B(0X58A8, ctx->r4) = ctx->r5;
    // 0x808015A8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808015AC: sh          $v1, 0x5884($a0)
    MEM_H(0X5884, ctx->r4) = ctx->r3;
    // 0x808015B0: j           L_80801630
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_80801630;
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808015B8:
    // 0x808015B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015BC: lbu         $at, 0x58A4($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58A4);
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
    // 0x808015E4: lhu         $at, 0x5880($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5880);
    // 0x808015E8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808015EC:
    // 0x808015EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F0: sb          $zero, 0x58A4($at)
    MEM_B(0X58A4, ctx->r1) = 0;
L_808015F4:
    // 0x808015F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F8: lbu         $at, 0x58A8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58A8);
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
    // 0x80801620: lhu         $at, 0x5884($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5884);
    // 0x80801624: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801628:
    // 0x80801628: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080162C: sb          $zero, 0x58A8($at)
    MEM_B(0X58A8, ctx->r1) = 0;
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
    // 0x80801664: sb          $a1, 0x58AC($a0)
    MEM_B(0X58AC, ctx->r4) = ctx->r5;
    // 0x80801668: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080166C: sh          $at, 0x5888($a0)
    MEM_H(0X5888, ctx->r4) = ctx->r1;
    // 0x80801670: j           L_808016B4
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
        goto L_808016B4;
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
L_80801678:
    // 0x80801678: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080167C: lbu         $at, 0x58AC($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58AC);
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
    // 0x808016A4: lhu         $at, 0x5888($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5888);
    // 0x808016A8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808016AC:
    // 0x808016AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016B0: sb          $zero, 0x58AC($at)
    MEM_B(0X58AC, ctx->r1) = 0;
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
    // 0x80801764: addiu       $v0, $v0, 0x5800
    ctx->r2 = ADD32(ctx->r2, 0X5800);
    // 0x80801768: addu        $s2, $v0, $at
    ctx->r18 = ADD32(ctx->r2, ctx->r1);
    // 0x8080176C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801770: addiu       $s3, $at, 0x55F0
    ctx->r19 = ADD32(ctx->r1, 0X55F0);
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
    // 0x808017F8: addiu       $at, $at, 0x5858
    ctx->r1 = ADD32(ctx->r1, 0X5858);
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
    // 0x80801848: addiu       $at, $at, 0x5858
    ctx->r1 = ADD32(ctx->r1, 0X5858);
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
    // 0x80802C14: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80802C18: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80802C1C: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80802C20: addiu       $at, $a0, -0xED
    ctx->r1 = ADD32(ctx->r4, -0XED);
    // 0x80802C24: sltiu       $at, $at, 0x3C
    ctx->r1 = ctx->r1 < 0X3C ? 1 : 0;
    // 0x80802C28: beq         $at, $zero, L_80802C4C
    if (ctx->r1 == 0) {
        // 0x80802C2C: nop
    
            goto L_80802C4C;
    }
    // 0x80802C2C: nop

    // 0x80802C30: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802C34: jal         0x8F000004
    // 0x80802C38: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80802C38: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    after_0:
    // 0x80802C3C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802C40: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802C44: bne         $at, $zero, L_80802C54
    if (ctx->r1 != 0) {
        // 0x80802C48: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_80802C54;
    }
    // 0x80802C48: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80802C4C:
    // 0x80802C4C: jal         0x808018C4
    // 0x80802C50: nop

    flag_get_raw_000008C4(rdram, ctx);
        goto after_1;
    // 0x80802C50: nop

    after_1:
L_80802C54:
    // 0x80802C54: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80802C58: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80802C5C: jr          $ra
    // 0x80802C60: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80802C60: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8010FC38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802C64: addiu       $sp, $sp, -0xC8
    ctx->r29 = ADD32(ctx->r29, -0XC8);
    // 0x80802C68: sdc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0XC0, ctx->r29);
    // 0x80802C6C: sdc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0XB8, ctx->r29);
    // 0x80802C70: sdc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0XB0, ctx->r29);
    // 0x80802C74: sdc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0XA8, ctx->r29);
    // 0x80802C78: sdc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0XA0, ctx->r29);
    // 0x80802C7C: sdc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X98, ctx->r29);
    // 0x80802C80: sw          $ra, 0x94($sp)
    MEM_W(0X94, ctx->r29) = ctx->r31;
    // 0x80802C84: sw          $s6, 0x90($sp)
    MEM_W(0X90, ctx->r29) = ctx->r22;
    // 0x80802C88: sw          $s5, 0x8C($sp)
    MEM_W(0X8C, ctx->r29) = ctx->r21;
    // 0x80802C8C: sw          $s4, 0x88($sp)
    MEM_W(0X88, ctx->r29) = ctx->r20;
    // 0x80802C90: sw          $s3, 0x84($sp)
    MEM_W(0X84, ctx->r29) = ctx->r19;
    // 0x80802C94: sw          $s2, 0x80($sp)
    MEM_W(0X80, ctx->r29) = ctx->r18;
    // 0x80802C98: sw          $s1, 0x7C($sp)
    MEM_W(0X7C, ctx->r29) = ctx->r17;
    // 0x80802C9C: sw          $s0, 0x78($sp)
    MEM_W(0X78, ctx->r29) = ctx->r16;
    // 0x80802CA0: lhu         $v0, 0x16($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X16);
    // 0x80802CA4: lbu         $at, 0x18($a0)
    ctx->r1 = MEM_BU(ctx->r4, 0X18);
    // 0x80802CA8: bne         $at, $zero, L_80802CBC
    if (ctx->r1 != 0) {
        // 0x80802CAC: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80802CBC;
    }
    // 0x80802CAC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802CB0: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80802CB4: beq         $at, $zero, L_80802D14
    if (ctx->r1 == 0) {
        // 0x80802CB8: nop
    
            goto L_80802D14;
    }
    // 0x80802CB8: nop

L_80802CBC:
    // 0x80802CBC: addiu       $at, $zero, 0x8
    ctx->r1 = ADD32(0, 0X8);
    // 0x80802CC0: beq         $v0, $at, L_80802D08
    if (ctx->r2 == ctx->r1) {
        // 0x80802CC4: nop
    
            goto L_80802D08;
    }
    // 0x80802CC4: nop

    // 0x80802CC8: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80802CCC: beq         $v0, $at, L_80802CF4
    if (ctx->r2 == ctx->r1) {
        // 0x80802CD0: nop
    
            goto L_80802CF4;
    }
    // 0x80802CD0: nop

    // 0x80802CD4: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802CD8: bne         $v0, $at, L_80802D14
    if (ctx->r2 != ctx->r1) {
        // 0x80802CDC: nop
    
            goto L_80802D14;
    }
    // 0x80802CDC: nop

    // 0x80802CE0: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80802CE4: jal         0x80000000
    // 0x80802CE8: nop

    func_80110588(rdram, ctx);
        goto after_0;
    // 0x80802CE8: nop

    after_0:
    // 0x80802CEC: j           L_80802D14
    // 0x80802CF0: nop

        goto L_80802D14;
    // 0x80802CF0: nop

L_80802CF4:
    // 0x80802CF4: lw          $a0, 0x8($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X8);
    // 0x80802CF8: jal         0x80000000
    // 0x80802CFC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncfixposrot_entrypoint_6(rdram, ctx);
        goto after_1;
    // 0x80802CFC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
    // 0x80802D00: j           L_80802D14
    // 0x80802D04: nop

        goto L_80802D14;
    // 0x80802D04: nop

L_80802D08:
    // 0x80802D08: lh          $a0, 0x14($s0)
    ctx->r4 = MEM_H(ctx->r16, 0X14);
    // 0x80802D0C: jal         0x80000000
    // 0x80802D10: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncpod_entrypoint_14(rdram, ctx);
        goto after_2;
    // 0x80802D10: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
L_80802D14:
    // 0x80802D14: lbu         $at, 0x18($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X18);
    // 0x80802D18: bne         $at, $zero, L_80802D28
    if (ctx->r1 != 0) {
        // 0x80802D1C: addiu       $s4, $zero, 0x1
        ctx->r20 = ADD32(0, 0X1);
            goto L_80802D28;
    }
    // 0x80802D1C: addiu       $s4, $zero, 0x1
    ctx->r20 = ADD32(0, 0X1);
    // 0x80802D20: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80802D24: sltu        $s4, $zero, $at
    ctx->r20 = 0 < ctx->r1 ? 1 : 0;
L_80802D28:
    // 0x80802D28: lhu         $s5, 0x16($s0)
    ctx->r21 = MEM_HU(ctx->r16, 0X16);
    // 0x80802D2C: lw          $s3, 0x4($s0)
    ctx->r19 = MEM_W(ctx->r16, 0X4);
    // 0x80802D30: lw          $s2, 0x0($s0)
    ctx->r18 = MEM_W(ctx->r16, 0X0);
    // 0x80802D34: lw          $s6, 0x1C($s0)
    ctx->r22 = MEM_W(ctx->r16, 0X1C);
    // 0x80802D38: jal         0x8F000004
    // 0x80802D3C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80802D3C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_3:
    // 0x80802D40: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802D44: jal         0x8F000004
    // 0x80802D48: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_4;
    // 0x80802D48: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_4:
    // 0x80802D4C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802D50: sw          $zero, 0x50($sp)
    MEM_W(0X50, ctx->r29) = 0;
    // 0x80802D54: lw          $a0, 0x54DC($at)
    ctx->r4 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802D58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D5C: lw          $v1, 0x57BC($at)
    ctx->r3 = MEM_W(ctx->r1, 0X57BC);
    // 0x80802D60: sltiu       $at, $s6, 0x8
    ctx->r1 = ctx->r22 < 0X8 ? 1 : 0;
    // 0x80802D64: beq         $at, $zero, L_80802EE0
    if (ctx->r1 == 0) {
        // 0x80802D68: sw          $zero, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = 0;
            goto L_80802EE0;
    }
    // 0x80802D68: sw          $zero, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = 0;
    // 0x80802D6C: bne         $s6, $a0, L_80802EE0
    if (ctx->r22 != ctx->r4) {
        // 0x80802D70: nop
    
            goto L_80802EE0;
    }
    // 0x80802D70: nop

    // 0x80802D74: beq         $s6, $v1, L_80802DA0
    if (ctx->r22 == ctx->r3) {
        // 0x80802D78: nop
    
            goto L_80802DA0;
    }
    // 0x80802D78: nop

    // 0x80802D7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D80: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80802D84: sb          $zero, 0x58C4($v1)
    MEM_B(0X58C4, ctx->r3) = 0;
    // 0x80802D88: sb          $zero, 0x58B4($at)
    MEM_B(0X58B4, ctx->r1) = 0;
    // 0x80802D8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D90: sw          $s6, 0x57BC($at)
    MEM_W(0X57BC, ctx->r1) = ctx->r22;
    // 0x80802D94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D98: lui         $v1, 0x3F80
    ctx->r3 = S32(0X3F80 << 16);
    // 0x80802D9C: sw          $v1, 0x57C0($at)
    MEM_W(0X57C0, ctx->r1) = ctx->r3;
L_80802DA0:
    // 0x80802DA0: sll         $at, $s6, 2
    ctx->r1 = S32(ctx->r22 << 2);
    // 0x80802DA4: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80802DA8: addiu       $v1, $v1, 0x5490
    ctx->r3 = ADD32(ctx->r3, 0X5490);
    // 0x80802DAC: addu        $at, $v1, $at
    ctx->r1 = ADD32(ctx->r3, ctx->r1);
    // 0x80802DB0: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80802DB4: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802DB8: bgez        $a2, L_80802DD8
    if (SIGNED(ctx->r6) >= 0) {
        // 0x80802DBC: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802DD8;
    }
    // 0x80802DBC: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802DC0: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802DC4: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802DC8: sltu        $at, $at, $a2
    ctx->r1 = ctx->r1 < ctx->r6 ? 1 : 0;
    // 0x80802DCC: bne         $at, $zero, L_80802DD8
    if (ctx->r1 != 0) {
        // 0x80802DD0: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802DD8;
    }
    // 0x80802DD0: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802DD4: lw          $v1, 0xE4($a2)
    ctx->r3 = MEM_W(ctx->r6, 0XE4);
L_80802DD8:
    // 0x80802DD8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80802DDC: xor         $at, $s1, $a1
    ctx->r1 = ctx->r17 ^ ctx->r5;
    // 0x80802DE0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802DE4: and         $at, $at, $s4
    ctx->r1 = ctx->r1 & ctx->r20;
    // 0x80802DE8: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x80802DEC: bne         $at, $a3, L_80802F00
    if (ctx->r1 != ctx->r7) {
        // 0x80802DF0: nop
    
            goto L_80802F00;
    }
    // 0x80802DF0: nop

    // 0x80802DF4: andi        $at, $s5, 0xFFFF
    ctx->r1 = ctx->r21 & 0XFFFF;
    // 0x80802DF8: bne         $at, $a1, L_80802EF8
    if (ctx->r1 != ctx->r5) {
        // 0x80802DFC: nop
    
            goto L_80802EF8;
    }
    // 0x80802DFC: nop

    // 0x80802E00: bgez        $s2, L_80802F10
    if (SIGNED(ctx->r18) >= 0) {
        // 0x80802E04: nop
    
            goto L_80802F10;
    }
    // 0x80802E04: nop

    // 0x80802E08: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E0C: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E10: sltu        $at, $at, $s2
    ctx->r1 = ctx->r1 < ctx->r18 ? 1 : 0;
    // 0x80802E14: bne         $at, $zero, L_80802F08
    if (ctx->r1 != 0) {
        // 0x80802E18: nop
    
            goto L_80802F08;
    }
    // 0x80802E18: nop

    // 0x80802E1C: bgez        $s3, L_80802F20
    if (SIGNED(ctx->r19) >= 0) {
        // 0x80802E20: nop
    
            goto L_80802F20;
    }
    // 0x80802E20: nop

    // 0x80802E24: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E28: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E2C: sltu        $at, $at, $s3
    ctx->r1 = ctx->r1 < ctx->r19 ? 1 : 0;
    // 0x80802E30: bne         $at, $zero, L_80802F18
    if (ctx->r1 != 0) {
        // 0x80802E34: nop
    
            goto L_80802F18;
    }
    // 0x80802E34: nop

    // 0x80802E38: bgez        $v1, L_80802F28
    if (SIGNED(ctx->r3) >= 0) {
        // 0x80802E3C: nop
    
            goto L_80802F28;
    }
    // 0x80802E3C: nop

    // 0x80802E40: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E44: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E48: sltu        $at, $at, $v1
    ctx->r1 = ctx->r1 < ctx->r3 ? 1 : 0;
    // 0x80802E4C: bne         $at, $zero, L_80802F2C
    if (ctx->r1 != 0) {
        // 0x80802E50: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_80802F2C;
    }
    // 0x80802E50: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802E54: lw          $a0, 0x120($a2)
    ctx->r4 = MEM_W(ctx->r6, 0X120);
    // 0x80802E58: bgez        $a0, L_80802E78
    if (SIGNED(ctx->r4) >= 0) {
        // 0x80802E5C: addiu       $a2, $zero, 0x0
        ctx->r6 = ADD32(0, 0X0);
            goto L_80802E78;
    }
    // 0x80802E5C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80802E60: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E64: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E68: sltu        $at, $at, $a0
    ctx->r1 = ctx->r1 < ctx->r4 ? 1 : 0;
    // 0x80802E6C: bne         $at, $zero, L_80802E78
    if (ctx->r1 != 0) {
        // 0x80802E70: nop
    
            goto L_80802E78;
    }
    // 0x80802E70: nop

    // 0x80802E74: lw          $a2, 0x4($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X4);
L_80802E78:
    // 0x80802E78: lbu         $at, 0x71($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X71);
    // 0x80802E7C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802E80: bne         $at, $zero, L_80802F2C
    if (ctx->r1 != 0) {
        // 0x80802E84: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80802F2C;
    }
    // 0x80802E84: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80802E88: lbu         $at, 0x72($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X72);
    // 0x80802E8C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80802E90: bne         $at, $zero, L_80802EC0
    if (ctx->r1 != 0) {
        // 0x80802E94: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802EC0;
    }
    // 0x80802E94: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802E98: addiu       $a0, $a2, -0x41
    ctx->r4 = ADD32(ctx->r6, -0X41);
    // 0x80802E9C: sltiu       $at, $a0, 0x5A
    ctx->r1 = ctx->r4 < 0X5A ? 1 : 0;
    // 0x80802EA0: beq         $at, $zero, L_80804C94
    if (ctx->r1 == 0) {
        // 0x80802EA4: nop
    
            goto L_80804C94;
    }
    // 0x80802EA4: nop

    // 0x80802EA8: sll         $at, $a0, 2
    ctx->r1 = S32(ctx->r4 << 2);
    // 0x80802EAC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80802EB0: addu        $at, $at, $a0
    gpr jr_addend_80802EB8 = ctx->r1;
    ctx->r1 = ADD32(ctx->r1, ctx->r4);
    // 0x80802EB4: lw          $at, 0x5608($at)
    ctx->r1 = ADD32(ctx->r1, 0X5608);
    // 0x80802EB8: jr          $at
    // 0x80802EBC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    switch (jr_addend_80802EB8 >> 2) {
        case 0: goto L_80802EC0; break;
        case 1: goto L_80804CA8; break;
        case 2: goto L_80804CA8; break;
        case 3: goto L_80804CA8; break;
        case 4: goto L_80804CA8; break;
        case 5: goto L_80804CA8; break;
        case 6: goto L_80804CA8; break;
        case 7: goto L_80804CA8; break;
        case 8: goto L_80804CA8; break;
        case 9: goto L_80804CA8; break;
        case 10: goto L_80804CA8; break;
        case 11: goto L_80804CA8; break;
        case 12: goto L_80804CA8; break;
        case 13: goto L_80804CA8; break;
        case 14: goto L_80804CA8; break;
        case 15: goto L_80804CA8; break;
        case 16: goto L_80804CA8; break;
        case 17: goto L_80804CA8; break;
        case 18: goto L_80804CA8; break;
        case 19: goto L_80804CA8; break;
        case 20: goto L_80804CA8; break;
        case 21: goto L_80804CA8; break;
        case 22: goto L_80804CA8; break;
        case 23: goto L_80804CA8; break;
        case 24: goto L_80804CA8; break;
        case 25: goto L_80804CA8; break;
        case 26: goto L_80804CA8; break;
        case 27: goto L_80804CA8; break;
        case 28: goto L_80802EC0; break;
        case 29: goto L_80804CA8; break;
        case 30: goto L_80804CA8; break;
        case 31: goto L_80804CA8; break;
        case 32: goto L_80804CA8; break;
        case 33: goto L_80804CA8; break;
        case 34: goto L_80804CA8; break;
        case 35: goto L_80804CA8; break;
        case 36: goto L_80804CA8; break;
        case 37: goto L_80804CA8; break;
        case 38: goto L_80804CA8; break;
        case 39: goto L_80804CA8; break;
        case 40: goto L_80804CA8; break;
        case 41: goto L_80804CA8; break;
        case 42: goto L_80804CA8; break;
        case 43: goto L_80804CA8; break;
        case 44: goto L_80804CA8; break;
        case 45: goto L_80804CA8; break;
        case 46: goto L_80804CA8; break;
        case 47: goto L_80804CA8; break;
        case 48: goto L_80804CA8; break;
        case 49: goto L_80804CA8; break;
        case 50: goto L_80804CA8; break;
        case 51: goto L_80804CA8; break;
        case 52: goto L_80802EC0; break;
        case 53: goto L_80804CA8; break;
        case 54: goto L_80804CA8; break;
        case 55: goto L_80804CA8; break;
        case 56: goto L_80804CA8; break;
        case 57: goto L_80804CA8; break;
        case 58: goto L_80804CA8; break;
        case 59: goto L_80804CA8; break;
        case 60: goto L_80804CA8; break;
        case 61: goto L_80804CA8; break;
        case 62: goto L_80804CA8; break;
        case 63: goto L_80804CA8; break;
        case 64: goto L_80804CA8; break;
        case 65: goto L_80804CA8; break;
        case 66: goto L_80804CA8; break;
        case 67: goto L_80804CA8; break;
        case 68: goto L_80804CA8; break;
        case 69: goto L_80804CA8; break;
        case 70: goto L_80804CA8; break;
        case 71: goto L_80804CA8; break;
        case 72: goto L_80804CA8; break;
        case 73: goto L_80804CA8; break;
        case 74: goto L_80804CA8; break;
        case 75: goto L_80804CA8; break;
        case 76: goto L_80804CA8; break;
        case 77: goto L_80804CA8; break;
        case 78: goto L_80802EC0; break;
        case 79: goto L_80804CA8; break;
        case 80: goto L_80804CA8; break;
        case 81: goto L_80802EC0; break;
        case 82: goto L_80802EC0; break;
        case 83: goto L_80804CA8; break;
        case 84: goto L_80804CA8; break;
        case 85: goto L_80804CA8; break;
        case 86: goto L_80802EC0; break;
        case 87: goto L_80802EC0; break;
        case 88: goto L_80804CA8; break;
        case 89: goto L_80802EC0; break;
        default: switch_error(__func__, 0x80802EB8, 0x80805608);
    }
    // 0x80802EBC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80802EC0:
    // 0x80802EC0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802EC4: lhu         $at, 0x57B8($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X57B8);
    // 0x80802EC8: lui         $a2, 0x8013
    ctx->r6 = S32(0X8013 << 16);
    // 0x80802ECC: lhu         $a2, 0x2DC2($a2)
    ctx->r6 = MEM_HU(ctx->r6, 0X2DC2);
    // 0x80802ED0: beq         $a2, $at, L_80802F44
    if (ctx->r6 == ctx->r1) {
        // 0x80802ED4: nop
    
            goto L_80802F44;
    }
    // 0x80802ED4: nop

    // 0x80802ED8: j           L_80802F2C
    // 0x80802EDC: nop

        goto L_80802F2C;
    // 0x80802EDC: nop

L_80802EE0:
    // 0x80802EE0: bne         $s6, $v1, L_80804BF4
    if (ctx->r22 != ctx->r3) {
        // 0x80802EE4: nop
    
            goto L_80804BF4;
    }
    // 0x80802EE4: nop

    // 0x80802EE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802EEC: lwc1        $f22, 0x55D8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80802EF0: j           L_80804BEC
    // 0x80802EF4: nop

        goto L_80804BEC;
    // 0x80802EF4: nop

L_80802EF8:
    // 0x80802EF8: j           L_80802F2C
    // 0x80802EFC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F2C;
    // 0x80802EFC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F00:
    // 0x80802F00: j           L_80802F2C
    // 0x80802F04: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F2C;
    // 0x80802F04: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F08:
    // 0x80802F08: j           L_80802F2C
    // 0x80802F0C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F2C;
    // 0x80802F0C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F10:
    // 0x80802F10: j           L_80802F2C
    // 0x80802F14: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F2C;
    // 0x80802F14: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F18:
    // 0x80802F18: j           L_80802F2C
    // 0x80802F1C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F2C;
    // 0x80802F1C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F20:
    // 0x80802F20: j           L_80802F2C
    // 0x80802F24: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802F2C;
    // 0x80802F24: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F28:
    // 0x80802F28: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802F2C:
    // 0x80802F2C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F30: sb          $zero, 0x58B4($at)
    MEM_B(0X58B4, ctx->r1) = 0;
    // 0x80802F34: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802F38: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80802F3C: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80802F40: sh          $at, 0x57B8($a2)
    MEM_H(0X57B8, ctx->r6) = ctx->r1;
L_80802F44:
    // 0x80802F44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F48: lwc1        $f22, 0x55D8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80802F4C: beq         $a1, $zero, L_80804BEC
    if (ctx->r5 == 0) {
        // 0x80802F50: nop
    
            goto L_80804BEC;
    }
    // 0x80802F50: nop

    // 0x80802F54: bne         $a0, $zero, L_80804BEC
    if (ctx->r4 != 0) {
        // 0x80802F58: nop
    
            goto L_80804BEC;
    }
    // 0x80802F58: nop

    // 0x80802F5C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802F60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F64: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802F68: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
    // 0x80802F6C: lwc1        $f22, 0x8($v1)
    ctx->f22.u32l = MEM_W(ctx->r3, 0X8);
    // 0x80802F70: lwc1        $f26, 0x8($s2)
    ctx->f26.u32l = MEM_W(ctx->r18, 0X8);
    // 0x80802F74: lwc1        $f30, 0x4($v1)
    ctx->f30.u32l = MEM_W(ctx->r3, 0X4);
    // 0x80802F78: lwc1        $f0, 0x1C($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X1C);
    // 0x80802F7C: swc1        $f0, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f0.u32l;
    // 0x80802F80: lwc1        $f0, 0x4($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X4);
    // 0x80802F84: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x80802F88: lwc1        $f0, 0x0($v1)
    ctx->f0.u32l = MEM_W(ctx->r3, 0X0);
    // 0x80802F8C: swc1        $f0, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->f0.u32l;
    // 0x80802F90: lwc1        $f28, 0x18($s2)
    ctx->f28.u32l = MEM_W(ctx->r18, 0X18);
    // 0x80802F94: lwc1        $f0, 0x0($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X0);
    // 0x80802F98: jal         0x80000000
    // 0x80802F9C: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x80802F9C: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    after_5:
    // 0x80802FA0: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802FA4: addiu       $a0, $sp, 0x50
    ctx->r4 = ADD32(ctx->r29, 0X50);
    // 0x80802FA8: jal         0x8F000020
    // 0x80802FAC: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    tooie_right_stick(rdram, ctx);
        goto after_6;
    // 0x80802FAC: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    after_6:
    // 0x80802FB0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802FB4: lwc1        $f0, 0x55B0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55B0);
    // 0x80802FB8: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802FBC: nop

    // 0x80802FC0: bc1f        L_80802FCC
    if (!c1cs) {
        // 0x80802FC4: nop
    
            goto L_80802FCC;
    }
    // 0x80802FC4: nop

    // 0x80802FC8: mov.s       $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.fl = ctx->f20.fl;
L_80802FCC:
    // 0x80802FCC: mtc1        $zero, $f24
    ctx->f24.u32l = 0;
    // 0x80802FD0: nop

    // 0x80802FD4: c.olt.s     $f20, $f24
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f20.fl < ctx->f24.fl;
    // 0x80802FD8: nop

    // 0x80802FDC: bc1t        L_80802FE8
    if (c1cs) {
        // 0x80802FE0: nop
    
            goto L_80802FE8;
    }
    // 0x80802FE0: nop

    // 0x80802FE4: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
L_80802FE8:
    // 0x80802FE8: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80802FEC: beq         $at, $zero, L_80803000
    if (ctx->r1 == 0) {
        // 0x80802FF0: nop
    
            goto L_80803000;
    }
    // 0x80802FF0: nop

    // 0x80802FF4: lwc1        $f0, 0x50($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80802FF8: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x80802FFC: swc1        $f0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->f0.u32l;
L_80803000:
    // 0x80803000: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80803004: beq         $at, $zero, L_80803014
    if (ctx->r1 == 0) {
        // 0x80803008: lwc1        $f20, 0x4C($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
            goto L_80803014;
    }
    // 0x80803008: lwc1        $f20, 0x4C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
    // 0x8080300C: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
    // 0x80803010: swc1        $f20, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->f20.u32l;
L_80803014:
    // 0x80803014: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803018: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x8080301C: c.ueq.s     $f20, $f6
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f20.fl == ctx->f6.fl;
    // 0x80803020: nop

    // 0x80803024: bc1t        L_80803030
    if (c1cs) {
        // 0x80803028: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80803030;
    }
    // 0x80803028: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x8080302C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803030:
    // 0x80803030: lwc1        $f16, 0x50($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80803034: c.ueq.s     $f16, $f6
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f16.fl == ctx->f6.fl;
    // 0x80803038: nop

    // 0x8080303C: bc1t        L_80803048
    if (c1cs) {
        // 0x80803040: nop
    
            goto L_80803048;
    }
    // 0x80803040: nop

    // 0x80803044: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80803048:
    // 0x80803048: or          $at, $v0, $v1
    ctx->r1 = ctx->r2 | ctx->r3;
    // 0x8080304C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803050: lbu         $v1, 0x58B4($v0)
    ctx->r3 = MEM_BU(ctx->r2, 0X58B4);
    // 0x80803054: bne         $v1, $zero, L_808033BC
    if (ctx->r3 != 0) {
        // 0x80803058: andi        $v0, $at, 0x1
        ctx->r2 = ctx->r1 & 0X1;
            goto L_808033BC;
    }
    // 0x80803058: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
    // 0x8080305C: beq         $v0, $zero, L_808033BC
    if (ctx->r2 == 0) {
        // 0x80803060: nop
    
            goto L_808033BC;
    }
    // 0x80803060: nop

    // 0x80803064: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x80803068: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080306C: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80803070: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803074: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x80803078: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x8080307C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803080: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803084: nop

    // 0x80803088: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x8080308C: nop

    // 0x80803090: bc1f        L_808030A0
    if (!c1cs) {
        // 0x80803094: nop
    
            goto L_808030A0;
    }
    // 0x80803094: nop

    // 0x80803098: j           L_808030A4
    // 0x8080309C: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
        goto L_808030A4;
    // 0x8080309C: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_808030A0:
    // 0x808030A0: sqrt.s      $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = sqrtf(ctx->f0.fl);
L_808030A4:
    // 0x808030A4: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808030A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808030AC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x808030B0: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808030B4: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808030B8: swc1        $f0, 0x58B8($a1)
    MEM_W(0X58B8, ctx->r5) = ctx->f0.u32l;
    // 0x808030BC: sb          $a0, 0x58B4($at)
    MEM_B(0X58B4, ctx->r1) = ctx->r4;
    // 0x808030C0: c.eq.s      $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f8.fl == ctx->f10.fl;
    // 0x808030C4: nop

    // 0x808030C8: bc1f        L_808030D4
    if (!c1cs) {
        // 0x808030CC: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_808030D4;
    }
    // 0x808030CC: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x808030D0: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_808030D4:
    // 0x808030D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808030D8: lwc1        $f0, 0x55C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x808030DC: add.s       $f0, $f30, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808030E0: lwc1        $f2, 0x3C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808030E4: sub.s       $f4, $f2, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x808030E8: c.eq.s      $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f4.fl == ctx->f10.fl;
    // 0x808030EC: nop

    // 0x808030F0: bc1f        L_808030FC
    if (!c1cs) {
        // 0x808030F4: nop
    
            goto L_808030FC;
    }
    // 0x808030F4: nop

    // 0x808030F8: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808030FC:
    // 0x808030FC: and         $v1, $a0, $v1
    ctx->r3 = ctx->r4 & ctx->r3;
    // 0x80803100: bne         $v1, $zero, L_80803240
    if (ctx->r3 != 0) {
        // 0x80803104: nop
    
            goto L_80803240;
    }
    // 0x80803104: nop

    // 0x80803108: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x8080310C: nop

    // 0x80803110: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803114: nop

    // 0x80803118: bc1t        L_8080318C
    if (c1cs) {
        // 0x8080311C: nop
    
            goto L_8080318C;
    }
    // 0x8080311C: nop

    // 0x80803120: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x80803124: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803128: nop

    // 0x8080312C: bc1t        L_808031A0
    if (c1cs) {
        // 0x80803130: nop
    
            goto L_808031A0;
    }
    // 0x80803130: nop

L_80803134:
    // 0x80803134: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80803138: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080313C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803140: lwc1        $f10, 0x5554($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80803144: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803148: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080314C: lwc1        $f12, 0x54FC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x80803150: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x80803154: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803158: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080315C: lwc1        $f12, 0x5520($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x80803160: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x80803164: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803168: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x8080316C: lwc1        $f12, 0x55DC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x80803170: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803174: lwc1        $f14, 0x55E0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x80803178: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x8080317C: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803180: add.s       $f2, $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x80803184: j           L_80803240
    // 0x80803188: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803240;
    // 0x80803188: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_8080318C:
    // 0x8080318C: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803190: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803194: nop

    // 0x80803198: bc1f        L_80803134
    if (!c1cs) {
        // 0x8080319C: nop
    
            goto L_80803134;
    }
    // 0x8080319C: nop

L_808031A0:
    // 0x808031A0: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x808031A4: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x808031A8: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x808031AC: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x808031B0: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808031B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031B8: lwc1        $f10, 0x5554($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x808031BC: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031C4: lwc1        $f14, 0x54FC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808031C8: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x808031CC: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031D4: lwc1        $f14, 0x5520($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x808031D8: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x808031DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031E0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808031E4: lwc1        $f14, 0x559C($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X559C);
    // 0x808031E8: lwc1        $f16, 0x55DC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x808031EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031F0: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031F4: lwc1        $f18, 0x55E0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x808031F8: add.s       $f10, $f10, $f18
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f18.fl;
    // 0x808031FC: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803200: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803204: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803208: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x8080320C: nop

    // 0x80803210: bc1f        L_80803234
    if (!c1cs) {
        // 0x80803214: sub.s       $f10, $f14, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_80803234;
    }
    // 0x80803214: sub.s       $f10, $f14, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x80803218: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080321C: lwc1        $f0, 0x553C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x80803220: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803224: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803228: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080322C: j           L_80803240
    // 0x80803230: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
        goto L_80803240;
    // 0x80803230: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
L_80803234:
    // 0x80803234: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803238: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x8080323C: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
L_80803240:
    // 0x80803240: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803244: lwc1        $f0, 0x55D0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x80803248: div.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = DIV_S(ctx->f10.fl, ctx->f0.fl);
    // 0x8080324C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803250: lwc1        $f0, 0x55EC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x80803254: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x80803258: nop

    // 0x8080325C: bc1f        L_80803268
    if (!c1cs) {
        // 0x80803260: nop
    
            goto L_80803268;
    }
    // 0x80803260: nop

    // 0x80803264: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803268:
    // 0x80803268: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080326C: lwc1        $f2, 0x5578($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80803270: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803274: nop

    // 0x80803278: bc1f        L_80803284
    if (!c1cs) {
        // 0x8080327C: nop
    
            goto L_80803284;
    }
    // 0x8080327C: nop

    // 0x80803280: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803284:
    // 0x80803284: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803288: swc1        $f0, 0x58BC($at)
    MEM_W(0X58BC, ctx->r1) = ctx->f0.u32l;
    // 0x8080328C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803290: lwc1        $f0, 0x55B4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55B4);
    // 0x80803294: c.ule.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80803298: nop

    // 0x8080329C: bc1f        L_80803334
    if (!c1cs) {
        // 0x808032A0: nop
    
            goto L_80803334;
    }
    // 0x808032A0: nop

    // 0x808032A4: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x808032A8: bne         $at, $zero, L_80803348
    if (ctx->r1 != 0) {
        // 0x808032AC: mov.s       $f10, $f28
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
            goto L_80803348;
    }
    // 0x808032AC: mov.s       $f10, $f28
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
L_808032B0:
    // 0x808032B0: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x808032B4: nop

    // 0x808032B8: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808032BC: nop

    // 0x808032C0: bc1t        L_80803440
    if (c1cs) {
        // 0x808032C4: nop
    
            goto L_80803440;
    }
    // 0x808032C4: nop

    // 0x808032C8: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x808032CC: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x808032D0: nop

    // 0x808032D4: bc1t        L_80803454
    if (c1cs) {
        // 0x808032D8: nop
    
            goto L_80803454;
    }
    // 0x808032D8: nop

L_808032DC:
    // 0x808032DC: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x808032E0: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808032E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032E8: lwc1        $f4, 0x5554($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x808032EC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808032F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032F4: lwc1        $f8, 0x54FC($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808032F8: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808032FC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803300: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803304: lwc1        $f8, 0x5520($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x80803308: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x8080330C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803310: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803314: lwc1        $f8, 0x55DC($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x80803318: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080331C: lwc1        $f12, 0x55E0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x80803320: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803324: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803328: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x8080332C: j           L_8080334C
    // 0x80803330: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_8080334C;
    // 0x80803330: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803334:
    // 0x80803334: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803338: lwc1        $f0, 0x555C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x8080333C: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x80803340: beq         $at, $zero, L_808032B0
    if (ctx->r1 == 0) {
        // 0x80803344: add.s       $f10, $f28, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_808032B0;
    }
    // 0x80803344: add.s       $f10, $f28, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
L_80803348:
    // 0x80803348: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_8080334C:
    // 0x8080334C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803350: lwc1        $f2, 0x55D0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x80803354: div.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803358: add.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f10.fl + ctx->f0.fl;
    // 0x8080335C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803360: lwc1        $f0, 0x552C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X552C);
    // 0x80803364: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x80803368: nop

    // 0x8080336C: bc1f        L_80803378
    if (!c1cs) {
        // 0x80803370: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80803378;
    }
    // 0x80803370: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803374: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803378:
    // 0x80803378: lwc1        $f2, 0x5540($v1)
    ctx->f2.u32l = MEM_W(ctx->r3, 0X5540);
    // 0x8080337C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803380: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803384: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803388: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    // 0x8080338C: sw          $a1, 0x57B0($a0)
    MEM_W(0X57B0, ctx->r4) = ctx->r5;
    // 0x80803390: sb          $zero, 0x58D0($v1)
    MEM_B(0X58D0, ctx->r3) = 0;
    // 0x80803394: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803398: nop

    // 0x8080339C: bc1f        L_808033A8
    if (!c1cs) {
        // 0x808033A0: sw          $a1, 0x57B4($at)
        MEM_W(0X57B4, ctx->r1) = ctx->r5;
            goto L_808033A8;
    }
    // 0x808033A0: sw          $a1, 0x57B4($at)
    MEM_W(0X57B4, ctx->r1) = ctx->r5;
    // 0x808033A4: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808033A8:
    // 0x808033A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033AC: swc1        $f0, 0x58C0($at)
    MEM_W(0X58C0, ctx->r1) = ctx->f0.u32l;
    // 0x808033B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033B4: sw          $zero, 0x58D4($at)
    MEM_W(0X58D4, ctx->r1) = 0;
    // 0x808033B8: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808033BC:
    // 0x808033BC: beq         $v0, $zero, L_808033D0
    if (ctx->r2 == 0) {
        // 0x808033C0: swc1        $f22, 0x44($sp)
        MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
            goto L_808033D0;
    }
    // 0x808033C0: swc1        $f22, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
    // 0x808033C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033C8: j           L_80803420
    // 0x808033CC: sb          $zero, 0x58C4($at)
    MEM_B(0X58C4, ctx->r1) = 0;
        goto L_80803420;
    // 0x808033CC: sb          $zero, 0x58C4($at)
    MEM_B(0X58C4, ctx->r1) = 0;
L_808033D0:
    // 0x808033D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033D4: lbu         $at, 0x58C4($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58C4);
    // 0x808033D8: and         $at, $v1, $at
    ctx->r1 = ctx->r3 & ctx->r1;
    // 0x808033DC: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808033E0: bne         $at, $v0, L_80803420
    if (ctx->r1 != ctx->r2) {
        // 0x808033E4: nop
    
            goto L_80803420;
    }
    // 0x808033E4: nop

    // 0x808033E8: add.s       $f0, $f24, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f24.fl + ctx->f24.fl;
    // 0x808033EC: c.ole.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x808033F0: nop

    // 0x808033F4: bc1t        L_80803550
    if (c1cs) {
        // 0x808033F8: mov.s       $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
            goto L_80803550;
    }
    // 0x808033F8: mov.s       $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
    // 0x808033FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803400: lwc1        $f2, 0x5598($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803404: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80803408: nop

    // 0x8080340C: bc1t        L_808034E8
    if (c1cs) {
        // 0x80803410: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808034E8;
    }
    // 0x80803410: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803414: lwc1        $f8, 0x55D8($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x80803418: j           L_80803550
    // 0x8080341C: nop

        goto L_80803550;
    // 0x8080341C: nop

L_80803420:
    // 0x80803420: beq         $v1, $zero, L_80803C50
    if (ctx->r3 == 0) {
        // 0x80803424: nop
    
            goto L_80803C50;
    }
    // 0x80803424: nop

    // 0x80803428: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080342C: lwc1        $f0, 0x55C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x80803430: add.s       $f18, $f30, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f18.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803434: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803438: j           L_80803C7C
    // 0x8080343C: lwc1        $f8, 0x58B8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58B8);
        goto L_80803C7C;
    // 0x8080343C: lwc1        $f8, 0x58B8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X58B8);
L_80803440:
    // 0x80803440: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803444: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803448: nop

    // 0x8080344C: bc1f        L_808032DC
    if (!c1cs) {
        // 0x80803450: nop
    
            goto L_808032DC;
    }
    // 0x80803450: nop

L_80803454:
    // 0x80803454: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x80803458: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x8080345C: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x80803460: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803464: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803468: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080346C: lwc1        $f8, 0x5554($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80803470: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803474: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803478: lwc1        $f14, 0x54FC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x8080347C: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803480: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803484: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803488: lwc1        $f14, 0x5520($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x8080348C: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803490: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803494: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803498: lwc1        $f14, 0x559C($v1)
    ctx->f14.u32l = MEM_W(ctx->r3, 0X559C);
    // 0x8080349C: lwc1        $f16, 0x55DC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x808034A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034A4: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808034A8: lwc1        $f18, 0x55E0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x808034AC: add.s       $f8, $f8, $f18
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f18.fl;
    // 0x808034B0: mul.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808034B4: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x808034B8: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808034BC: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808034C0: nop

    // 0x808034C4: bc1f        L_808036E4
    if (!c1cs) {
        // 0x808034C8: sub.s       $f0, $f14, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_808036E4;
    }
    // 0x808034C8: sub.s       $f0, $f14, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x808034CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034D0: lwc1        $f2, 0x553C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x808034D4: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808034D8: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808034DC: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808034E0: j           L_8080334C
    // 0x808034E4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_8080334C;
    // 0x808034E4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_808034E8:
    // 0x808034E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034EC: lwc1        $f2, 0x5538($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x808034F0: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808034F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034F8: lwc1        $f2, 0x5558($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x808034FC: div.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803504: lwc1        $f4, 0x5510($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5510);
    // 0x80803508: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080350C: lwc1        $f8, 0x55D8($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x80803510: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x80803514: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803518: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x8080351C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803520: lwc1        $f4, 0x5544($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5544);
    // 0x80803524: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803528: mul.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x8080352C: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x80803530: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803534: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803538: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080353C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803540: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803544: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803548: div.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f0.fl);
    // 0x8080354C: sub.s       $f8, $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f0.fl;
L_80803550:
    // 0x80803550: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x80803554: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803558: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080355C: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803560: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x80803564: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80803568: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x8080356C: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803570: nop

    // 0x80803574: bc1f        L_80803584
    if (!c1cs) {
        // 0x80803578: nop
    
            goto L_80803584;
    }
    // 0x80803578: nop

    // 0x8080357C: j           L_80803588
    // 0x80803580: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
        goto L_80803588;
    // 0x80803580: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
L_80803584:
    // 0x80803584: sqrt.s      $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = sqrtf(ctx->f0.fl);
L_80803588:
    // 0x80803588: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x8080358C: c.eq.s      $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f14.fl == ctx->f6.fl;
    // 0x80803590: nop

    // 0x80803594: bc1f        L_808035A0
    if (!c1cs) {
        // 0x80803598: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_808035A0;
    }
    // 0x80803598: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x8080359C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808035A0:
    // 0x808035A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035A4: lwc1        $f0, 0x55C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55C8);
    // 0x808035A8: add.s       $f30, $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808035AC: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808035B0: sub.s       $f12, $f0, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x808035B4: c.eq.s      $f12, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f12.fl == ctx->f6.fl;
    // 0x808035B8: nop

    // 0x808035BC: bc1f        L_808035C8
    if (!c1cs) {
        // 0x808035C0: nop
    
            goto L_808035C8;
    }
    // 0x808035C0: nop

    // 0x808035C4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_808035C8:
    // 0x808035C8: and         $v0, $v1, $v0
    ctx->r2 = ctx->r3 & ctx->r2;
    // 0x808035CC: bne         $v0, $zero, L_808036FC
    if (ctx->r2 != 0) {
        // 0x808035D0: nop
    
            goto L_808036FC;
    }
    // 0x808035D0: nop

    // 0x808035D4: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x808035D8: nop

    // 0x808035DC: c.olt.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x808035E0: nop

    // 0x808035E4: bc1t        L_808035F4
    if (c1cs) {
        // 0x808035E8: nop
    
            goto L_808035F4;
    }
    // 0x808035E8: nop

    // 0x808035EC: j           L_808035F8
    // 0x808035F0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_808035F8;
    // 0x808035F0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_808035F4:
    // 0x808035F4: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_808035F8:
    // 0x808035F8: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x808035FC: nop

    // 0x80803600: bc1f        L_8080368C
    if (!c1cs) {
        // 0x80803604: nop
    
            goto L_8080368C;
    }
    // 0x80803604: nop

    // 0x80803608: mov.s       $f22, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 16);
    ctx->f22.fl = ctx->f16.fl;
    // 0x8080360C: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80803610: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803614: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803618: lwc1        $f4, 0x5554($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x8080361C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803620: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803624: lwc1        $f6, 0x54FC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x80803628: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080362C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803630: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803634: lwc1        $f6, 0x5520($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x80803638: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080363C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803640: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803644: lwc1        $f6, 0x559C($v1)
    ctx->f6.u32l = MEM_W(ctx->r3, 0X559C);
    // 0x80803648: lwc1        $f16, 0x55DC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x8080364C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803650: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803654: lwc1        $f18, 0x55E0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x80803658: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x8080365C: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803660: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803664: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803668: c.ult.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x8080366C: nop

    // 0x80803670: bc1f        L_808036F8
    if (!c1cs) {
        // 0x80803674: sub.s       $f6, $f6, $f0
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_808036F8;
    }
    // 0x80803674: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803678: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080367C: lwc1        $f0, 0x553C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x80803680: add.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f0.fl;
    // 0x80803684: j           L_808036FC
    // 0x80803688: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
        goto L_808036FC;
    // 0x80803688: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_8080368C:
    // 0x8080368C: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803690: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803694: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803698: lwc1        $f4, 0x5554($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x8080369C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036A4: lwc1        $f6, 0x54FC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808036A8: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808036AC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036B4: lwc1        $f6, 0x5520($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x808036B8: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808036BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036C0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036C4: lwc1        $f6, 0x55DC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x808036C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036CC: lwc1        $f10, 0x55E0($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x808036D0: add.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f10.fl;
    // 0x808036D4: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808036D8: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x808036DC: j           L_808036FC
    // 0x808036E0: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_808036FC;
    // 0x808036E0: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808036E4:
    // 0x808036E4: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808036E8: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808036EC: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808036F0: j           L_8080334C
    // 0x808036F4: nop

        goto L_8080334C;
    // 0x808036F4: nop

L_808036F8:
    // 0x808036F8: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_808036FC:
    // 0x808036FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803700: lwc1        $f0, 0x55D0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x80803704: div.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80803708: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080370C: lwc1        $f6, 0x55EC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x80803710: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803714: lwc1        $f2, 0x55B4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55B4);
    // 0x80803718: c.ule.s     $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f28.fl <= ctx->f2.fl;
    // 0x8080371C: nop

    // 0x80803720: bc1t        L_80803738
    if (c1cs) {
        // 0x80803724: nop
    
            goto L_80803738;
    }
    // 0x80803724: nop

    // 0x80803728: mov.s       $f4, $f28
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 28);
    ctx->f4.fl = ctx->f28.fl;
    // 0x8080372C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803730: lwc1        $f2, 0x555C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80803734: add.s       $f28, $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f2.fl;
L_80803738:
    // 0x80803738: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x8080373C: nop

    // 0x80803740: bc1f        L_8080374C
    if (!c1cs) {
        // 0x80803744: nop
    
            goto L_8080374C;
    }
    // 0x80803744: nop

    // 0x80803748: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_8080374C:
    // 0x8080374C: swc1        $f26, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f26.u32l;
    // 0x80803750: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803754: lwc1        $f0, 0x5578($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80803758: c.ult.s     $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f6.fl < ctx->f0.fl;
    // 0x8080375C: nop

    // 0x80803760: bc1f        L_8080376C
    if (!c1cs) {
        // 0x80803764: nop
    
            goto L_8080376C;
    }
    // 0x80803764: nop

    // 0x80803768: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_8080376C:
    // 0x8080376C: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803770: swc1        $f16, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->f16.u32l;
    // 0x80803774: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x80803778: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x8080377C: bne         $at, $zero, L_80803888
    if (ctx->r1 != 0) {
        // 0x80803780: mov.s       $f26, $f10
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
            goto L_80803888;
    }
    // 0x80803780: mov.s       $f26, $f10
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
    // 0x80803784: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x80803788: nop

    // 0x8080378C: c.olt.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803790: nop

    // 0x80803794: bc1t        L_808037A4
    if (c1cs) {
        // 0x80803798: nop
    
            goto L_808037A4;
    }
    // 0x80803798: nop

    // 0x8080379C: j           L_808037A8
    // 0x808037A0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_808037A8;
    // 0x808037A0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_808037A4:
    // 0x808037A4: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_808037A8:
    // 0x808037A8: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x808037AC: nop

    // 0x808037B0: bc1f        L_80803834
    if (!c1cs) {
        // 0x808037B4: nop
    
            goto L_80803834;
    }
    // 0x808037B4: nop

    // 0x808037B8: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808037BC: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808037C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037C4: lwc1        $f4, 0x5554($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x808037C8: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808037CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037D0: lwc1        $f6, 0x54FC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808037D4: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808037D8: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808037DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037E0: lwc1        $f6, 0x5520($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x808037E4: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808037E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037EC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808037F0: lwc1        $f6, 0x559C($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X559C);
    // 0x808037F4: lwc1        $f14, 0x55DC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x808037F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037FC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803800: lwc1        $f18, 0x55E0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x80803804: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x80803808: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080380C: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80803810: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803814: c.ult.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803818: nop

    // 0x8080381C: bc1f        L_80803888
    if (!c1cs) {
        // 0x80803820: sub.s       $f26, $f6, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_80803888;
    }
    // 0x80803820: sub.s       $f26, $f6, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803824: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803828: lwc1        $f0, 0x553C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x8080382C: j           L_80803888
    // 0x80803830: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
        goto L_80803888;
    // 0x80803830: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
L_80803834:
    // 0x80803834: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803838: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080383C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803840: lwc1        $f4, 0x5554($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80803844: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803848: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080384C: lwc1        $f6, 0x54FC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x80803850: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803854: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803858: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080385C: lwc1        $f6, 0x5520($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x80803860: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803864: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803868: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080386C: lwc1        $f6, 0x55DC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55DC);
    // 0x80803870: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803874: lwc1        $f12, 0x55E0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55E0);
    // 0x80803878: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x8080387C: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803880: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x80803884: mul.s       $f26, $f0, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f26.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803888:
    // 0x80803888: swc1        $f30, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f30.u32l;
    // 0x8080388C: swc1        $f20, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f20.u32l;
    // 0x80803890: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80803894: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803898: lwc1        $f30, 0x58B8($v0)
    ctx->f30.u32l = MEM_W(ctx->r2, 0X58B8);
    // 0x8080389C: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808038A0: sub.s       $f14, $f0, $f30
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f14.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x808038A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038A8: lwc1        $f22, 0x55C4($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55C4);
    // 0x808038AC: div.s       $f4, $f14, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f14.fl, ctx->f22.fl);
    // 0x808038B0: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x808038B4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808038B8: lwc1        $f24, 0x57B0($v1)
    ctx->f24.u32l = MEM_W(ctx->r3, 0X57B0);
    // 0x808038BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038C0: lwc1        $f16, 0x55D8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x808038C4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808038C8: sub.s       $f0, $f16, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f16.fl - ctx->f24.fl;
    // 0x808038CC: mfc1        $a3, $f2
    ctx->r7 = (int32_t)ctx->f2.u32l;
    // 0x808038D0: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808038D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038D8: lwc1        $f6, 0x55D0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x808038DC: lwc1        $f20, 0x58BC($a0)
    ctx->f20.u32l = MEM_W(ctx->r4, 0X58BC);
    // 0x808038E0: lwc1        $f18, 0x57B4($a1)
    ctx->f18.u32l = MEM_W(ctx->r5, 0X57B4);
    // 0x808038E4: mtc1        $a3, $f2
    ctx->f2.u32l = ctx->r7;
    // 0x808038E8: nop

    // 0x808038EC: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x808038F0: div.s       $f6, $f26, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = DIV_S(ctx->f26.fl, ctx->f6.fl);
    // 0x808038F4: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808038F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038FC: lwc1        $f12, 0x552C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X552C);
    // 0x80803900: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803904: nop

    // 0x80803908: bc1f        L_80803920
    if (!c1cs) {
        // 0x8080390C: add.s       $f28, $f28, $f6
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_80803920;
    }
    // 0x8080390C: add.s       $f28, $f28, $f6
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x80803910: addiu       $at, $a3, -0x1
    ctx->r1 = ADD32(ctx->r7, -0X1);
    // 0x80803914: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803918: nop

    // 0x8080391C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803920:
    // 0x80803920: mul.s       $f6, $f0, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803924: sub.s       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x80803928: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x8080392C: lwc1        $f26, 0x555C($a2)
    ctx->f26.u32l = MEM_W(ctx->r6, 0X555C);
    // 0x80803930: c.ule.s     $f28, $f12
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f28.fl <= ctx->f12.fl;
    // 0x80803934: nop

    // 0x80803938: bc1f        L_80803944
    if (!c1cs) {
        // 0x8080393C: sub.s       $f0, $f0, $f20
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
            goto L_80803944;
    }
    // 0x8080393C: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80803940: mov.s       $f12, $f28
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 28);
    ctx->f12.fl = ctx->f28.fl;
L_80803944:
    // 0x80803944: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803948: mul.s       $f28, $f4, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x8080394C: add.s       $f4, $f6, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f6.fl + ctx->f24.fl;
    // 0x80803950: swc1        $f4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f4.u32l;
    // 0x80803954: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803958: lwc1        $f4, 0x5540($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5540);
    // 0x8080395C: c.ult.s     $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f12.fl < ctx->f4.fl;
    // 0x80803960: nop

    // 0x80803964: bc1f        L_80803970
    if (!c1cs) {
        // 0x80803968: mul.s       $f2, $f2, $f26
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
            goto L_80803970;
    }
    // 0x80803968: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x8080396C: mov.s       $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    ctx->f12.fl = ctx->f4.fl;
L_80803970:
    // 0x80803970: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803974: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803978: lwc1        $f4, 0x58C0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58C0);
    // 0x8080397C: sub.s       $f6, $f12, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f4.fl;
    // 0x80803980: mul.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f8.fl);
    // 0x80803984: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80803988: add.s       $f24, $f6, $f4
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f24.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x8080398C: add.s       $f6, $f28, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f6.fl = ctx->f28.fl + ctx->f18.fl;
    // 0x80803990: add.s       $f28, $f0, $f20
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f28.fl = ctx->f0.fl + ctx->f20.fl;
    // 0x80803994: lui         $a3, 0x8080
    ctx->r7 = S32(0X8080 << 16);
    // 0x80803998: lwc1        $f0, 0x58D4($a3)
    ctx->f0.u32l = MEM_W(ctx->r7, 0X58D4);
    // 0x8080399C: mul.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808039A0: sub.s       $f20, $f0, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f0.fl - ctx->f4.fl;
    // 0x808039A4: swc1        $f20, 0x58D4($a3)
    MEM_W(0X58D4, ctx->r7) = ctx->f20.u32l;
    // 0x808039A8: swc1        $f28, 0x58BC($a0)
    MEM_W(0X58BC, ctx->r4) = ctx->f28.u32l;
    // 0x808039AC: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808039B0: swc1        $f0, 0x57B0($v1)
    MEM_W(0X57B0, ctx->r3) = ctx->f0.u32l;
    // 0x808039B4: swc1        $f6, 0x57B4($a1)
    MEM_W(0X57B4, ctx->r5) = ctx->f6.u32l;
    // 0x808039B8: c.olt.s     $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f2.fl < ctx->f10.fl;
    // 0x808039BC: nop

    // 0x808039C0: bc1t        L_808039D0
    if (c1cs) {
        // 0x808039C4: swc1        $f24, 0x58C0($at)
        MEM_W(0X58C0, ctx->r1) = ctx->f24.u32l;
            goto L_808039D0;
    }
    // 0x808039C4: swc1        $f24, 0x58C0($at)
    MEM_W(0X58C0, ctx->r1) = ctx->f24.u32l;
    // 0x808039C8: j           L_808039D4
    // 0x808039CC: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
        goto L_808039D4;
    // 0x808039CC: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_808039D0:
    // 0x808039D0: add.s       $f0, $f2, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f22.fl;
L_808039D4:
    // 0x808039D4: lwc1        $f14, 0x55B4($a2)
    ctx->f14.u32l = MEM_W(ctx->r6, 0X55B4);
    // 0x808039D8: c.olt.s     $f2, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f2.fl < ctx->f22.fl;
    // 0x808039DC: nop

    // 0x808039E0: bc1t        L_808039EC
    if (c1cs) {
        // 0x808039E4: nop
    
            goto L_808039EC;
    }
    // 0x808039E4: nop

    // 0x808039E8: add.s       $f0, $f2, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f26.fl;
L_808039EC:
    // 0x808039EC: c.ule.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x808039F0: nop

    // 0x808039F4: bc1t        L_80803A00
    if (c1cs) {
        // 0x808039F8: nop
    
            goto L_80803A00;
    }
    // 0x808039F8: nop

    // 0x808039FC: add.s       $f0, $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f26.fl;
L_80803A00:
    // 0x80803A00: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803A04: add.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f30.fl;
    // 0x80803A08: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803A0C: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803A10: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803A14: nop

    // 0x80803A18: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803A1C: nop

    // 0x80803A20: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803A24: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803A28: nop

    // 0x80803A2C: bc1f        L_80803A44
    if (!c1cs) {
        // 0x80803A30: nop
    
            goto L_80803A44;
    }
    // 0x80803A30: nop

    // 0x80803A34: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803A38: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803A3C: nop

    // 0x80803A40: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803A44:
    // 0x80803A44: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803A48: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803A4C: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803A50: nop

    // 0x80803A54: bc1t        L_80803A64
    if (c1cs) {
        // 0x80803A58: nop
    
            goto L_80803A64;
    }
    // 0x80803A58: nop

    // 0x80803A5C: j           L_80803A68
    // 0x80803A60: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803A68;
    // 0x80803A60: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803A64:
    // 0x80803A64: add.s       $f8, $f0, $f22
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f22.fl;
L_80803A68:
    // 0x80803A68: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803A6C: nop

    // 0x80803A70: bc1t        L_80803A7C
    if (c1cs) {
        // 0x80803A74: nop
    
            goto L_80803A7C;
    }
    // 0x80803A74: nop

    // 0x80803A78: add.s       $f8, $f0, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f26.fl;
L_80803A7C:
    // 0x80803A7C: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803A80: sub.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f8.fl;
    // 0x80803A84: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803A88: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803A8C: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803A90: nop

    // 0x80803A94: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803A98: nop

    // 0x80803A9C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803AA0: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803AA4: nop

    // 0x80803AA8: bc1f        L_80803AC0
    if (!c1cs) {
        // 0x80803AAC: nop
    
            goto L_80803AC0;
    }
    // 0x80803AAC: nop

    // 0x80803AB0: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803AB4: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803AB8: nop

    // 0x80803ABC: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803AC0:
    // 0x80803AC0: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803AC4: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803AC8: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803ACC: nop

    // 0x80803AD0: bc1t        L_80803AE0
    if (c1cs) {
        // 0x80803AD4: swc1        $f8, 0x58B8($v0)
        MEM_W(0X58B8, ctx->r2) = ctx->f8.u32l;
            goto L_80803AE0;
    }
    // 0x80803AD4: swc1        $f8, 0x58B8($v0)
    MEM_W(0X58B8, ctx->r2) = ctx->f8.u32l;
    // 0x80803AD8: j           L_80803AE4
    // 0x80803ADC: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
        goto L_80803AE4;
    // 0x80803ADC: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
L_80803AE0:
    // 0x80803AE0: add.s       $f18, $f0, $f22
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f22.fl;
L_80803AE4:
    // 0x80803AE4: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803AE8: nop

    // 0x80803AEC: bc1t        L_80803AF8
    if (c1cs) {
        // 0x80803AF0: nop
    
            goto L_80803AF8;
    }
    // 0x80803AF0: nop

    // 0x80803AF4: add.s       $f18, $f0, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f26.fl;
L_80803AF8:
    // 0x80803AF8: c.ule.s     $f18, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f18.fl <= ctx->f14.fl;
    // 0x80803AFC: nop

    // 0x80803B00: bc1f        L_80803B4C
    if (!c1cs) {
        // 0x80803B04: nop
    
            goto L_80803B4C;
    }
    // 0x80803B04: nop

    // 0x80803B08: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803B0C: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803B10: nop

    // 0x80803B14: bc1f        L_80803B64
    if (!c1cs) {
        // 0x80803B18: nop
    
            goto L_80803B64;
    }
    // 0x80803B18: nop

L_80803B1C:
    // 0x80803B1C: neg.s       $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = -ctx->f18.fl;
    // 0x80803B20: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803B24: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803B28: nop

    // 0x80803B2C: bc1t        L_80803B78
    if (c1cs) {
        // 0x80803B30: nop
    
            goto L_80803B78;
    }
    // 0x80803B30: nop

L_80803B34:
    // 0x80803B34: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803B38: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803B3C: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803B40: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803B44: j           L_80803C7C
    // 0x80803B48: nop

        goto L_80803C7C;
    // 0x80803B48: nop

L_80803B4C:
    // 0x80803B4C: add.s       $f18, $f18, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f26.fl;
    // 0x80803B50: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803B54: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803B58: nop

    // 0x80803B5C: bc1t        L_80803B1C
    if (c1cs) {
        // 0x80803B60: nop
    
            goto L_80803B1C;
    }
    // 0x80803B60: nop

L_80803B64:
    // 0x80803B64: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803B68: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803B6C: nop

    // 0x80803B70: bc1f        L_80803B34
    if (!c1cs) {
        // 0x80803B74: nop
    
            goto L_80803B34;
    }
    // 0x80803B74: nop

L_80803B78:
    // 0x80803B78: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
    // 0x80803B7C: sub.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f28.fl;
    // 0x80803B80: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803B84: nop

    // 0x80803B88: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803B8C: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803B90: bc1f        L_80803B9C
    if (!c1cs) {
        // 0x80803B94: nop
    
            goto L_80803B9C;
    }
    // 0x80803B94: nop

    // 0x80803B98: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803B9C:
    // 0x80803B9C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BA0: lwc1        $f2, 0x55D8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80803BA4: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803BA8: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803BAC: bc1f        L_80803C68
    if (!c1cs) {
        // 0x80803BB0: nop
    
            goto L_80803C68;
    }
    // 0x80803BB0: nop

    // 0x80803BB4: sub.s       $f0, $f12, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f12.fl - ctx->f24.fl;
    // 0x80803BB8: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803BBC: nop

    // 0x80803BC0: bc1f        L_80803BCC
    if (!c1cs) {
        // 0x80803BC4: nop
    
            goto L_80803BCC;
    }
    // 0x80803BC4: nop

    // 0x80803BC8: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803BCC:
    // 0x80803BCC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BD0: lwc1        $f2, 0x55D8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80803BD4: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803BD8: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803BDC: bc1f        L_80803C78
    if (!c1cs) {
        // 0x80803BE0: nop
    
            goto L_80803C78;
    }
    // 0x80803BE0: nop

    // 0x80803BE4: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803BE8: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80803BEC: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803BF0: nop

    // 0x80803BF4: bc1f        L_80803C00
    if (!c1cs) {
        // 0x80803BF8: nop
    
            goto L_80803C00;
    }
    // 0x80803BF8: nop

    // 0x80803BFC: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803C00:
    // 0x80803C00: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C04: lwc1        $f2, 0x5530($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5530);
    // 0x80803C08: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803C0C: nop

    // 0x80803C10: bc1f        L_80804C7C
    if (!c1cs) {
        // 0x80803C14: nop
    
            goto L_80804C7C;
    }
    // 0x80803C14: nop

    // 0x80803C18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C1C: lwc1        $f0, 0x55D8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80803C20: c.ult.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80803C24: nop

    // 0x80803C28: bc1f        L_80804C88
    if (!c1cs) {
        // 0x80803C2C: nop
    
            goto L_80804C88;
    }
    // 0x80803C2C: nop

    // 0x80803C30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C34: lwc1        $f0, 0x557C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X557C);
    // 0x80803C38: c.ole.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl <= ctx->f0.fl;
    // 0x80803C3C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803C40: bc1t        L_80803C7C
    if (c1cs) {
        // 0x80803C44: nop
    
            goto L_80803C7C;
    }
    // 0x80803C44: nop

    // 0x80803C48: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C4C: sb          $zero, 0x58B4($at)
    MEM_B(0X58B4, ctx->r1) = 0;
L_80803C50:
    // 0x80803C50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C54: sb          $zero, 0x58C4($at)
    MEM_B(0X58C4, ctx->r1) = 0;
    // 0x80803C58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C5C: lwc1        $f22, 0x55D8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80803C60: j           L_80804BEC
    // 0x80803C64: nop

        goto L_80804BEC;
    // 0x80803C64: nop

L_80803C68:
    // 0x80803C68: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803C6C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803C70: j           L_80803C7C
    // 0x80803C74: nop

        goto L_80803C7C;
    // 0x80803C74: nop

L_80803C78:
    // 0x80803C78: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
L_80803C7C:
    // 0x80803C7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C80: lwc1        $f0, 0x5524($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5524);
    // 0x80803C84: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x80803C88: mul.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80803C8C: mul.s       $f0, $f0, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f24.fl);
    // 0x80803C90: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803C94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C98: lwc1        $f10, 0x55C4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55C4);
    // 0x80803C9C: div.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = DIV_S(ctx->f0.fl, ctx->f10.fl);
    // 0x80803CA0: trunc.w.s   $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    ctx->f4.u32l = TRUNC_W_S(ctx->f8.fl);
    // 0x80803CA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CA8: lwc1        $f12, 0x555C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80803CAC: mfc1        $v0, $f4
    ctx->r2 = (int32_t)ctx->f4.u32l;
    // 0x80803CB0: nop

    // 0x80803CB4: mtc1        $v0, $f4
    ctx->f4.u32l = ctx->r2;
    // 0x80803CB8: nop

    // 0x80803CBC: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
    // 0x80803CC0: c.olt.s     $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f8.fl < ctx->f4.fl;
    // 0x80803CC4: nop

    // 0x80803CC8: bc1f        L_80803CE0
    if (!c1cs) {
        // 0x80803CCC: mtc1        $zero, $f6
        ctx->f6.u32l = 0;
            goto L_80803CE0;
    }
    // 0x80803CCC: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803CD0: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803CD4: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x80803CD8: nop

    // 0x80803CDC: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
L_80803CE0:
    // 0x80803CE0: mul.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x80803CE4: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80803CE8: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803CEC: nop

    // 0x80803CF0: bc1t        L_80803D00
    if (c1cs) {
        // 0x80803CF4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803D00;
    }
    // 0x80803CF4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803CF8: j           L_80803D04
    // 0x80803CFC: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803D04;
    // 0x80803CFC: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803D00:
    // 0x80803D00: add.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f10.fl;
L_80803D04:
    // 0x80803D04: lbu         $v0, 0x58D0($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X58D0);
    // 0x80803D08: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803D0C: nop

    // 0x80803D10: bc1t        L_80803D1C
    if (c1cs) {
        // 0x80803D14: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80803D1C;
    }
    // 0x80803D14: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803D18: add.s       $f8, $f0, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f12.fl;
L_80803D1C:
    // 0x80803D1C: swc1        $f8, 0x58B8($v1)
    MEM_W(0X58B8, ctx->r3) = ctx->f8.u32l;
    // 0x80803D20: beq         $v0, $zero, L_80803E60
    if (ctx->r2 == 0) {
        // 0x80803D24: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80803E60;
    }
    // 0x80803D24: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x80803D28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D2C: lwc1        $f0, 0x58CC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58CC);
    // 0x80803D30: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x80803D34: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x80803D38: nop

    // 0x80803D3C: c.olt.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl < ctx->f14.fl;
    // 0x80803D40: nop

    // 0x80803D44: bc1f        L_80803D50
    if (!c1cs) {
        // 0x80803D48: nop
    
            goto L_80803D50;
    }
    // 0x80803D48: nop

    // 0x80803D4C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803D50:
    // 0x80803D50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D54: lwc1        $f4, 0x5560($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80803D58: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80803D5C: nop

    // 0x80803D60: bc1f        L_80803E60
    if (!c1cs) {
        // 0x80803D64: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80803E60;
    }
    // 0x80803D64: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x80803D68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D6C: lwc1        $f0, 0x5518($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x80803D70: mul.s       $f0, $f24, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f0.fl);
    // 0x80803D74: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D78: lwc1        $f10, 0x58C8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X58C8);
    // 0x80803D7C: c.ole.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80803D80: nop

    // 0x80803D84: bc1t        L_80803E18
    if (c1cs) {
        // 0x80803D88: sub.s       $f12, $f18, $f10
        CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
            goto L_80803E18;
    }
    // 0x80803D88: sub.s       $f12, $f18, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
    // 0x80803D8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D90: lwc1        $f4, 0x5598($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803D94: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80803D98: nop

    // 0x80803D9C: bc1t        L_80803DB0
    if (c1cs) {
        // 0x80803DA0: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803DB0;
    }
    // 0x80803DA0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803DA4: lwc1        $f14, 0x55D8($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x80803DA8: j           L_80803E18
    // 0x80803DAC: nop

        goto L_80803E18;
    // 0x80803DAC: nop

L_80803DB0:
    // 0x80803DB0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DB4: lwc1        $f4, 0x5538($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80803DB8: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803DBC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DC0: lwc1        $f4, 0x5558($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80803DC4: div.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803DC8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DCC: lwc1        $f14, 0x5510($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5510);
    // 0x80803DD0: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80803DD4: lwc1        $f16, 0x55D8($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x80803DD8: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80803DDC: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80803DE0: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80803DE4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DE8: lwc1        $f14, 0x5544($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5544);
    // 0x80803DEC: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80803DF0: mul.s       $f4, $f14, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f14.fl, ctx->f4.fl);
    // 0x80803DF4: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80803DF8: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803DFC: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x80803E00: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E04: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E08: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E0C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E10: div.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80803E14: sub.s       $f14, $f16, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = ctx->f16.fl - ctx->f0.fl;
L_80803E18:
    // 0x80803E18: mul.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803E1C: add.s       $f0, $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f10.fl;
    // 0x80803E20: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E24: lwc1        $f4, 0x5560($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x80803E28: add.s       $f10, $f18, $f4
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f10.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80803E2C: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x80803E30: nop

    // 0x80803E34: bc1f        L_80803E40
    if (!c1cs) {
        // 0x80803E38: nop
    
            goto L_80803E40;
    }
    // 0x80803E38: nop

    // 0x80803E3C: mov.s       $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    ctx->f10.fl = ctx->f0.fl;
L_80803E40:
    // 0x80803E40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E44: lwc1        $f4, 0x5588($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x80803E48: add.s       $f2, $f18, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80803E4C: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803E50: nop

    // 0x80803E54: bc1t        L_80803E60
    if (c1cs) {
        // 0x80803E58: nop
    
            goto L_80803E60;
    }
    // 0x80803E58: nop

    // 0x80803E5C: mov.s       $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    ctx->f2.fl = ctx->f10.fl;
L_80803E60:
    // 0x80803E60: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803E64: sub.s       $f12, $f8, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80803E68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E6C: lwc1        $f10, 0x55C4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55C4);
    // 0x80803E70: div.s       $f4, $f12, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80803E74: trunc.w.s   $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803E78: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
    // 0x80803E7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E80: mtc1        $v0, $f0
    ctx->f0.u32l = ctx->r2;
    // 0x80803E84: nop

    // 0x80803E88: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
    // 0x80803E8C: lwc1        $f8, 0x555C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80803E90: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803E94: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803E98: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803E9C: c.olt.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl < ctx->f0.fl;
    // 0x80803EA0: nop

    // 0x80803EA4: bc1f        L_80803EBC
    if (!c1cs) {
        // 0x80803EA8: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80803EBC;
    }
    // 0x80803EA8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80803EAC: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803EB0: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x80803EB4: nop

    // 0x80803EB8: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
L_80803EBC:
    // 0x80803EBC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803EC0: swc1        $f18, 0x58CC($a2)
    MEM_W(0X58CC, ctx->r6) = ctx->f18.u32l;
    // 0x80803EC4: swc1        $f2, 0x58C8($a0)
    MEM_W(0X58C8, ctx->r4) = ctx->f2.u32l;
    // 0x80803EC8: sb          $a1, 0x58D0($v1)
    MEM_B(0X58D0, ctx->r3) = ctx->r5;
    // 0x80803ECC: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803ED0: add.s       $f0, $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f12.fl;
    // 0x80803ED4: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803ED8: nop

    // 0x80803EDC: bc1t        L_80803EEC
    if (c1cs) {
        // 0x80803EE0: swc1        $f2, 0x40($sp)
        MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
            goto L_80803EEC;
    }
    // 0x80803EE0: swc1        $f2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
    // 0x80803EE4: j           L_80803EF0
    // 0x80803EE8: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
        goto L_80803EF0;
    // 0x80803EE8: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
L_80803EEC:
    // 0x80803EEC: add.s       $f4, $f0, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f10.fl;
L_80803EF0:
    // 0x80803EF0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803EF4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803EF8: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803EFC: lwc1        $f16, 0x55B4($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X55B4);
    // 0x80803F00: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803F04: nop

    // 0x80803F08: bc1t        L_80803F14
    if (c1cs) {
        // 0x80803F0C: lui         $a2, 0x8080
        ctx->r6 = S32(0X8080 << 16);
            goto L_80803F14;
    }
    // 0x80803F0C: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803F10: add.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f8.fl;
L_80803F14:
    // 0x80803F14: lwc1        $f10, 0x551C($a2)
    ctx->f10.u32l = MEM_W(ctx->r6, 0X551C);
    // 0x80803F18: lwc1        $f14, 0x5508($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X5508);
    // 0x80803F1C: lwc1        $f12, 0x559C($a1)
    ctx->f12.u32l = MEM_W(ctx->r5, 0X559C);
    // 0x80803F20: lwc1        $f18, 0x55D0($v1)
    ctx->f18.u32l = MEM_W(ctx->r3, 0X55D0);
    // 0x80803F24: c.ule.s     $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f4.fl <= ctx->f16.fl;
    // 0x80803F28: nop

    // 0x80803F2C: bc1t        L_80803F38
    if (c1cs) {
        // 0x80803F30: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803F38;
    }
    // 0x80803F30: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803F34: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
L_80803F38:
    // 0x80803F38: lwc1        $f0, 0x5500($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5500);
    // 0x80803F3C: mul.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f18.fl);
    // 0x80803F40: add.s       $f8, $f4, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803F44: add.s       $f14, $f8, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803F48: div.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f14.fl, ctx->f10.fl);
    // 0x80803F4C: trunc.w.s   $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    ctx->f10.u32l = TRUNC_W_S(ctx->f14.fl);
    // 0x80803F50: mfc1        $v0, $f10
    ctx->r2 = (int32_t)ctx->f10.u32l;
    // 0x80803F54: nop

    // 0x80803F58: mtc1        $v0, $f10
    ctx->f10.u32l = ctx->r2;
    // 0x80803F5C: nop

    // 0x80803F60: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
    // 0x80803F64: c.olt.s     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f14.fl < ctx->f10.fl;
    // 0x80803F68: nop

    // 0x80803F6C: bc1f        L_80803F84
    if (!c1cs) {
        // 0x80803F70: nop
    
            goto L_80803F84;
    }
    // 0x80803F70: nop

    // 0x80803F74: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803F78: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80803F7C: nop

    // 0x80803F80: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
L_80803F84:
    // 0x80803F84: mul.s       $f0, $f10, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f10.fl, ctx->f0.fl);
    // 0x80803F88: add.s       $f10, $f0, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803F8C: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80803F90: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80803F94: bc1t        L_80803FB4
    if (c1cs) {
        // 0x80803F98: swc1        $f6, 0x30($sp)
        MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
            goto L_80803FB4;
    }
    // 0x80803F98: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803F9C: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803FA0: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80803FA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FA8: lwc1        $f0, 0x5508($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x80803FAC: j           L_80803FEC
    // 0x80803FB0: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80803FEC;
    // 0x80803FB0: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80803FB4:
    // 0x80803FB4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FB8: lwc1        $f0, 0x55E4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55E4);
    // 0x80803FBC: c.ult.s     $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f10.fl < ctx->f0.fl;
    // 0x80803FC0: nop

    // 0x80803FC4: bc1f        L_80803FE4
    if (!c1cs) {
        // 0x80803FC8: nop
    
            goto L_80803FE4;
    }
    // 0x80803FC8: nop

    // 0x80803FCC: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803FD0: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80803FD4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FD8: lwc1        $f0, 0x553C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x80803FDC: j           L_80803FEC
    // 0x80803FE0: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80803FEC;
    // 0x80803FE0: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80803FE4:
    // 0x80803FE4: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803FE8: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
L_80803FEC:
    // 0x80803FEC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803FF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FF4: lwc1        $f0, 0x5508($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x80803FF8: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80803FFC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804000: lwc1        $f8, 0x551C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x80804004: div.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804008: trunc.w.s   $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x8080400C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804010: lwc1        $f12, 0x5504($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x80804014: mul.s       $f14, $f10, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80804018: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x8080401C: div.s       $f8, $f14, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804020: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804024: lwc1        $f12, 0x55D8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80804028: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080402C: lwc1        $f16, 0x5578($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80804030: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804034: add.s       $f18, $f8, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f8.fl + ctx->f12.fl;
    // 0x80804038: mtc1        $v1, $f26
    ctx->f26.u32l = ctx->r3;
    // 0x8080403C: nop

    // 0x80804040: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804044: lwc1        $f8, 0x55D4($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55D4);
    // 0x80804048: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080404C: lwc1        $f20, 0x55A8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80804050: div.s       $f20, $f14, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = DIV_S(ctx->f14.fl, ctx->f20.fl);
    // 0x80804054: div.s       $f22, $f14, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f22.fl = DIV_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804058: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080405C: lwc1        $f30, 0x5500($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5500);
    // 0x80804060: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804064: lwc1        $f24, 0x559C($at)
    ctx->f24.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80804068: c.olt.s     $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f0.fl < ctx->f26.fl;
    // 0x8080406C: nop

    // 0x80804070: bc1t        L_80804084
    if (c1cs) {
        // 0x80804074: div.s       $f28, $f14, $f8
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
            goto L_80804084;
    }
    // 0x80804074: div.s       $f28, $f14, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
    // 0x80804078: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080407C: j           L_80804098
    // 0x80804080: nop

        goto L_80804098;
    // 0x80804080: nop

L_80804084:
    // 0x80804084: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804088: mtc1        $at, $f26
    ctx->f26.u32l = ctx->r1;
    // 0x8080408C: nop

    // 0x80804090: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804094: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
L_80804098:
    // 0x80804098: mul.s       $f14, $f2, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x8080409C: lwc1        $f16, 0x5544($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5544);
    // 0x808040A0: lwc1        $f0, 0x44($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808040A4: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x808040A8: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808040AC: lwc1        $f2, 0x40($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808040B0: sub.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f2.fl;
    // 0x808040B4: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x808040B8: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808040BC: lwc1        $f8, 0x38($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X38);
    // 0x808040C0: sub.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x808040C4: mul.s       $f26, $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f26.fl = MUL_S(ctx->f26.fl, ctx->f30.fl);
    // 0x808040C8: add.s       $f4, $f26, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f26.fl + ctx->f4.fl;
    // 0x808040CC: mul.s       $f18, $f28, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f28.fl, ctx->f18.fl);
    // 0x808040D0: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x808040D4: mul.s       $f18, $f22, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f22.fl, ctx->f18.fl);
    // 0x808040D8: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x808040DC: mul.s       $f18, $f20, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f20.fl, ctx->f18.fl);
    // 0x808040E0: add.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x808040E4: c.ole.s     $f4, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f4.fl <= ctx->f24.fl;
    // 0x808040E8: nop

    // 0x808040EC: bc1t        L_80804110
    if (c1cs) {
        // 0x808040F0: mul.s       $f10, $f10, $f12
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
            goto L_80804110;
    }
    // 0x808040F0: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808040F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040F8: lwc1        $f12, 0x5508($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x808040FC: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804100: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804104: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804108: j           L_80804148
    // 0x8080410C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_80804148;
    // 0x8080410C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804110:
    // 0x80804110: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804114: lwc1        $f12, 0x55E4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55E4);
    // 0x80804118: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x8080411C: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804120: bc1f        L_80804140
    if (!c1cs) {
        // 0x80804124: nop
    
            goto L_80804140;
    }
    // 0x80804124: nop

    // 0x80804128: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080412C: lwc1        $f12, 0x553C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x80804130: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804134: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804138: j           L_80804148
    // 0x8080413C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_80804148;
    // 0x8080413C: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804140:
    // 0x80804140: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804144: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
L_80804148:
    // 0x80804148: mul.s       $f12, $f14, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x8080414C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804150: lwc1        $f14, 0x55D4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55D4);
    // 0x80804154: mul.s       $f16, $f4, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804158: div.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f16.fl, ctx->f14.fl);
    // 0x8080415C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804160: lwc1        $f18, 0x5504($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x80804164: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804168: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080416C: lwc1        $f20, 0x55D8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80804170: add.s       $f18, $f18, $f20
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f20.fl;
    // 0x80804174: mul.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f18.fl);
    // 0x80804178: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080417C: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804180: lwc1        $f18, 0x5578($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80804184: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804188: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080418C: lwc1        $f22, 0x55A8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80804190: mul.s       $f14, $f18, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f18.fl, ctx->f14.fl);
    // 0x80804194: mul.s       $f18, $f6, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f18.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x80804198: div.s       $f16, $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f16.fl = DIV_S(ctx->f16.fl, ctx->f22.fl);
    // 0x8080419C: mul.s       $f22, $f0, $f10
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f10.fl);
    // 0x808041A0: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808041A4: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x808041A8: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808041AC: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x808041B0: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x808041B4: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808041B8: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x808041BC: mul.s       $f14, $f0, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808041C0: mul.s       $f4, $f6, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f4.fl);
    // 0x808041C4: add.s       $f6, $f22, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f22.fl + ctx->f4.fl;
    // 0x808041C8: mul.s       $f4, $f6, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x808041CC: add.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f14.fl;
    // 0x808041D0: c.ule.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x808041D4: nop

    // 0x808041D8: bc1f        L_808041E8
    if (!c1cs) {
        // 0x808041DC: mul.s       $f10, $f8, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
            goto L_808041E8;
    }
    // 0x808041DC: mul.s       $f10, $f8, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x808041E0: j           L_808041EC
    // 0x808041E4: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
        goto L_808041EC;
    // 0x808041E4: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
L_808041E8:
    // 0x808041E8: sqrt.s      $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = sqrtf(ctx->f4.fl);
L_808041EC:
    // 0x808041EC: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x808041F0: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808041F4: mul.s       $f14, $f4, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x808041F8: add.s       $f10, $f14, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x808041FC: c.ule.s     $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f10.fl <= ctx->f2.fl;
    // 0x80804200: nop

    // 0x80804204: bc1f        L_80804214
    if (!c1cs) {
        // 0x80804208: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804214;
    }
    // 0x80804208: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080420C: j           L_80804218
    // 0x80804210: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
        goto L_80804218;
    // 0x80804210: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
L_80804214:
    // 0x80804214: sqrt.s      $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = sqrtf(ctx->f10.fl);
L_80804218:
    // 0x80804218: c.ole.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x8080421C: nop

    // 0x80804220: bc1t        L_80804264
    if (c1cs) {
        // 0x80804224: lwc1        $f14, 0x58D4($v0)
        ctx->f14.u32l = MEM_W(ctx->r2, 0X58D4);
            goto L_80804264;
    }
    // 0x80804224: lwc1        $f14, 0x58D4($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X58D4);
    // 0x80804228: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x8080422C: nop

    // 0x80804230: c.ole.s     $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f14.fl <= ctx->f2.fl;
    // 0x80804234: nop

    // 0x80804238: bc1t        L_80804264
    if (c1cs) {
        // 0x8080423C: nop
    
            goto L_80804264;
    }
    // 0x8080423C: nop

    // 0x80804240: c.olt.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x80804244: nop

    // 0x80804248: bc1t        L_80804254
    if (c1cs) {
        // 0x8080424C: mov.s       $f2, $f12
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
            goto L_80804254;
    }
    // 0x8080424C: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
    // 0x80804250: mov.s       $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    ctx->f2.fl = ctx->f14.fl;
L_80804254:
    // 0x80804254: sub.s       $f14, $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f14.fl - ctx->f2.fl;
    // 0x80804258: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080425C: swc1        $f14, 0x58D4($at)
    MEM_W(0X58D4, ctx->r1) = ctx->f14.u32l;
    // 0x80804260: sub.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f2.fl;
L_80804264:
    // 0x80804264: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804268: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x8080426C: nop

    // 0x80804270: c.ult.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl < ctx->f8.fl;
    // 0x80804274: nop

    // 0x80804278: bc1f        L_808042C0
    if (!c1cs) {
        // 0x8080427C: lwc1        $f2, 0x57B0($at)
        ctx->f2.u32l = MEM_W(ctx->r1, 0X57B0);
            goto L_808042C0;
    }
    // 0x8080427C: lwc1        $f2, 0x57B0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X57B0);
    // 0x80804280: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804284: lwc1        $f16, 0x55D8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80804288: c.ole.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl <= ctx->f16.fl;
    // 0x8080428C: nop

    // 0x80804290: bc1t        L_808042C0
    if (c1cs) {
        // 0x80804294: nop
    
            goto L_808042C0;
    }
    // 0x80804294: nop

    // 0x80804298: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x8080429C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042A0: lwc1        $f18, 0x5568($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x808042A4: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808042A8: c.ule.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl <= ctx->f18.fl;
    // 0x808042AC: nop

    // 0x808042B0: bc1f        L_8080430C
    if (!c1cs) {
        // 0x808042B4: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_8080430C;
    }
    // 0x808042B4: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x808042B8: j           L_8080430C
    // 0x808042BC: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
        goto L_8080430C;
    // 0x808042BC: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_808042C0:
    // 0x808042C0: c.ole.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl <= ctx->f8.fl;
    // 0x808042C4: nop

    // 0x808042C8: bc1t        L_80804328
    if (c1cs) {
        // 0x808042CC: nop
    
            goto L_80804328;
    }
    // 0x808042CC: nop

    // 0x808042D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042D4: lwc1        $f16, 0x55D8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x808042D8: c.ult.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl < ctx->f16.fl;
    // 0x808042DC: nop

    // 0x808042E0: bc1f        L_80804328
    if (!c1cs) {
        // 0x808042E4: nop
    
            goto L_80804328;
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
    // 0x808042F0: lwc1        $f18, 0x5568($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x808042F4: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808042F8: c.olt.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl < ctx->f18.fl;
    // 0x808042FC: nop

    // 0x80804300: bc1t        L_8080430C
    if (c1cs) {
        // 0x80804304: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_8080430C;
    }
    // 0x80804304: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x80804308: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_8080430C:
    // 0x8080430C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804310: lwc1        $f18, 0x5568($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x80804314: mul.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804318: add.s       $f2, $f18, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f2.fl;
    // 0x8080431C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804320: swc1        $f2, 0x57B0($at)
    MEM_W(0X57B0, ctx->r1) = ctx->f2.u32l;
    // 0x80804324: sub.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f16.fl;
L_80804328:
    // 0x80804328: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080432C: lwc1        $f16, 0x58BC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X58BC);
    // 0x80804330: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804334: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804338: lwc1        $f30, 0x55BC($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X55BC);
    // 0x8080433C: c.ult.s     $f12, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f12.fl < ctx->f30.fl;
    // 0x80804340: nop

    // 0x80804344: bc1f        L_80804368
    if (!c1cs) {
        // 0x80804348: swc1        $f8, 0x38($sp)
        MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
            goto L_80804368;
    }
    // 0x80804348: swc1        $f8, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
    // 0x8080434C: sub.s       $f12, $f30, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f30.fl - ctx->f12.fl;
    // 0x80804350: add.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x80804354: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804358: swc1        $f12, 0x58D4($at)
    MEM_W(0X58D4, ctx->r1) = ctx->f12.u32l;
    // 0x8080435C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804360: j           L_808043F0
    // 0x80804364: nop

        goto L_808043F0;
    // 0x80804364: nop

L_80804368:
    // 0x80804368: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080436C: lwc1        $f14, 0x55EC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x80804370: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804374: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804378: bc1t        L_808043EC
    if (c1cs) {
        // 0x8080437C: nop
    
            goto L_808043EC;
    }
    // 0x8080437C: nop

    // 0x80804380: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804384: lwc1        $f14, 0x55CC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55CC);
    // 0x80804388: add.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f14.fl;
    // 0x8080438C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804390: lwc1        $f14, 0x5568($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x80804394: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804398: add.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f2.fl;
    // 0x8080439C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043A0: lwc1        $f2, 0x5528($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5528);
    // 0x808043A4: c.ule.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x808043A8: nop

    // 0x808043AC: bc1f        L_808043B8
    if (!c1cs) {
        // 0x808043B0: nop
    
            goto L_808043B8;
    }
    // 0x808043B0: nop

    // 0x808043B4: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_808043B8:
    // 0x808043B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043BC: lwc1        $f12, 0x5510($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5510);
    // 0x808043C0: c.ult.s     $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f2.fl < ctx->f12.fl;
    // 0x808043C4: nop

    // 0x808043C8: bc1f        L_808043D4
    if (!c1cs) {
        // 0x808043CC: nop
    
            goto L_808043D4;
    }
    // 0x808043CC: nop

    // 0x808043D0: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_808043D4:
    // 0x808043D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043D8: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808043DC: swc1        $f2, 0x57B0($v0)
    MEM_W(0X57B0, ctx->r2) = ctx->f2.u32l;
    // 0x808043E0: lwc1        $f30, 0x55EC($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X55EC);
    // 0x808043E4: j           L_808043F0
    // 0x808043E8: nop

        goto L_808043F0;
    // 0x808043E8: nop

L_808043EC:
    // 0x808043EC: mov.s       $f30, $f12
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    ctx->f30.fl = ctx->f12.fl;
L_808043F0:
    // 0x808043F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043F4: swc1        $f30, 0x58BC($at)
    MEM_W(0X58BC, ctx->r1) = ctx->f30.u32l;
    // 0x808043F8: add.s       $f26, $f24, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f24.fl + ctx->f0.fl;
    // 0x808043FC: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804400: add.s       $f24, $f16, $f8
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f24.fl = ctx->f16.fl + ctx->f8.fl;
    // 0x80804404: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804408: lwc1        $f8, 0x55D8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x8080440C: c.ole.s     $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f4.fl <= ctx->f8.fl;
    // 0x80804410: nop

    // 0x80804414: bc1t        L_8080466C
    if (c1cs) {
        // 0x80804418: add.s       $f22, $f28, $f6
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_8080466C;
    }
    // 0x80804418: add.s       $f22, $f28, $f6
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x8080441C: c.ole.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80804420: nop

    // 0x80804424: bc1t        L_8080466C
    if (c1cs) {
        // 0x80804428: nop
    
            goto L_8080466C;
    }
    // 0x80804428: nop

    // 0x8080442C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804430: lwc1        $f8, 0x55D0($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55D0);
    // 0x80804434: mul.s       $f8, $f30, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f30.fl, ctx->f8.fl);
    // 0x80804438: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080443C: lwc1        $f14, 0x559C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80804440: add.s       $f12, $f8, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80804444: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804448: lwc1        $f16, 0x5508($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x8080444C: add.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804450: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804454: lwc1        $f18, 0x551C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x80804458: div.s       $f20, $f16, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f20.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x8080445C: trunc.w.s   $f16, $f20
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    ctx->f16.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804460: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804464: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x80804468: lwc1        $f16, 0x5500($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5500);
    // 0x8080446C: mtc1        $v0, $f18
    ctx->f18.u32l = ctx->r2;
    // 0x80804470: nop

    // 0x80804474: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
    // 0x80804478: c.olt.s     $f20, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f20.fl < ctx->f18.fl;
    // 0x8080447C: nop

    // 0x80804480: bc1f        L_80804498
    if (!c1cs) {
        // 0x80804484: nop
    
            goto L_80804498;
    }
    // 0x80804484: nop

    // 0x80804488: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x8080448C: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80804490: nop

    // 0x80804494: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
L_80804498:
    // 0x80804498: mul.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f18.fl, ctx->f16.fl);
    // 0x8080449C: add.s       $f12, $f16, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f12.fl;
    // 0x808044A0: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808044A4: nop

    // 0x808044A8: bc1t        L_808044C0
    if (c1cs) {
        // 0x808044AC: nop
    
            goto L_808044C0;
    }
    // 0x808044AC: nop

    // 0x808044B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044B4: lwc1        $f14, 0x5508($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x808044B8: j           L_808044E4
    // 0x808044BC: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
        goto L_808044E4;
    // 0x808044BC: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_808044C0:
    // 0x808044C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044C4: lwc1        $f14, 0x55E4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55E4);
    // 0x808044C8: c.ult.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x808044CC: nop

    // 0x808044D0: bc1f        L_808044E4
    if (!c1cs) {
        // 0x808044D4: nop
    
            goto L_808044E4;
    }
    // 0x808044D4: nop

    // 0x808044D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044DC: lwc1        $f14, 0x553C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x808044E0: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_808044E4:
    // 0x808044E4: mul.s       $f2, $f10, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f10.fl, ctx->f2.fl);
    // 0x808044E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044EC: lwc1        $f10, 0x55D4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55D4);
    // 0x808044F0: mul.s       $f18, $f12, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808044F4: div.s       $f14, $f18, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x808044F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044FC: lwc1        $f10, 0x5504($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x80804500: div.s       $f16, $f18, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x80804504: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804508: lwc1        $f10, 0x55D8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x8080450C: add.s       $f16, $f16, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f10.fl;
    // 0x80804510: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804514: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804518: lwc1        $f16, 0x5508($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x8080451C: add.s       $f16, $f8, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f8.fl + ctx->f16.fl;
    // 0x80804520: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804524: lwc1        $f20, 0x551C($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x80804528: div.s       $f26, $f16, $f20
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f26.fl = DIV_S(ctx->f16.fl, ctx->f20.fl);
    // 0x8080452C: add.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x80804530: trunc.w.s   $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.u32l = TRUNC_W_S(ctx->f26.fl);
    // 0x80804534: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x80804538: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080453C: lwc1        $f16, 0x5578($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80804540: div.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f16.fl);
    // 0x80804544: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804548: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080454C: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804550: mtc1        $v0, $f24
    ctx->f24.u32l = ctx->r2;
    // 0x80804554: nop

    // 0x80804558: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
    // 0x8080455C: lwc1        $f20, 0x5500($v1)
    ctx->f20.u32l = MEM_W(ctx->r3, 0X5500);
    // 0x80804560: lwc1        $f22, 0x55A8($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80804564: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804568: div.s       $f22, $f18, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = DIV_S(ctx->f18.fl, ctx->f22.fl);
    // 0x8080456C: lwc1        $f18, 0x559C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80804570: c.olt.s     $f26, $f24
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f26.fl < ctx->f24.fl;
    // 0x80804574: nop

    // 0x80804578: bc1f        L_80804590
    if (!c1cs) {
        // 0x8080457C: div.s       $f16, $f6, $f4
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
            goto L_80804590;
    }
    // 0x8080457C: div.s       $f16, $f6, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804580: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804584: mtc1        $at, $f24
    ctx->f24.u32l = ctx->r1;
    // 0x80804588: nop

    // 0x8080458C: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
L_80804590:
    // 0x80804590: mul.s       $f6, $f24, $f20
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f6.fl = MUL_S(ctx->f24.fl, ctx->f20.fl);
    // 0x80804594: add.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f8.fl;
    // 0x80804598: add.s       $f8, $f14, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x8080459C: mul.s       $f8, $f22, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f22.fl, ctx->f8.fl);
    // 0x808045A0: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x808045A4: mul.s       $f8, $f12, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f12.fl, ctx->f8.fl);
    // 0x808045A8: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x808045AC: c.ole.s     $f6, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f6.fl <= ctx->f18.fl;
    // 0x808045B0: nop

    // 0x808045B4: bc1t        L_808045D0
    if (c1cs) {
        // 0x808045B8: mul.s       $f10, $f16, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
            goto L_808045D0;
    }
    // 0x808045B8: mul.s       $f10, $f16, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
    // 0x808045BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045C0: lwc1        $f12, 0x5508($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x808045C4: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808045C8: j           L_808045F4
    // 0x808045CC: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
        goto L_808045F4;
    // 0x808045CC: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_808045D0:
    // 0x808045D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045D4: lwc1        $f12, 0x55E4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55E4);
    // 0x808045D8: c.ult.s     $f6, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f6.fl < ctx->f12.fl;
    // 0x808045DC: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808045E0: bc1f        L_808045F4
    if (!c1cs) {
        // 0x808045E4: nop
    
            goto L_808045F4;
    }
    // 0x808045E4: nop

    // 0x808045E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045EC: lwc1        $f12, 0x553C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x808045F0: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_808045F4:
    // 0x808045F4: add.s       $f22, $f10, $f28
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f22.fl = ctx->f10.fl + ctx->f28.fl;
    // 0x808045F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045FC: lwc1        $f10, 0x55D4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55D4);
    // 0x80804600: mul.s       $f12, $f6, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f12.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804604: div.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804608: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080460C: lwc1        $f14, 0x5504($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x80804610: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804614: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804618: lwc1        $f16, 0x55D8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x8080461C: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804620: mul.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804624: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x80804628: div.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080462C: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804630: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804634: lwc1        $f4, 0x5578($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80804638: div.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f4.fl);
    // 0x8080463C: mul.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f10.fl);
    // 0x80804640: add.s       $f26, $f0, $f18
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f26.fl = ctx->f0.fl + ctx->f18.fl;
    // 0x80804644: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804648: lwc1        $f0, 0x55A8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x8080464C: div.s       $f0, $f12, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f0.fl);
    // 0x80804650: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80804654: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804658: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x8080465C: mul.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80804660: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80804664: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804668: add.s       $f24, $f0, $f16
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f24.fl = ctx->f0.fl + ctx->f16.fl;
L_8080466C:
    // 0x8080466C: swc1        $f30, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f30.u32l;
    // 0x80804670: swc1        $f28, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f28.u32l;
    // 0x80804674: swc1        $f16, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f16.u32l;
    // 0x80804678: lwc1        $f20, 0x44($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080467C: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x80804680: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804684: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804688: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x8080468C: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804690: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804694: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804698: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x8080469C: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x808046A0: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x808046A4: ori         $s1, $at, 0x20
    ctx->r17 = ctx->r1 | 0X20;
    // 0x808046A8: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x808046AC: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x808046B0: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x808046B4: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    // 0x808046B8: jal         0x80000000
    // 0x808046BC: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    func_800FAB50(rdram, ctx);
        goto after_7;
    // 0x808046BC: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    after_7:
    // 0x808046C0: beq         $v0, $zero, L_8080473C
    if (ctx->r2 == 0) {
        // 0x808046C4: nop
    
            goto L_8080473C;
    }
    // 0x808046C4: nop

    // 0x808046C8: mov.s       $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    ctx->f0.fl = ctx->f28.fl;
    // 0x808046CC: lwc1        $f2, 0x68($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X68);
    // 0x808046D0: swc1        $f2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f2.u32l;
    // 0x808046D4: lwc1        $f28, 0x64($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X64);
    // 0x808046D8: lwc1        $f2, 0x60($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X60);
    // 0x808046DC: swc1        $f2, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f2.u32l;
    // 0x808046E0: swc1        $f0, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f0.u32l;
    // 0x808046E4: swc1        $f30, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f30.u32l;
    // 0x808046E8: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x808046EC: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x808046F0: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x808046F4: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x808046F8: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x808046FC: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804700: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804704: lui         $at, 0x4140
    ctx->r1 = S32(0X4140 << 16);
    // 0x80804708: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x8080470C: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804710: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804714: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804718: jal         0x80000000
    // 0x8080471C: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    func_800FAB50(rdram, ctx);
        goto after_8;
    // 0x8080471C: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    after_8:
    // 0x80804720: bne         $v0, $zero, L_8080474C
    if (ctx->r2 != 0) {
        // 0x80804724: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080474C;
    }
    // 0x80804724: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804728: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x8080472C: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804730: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804734: j           L_8080474C
    // 0x80804738: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
        goto L_8080474C;
    // 0x80804738: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_8080473C:
    // 0x8080473C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804740: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804744: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804748: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_8080474C:
    // 0x8080474C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804750: sub.s       $f2, $f24, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f24.fl - ctx->f16.fl;
    // 0x80804754: mul.s       $f4, $f2, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80804758: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080475C: sub.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f22.fl - ctx->f0.fl;
    // 0x80804760: mul.s       $f6, $f0, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804764: add.s       $f6, $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x80804768: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080476C: sub.s       $f4, $f26, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f26.fl - ctx->f24.fl;
    // 0x80804770: mul.s       $f8, $f4, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f8.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804774: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804778: lwc1        $f26, 0x38($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X38);
    // 0x8080477C: c.ule.s     $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f6.fl <= ctx->f26.fl;
    // 0x80804780: lwc1        $f30, 0x3C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804784: bc1t        L_80804790
    if (c1cs) {
        // 0x80804788: nop
    
            goto L_80804790;
    }
    // 0x80804788: nop

    // 0x8080478C: sqrt.s      $f26, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = sqrtf(ctx->f6.fl);
L_80804790:
    // 0x80804790: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804794: lwc1        $f22, 0x55D8($v0)
    ctx->f22.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x80804798: c.ule.s     $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f26.fl <= ctx->f22.fl;
    // 0x8080479C: nop

    // 0x808047A0: bc1t        L_808047C0
    if (c1cs) {
        // 0x808047A4: nop
    
            goto L_808047C0;
    }
    // 0x808047A4: nop

    // 0x808047A8: beq         $v1, $zero, L_808047DC
    if (ctx->r3 == 0) {
        // 0x808047AC: nop
    
            goto L_808047DC;
    }
    // 0x808047AC: nop

    // 0x808047B0: lwc1        $f10, 0x55D8($v0)
    ctx->f10.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x808047B4: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808047B8: j           L_80804844
    // 0x808047BC: nop

        goto L_80804844;
    // 0x808047BC: nop

L_808047C0:
    // 0x808047C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047C4: lui         $v0, 0x3F80
    ctx->r2 = S32(0X3F80 << 16);
    // 0x808047C8: sw          $v0, 0x57B4($at)
    MEM_W(0X57B4, ctx->r1) = ctx->r2;
    // 0x808047CC: lwc1        $f24, 0x30($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808047D0: lwc1        $f20, 0x2C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808047D4: j           L_80804A70
    // 0x808047D8: nop

        goto L_80804A70;
    // 0x808047D8: nop

L_808047DC:
    // 0x808047DC: sub.s       $f6, $f28, $f16
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f6.fl = ctx->f28.fl - ctx->f16.fl;
    // 0x808047E0: mul.s       $f6, $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x808047E4: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808047E8: lwc1        $f8, 0x2C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808047EC: sub.s       $f8, $f8, $f20
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f20.fl;
    // 0x808047F0: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x808047F4: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x808047F8: lwc1        $f8, 0x30($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808047FC: sub.s       $f8, $f8, $f24
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f24.fl;
    // 0x80804800: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804804: add.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804808: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x8080480C: nop

    // 0x80804810: c.ule.s     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f8.fl <= ctx->f6.fl;
    // 0x80804814: nop

    // 0x80804818: bc1t        L_80804824
    if (c1cs) {
        // 0x8080481C: nop
    
            goto L_80804824;
    }
    // 0x8080481C: nop

    // 0x80804820: sqrt.s      $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = sqrtf(ctx->f8.fl);
L_80804824:
    // 0x80804824: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804828: div.s       $f6, $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f6.fl = DIV_S(ctx->f6.fl, ctx->f26.fl);
    // 0x8080482C: lwc1        $f10, 0x55D8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80804830: c.ule.s     $f6, $f10
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f6.fl <= ctx->f10.fl;
    // 0x80804834: nop

    // 0x80804838: bc1f        L_80804844
    if (!c1cs) {
        // 0x8080483C: nop
    
            goto L_80804844;
    }
    // 0x8080483C: nop

    // 0x80804840: mov.s       $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    ctx->f10.fl = ctx->f6.fl;
L_80804844:
    // 0x80804844: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804848: lwc1        $f6, 0x57B4($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X57B4);
    // 0x8080484C: c.ult.s     $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f10.fl < ctx->f6.fl;
    // 0x80804850: nop

    // 0x80804854: bc1f        L_808048A8
    if (!c1cs) {
        // 0x80804858: sub.s       $f8, $f10, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
            goto L_808048A8;
    }
    // 0x80804858: sub.s       $f8, $f10, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
    // 0x8080485C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804860: lwc1        $f12, 0x55C0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55C0);
    // 0x80804864: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804868: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x8080486C: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x80804870: nop

    // 0x80804874: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804878: nop

    // 0x8080487C: bc1t        L_80804960
    if (c1cs) {
        // 0x80804880: nop
    
            goto L_80804960;
    }
    // 0x80804880: nop

    // 0x80804884: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804888: lwc1        $f14, 0x5598($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x8080488C: c.ule.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804890: nop

    // 0x80804894: bc1t        L_808048F4
    if (c1cs) {
        // 0x80804898: nop
    
            goto L_808048F4;
    }
    // 0x80804898: nop

    // 0x8080489C: lwc1        $f14, 0x55D8($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x808048A0: j           L_80804960
    // 0x808048A4: nop

        goto L_80804960;
    // 0x808048A4: nop

L_808048A8:
    // 0x808048A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048AC: lwc1        $f10, 0x5558($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x808048B0: lwc1        $f12, 0x34($sp)
    ctx->f12.u32l = MEM_W(ctx->r29, 0X34);
    // 0x808048B4: mul.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f12.fl, ctx->f10.fl);
    // 0x808048B8: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x808048BC: nop

    // 0x808048C0: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x808048C4: nop

    // 0x808048C8: bc1t        L_808049FC
    if (c1cs) {
        // 0x808048CC: nop
    
            goto L_808049FC;
    }
    // 0x808048CC: nop

    // 0x808048D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048D4: lwc1        $f12, 0x5598($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808048D8: c.ule.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x808048DC: nop

    // 0x808048E0: bc1t        L_80804990
    if (c1cs) {
        // 0x808048E4: nop
    
            goto L_80804990;
    }
    // 0x808048E4: nop

    // 0x808048E8: lwc1        $f12, 0x55D8($v0)
    ctx->f12.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x808048EC: j           L_808049FC
    // 0x808048F0: nop

        goto L_808049FC;
    // 0x808048F0: nop

L_808048F4:
    // 0x808048F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048F8: lwc1        $f14, 0x5538($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x808048FC: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804900: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804904: lwc1        $f14, 0x5558($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80804908: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x8080490C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804910: lwc1        $f16, 0x5510($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5510);
    // 0x80804914: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80804918: lwc1        $f18, 0x55D8($v0)
    ctx->f18.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x8080491C: add.s       $f16, $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f18.fl;
    // 0x80804920: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804924: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804928: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080492C: lwc1        $f16, 0x5544($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5544);
    // 0x80804930: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80804934: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804938: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x8080493C: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804940: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804944: add.s       $f12, $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f18.fl;
    // 0x80804948: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x8080494C: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804950: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804954: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804958: div.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f18.fl, ctx->f12.fl);
    // 0x8080495C: sub.s       $f14, $f18, $f12
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f14.fl = ctx->f18.fl - ctx->f12.fl;
L_80804960:
    // 0x80804960: mul.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f14.fl);
    // 0x80804964: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804968: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080496C: lwc1        $f8, 0x5534($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5534);
    // 0x80804970: div.s       $f8, $f8, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = DIV_S(ctx->f8.fl, ctx->f26.fl);
    // 0x80804974: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804978: c.ule.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl <= ctx->f8.fl;
    // 0x8080497C: nop

    // 0x80804980: bc1t        L_80804A04
    if (c1cs) {
        // 0x80804984: nop
    
            goto L_80804A04;
    }
    // 0x80804984: nop

    // 0x80804988: j           L_80804A04
    // 0x8080498C: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
        goto L_80804A04;
    // 0x8080498C: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804990:
    // 0x80804990: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804994: lwc1        $f12, 0x5538($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80804998: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x8080499C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049A0: lwc1        $f12, 0x5558($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x808049A4: div.s       $f12, $f10, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808049A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049AC: lwc1        $f14, 0x5510($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5510);
    // 0x808049B0: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x808049B4: lwc1        $f16, 0x55D8($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X55D8);
    // 0x808049B8: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x808049BC: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808049C0: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x808049C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049C8: lwc1        $f14, 0x5544($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5544);
    // 0x808049CC: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x808049D0: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808049D4: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x808049D8: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808049DC: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x808049E0: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049E4: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049E8: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049EC: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049F0: div.s       $f10, $f16, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f16.fl, ctx->f10.fl);
    // 0x808049F4: sub.s       $f12, $f16, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f16.fl - ctx->f10.fl;
    // 0x808049F8: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
L_808049FC:
    // 0x808049FC: mul.s       $f8, $f8, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f12.fl);
    // 0x80804A00: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
L_80804A04:
    // 0x80804A04: mul.s       $f8, $f26, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f26.fl, ctx->f6.fl);
    // 0x80804A08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A0C: lwc1        $f10, 0x5548($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5548);
    // 0x80804A10: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804A14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A18: lwc1        $f10, 0x55A0($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x80804A1C: div.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f10.fl);
    // 0x80804A20: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A24: lwc1        $f8, 0x55D8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80804A28: c.ule.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80804A2C: nop

    // 0x80804A30: bc1f        L_80804A3C
    if (!c1cs) {
        // 0x80804A34: nop
    
            goto L_80804A3C;
    }
    // 0x80804A34: nop

    // 0x80804A38: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_80804A3C:
    // 0x80804A3C: mul.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
    // 0x80804A40: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80804A44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A48: c.olt.s     $f10, $f22
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f10.fl < ctx->f22.fl;
    // 0x80804A4C: nop

    // 0x80804A50: bc1t        L_80804A5C
    if (c1cs) {
        // 0x80804A54: swc1        $f6, 0x57B4($at)
        MEM_W(0X57B4, ctx->r1) = ctx->f6.u32l;
            goto L_80804A5C;
    }
    // 0x80804A54: swc1        $f6, 0x57B4($at)
    MEM_W(0X57B4, ctx->r1) = ctx->f6.u32l;
    // 0x80804A58: mov.s       $f22, $f8
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    ctx->f22.fl = ctx->f8.fl;
L_80804A5C:
    // 0x80804A5C: add.s       $f24, $f4, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = ctx->f4.fl + ctx->f24.fl;
    // 0x80804A60: mul.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f6.fl);
    // 0x80804A64: add.s       $f28, $f2, $f16
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f28.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80804A68: mul.s       $f0, $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f6.fl);
    // 0x80804A6C: add.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f20.fl;
L_80804A70:
    // 0x80804A70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A74: lwc1        $f0, 0x556C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X556C);
    // 0x80804A78: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804A7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A80: swc1        $f20, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f20.u32l;
    // 0x80804A84: swc1        $f24, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f24.u32l;
    // 0x80804A88: swc1        $f20, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f20.u32l;
    // 0x80804A8C: swc1        $f24, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f24.u32l;
    // 0x80804A90: swc1        $f0, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f0.u32l;
    // 0x80804A94: lwc1        $f0, 0x55E8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55E8);
    // 0x80804A98: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804A9C: swc1        $f0, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f0.u32l;
    // 0x80804AA0: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804AA4: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804AA8: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804AAC: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80804AB0: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804AB4: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804AB8: ori         $a3, $at, 0x20
    ctx->r7 = ctx->r1 | 0X20;
    // 0x80804ABC: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804AC0: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804AC4: jal         0x80000000
    // 0x80804AC8: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    func_800FAB50(rdram, ctx);
        goto after_9;
    // 0x80804AC8: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    after_9:
    // 0x80804ACC: beq         $v0, $zero, L_80804AEC
    if (ctx->r2 == 0) {
        // 0x80804AD0: nop
    
            goto L_80804AEC;
    }
    // 0x80804AD0: nop

    // 0x80804AD4: lwc1        $f0, 0x64($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804AD8: c.ole.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl <= ctx->f28.fl;
    // 0x80804ADC: nop

    // 0x80804AE0: bc1t        L_80804AEC
    if (c1cs) {
        // 0x80804AE4: nop
    
            goto L_80804AEC;
    }
    // 0x80804AE4: nop

    // 0x80804AE8: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80804AEC:
    // 0x80804AEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AF0: lwc1        $f0, 0x58C0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X58C0);
    // 0x80804AF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AF8: lwc1        $f4, 0x58D4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X58D4);
    // 0x80804AFC: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x80804B00: nop

    // 0x80804B04: c.ole.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804B08: nop

    // 0x80804B0C: bc1t        L_80804B54
    if (c1cs) {
        // 0x80804B10: sub.s       $f0, $f0, $f30
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
            goto L_80804B54;
    }
    // 0x80804B10: sub.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80804B14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B18: lwc1        $f6, 0x5590($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x80804B1C: sub.s       $f8, $f6, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80804B20: c.olt.s     $f8, $f2
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f8.fl < ctx->f2.fl;
    // 0x80804B24: nop

    // 0x80804B28: bc1t        L_80804B34
    if (c1cs) {
        // 0x80804B2C: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_80804B34;
    }
    // 0x80804B2C: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80804B30: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804B34:
    // 0x80804B34: c.ole.s     $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f4.fl <= ctx->f6.fl;
    // 0x80804B38: nop

    // 0x80804B3C: bc1t        L_80804B50
    if (c1cs) {
        // 0x80804B40: nop
    
            goto L_80804B50;
    }
    // 0x80804B40: nop

    // 0x80804B44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B48: swc1        $f6, 0x58D4($at)
    MEM_W(0X58D4, ctx->r1) = ctx->f6.u32l;
    // 0x80804B4C: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
L_80804B50:
    // 0x80804B50: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_80804B54:
    // 0x80804B54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B58: lwc1        $f4, 0x55C4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X55C4);
    // 0x80804B5C: div.s       $f6, $f0, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804B60: trunc.w.s   $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.u32l = TRUNC_W_S(ctx->f6.fl);
    // 0x80804B64: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x80804B68: nop

    // 0x80804B6C: mtc1        $v1, $f8
    ctx->f8.u32l = ctx->r3;
    // 0x80804B70: nop

    // 0x80804B74: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
    // 0x80804B78: swc1        $f24, 0x8($s2)
    MEM_W(0X8, ctx->r18) = ctx->f24.u32l;
    // 0x80804B7C: swc1        $f28, 0x4($s2)
    MEM_W(0X4, ctx->r18) = ctx->f28.u32l;
    // 0x80804B80: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80804B84: c.olt.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl < ctx->f8.fl;
    // 0x80804B88: nop

    // 0x80804B8C: bc1f        L_80804BA4
    if (!c1cs) {
        // 0x80804B90: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804BA4;
    }
    // 0x80804B90: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804B94: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804B98: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x80804B9C: nop

    // 0x80804BA0: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
L_80804BA4:
    // 0x80804BA4: lwc1        $f6, 0x555C($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X555C);
    // 0x80804BA8: mul.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f6.fl);
    // 0x80804BAC: add.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f0.fl;
    // 0x80804BB0: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804BB4: nop

    // 0x80804BB8: bc1t        L_80804BC8
    if (c1cs) {
        // 0x80804BBC: nop
    
            goto L_80804BC8;
    }
    // 0x80804BBC: nop

    // 0x80804BC0: j           L_80804BCC
    // 0x80804BC4: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
        goto L_80804BCC;
    // 0x80804BC4: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_80804BC8:
    // 0x80804BC8: add.s       $f2, $f0, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f4.fl;
L_80804BCC:
    // 0x80804BCC: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80804BD0: nop

    // 0x80804BD4: bc1t        L_80804BE0
    if (c1cs) {
        // 0x80804BD8: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804BE0;
    }
    // 0x80804BD8: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804BDC: add.s       $f2, $f0, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f6.fl;
L_80804BE0:
    // 0x80804BE0: swc1        $f2, 0x18($s2)
    MEM_W(0X18, ctx->r18) = ctx->f2.u32l;
    // 0x80804BE4: lwc1        $f0, 0x58B8($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X58B8);
    // 0x80804BE8: swc1        $f0, 0x1C($s2)
    MEM_W(0X1C, ctx->r18) = ctx->f0.u32l;
L_80804BEC:
    // 0x80804BEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BF0: swc1        $f22, 0x57C0($at)
    MEM_W(0X57C0, ctx->r1) = ctx->f22.u32l;
L_80804BF4:
    // 0x80804BF4: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804BF8: addiu       $s1, $sp, 0x6C
    ctx->r17 = ADD32(ctx->r29, 0X6C);
    // 0x80804BFC: addiu       $s2, $sp, 0x60
    ctx->r18 = ADD32(ctx->r29, 0X60);
    // 0x80804C00: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804C04: jal         0x80000000
    // 0x80804C08: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA8B4(rdram, ctx);
        goto after_10;
    // 0x80804C08: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_10:
    // 0x80804C0C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80804C10: jal         0x80000000
    // 0x80804C14: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_800E1A58(rdram, ctx);
        goto after_11;
    // 0x80804C14: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_11:
    // 0x80804C18: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804C1C: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804C20: jal         0x80000000
    // 0x80804C24: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA628(rdram, ctx);
        goto after_12;
    // 0x80804C24: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_12:
    // 0x80804C28: lw          $a0, 0xC($s0)
    ctx->r4 = MEM_W(ctx->r16, 0XC);
    // 0x80804C2C: beq         $a0, $zero, L_80804C3C
    if (ctx->r4 == 0) {
        // 0x80804C30: nop
    
            goto L_80804C3C;
    }
    // 0x80804C30: nop

    // 0x80804C34: jal         0x80000000
    // 0x80804C38: nop

    func_801151C4(rdram, ctx);
        goto after_13;
    // 0x80804C38: nop

    after_13:
L_80804C3C:
    // 0x80804C3C: lw          $s0, 0x78($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X78);
    // 0x80804C40: lw          $s1, 0x7C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X7C);
    // 0x80804C44: lw          $s2, 0x80($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X80);
    // 0x80804C48: lw          $s3, 0x84($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X84);
    // 0x80804C4C: lw          $s4, 0x88($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X88);
    // 0x80804C50: lw          $s5, 0x8C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X8C);
    // 0x80804C54: lw          $s6, 0x90($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X90);
    // 0x80804C58: lw          $ra, 0x94($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X94);
    // 0x80804C5C: ldc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X98);
    // 0x80804C60: ldc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0XA0);
    // 0x80804C64: ldc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0XA8);
    // 0x80804C68: ldc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0XB0);
    // 0x80804C6C: ldc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0XB8);
    // 0x80804C70: ldc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0XC0);
    // 0x80804C74: jr          $ra
    // 0x80804C78: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
    return;
    // 0x80804C78: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
L_80804C7C:
    // 0x80804C7C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804C80: j           L_80803C7C
    // 0x80804C84: nop

        goto L_80803C7C;
    // 0x80804C84: nop

L_80804C88:
    // 0x80804C88: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804C8C: j           L_80803C7C
    // 0x80804C90: nop

        goto L_80803C7C;
    // 0x80804C90: nop

L_80804C94:
    // 0x80804C94: beq         $a2, $zero, L_80802EC0
    if (ctx->r6 == 0) {
        // 0x80804C98: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802EC0;
    }
    // 0x80804C98: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80804C9C: addiu       $at, $zero, 0x101
    ctx->r1 = ADD32(0, 0X101);
    // 0x80804CA0: beq         $a2, $at, L_80802EC0
    if (ctx->r6 == ctx->r1) {
        // 0x80804CA4: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802EC0;
    }
    // 0x80804CA4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80804CA8:
    // 0x80804CA8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80804CAC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80804CB0: j           L_80802EC0
    // 0x80804CB4: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
        goto L_80802EC0;
    // 0x80804CB4: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
;}
RECOMP_FUNC void func_80092258(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804CB8: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80804CBC: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80804CC0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804CC4: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80804CC8: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80804CCC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80804CD0: lw          $v0, 0x50($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X50);
    // 0x80804CD4: lbu         $at, 0x88($v0)
    ctx->r1 = MEM_BU(ctx->r2, 0X88);
    // 0x80804CD8: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80804CDC: bne         $at, $zero, L_80804CE8
    if (ctx->r1 != 0) {
        // 0x80804CE0: addiu       $v1, $zero, 0x14
        ctx->r3 = ADD32(0, 0X14);
            goto L_80804CE8;
    }
    // 0x80804CE0: addiu       $v1, $zero, 0x14
    ctx->r3 = ADD32(0, 0X14);
    // 0x80804CE4: addiu       $v1, $zero, 0x8C
    ctx->r3 = ADD32(0, 0X8C);
L_80804CE8:
    // 0x80804CE8: addu        $at, $v0, $v1
    ctx->r1 = ADD32(ctx->r2, ctx->r3);
    // 0x80804CEC: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80804CF0: mtc1        $at, $f20
    ctx->f20.u32l = ctx->r1;
    // 0x80804CF4: nop

    // 0x80804CF8: cvt.s.w     $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    ctx->f20.fl = CVT_S_W(ctx->f20.u32l);
    // 0x80804CFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804D00: jal         0x80000000
    // 0x80804D04: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    func_8009AD78(rdram, ctx);
        goto after_0;
    // 0x80804D04: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    after_0:
    // 0x80804D08: beq         $v0, $zero, L_80804D54
    if (ctx->r2 == 0) {
        // 0x80804D0C: nop
    
            goto L_80804D54;
    }
    // 0x80804D0C: nop

    // 0x80804D10: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804D14: jal         0x80000000
    // 0x80804D18: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80093DF4(rdram, ctx);
        goto after_1;
    // 0x80804D18: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
    // 0x80804D1C: beq         $v0, $zero, L_80804D44
    if (ctx->r2 == 0) {
        // 0x80804D20: nop
    
            goto L_80804D44;
    }
    // 0x80804D20: nop

    // 0x80804D24: jal         0x80000000
    // 0x80804D28: nop

    func_800A89F8(rdram, ctx);
        goto after_2;
    // 0x80804D28: nop

    after_2:
    // 0x80804D2C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80804D30: jal         0x80000000
    // 0x80804D34: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_3;
    // 0x80804D34: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80804D38: xor         $at, $v0, $s1
    ctx->r1 = ctx->r2 ^ ctx->r17;
    // 0x80804D3C: j           L_80804D48
    // 0x80804D40: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_80804D48;
    // 0x80804D40: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
L_80804D44:
    // 0x80804D44: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80804D48:
    // 0x80804D48: jal         0x80000000
    // 0x80804D4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bainvisible_entrypoint_2(rdram, ctx);
        goto after_4;
    // 0x80804D4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80804D50: mul.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
L_80804D54:
    // 0x80804D54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D58: lwc1        $f0, 0x5570($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80804D5C: c.olt.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80804D60: nop

    // 0x80804D64: bc1t        L_80804D84
    if (c1cs) {
        // 0x80804D68: nop
    
            goto L_80804D84;
    }
    // 0x80804D68: nop

    // 0x80804D6C: sub.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80804D70: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804D74: mfc1        $at, $f0
    ctx->r1 = (int32_t)ctx->f0.u32l;
    // 0x80804D78: lui         $v0, 0x8000
    ctx->r2 = S32(0X8000 << 16);
    // 0x80804D7C: j           L_80804D8C
    // 0x80804D80: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
        goto L_80804D8C;
    // 0x80804D80: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
L_80804D84:
    // 0x80804D84: trunc.w.s   $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804D88: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80804D8C:
    // 0x80804D8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D90: lwc1        $f0, 0x57C0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X57C0);
    // 0x80804D94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D98: lwc1        $f2, 0x55D8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X55D8);
    // 0x80804D9C: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804DA0: nop

    // 0x80804DA4: bc1f        L_80804DD8
    if (!c1cs) {
        // 0x80804DA8: andi        $v0, $v0, 0xFF
        ctx->r2 = ctx->r2 & 0XFF;
            goto L_80804DD8;
    }
    // 0x80804DA8: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80804DAC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DB0: lw          $at, 0x57BC($at)
    ctx->r1 = MEM_W(ctx->r1, 0X57BC);
    // 0x80804DB4: lw          $v1, 0x184($s0)
    ctx->r3 = MEM_W(ctx->r16, 0X184);
    // 0x80804DB8: bne         $v1, $at, L_80804DD8
    if (ctx->r3 != ctx->r1) {
        // 0x80804DBC: nop
    
            goto L_80804DD8;
    }
    // 0x80804DBC: nop

    // 0x80804DC0: mtc1        $v0, $f2
    ctx->f2.u32l = ctx->r2;
    // 0x80804DC4: nop

    // 0x80804DC8: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80804DCC: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80804DD0: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804DD4: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80804DD8:
    // 0x80804DD8: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80804DDC: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80804DE0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80804DE4: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x80804DE8: jr          $ra
    // 0x80804DEC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80804DEC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_80015178(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804DF0: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80804DF4: sw          $a0, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r4;
    // 0x80804DF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DFC: jr          $ra
    // 0x80804E00: sw          $a0, 0x57D0($at)
    MEM_W(0X57D0, ctx->r1) = ctx->r4;
    return;
    // 0x80804E00: sw          $a0, 0x57D0($at)
    MEM_W(0X57D0, ctx->r1) = ctx->r4;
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
    // 0x80801A44: lbu         $at, 0x58E0($v1)
    ctx->r1 = MEM_BU(ctx->r3, 0X58E0);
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
    // 0x80801A5C: sw          $a0, 0x58E4($at)
    MEM_W(0X58E4, ctx->r1) = ctx->r4;
    // 0x80801A60: j           L_80801AD4
    // 0x80801A64: sh          $v0, 0x58E0($v1)
    MEM_H(0X58E0, ctx->r3) = ctx->r2;
        goto L_80801AD4;
    // 0x80801A64: sh          $v0, 0x58E0($v1)
    MEM_H(0X58E0, ctx->r3) = ctx->r2;
L_80801A68:
    // 0x80801A68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A6C: sh          $v0, 0x58E0($at)
    MEM_H(0X58E0, ctx->r1) = ctx->r2;
    // 0x80801A70: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801A74: lw          $v0, 0x58E4($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X58E4);
    // 0x80801A78: beq         $v0, $zero, L_80801AD4
    if (ctx->r2 == 0) {
        // 0x80801A7C: nop
    
            goto L_80801AD4;
    }
    // 0x80801A7C: nop

    // 0x80801A80: addiu       $at, $v0, 0x1
    ctx->r1 = ADD32(ctx->r2, 0X1);
    // 0x80801A84: sw          $at, 0x58E4($v1)
    MEM_W(0X58E4, ctx->r3) = ctx->r1;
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
    // 0x80801A98: sw          $zero, 0x58E4($at)
    MEM_W(0X58E4, ctx->r1) = 0;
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
    // 0x80801BA4: addiu       $at, $at, 0x5770
    ctx->r1 = ADD32(ctx->r1, 0X5770);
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
    // 0x80801C0C: lbu         $at, 0x58E8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58E8);
    // 0x80801C10: beq         $at, $zero, L_80801C34
    if (ctx->r1 == 0) {
        // 0x80801C14: nop
    
            goto L_80801C34;
    }
    // 0x80801C14: nop

    // 0x80801C18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C1C: lw          $v1, 0x57D0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X57D0);
L_80801C20:
    // 0x80801C20: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801C24: sw          $v1, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r3;
    // 0x80801C28: sltu        $at, $zero, $v0
    ctx->r1 = 0 < ctx->r2 ? 1 : 0;
    // 0x80801C2C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801C30: sb          $at, 0x58E8($v0)
    MEM_B(0X58E8, ctx->r2) = ctx->r1;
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
    // 0x80804E04: beq         $a1, $zero, L_80804FA8
    if (ctx->r5 == 0) {
        // 0x80804E08: nop
    
            goto L_80804FA8;
    }
    // 0x80804E08: nop

    // 0x80804E0C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80804E10: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804E14: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80804E18: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80804E1C: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80804E20: lw          $at, 0x120($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X120);
    // 0x80804E24: sw          $a1, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r5;
    // 0x80804E28: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804E2C: jal         0x80000000
    // 0x80804E30: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_0;
    // 0x80804E30: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80804E34: beq         $v0, $zero, L_80804E58
    if (ctx->r2 == 0) {
        // 0x80804E38: nop
    
            goto L_80804E58;
    }
    // 0x80804E38: nop

    // 0x80804E3C: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804E40: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804E44: jal         0x80000000
    // 0x80804E48: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_1;
    // 0x80804E48: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80804E4C: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80804E50: jalr        $t9
    // 0x80804E54: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_2;
    // 0x80804E54: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
L_80804E58:
    // 0x80804E58: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804E5C: lw          $v0, 0x4($at)
    ctx->r2 = MEM_W(ctx->r1, 0X4);
    // 0x80804E60: sw          $v0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r2;
    // 0x80804E64: lw          $v0, 0x8($at)
    ctx->r2 = MEM_W(ctx->r1, 0X8);
    // 0x80804E68: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
    // 0x80804E6C: sw          $zero, 0x8($at)
    MEM_W(0X8, ctx->r1) = 0;
    // 0x80804E70: jal         0x8F000004
    // 0x80804E74: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80804E74: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x80804E78: bne         $v0, $zero, L_80804EB4
    if (ctx->r2 != 0) {
        // 0x80804E7C: nop
    
            goto L_80804EB4;
    }
    // 0x80804E7C: nop

    // 0x80804E80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E84: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x80804E88: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804E8C: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
    // 0x80804E90: beq         $at, $zero, L_80804EB4
    if (ctx->r1 == 0) {
        // 0x80804E94: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80804EB4;
    }
    // 0x80804E94: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
L_80804E98:
    // 0x80804E98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E9C: sw          $s1, 0x58F4($at)
    MEM_W(0X58F4, ctx->r1) = ctx->r17;
    // 0x80804EA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EA4: sw          $v1, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r3;
    // 0x80804EA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EAC: j           L_80804F60
    // 0x80804EB0: sb          $a0, 0x58F8($at)
    MEM_B(0X58F8, ctx->r1) = ctx->r4;
        goto L_80804F60;
    // 0x80804EB0: sb          $a0, 0x58F8($at)
    MEM_B(0X58F8, ctx->r1) = ctx->r4;
L_80804EB4:
    // 0x80804EB4: beq         $v0, $zero, L_80804F60
    if (ctx->r2 == 0) {
        // 0x80804EB8: nop
    
            goto L_80804F60;
    }
    // 0x80804EB8: nop

    // 0x80804EBC: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804EC0: lw          $s2, 0x0($at)
    ctx->r18 = MEM_W(ctx->r1, 0X0);
    // 0x80804EC4: lw          $s1, 0x4($at)
    ctx->r17 = MEM_W(ctx->r1, 0X4);
    // 0x80804EC8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804ECC: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804ED0: jal         0x80000000
    // 0x80804ED4: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_4;
    // 0x80804ED4: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_4:
    // 0x80804ED8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EDC: lw          $a0, 0x58F0($at)
    ctx->r4 = MEM_W(ctx->r1, 0X58F0);
    // 0x80804EE0: bne         $a0, $s0, L_80804F10
    if (ctx->r4 != ctx->r16) {
        // 0x80804EE4: nop
    
            goto L_80804F10;
    }
    // 0x80804EE4: nop

    // 0x80804EE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EEC: lw          $at, 0x58F4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F4);
    // 0x80804EF0: bne         $at, $s2, L_80804F18
    if (ctx->r1 != ctx->r18) {
        // 0x80804EF4: nop
    
            goto L_80804F18;
    }
    // 0x80804EF4: nop

    // 0x80804EF8: beq         $v0, $zero, L_80804F18
    if (ctx->r2 == 0) {
        // 0x80804EFC: nop
    
            goto L_80804F18;
    }
    // 0x80804EFC: nop

    // 0x80804F00: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F04: sw          $s1, 0x58F4($at)
    MEM_W(0X58F4, ctx->r1) = ctx->r17;
    // 0x80804F08: j           L_80804F38
    // 0x80804F0C: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_80804F38;
    // 0x80804F0C: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80804F10:
    // 0x80804F10: j           L_80804F38
    // 0x80804F14: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_80804F38;
    // 0x80804F14: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80804F18:
    // 0x80804F18: beq         $a0, $zero, L_80804F38
    if (ctx->r4 == 0) {
        // 0x80804F1C: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80804F38;
    }
    // 0x80804F1C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804F20: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F24: sb          $zero, 0x58F8($at)
    MEM_B(0X58F8, ctx->r1) = 0;
    // 0x80804F28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F2C: sw          $zero, 0x58F4($at)
    MEM_W(0X58F4, ctx->r1) = 0;
    // 0x80804F30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804F34: sw          $zero, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = 0;
L_80804F38:
    // 0x80804F38: bne         $v1, $zero, L_80804F60
    if (ctx->r3 != 0) {
        // 0x80804F3C: nop
    
            goto L_80804F60;
    }
    // 0x80804F3C: nop

    // 0x80804F40: beq         $v0, $zero, L_80804F60
    if (ctx->r2 == 0) {
        // 0x80804F44: nop
    
            goto L_80804F60;
    }
    // 0x80804F44: nop

    // 0x80804F48: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804F4C: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80804F50: jal         0x80000000
    // 0x80804F54: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_5;
    // 0x80804F54: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_5:
    // 0x80804F58: beq         $v0, $zero, L_80804FB0
    if (ctx->r2 == 0) {
        // 0x80804F5C: nop
    
            goto L_80804FB0;
    }
    // 0x80804F5C: nop

L_80804F60:
    // 0x80804F60: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804F64: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804F68: jal         0x80000000
    // 0x80804F6C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_6;
    // 0x80804F6C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80804F70: beq         $v0, $zero, L_80804F94
    if (ctx->r2 == 0) {
        // 0x80804F74: nop
    
            goto L_80804F94;
    }
    // 0x80804F74: nop

    // 0x80804F78: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804F7C: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804F80: jal         0x80000000
    // 0x80804F84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_7;
    // 0x80804F84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80804F88: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80804F8C: jalr        $t9
    // 0x80804F90: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_8;
    // 0x80804F90: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
L_80804F94:
    // 0x80804F94: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80804F98: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80804F9C: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80804FA0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80804FA4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
L_80804FA8:
    // 0x80804FA8: jr          $ra
    // 0x80804FAC: nop

    return;
    // 0x80804FAC: nop

L_80804FB0:
    // 0x80804FB0: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80804FB4: j           L_80804E98
    // 0x80804FB8: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
        goto L_80804E98;
    // 0x80804FB8: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
;}
RECOMP_FUNC void func_8009819C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804FBC: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80804FC0: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80804FC4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804FC8: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80804FCC: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80804FD0: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80804FD4: lw          $at, 0xA4($a0)
    ctx->r1 = MEM_W(ctx->r4, 0XA4);
    // 0x80804FD8: lwc1        $f20, 0x8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X8);
    // 0x80804FDC: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80804FE0: nop

    // 0x80804FE4: c.eq.s      $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x80804FE8: nop

    // 0x80804FEC: bc1t        L_80805010
    if (c1cs) {
        // 0x80804FF0: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80805010;
    }
    // 0x80804FF0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80804FF4: jal         0x80000000
    // 0x80804FF8: nop

    func_800D8FF8(rdram, ctx);
        goto after_0;
    // 0x80804FF8: nop

    after_0:
    // 0x80804FFC: sub.s       $f12, $f20, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80805000: jal         0x80000000
    // 0x80805004: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    func_800F0E00(rdram, ctx);
        goto after_1;
    // 0x80805004: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    after_1:
    // 0x80805008: lw          $at, 0xA4($s0)
    ctx->r1 = MEM_W(ctx->r16, 0XA4);
    // 0x8080500C: swc1        $f0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->f0.u32l;
L_80805010:
    // 0x80805010: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805014: addiu       $a1, $zero, 0x6
    ctx->r5 = ADD32(0, 0X6);
    // 0x80805018: jal         0x80000000
    // 0x8080501C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_80098140(rdram, ctx);
        goto after_2;
    // 0x8080501C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80805020: jal         0x8F000004
    // 0x80805024: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80805024: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x80805028: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080502C: bne         $v0, $zero, L_80805084
    if (ctx->r2 != 0) {
        // 0x80805030: lw          $v1, 0x58F0($at)
        ctx->r3 = MEM_W(ctx->r1, 0X58F0);
            goto L_80805084;
    }
    // 0x80805030: lw          $v1, 0x58F0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805034: beq         $v1, $zero, L_80805084
    if (ctx->r3 == 0) {
        // 0x80805038: nop
    
            goto L_80805084;
    }
    // 0x80805038: nop

L_8080503C:
    // 0x8080503C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805040: sw          $zero, 0x58F4($at)
    MEM_W(0X58F4, ctx->r1) = 0;
    // 0x80805044: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805048: sw          $zero, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = 0;
    // 0x8080504C: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
L_80805050:
    // 0x80805050: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805054: sb          $s1, 0x58F8($at)
    MEM_B(0X58F8, ctx->r1) = ctx->r17;
L_80805058:
    // 0x80805058: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080505C: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805060: jal         0x8F000030
    // 0x80805064: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    tooie_trot_active(rdram, ctx);
        goto after_4;
    // 0x80805064: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    after_4:
    // 0x80805068: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x8080506C: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80805070: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80805074: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805078: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x8080507C: jr          $ra
    // 0x80805080: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80805080: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
L_80805084:
    // 0x80805084: beq         $v0, $zero, L_80805058
    if (ctx->r2 == 0) {
        // 0x80805088: nop
    
            goto L_80805058;
    }
    // 0x80805088: nop

    // 0x8080508C: bne         $v1, $s0, L_80805058
    if (ctx->r3 != ctx->r16) {
        // 0x80805090: nop
    
            goto L_80805058;
    }
    // 0x80805090: nop

    // 0x80805094: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805098: lw          $at, 0x58F4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F4);
    // 0x8080509C: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x808050A0: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x808050A4: bne         $v0, $at, L_808050FC
    if (ctx->r2 != ctx->r1) {
        // 0x808050A8: nop
    
            goto L_808050FC;
    }
    // 0x808050A8: nop

    // 0x808050AC: addiu       $s2, $zero, 0x2
    ctx->r18 = ADD32(0, 0X2);
    // 0x808050B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808050B4: jal         0x80000000
    // 0x808050B8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80091A58(rdram, ctx);
        goto after_5;
    // 0x808050B8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_5:
    // 0x808050BC: bne         $v0, $zero, L_80805050
    if (ctx->r2 != 0) {
        // 0x808050C0: addiu       $s1, $zero, 0x3
        ctx->r17 = ADD32(0, 0X3);
            goto L_80805050;
    }
    // 0x808050C0: addiu       $s1, $zero, 0x3
    ctx->r17 = ADD32(0, 0X3);
    // 0x808050C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050C8: lbu         $v0, 0x58F8($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X58F8);
    // 0x808050CC: beq         $v0, $s2, L_8080510C
    if (ctx->r2 == ctx->r18) {
        // 0x808050D0: nop
    
            goto L_8080510C;
    }
    // 0x808050D0: nop

    // 0x808050D4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x808050D8: bne         $v0, $at, L_80805058
    if (ctx->r2 != ctx->r1) {
        // 0x808050DC: nop
    
            goto L_80805058;
    }
    // 0x808050DC: nop

    // 0x808050E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808050E4: jal         0x80000000
    // 0x808050E8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_6;
    // 0x808050E8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_6:
    // 0x808050EC: bne         $v0, $zero, L_80805050
    if (ctx->r2 != 0) {
        // 0x808050F0: addiu       $s1, $zero, 0x2
        ctx->r17 = ADD32(0, 0X2);
            goto L_80805050;
    }
    // 0x808050F0: addiu       $s1, $zero, 0x2
    ctx->r17 = ADD32(0, 0X2);
    // 0x808050F4: j           L_80805058
    // 0x808050F8: nop

        goto L_80805058;
    // 0x808050F8: nop

L_808050FC:
    // 0x808050FC: bne         $v1, $zero, L_8080503C
    if (ctx->r3 != 0) {
        // 0x80805100: nop
    
            goto L_8080503C;
    }
    // 0x80805100: nop

    // 0x80805104: j           L_80805058
    // 0x80805108: nop

        goto L_80805058;
    // 0x80805108: nop

L_8080510C:
    // 0x8080510C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805110: jal         0x80000000
    // 0x80805114: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A58(rdram, ctx);
        goto after_7;
    // 0x80805114: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_7:
    // 0x80805118: bne         $v0, $zero, L_80805050
    if (ctx->r2 != 0) {
        // 0x8080511C: nop
    
            goto L_80805050;
    }
    // 0x8080511C: nop

    // 0x80805120: j           L_80805058
    // 0x80805124: nop

        goto L_80805058;
    // 0x80805124: nop

;}
RECOMP_FUNC void func_80800710_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805128: lw          $at, 0x164($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X164);
    // 0x8080512C: beq         $at, $zero, L_8080513C
    if (ctx->r1 == 0) {
        // 0x80805130: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_8080513C;
    }
    // 0x80805130: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80805134: jr          $ra
    // 0x80805138: nop

    return;
    // 0x80805138: nop

L_8080513C:
    // 0x8080513C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80805140: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80805144: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805148: jal         0x80000000
    // 0x8080514C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8008E39C(rdram, ctx);
        goto after_0;
    // 0x8080514C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80805150: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80805154: bne         $at, $zero, L_8080519C
    if (ctx->r1 != 0) {
        // 0x80805158: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_8080519C;
    }
    // 0x80805158: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x8080515C: jal         0x8F000004
    // 0x80805160: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x80805160: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_1:
    // 0x80805164: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805168: bne         $v0, $zero, L_808051AC
    if (ctx->r2 != 0) {
        // 0x8080516C: lw          $v1, 0x58F0($at)
        ctx->r3 = MEM_W(ctx->r1, 0X58F0);
            goto L_808051AC;
    }
    // 0x8080516C: lw          $v1, 0x58F0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805170: beq         $v1, $zero, L_808051AC
    if (ctx->r3 == 0) {
        // 0x80805174: nop
    
            goto L_808051AC;
    }
    // 0x80805174: nop

L_80805178:
    // 0x80805178: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080517C: sb          $zero, 0x58F8($at)
    MEM_B(0X58F8, ctx->r1) = 0;
    // 0x80805180: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805184: sw          $zero, 0x58F4($at)
    MEM_W(0X58F4, ctx->r1) = 0;
    // 0x80805188: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080518C: sw          $zero, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = 0;
L_80805190:
    // 0x80805190: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805194: jal         0x80000000
    // 0x80805198: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_2;
    // 0x80805198: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_2:
L_8080519C:
    // 0x8080519C: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808051A0: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x808051A4: jr          $ra
    // 0x808051A8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x808051A8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
L_808051AC:
    // 0x808051AC: beq         $v0, $zero, L_80805190
    if (ctx->r2 == 0) {
        // 0x808051B0: nop
    
            goto L_80805190;
    }
    // 0x808051B0: nop

    // 0x808051B4: bne         $v1, $s0, L_80805190
    if (ctx->r3 != ctx->r16) {
        // 0x808051B8: nop
    
            goto L_80805190;
    }
    // 0x808051B8: nop

    // 0x808051BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051C0: lw          $at, 0x58F4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F4);
    // 0x808051C4: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x808051C8: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x808051CC: bne         $v0, $at, L_808051EC
    if (ctx->r2 != ctx->r1) {
        // 0x808051D0: nop
    
            goto L_808051EC;
    }
    // 0x808051D0: nop

    // 0x808051D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051D8: lbu         $at, 0x58F8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58F8);
    // 0x808051DC: addiu       $v0, $zero, 0x3
    ctx->r2 = ADD32(0, 0X3);
    // 0x808051E0: xor         $at, $at, $v0
    ctx->r1 = ctx->r1 ^ ctx->r2;
    // 0x808051E4: j           L_8080519C
    // 0x808051E8: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_8080519C;
    // 0x808051E8: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
L_808051EC:
    // 0x808051EC: bne         $v1, $zero, L_80805178
    if (ctx->r3 != 0) {
        // 0x808051F0: nop
    
            goto L_80805178;
    }
    // 0x808051F0: nop

    // 0x808051F4: j           L_80805190
    // 0x808051F8: nop

        goto L_80805190;
    // 0x808051F8: nop

;}
RECOMP_FUNC void func_800F86D8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808051FC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805200: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805204: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805208: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080520C: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x80805210: lw          $s0, 0x5490($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X5490);
    // 0x80805214: beq         $s0, $zero, L_8080524C
    if (ctx->r16 == 0) {
        // 0x80805218: nop
    
            goto L_8080524C;
    }
    // 0x80805218: nop

    // 0x8080521C: jal         0x80000000
    // 0x80805220: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_0;
    // 0x80805220: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
    // 0x80805224: beq         $s0, $v0, L_80805244
    if (ctx->r16 == ctx->r2) {
        // 0x80805228: nop
    
            goto L_80805244;
    }
    // 0x80805228: nop

    // 0x8080522C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805230: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805234: bne         $at, $s0, L_80805244
    if (ctx->r1 != ctx->r16) {
        // 0x80805238: nop
    
            goto L_80805244;
    }
    // 0x80805238: nop

    // 0x8080523C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805240: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_80805244:
    // 0x80805244: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805248: sw          $v0, 0x5490($at)
    MEM_W(0X5490, ctx->r1) = ctx->r2;
L_8080524C:
    // 0x8080524C: addiu       $at, $s1, 0x5490
    ctx->r1 = ADD32(ctx->r17, 0X5490);
    // 0x80805250: lw          $s0, 0x4($at)
    ctx->r16 = MEM_W(ctx->r1, 0X4);
    // 0x80805254: beq         $s0, $zero, L_80805290
    if (ctx->r16 == 0) {
        // 0x80805258: nop
    
            goto L_80805290;
    }
    // 0x80805258: nop

    // 0x8080525C: jal         0x80000000
    // 0x80805260: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_1;
    // 0x80805260: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80805264: beq         $s0, $v0, L_80805284
    if (ctx->r16 == ctx->r2) {
        // 0x80805268: nop
    
            goto L_80805284;
    }
    // 0x80805268: nop

    // 0x8080526C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805270: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805274: bne         $at, $s0, L_80805284
    if (ctx->r1 != ctx->r16) {
        // 0x80805278: nop
    
            goto L_80805284;
    }
    // 0x80805278: nop

    // 0x8080527C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805280: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_80805284:
    // 0x80805284: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805288: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x8080528C: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
L_80805290:
    // 0x80805290: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805294: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805298: lw          $s0, 0x8($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X8);
    // 0x8080529C: beq         $s0, $zero, L_808052D8
    if (ctx->r16 == 0) {
        // 0x808052A0: nop
    
            goto L_808052D8;
    }
    // 0x808052A0: nop

    // 0x808052A4: jal         0x80000000
    // 0x808052A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_2;
    // 0x808052A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x808052AC: beq         $s0, $v0, L_808052CC
    if (ctx->r16 == ctx->r2) {
        // 0x808052B0: nop
    
            goto L_808052CC;
    }
    // 0x808052B0: nop

    // 0x808052B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052B8: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x808052BC: bne         $at, $s0, L_808052CC
    if (ctx->r1 != ctx->r16) {
        // 0x808052C0: nop
    
            goto L_808052CC;
    }
    // 0x808052C0: nop

    // 0x808052C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052C8: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_808052CC:
    // 0x808052CC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808052D0: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808052D4: sw          $v0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r2;
L_808052D8:
    // 0x808052D8: lw          $s0, 0xC($s1)
    ctx->r16 = MEM_W(ctx->r17, 0XC);
    // 0x808052DC: beq         $s0, $zero, L_80805318
    if (ctx->r16 == 0) {
        // 0x808052E0: nop
    
            goto L_80805318;
    }
    // 0x808052E0: nop

    // 0x808052E4: jal         0x80000000
    // 0x808052E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_3;
    // 0x808052E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x808052EC: beq         $s0, $v0, L_8080530C
    if (ctx->r16 == ctx->r2) {
        // 0x808052F0: nop
    
            goto L_8080530C;
    }
    // 0x808052F0: nop

    // 0x808052F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052F8: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x808052FC: bne         $at, $s0, L_8080530C
    if (ctx->r1 != ctx->r16) {
        // 0x80805300: nop
    
            goto L_8080530C;
    }
    // 0x80805300: nop

    // 0x80805304: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805308: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_8080530C:
    // 0x8080530C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805310: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805314: sw          $v0, 0xC($at)
    MEM_W(0XC, ctx->r1) = ctx->r2;
L_80805318:
    // 0x80805318: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080531C: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805320: lw          $s0, 0x10($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X10);
    // 0x80805324: beq         $s0, $zero, L_80805360
    if (ctx->r16 == 0) {
        // 0x80805328: nop
    
            goto L_80805360;
    }
    // 0x80805328: nop

    // 0x8080532C: jal         0x80000000
    // 0x80805330: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_4;
    // 0x80805330: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80805334: beq         $s0, $v0, L_80805354
    if (ctx->r16 == ctx->r2) {
        // 0x80805338: nop
    
            goto L_80805354;
    }
    // 0x80805338: nop

    // 0x8080533C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805340: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805344: bne         $at, $s0, L_80805354
    if (ctx->r1 != ctx->r16) {
        // 0x80805348: nop
    
            goto L_80805354;
    }
    // 0x80805348: nop

    // 0x8080534C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805350: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_80805354:
    // 0x80805354: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805358: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x8080535C: sw          $v0, 0x10($at)
    MEM_W(0X10, ctx->r1) = ctx->r2;
L_80805360:
    // 0x80805360: lw          $s0, 0x14($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X14);
    // 0x80805364: beq         $s0, $zero, L_808053A0
    if (ctx->r16 == 0) {
        // 0x80805368: nop
    
            goto L_808053A0;
    }
    // 0x80805368: nop

    // 0x8080536C: jal         0x80000000
    // 0x80805370: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_5;
    // 0x80805370: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80805374: beq         $s0, $v0, L_80805394
    if (ctx->r16 == ctx->r2) {
        // 0x80805378: nop
    
            goto L_80805394;
    }
    // 0x80805378: nop

    // 0x8080537C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805380: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x80805384: bne         $at, $s0, L_80805394
    if (ctx->r1 != ctx->r16) {
        // 0x80805388: nop
    
            goto L_80805394;
    }
    // 0x80805388: nop

    // 0x8080538C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805390: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_80805394:
    // 0x80805394: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805398: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x8080539C: sw          $v0, 0x14($at)
    MEM_W(0X14, ctx->r1) = ctx->r2;
L_808053A0:
    // 0x808053A0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053A4: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x808053A8: lw          $s0, 0x18($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X18);
    // 0x808053AC: beq         $s0, $zero, L_808053E8
    if (ctx->r16 == 0) {
        // 0x808053B0: nop
    
            goto L_808053E8;
    }
    // 0x808053B0: nop

    // 0x808053B4: jal         0x80000000
    // 0x808053B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_6;
    // 0x808053B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x808053BC: beq         $s0, $v0, L_808053DC
    if (ctx->r16 == ctx->r2) {
        // 0x808053C0: nop
    
            goto L_808053DC;
    }
    // 0x808053C0: nop

    // 0x808053C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053C8: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x808053CC: bne         $at, $s0, L_808053DC
    if (ctx->r1 != ctx->r16) {
        // 0x808053D0: nop
    
            goto L_808053DC;
    }
    // 0x808053D0: nop

    // 0x808053D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053D8: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_808053DC:
    // 0x808053DC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053E0: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808053E4: sw          $v0, 0x18($at)
    MEM_W(0X18, ctx->r1) = ctx->r2;
L_808053E8:
    // 0x808053E8: lw          $s0, 0x1C($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X1C);
    // 0x808053EC: beq         $s0, $zero, L_80805428
    if (ctx->r16 == 0) {
        // 0x808053F0: nop
    
            goto L_80805428;
    }
    // 0x808053F0: nop

    // 0x808053F4: jal         0x80000000
    // 0x808053F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_7;
    // 0x808053F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808053FC: beq         $s0, $v0, L_8080541C
    if (ctx->r16 == ctx->r2) {
        // 0x80805400: nop
    
            goto L_8080541C;
    }
    // 0x80805400: nop

    // 0x80805404: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805408: lw          $at, 0x58F0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58F0);
    // 0x8080540C: bne         $at, $s0, L_8080541C
    if (ctx->r1 != ctx->r16) {
        // 0x80805410: nop
    
            goto L_8080541C;
    }
    // 0x80805410: nop

    // 0x80805414: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805418: sw          $v0, 0x58F0($at)
    MEM_W(0X58F0, ctx->r1) = ctx->r2;
L_8080541C:
    // 0x8080541C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805420: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805424: sw          $v0, 0x1C($at)
    MEM_W(0X1C, ctx->r1) = ctx->r2;
L_80805428:
    // 0x80805428: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080542C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805430: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805434: jr          $ra
    // 0x80805438: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805438: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_808000DC_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080543C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805440: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805444: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805448: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080544C: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805450: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805454: jal         0x8F000004
    // 0x80805458: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80805458: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x8080545C: bne         $v0, $zero, L_80805488
    if (ctx->r2 != 0) {
        // 0x80805460: nop
    
            goto L_80805488;
    }
    // 0x80805460: nop

    // 0x80805464: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805468: addiu       $at, $at, 0x579C
    ctx->r1 = ADD32(ctx->r1, 0X579C);
    // 0x8080546C: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805470: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805474: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80805478: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x8080547C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805480: jal         0x80000000
    // 0x80805484: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805484: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_80805488:
    // 0x80805488: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080548C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805490: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805494: jr          $ra
    // 0x80805498: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805498: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_80800020_bsblongleg(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080549C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808054A0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808054A4: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808054A8: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808054AC: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x808054B0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x808054B4: jal         0x8F000004
    // 0x808054B8: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x808054B8: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x808054BC: bne         $v0, $zero, L_808054E8
    if (ctx->r2 != 0) {
        // 0x808054C0: nop
    
            goto L_808054E8;
    }
    // 0x808054C0: nop

    // 0x808054C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808054C8: addiu       $at, $at, 0x5794
    ctx->r1 = ADD32(ctx->r1, 0X5794);
    // 0x808054CC: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x808054D0: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x808054D4: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x808054D8: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x808054DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808054E0: jal         0x80000000
    // 0x808054E4: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x808054E4: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_808054E8:
    // 0x808054E8: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808054EC: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808054F0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808054F4: jr          $ra
    // 0x808054F8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808054F8: addiu       $sp, $sp, 0x20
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
    // 0x80801CA4: lwc1        $f2, 0x5558($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5558);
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
    // 0x80801CBC: lwc1        $f0, 0x55A4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55A4);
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
