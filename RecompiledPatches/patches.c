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
RECOMP_FUNC void flag_get_raw_00000890(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801890: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80801894: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80801898: sltiu       $at, $a0, 0x20
    ctx->r1 = ctx->r4 < 0X20 ? 1 : 0;
    // 0x8080189C: beq         $at, $zero, L_808018B8
    if (ctx->r1 == 0) {
        // 0x808018A0: nop
    
            goto L_808018B8;
    }
    // 0x808018A0: nop

    // 0x808018A4: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808018A8: lw          $at, -0x4670($at)
    ctx->r1 = MEM_W(ctx->r1, -0X4670);
    // 0x808018AC: srlv        $at, $at, $a0
    ctx->r1 = S32(U32(ctx->r1) >> (ctx->r4 & 31));
    // 0x808018B0: j           L_80801994
    // 0x808018B4: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
        goto L_80801994;
    // 0x808018B4: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
L_808018B8:
    // 0x808018B8: addiu       $at, $a0, -0x29
    ctx->r1 = ADD32(ctx->r4, -0X29);
    // 0x808018BC: sltiu       $at, $at, 0x57C
    ctx->r1 = ctx->r1 < 0X57C ? 1 : 0;
    // 0x808018C0: beq         $at, $zero, L_808018E4
    if (ctx->r1 == 0) {
        // 0x808018C4: nop
    
            goto L_808018E4;
    }
    // 0x808018C4: nop

    // 0x808018C8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808018CC: lw          $at, -0x3890($at)
    ctx->r1 = MEM_W(ctx->r1, -0X3890);
    // 0x808018D0: addiu       $a1, $a0, -0x28
    ctx->r5 = ADD32(ctx->r4, -0X28);
    // 0x808018D4: jal         0x80000000
    // 0x808018D8: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_0;
    // 0x808018D8: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_0:
    // 0x808018DC: j           L_80801994
    // 0x808018E0: nop

        goto L_80801994;
    // 0x808018E0: nop

L_808018E4:
    // 0x808018E4: addiu       $at, $a0, -0x641
    ctx->r1 = ADD32(ctx->r4, -0X641);
    // 0x808018E8: sltiu       $at, $at, 0xAC
    ctx->r1 = ctx->r1 < 0XAC ? 1 : 0;
    // 0x808018EC: beq         $at, $zero, L_80801914
    if (ctx->r1 == 0) {
        // 0x808018F0: nop
    
            goto L_80801914;
    }
    // 0x808018F0: nop

    // 0x808018F4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808018F8: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x808018FC: lw          $at, 0x4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X4);
    // 0x80801900: addiu       $a1, $a0, -0x640
    ctx->r5 = ADD32(ctx->r4, -0X640);
    // 0x80801904: jal         0x80000000
    // 0x80801908: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_1;
    // 0x80801908: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_1:
    // 0x8080190C: j           L_80801994
    // 0x80801910: nop

        goto L_80801994;
    // 0x80801910: nop

L_80801914:
    // 0x80801914: addiu       $at, $a0, -0x9C5
    ctx->r1 = ADD32(ctx->r4, -0X9C5);
    // 0x80801918: sltiu       $at, $at, 0xFF
    ctx->r1 = ctx->r1 < 0XFF ? 1 : 0;
    // 0x8080191C: beq         $at, $zero, L_80801944
    if (ctx->r1 == 0) {
        // 0x80801920: nop
    
            goto L_80801944;
    }
    // 0x80801920: nop

    // 0x80801924: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801928: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x8080192C: lw          $at, 0x8($at)
    ctx->r1 = MEM_W(ctx->r1, 0X8);
    // 0x80801930: addiu       $a1, $a0, -0x9C4
    ctx->r5 = ADD32(ctx->r4, -0X9C4);
    // 0x80801934: jal         0x80000000
    // 0x80801938: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_2;
    // 0x80801938: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_2:
    // 0x8080193C: j           L_80801994
    // 0x80801940: nop

        goto L_80801994;
    // 0x80801940: nop

L_80801944:
    // 0x80801944: addiu       $at, $a0, -0xBB9
    ctx->r1 = ADD32(ctx->r4, -0XBB9);
    // 0x80801948: sltiu       $at, $at, 0x5D
    ctx->r1 = ctx->r1 < 0X5D ? 1 : 0;
    // 0x8080194C: beq         $at, $zero, L_80801970
    if (ctx->r1 == 0) {
        // 0x80801950: nop
    
            goto L_80801970;
    }
    // 0x80801950: nop

    // 0x80801954: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801958: addiu       $at, $at, -0x3880
    ctx->r1 = ADD32(ctx->r1, -0X3880);
    // 0x8080195C: addiu       $a1, $a0, -0xBB8
    ctx->r5 = ADD32(ctx->r4, -0XBB8);
    // 0x80801960: jal         0x80000000
    // 0x80801964: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_3;
    // 0x80801964: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_3:
    // 0x80801968: j           L_80801994
    // 0x8080196C: nop

        goto L_80801994;
    // 0x8080196C: nop

L_80801970:
    // 0x80801970: addiu       $at, $a0, -0xD49
    ctx->r1 = ADD32(ctx->r4, -0XD49);
    // 0x80801974: sltiu       $at, $at, 0x2C
    ctx->r1 = ctx->r1 < 0X2C ? 1 : 0;
    // 0x80801978: beq         $at, $zero, L_80801994
    if (ctx->r1 == 0) {
        // 0x8080197C: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80801994;
    }
    // 0x8080197C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80801980: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801984: addiu       $at, $at, -0x3874
    ctx->r1 = ADD32(ctx->r1, -0X3874);
    // 0x80801988: addiu       $a1, $a0, -0xD48
    ctx->r5 = ADD32(ctx->r4, -0XD48);
    // 0x8080198C: jal         0x80000000
    // 0x80801990: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_4;
    // 0x80801990: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_4:
L_80801994:
    // 0x80801994: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80801998: jr          $ra
    // 0x8080199C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x8080199C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_808000B4_baeggaim(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801CA0: addiu       $sp, $sp, -0x80
    ctx->r29 = ADD32(ctx->r29, -0X80);
    // 0x80801CA4: sdc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X78, ctx->r29);
    // 0x80801CA8: sdc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X70, ctx->r29);
    // 0x80801CAC: sdc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X68, ctx->r29);
    // 0x80801CB0: sdc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X60, ctx->r29);
    // 0x80801CB4: sdc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X58, ctx->r29);
    // 0x80801CB8: sdc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X50, ctx->r29);
    // 0x80801CBC: sw          $ra, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r31;
    // 0x80801CC0: sw          $s5, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->r21;
    // 0x80801CC4: sw          $s4, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r20;
    // 0x80801CC8: sw          $s3, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r19;
    // 0x80801CCC: sw          $s2, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r18;
    // 0x80801CD0: sw          $s1, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r17;
    // 0x80801CD4: sw          $s0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r16;
    // 0x80801CD8: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80801CDC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80801CE0: lw          $at, 0x68($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X68);
    // 0x80801CE4: lbu         $s5, 0x9($at)
    ctx->r21 = MEM_BU(ctx->r1, 0X9);
    // 0x80801CE8: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x80801CEC: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x80801CF0: addiu       $s2, $a1, 0x4
    ctx->r18 = ADD32(ctx->r5, 0X4);
    // 0x80801CF4: jal         0x80000000
    // 0x80801CF8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    _baeggcursor_entrypoint_3(rdram, ctx);
        goto after_0;
    // 0x80801CF8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_0:
    // 0x80801CFC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801D00: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801D04: bne         $at, $zero, L_80801DCC
    if (ctx->r1 != 0) {
        // 0x80801D08: nop
    
            goto L_80801DCC;
    }
    // 0x80801D08: nop

    // 0x80801D0C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801D10: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80801D14: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80801D18: beq         $at, $zero, L_80801DCC
    if (ctx->r1 == 0) {
        // 0x80801D1C: nop
    
            goto L_80801DCC;
    }
    // 0x80801D1C: nop

    // 0x80801D20: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80801D24: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80801D28: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80801D2C: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801D30: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80801D34: bne         $at, $s0, L_80801DCC
    if (ctx->r1 != ctx->r16) {
        // 0x80801D38: nop
    
            goto L_80801DCC;
    }
    // 0x80801D38: nop

    // 0x80801D3C: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80801D40: jal         0x8F000028
    // 0x80801D44: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_gyro(rdram, ctx);
        goto after_1;
    // 0x80801D44: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_1:
    // 0x80801D48: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801D4C: jal         0x80000000
    // 0x80801D50: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    func_80095738(rdram, ctx);
        goto after_2;
    // 0x80801D50: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    after_2:
    // 0x80801D54: beq         $v0, $zero, L_80801E84
    if (ctx->r2 == 0) {
        // 0x80801D58: or          $s3, $v0, $zero
        ctx->r19 = ctx->r2 | 0;
            goto L_80801E84;
    }
    // 0x80801D58: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
L_80801D5C:
    // 0x80801D5C: jal         0x8F000004
    // 0x80801D60: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801D60: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_3:
    // 0x80801D64: or          $s4, $v0, $zero
    ctx->r20 = ctx->r2 | 0;
    // 0x80801D68: jal         0x80000000
    // 0x80801D6C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_4;
    // 0x80801D6C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80801D70: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80801D74: jal         0x80000000
    // 0x80801D78: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_5;
    // 0x80801D78: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80801D7C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80801D80: addiu       $a0, $sp, 0x28
    ctx->r4 = ADD32(ctx->r29, 0X28);
    // 0x80801D84: jal         0x80801050
    // 0x80801D88: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    tooie_aim_stick(rdram, ctx);
        goto after_6;
    // 0x80801D88: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_6:
    // 0x80801D8C: beq         $v0, $zero, L_80801EA4
    if (ctx->r2 == 0) {
        // 0x80801D90: nop
    
            goto L_80801EA4;
    }
    // 0x80801D90: nop

    // 0x80801D94: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80801D98: lwc1        $f28, 0x28($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80801D9C: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80801DA0: nop

    // 0x80801DA4: bc1f        L_80801DB0
    if (!c1cs) {
        // 0x80801DA8: nop
    
            goto L_80801DB0;
    }
    // 0x80801DA8: nop

    // 0x80801DAC: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_80801DB0:
    // 0x80801DB0: lwc1        $f24, 0x24($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80801DB4: c.eq.s      $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x80801DB8: nop

    // 0x80801DBC: bc1f        L_80801EAC
    if (!c1cs) {
        // 0x80801DC0: nop
    
            goto L_80801EAC;
    }
    // 0x80801DC0: nop

    // 0x80801DC4: j           L_80801EAC
    // 0x80801DC8: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
        goto L_80801EAC;
    // 0x80801DC8: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_80801DCC:
    // 0x80801DCC: jal         0x80000000
    // 0x80801DD0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_7;
    // 0x80801DD0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80801DD4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801DD8: lwc1        $f2, 0x54CC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X54CC);
    // 0x80801DDC: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801DE0: add.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80801DE4: jal         0x80000000
    // 0x80801DE8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x80801DE8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80801DEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801DF0: lwc1        $f2, 0x556C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X556C);
    // 0x80801DF4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801DF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801DFC: lwc1        $f4, 0x5524($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5524);
    // 0x80801E00: add.s       $f22, $f0, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f22.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80801E04: add.s       $f14, $f20, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = ctx->f20.fl + ctx->f4.fl;
    // 0x80801E08: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x80801E0C: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x80801E10: jal         0x80000000
    // 0x80801E14: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_9;
    // 0x80801E14: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_9:
    // 0x80801E18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E1C: lwc1        $f2, 0x5540($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5540);
    // 0x80801E20: add.s       $f14, $f22, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f22.fl + ctx->f2.fl;
    // 0x80801E24: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x80801E28: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x80801E2C: jal         0x80000000
    // 0x80801E30: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_10;
    // 0x80801E30: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_10:
    // 0x80801E34: swc1        $f0, 0x4($s1)
    MEM_W(0X4, ctx->r17) = ctx->f0.u32l;
    // 0x80801E38: mfc1        $a2, $f0
    ctx->r6 = (int32_t)ctx->f0.u32l;
    // 0x80801E3C: lw          $a1, 0x0($s1)
    ctx->r5 = MEM_W(ctx->r17, 0X0);
    // 0x80801E40: jal         0x80000000
    // 0x80801E44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_11;
    // 0x80801E44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
L_80801E48:
    // 0x80801E48: lw          $s0, 0x34($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X34);
    // 0x80801E4C: lw          $s1, 0x38($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X38);
    // 0x80801E50: lw          $s2, 0x3C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X3C);
    // 0x80801E54: lw          $s3, 0x40($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X40);
    // 0x80801E58: lw          $s4, 0x44($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X44);
    // 0x80801E5C: lw          $s5, 0x48($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X48);
    // 0x80801E60: lw          $ra, 0x4C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X4C);
    // 0x80801E64: ldc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X50);
    // 0x80801E68: ldc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X58);
    // 0x80801E6C: ldc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X60);
    // 0x80801E70: ldc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X68);
    // 0x80801E74: ldc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X70);
    // 0x80801E78: ldc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X78);
    // 0x80801E7C: jr          $ra
    // 0x80801E80: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
    return;
    // 0x80801E80: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
L_80801E84:
    // 0x80801E84: jal         0x80000000
    // 0x80801E88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_1(rdram, ctx);
        goto after_12;
    // 0x80801E88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x80801E8C: beq         $v0, $zero, L_80801D5C
    if (ctx->r2 == 0) {
        // 0x80801E90: nop
    
            goto L_80801D5C;
    }
    // 0x80801E90: nop

    // 0x80801E94: mtc1        $zero, $f28
    ctx->f28.u32l = 0;
    // 0x80801E98: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x80801E9C: j           L_80801ED8
    // 0x80801EA0: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
        goto L_80801ED8;
    // 0x80801EA0: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
L_80801EA4:
    // 0x80801EA4: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
    // 0x80801EA8: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_80801EAC:
    // 0x80801EAC: andi        $at, $s4, 0x2
    ctx->r1 = ctx->r20 & 0X2;
    // 0x80801EB0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80801EB4: bne         $at, $zero, L_80801EC0
    if (ctx->r1 != 0) {
        // 0x80801EB8: nop
    
            goto L_80801EC0;
    }
    // 0x80801EB8: nop

    // 0x80801EBC: neg.s       $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = -ctx->f24.fl;
L_80801EC0:
    // 0x80801EC0: andi        $at, $s4, 0x1
    ctx->r1 = ctx->r20 & 0X1;
    // 0x80801EC4: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80801EC8: bne         $at, $zero, L_80801ED4
    if (ctx->r1 != 0) {
        // 0x80801ECC: nop
    
            goto L_80801ED4;
    }
    // 0x80801ECC: nop

    // 0x80801ED0: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80801ED4:
    // 0x80801ED4: sltiu       $s4, $s3, 0x1
    ctx->r20 = ctx->r19 < 0X1 ? 1 : 0;
L_80801ED8:
    // 0x80801ED8: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80801EDC: beq         $s5, $at, L_80801F00
    if (ctx->r21 == ctx->r1) {
        // 0x80801EE0: nop
    
            goto L_80801F00;
    }
    // 0x80801EE0: nop

    // 0x80801EE4: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x80801EE8: beq         $s5, $at, L_80801F00
    if (ctx->r21 == ctx->r1) {
        // 0x80801EEC: nop
    
            goto L_80801F00;
    }
    // 0x80801EEC: nop

    // 0x80801EF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801EF4: sw          $zero, 0x57A0($at)
    MEM_W(0X57A0, ctx->r1) = 0;
    // 0x80801EF8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801EFC: sw          $zero, 0x57A4($at)
    MEM_W(0X57A4, ctx->r1) = 0;
L_80801F00:
    // 0x80801F00: jal         0x80000000
    // 0x80801F04: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_13;
    // 0x80801F04: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_13:
    // 0x80801F08: jal         0x80000000
    // 0x80801F0C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800A8984(rdram, ctx);
        goto after_14;
    // 0x80801F0C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_14:
    // 0x80801F10: beq         $v0, $zero, L_80801F24
    if (ctx->r2 == 0) {
        // 0x80801F14: nop
    
            goto L_80801F24;
    }
    // 0x80801F14: nop

    // 0x80801F18: lwc1        $f0, 0xF4($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0XF4);
    // 0x80801F1C: j           L_80801F28
    // 0x80801F20: nop

        goto L_80801F28;
    // 0x80801F20: nop

L_80801F24:
    // 0x80801F24: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_80801F28:
    // 0x80801F28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F2C: lwc1        $f4, 0x54D4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X54D4);
    // 0x80801F30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F34: lwc1        $f2, 0x550C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X550C);
    // 0x80801F38: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80801F3C: nop

    // 0x80801F40: bc1t        L_80801F50
    if (c1cs) {
        // 0x80801F44: nop
    
            goto L_80801F50;
    }
    // 0x80801F44: nop

    // 0x80801F48: j           L_80801F68
    // 0x80801F4C: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
        goto L_80801F68;
    // 0x80801F4C: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80801F50:
    // 0x80801F50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F54: lwc1        $f4, 0x54CC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X54CC);
    // 0x80801F58: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80801F5C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F60: lwc1        $f6, 0x5590($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x80801F64: mul.s       $f26, $f4, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
L_80801F68:
    // 0x80801F68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F6C: lwc1        $f4, 0x5570($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80801F70: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80801F74: nop

    // 0x80801F78: bc1f        L_80801F84
    if (!c1cs) {
        // 0x80801F7C: nop
    
            goto L_80801F84;
    }
    // 0x80801F7C: nop

    // 0x80801F80: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80801F84:
    // 0x80801F84: jal         0x80000000
    // 0x80801F88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_15;
    // 0x80801F88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80801F8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F90: lwc1        $f2, 0x5534($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5534);
    // 0x80801F94: jal         0x80000000
    // 0x80801F98: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    func_800D8FF8(rdram, ctx);
        goto after_16;
    // 0x80801F98: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    after_16:
    // 0x80801F9C: mul.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f20.fl, ctx->f0.fl);
    // 0x80801FA0: beq         $s4, $zero, L_808020F8
    if (ctx->r20 == 0) {
        // 0x80801FA4: mul.s       $f22, $f0, $f26
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
            goto L_808020F8;
    }
    // 0x80801FA4: mul.s       $f22, $f0, $f26
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
    // 0x80801FA8: lwc1        $f2, 0x1C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80801FAC: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
    // 0x80801FB0: nop

    // 0x80801FB4: c.ueq.s     $f28, $f30
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f28.fl == ctx->f30.fl;
    // 0x80801FB8: nop

    // 0x80801FBC: bc1f        L_80801FFC
    if (!c1cs) {
        // 0x80801FC0: lwc1        $f20, 0x20($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
            goto L_80801FFC;
    }
    // 0x80801FC0: lwc1        $f20, 0x20($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80801FC4: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80801FC8: nop

    // 0x80801FCC: c.ueq.s     $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x80801FD0: nop

    // 0x80801FD4: bc1f        L_80801FFC
    if (!c1cs) {
        // 0x80801FD8: nop
    
            goto L_80801FFC;
    }
    // 0x80801FD8: nop

    // 0x80801FDC: c.ueq.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x80801FE0: nop

    // 0x80801FE4: bc1f        L_80801FFC
    if (!c1cs) {
        // 0x80801FE8: nop
    
            goto L_80801FFC;
    }
    // 0x80801FE8: nop

    // 0x80801FEC: c.eq.s      $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x80801FF0: nop

    // 0x80801FF4: bc1t        L_8080209C
    if (c1cs) {
        // 0x80801FF8: nop
    
            goto L_8080209C;
    }
    // 0x80801FF8: nop

L_80801FFC:
    // 0x80801FFC: swc1        $f2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f2.u32l;
    // 0x80802000: swc1        $f22, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f22.u32l;
    // 0x80802004: jal         0x80000000
    // 0x80802008: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_17;
    // 0x80802008: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
    // 0x8080200C: jal         0x80000000
    // 0x80802010: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_18;
    // 0x80802010: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    after_18:
    // 0x80802014: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802018: jal         0x80000000
    // 0x8080201C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_19;
    // 0x8080201C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_19:
    // 0x80802020: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
    // 0x80802024: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x80802028: jal         0x80000000
    // 0x8080202C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_20;
    // 0x8080202C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_20:
    // 0x80802030: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802034: lwc1        $f0, 0x5534($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5534);
    // 0x80802038: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x8080203C: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80802040: mul.s       $f22, $f0, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80802044: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x80802048: lwc1        $f2, 0x2C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080204C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802050: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80802054: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x80802058: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080205C: jal         0x80000000
    // 0x80802060: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_21;
    // 0x80802060: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_21:
    // 0x80802064: bne         $v0, $zero, L_80802088
    if (ctx->r2 != 0) {
        // 0x80802068: nop
    
            goto L_80802088;
    }
    // 0x80802068: nop

    // 0x8080206C: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x80802070: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802074: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802078: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x8080207C: jal         0x80000000
    // 0x80802080: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_22;
    // 0x80802080: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    after_22:
    // 0x80802084: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80802088:
    // 0x80802088: sw          $zero, 0x30($sp)
    MEM_W(0X30, ctx->r29) = 0;
    // 0x8080208C: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x80802090: jal         0x80000000
    // 0x80802094: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_23;
    // 0x80802094: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    after_23:
    // 0x80802098: lwc1        $f22, 0x18($sp)
    ctx->f22.u32l = MEM_W(ctx->r29, 0X18);
L_8080209C:
    // 0x8080209C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020A0: sw          $zero, 0x57A0($at)
    MEM_W(0X57A0, ctx->r1) = 0;
    // 0x808020A4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808020A8: jal         0x80000000
    // 0x808020AC: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_24;
    // 0x808020AC: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_24:
    // 0x808020B0: beq         $v0, $zero, L_808020EC
    if (ctx->r2 == 0) {
        // 0x808020B4: nop
    
            goto L_808020EC;
    }
    // 0x808020B4: nop

    // 0x808020B8: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808020BC: beq         $s5, $at, L_808020D0
    if (ctx->r21 == ctx->r1) {
        // 0x808020C0: nop
    
            goto L_808020D0;
    }
    // 0x808020C0: nop

    // 0x808020C4: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808020C8: bne         $s5, $at, L_8080213C
    if (ctx->r21 != ctx->r1) {
        // 0x808020CC: nop
    
            goto L_8080213C;
    }
    // 0x808020CC: nop

L_808020D0:
    // 0x808020D0: lwc1        $f0, 0x1C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x808020D4: mul.s       $f0, $f26, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f26.fl, ctx->f0.fl);
    // 0x808020D8: mul.s       $f2, $f24, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x808020DC: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x808020E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020E4: lwc1        $f2, 0x57A4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X57A4);
    // 0x808020E8: add.s       $f30, $f2, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f2.fl + ctx->f0.fl;
L_808020EC:
    // 0x808020EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020F0: j           L_8080213C
    // 0x808020F4: swc1        $f30, 0x57A4($at)
    MEM_W(0X57A4, ctx->r1) = ctx->f30.u32l;
        goto L_8080213C;
    // 0x808020F4: swc1        $f30, 0x57A4($at)
    MEM_W(0X57A4, ctx->r1) = ctx->f30.u32l;
L_808020F8:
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
    // 0x80802108: bne         $s5, $at, L_8080213C
    if (ctx->r21 != ctx->r1) {
        // 0x8080210C: nop
    
            goto L_8080213C;
    }
    // 0x8080210C: nop

L_80802110:
    // 0x80802110: beq         $s3, $zero, L_80802148
    if (ctx->r19 == 0) {
        // 0x80802114: nop
    
            goto L_80802148;
    }
    // 0x80802114: nop

    // 0x80802118: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x8080211C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802120: lwc1        $f2, 0x57A4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X57A4);
    // 0x80802124: add.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802128: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x8080212C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802130: lwc1        $f4, 0x57A0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X57A0);
    // 0x80802134: j           L_808021F8
    // 0x80802138: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
        goto L_808021F8;
    // 0x80802138: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_8080213C:
    // 0x8080213C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802140: j           L_80802220
    // 0x80802144: lwc1        $f0, 0x57A0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X57A0);
        goto L_80802220;
    // 0x80802144: lwc1        $f0, 0x57A0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X57A0);
L_80802148:
    // 0x80802148: jal         0x80000000
    // 0x8080214C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_25;
    // 0x8080214C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_25:
    // 0x80802150: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80802154: nop

    // 0x80802158: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x8080215C: nop

    // 0x80802160: bc1f        L_8080216C
    if (!c1cs) {
        // 0x80802164: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_8080216C;
    }
    // 0x80802164: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802168: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
L_8080216C:
    // 0x8080216C: jal         0x80000000
    // 0x80802170: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_26;
    // 0x80802170: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_26:
    // 0x80802174: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80802178: nop

    // 0x8080217C: bc1f        L_80802188
    if (!c1cs) {
        // 0x80802180: nop
    
            goto L_80802188;
    }
    // 0x80802180: nop

    // 0x80802184: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80802188:
    // 0x80802188: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x8080218C: nop

    // 0x80802190: bc1f        L_8080219C
    if (!c1cs) {
        // 0x80802194: nop
    
            goto L_8080219C;
    }
    // 0x80802194: nop

    // 0x80802198: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_8080219C:
    // 0x8080219C: jal         0x80000000
    // 0x808021A0: nop

    func_800D8FF8(rdram, ctx);
        goto after_27;
    // 0x808021A0: nop

    after_27:
    // 0x808021A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021A8: lwc1        $f2, 0x5598($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808021AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808021B0: lwc1        $f4, 0x5568($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x808021B4: mul.s       $f4, $f20, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f20.fl, ctx->f4.fl);
    // 0x808021B8: mul.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f4.fl, ctx->f0.fl);
    // 0x808021BC: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808021C0: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x808021C4: nop

    // 0x808021C8: bc1f        L_808021D4
    if (!c1cs) {
        // 0x808021CC: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808021D4;
    }
    // 0x808021CC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808021D0: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_808021D4:
    // 0x808021D4: lwc1        $f4, 0x57A4($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X57A4);
    // 0x808021D8: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x808021DC: nop

    // 0x808021E0: bc1t        L_808021EC
    if (c1cs) {
        // 0x808021E4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808021EC;
    }
    // 0x808021E4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808021E8: mov.s       $f22, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    ctx->f22.fl = ctx->f2.fl;
L_808021EC:
    // 0x808021EC: mul.s       $f2, $f4, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f22.fl);
    // 0x808021F0: lwc1        $f0, 0x57A0($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X57A0);
    // 0x808021F4: mul.s       $f0, $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
L_808021F8:
    // 0x808021F8: lwc1        $f4, 0x20($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X20);
    // 0x808021FC: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x80802200: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80802204: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802208: swc1        $f0, 0x57A0($at)
    MEM_W(0X57A0, ctx->r1) = ctx->f0.u32l;
    // 0x8080220C: lwc1        $f4, 0x1C($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80802210: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x80802214: sub.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f2.fl - ctx->f4.fl;
    // 0x80802218: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080221C: swc1        $f2, 0x57A4($at)
    MEM_W(0X57A4, ctx->r1) = ctx->f2.u32l;
L_80802220:
    // 0x80802220: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802224: lwc1        $f2, 0x554C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X554C);
    // 0x80802228: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080222C: nop

    // 0x80802230: bc1t        L_80802250
    if (c1cs) {
        // 0x80802234: nop
    
            goto L_80802250;
    }
    // 0x80802234: nop

    // 0x80802238: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080223C: lwc1        $f2, 0x54CC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X54CC);
    // 0x80802240: c.ole.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80802244: nop

    // 0x80802248: bc1t        L_8080225C
    if (c1cs) {
        // 0x8080224C: nop
    
            goto L_8080225C;
    }
    // 0x8080224C: nop

L_80802250:
    // 0x80802250: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802254: swc1        $f2, 0x57A0($at)
    MEM_W(0X57A0, ctx->r1) = ctx->f2.u32l;
    // 0x80802258: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080225C:
    // 0x8080225C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802260: lwc1        $f4, 0x5554($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5554);
    // 0x80802264: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802268: lwc1        $f2, 0x57A4($v0)
    ctx->f2.u32l = MEM_W(ctx->r2, 0X57A4);
    // 0x8080226C: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x80802270: nop

    // 0x80802274: bc1t        L_80802294
    if (c1cs) {
        // 0x80802278: nop
    
            goto L_80802294;
    }
    // 0x80802278: nop

    // 0x8080227C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802280: lwc1        $f4, 0x556C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X556C);
    // 0x80802284: c.ole.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl <= ctx->f4.fl;
    // 0x80802288: nop

    // 0x8080228C: bc1t        L_8080229C
    if (c1cs) {
        // 0x80802290: nop
    
            goto L_8080229C;
    }
    // 0x80802290: nop

L_80802294:
    // 0x80802294: swc1        $f4, 0x57A4($v0)
    MEM_W(0X57A4, ctx->r2) = ctx->f4.u32l;
    // 0x80802298: mov.s       $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.fl = ctx->f4.fl;
L_8080229C:
    // 0x8080229C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022A0: lwc1        $f4, 0x54CC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X54CC);
    // 0x808022A4: add.s       $f20, $f2, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x808022A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022AC: lwc1        $f2, 0x5544($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5544);
    // 0x808022B0: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808022B4: beq         $s5, $at, L_808022C8
    if (ctx->r21 == ctx->r1) {
        // 0x808022B8: add.s       $f14, $f0, $f2
        CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
            goto L_808022C8;
    }
    // 0x808022B8: add.s       $f14, $f0, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808022BC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808022C0: bne         $s5, $at, L_808022D0
    if (ctx->r21 != ctx->r1) {
        // 0x808022C4: nop
    
            goto L_808022D0;
    }
    // 0x808022C4: nop

L_808022C8:
    // 0x808022C8: j           L_808022FC
    // 0x808022CC: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
        goto L_808022FC;
    // 0x808022CC: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
L_808022D0:
    // 0x808022D0: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x808022D4: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x808022D8: jal         0x80000000
    // 0x808022DC: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_28;
    // 0x808022DC: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_28:
    // 0x808022E0: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x808022E4: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x808022E8: mov.s       $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    ctx->f14.fl = ctx->f20.fl;
    // 0x808022EC: jal         0x80000000
    // 0x808022F0: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_29;
    // 0x808022F0: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_29:
    // 0x808022F4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808022F8: lwc1        $f14, 0x0($s1)
    ctx->f14.u32l = MEM_W(ctx->r17, 0X0);
L_808022FC:
    // 0x808022FC: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80802300: mfc1        $a1, $f14
    ctx->r5 = (int32_t)ctx->f14.u32l;
    // 0x80802304: nop

    // 0x80802308: mfc1        $a2, $f20
    ctx->r6 = (int32_t)ctx->f20.u32l;
    // 0x8080230C: nop

    // 0x80802310: jal         0x80000000
    // 0x80802314: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_30;
    // 0x80802314: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_30:
    // 0x80802318: j           L_80801E48
    // 0x8080231C: nop

        goto L_80801E48;
    // 0x8080231C: nop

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
    // 0x80801094: sb          $v0, 0x57B0($at)
    MEM_B(0X57B0, ctx->r1) = ctx->r2;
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
    // 0x80802320: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x80802324: sdc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X58, ctx->r29);
    // 0x80802328: sdc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X50, ctx->r29);
    // 0x8080232C: sdc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X48, ctx->r29);
    // 0x80802330: sdc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X40, ctx->r29);
    // 0x80802334: sdc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X38, ctx->r29);
    // 0x80802338: sdc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X30, ctx->r29);
    // 0x8080233C: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x80802340: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x80802344: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x80802348: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x8080234C: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x80802350: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80802354: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80802358: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8080235C: lw          $s3, 0x188($a0)
    ctx->r19 = MEM_W(ctx->r4, 0X188);
    // 0x80802360: addiu       $a3, $s3, 0x11C
    ctx->r7 = ADD32(ctx->r19, 0X11C);
    // 0x80802364: addiu       $a1, $zero, 0xA
    ctx->r5 = ADD32(0, 0XA);
    // 0x80802368: jal         0x80000000
    // 0x8080236C: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_0;
    // 0x8080236C: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    after_0:
    // 0x80802370: addiu       $a3, $s3, 0x124
    ctx->r7 = ADD32(ctx->r19, 0X124);
    // 0x80802374: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802378: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    // 0x8080237C: jal         0x80000000
    // 0x80802380: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_1;
    // 0x80802380: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    after_1:
    // 0x80802384: addiu       $s2, $zero, 0x0
    ctx->r18 = ADD32(0, 0X0);
    // 0x80802388: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x8080238C: beq         $s1, $at, L_8080245C
    if (ctx->r17 == ctx->r1) {
        // 0x80802390: mtc1        $zero, $f22
        ctx->f22.u32l = 0;
            goto L_8080245C;
    }
    // 0x80802390: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80802394: lw          $s4, 0x118($s3)
    ctx->r20 = MEM_W(ctx->r19, 0X118);
    // 0x80802398: lwc1        $f30, 0x124($s3)
    ctx->f30.u32l = MEM_W(ctx->r19, 0X124);
    // 0x8080239C: lwc1        $f28, 0x11C($s3)
    ctx->f28.u32l = MEM_W(ctx->r19, 0X11C);
    // 0x808023A0: beq         $s1, $zero, L_808023E0
    if (ctx->r17 == 0) {
        // 0x808023A4: nop
    
            goto L_808023E0;
    }
    // 0x808023A4: nop

    // 0x808023A8: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x808023AC: bne         $s1, $at, L_808026B4
    if (ctx->r17 != ctx->r1) {
        // 0x808023B0: nop
    
            goto L_808026B4;
    }
    // 0x808023B0: nop

    // 0x808023B4: sltiu       $at, $s4, 0x1
    ctx->r1 = ctx->r20 < 0X1 ? 1 : 0;
    // 0x808023B8: bne         $at, $zero, L_808023C4
    if (ctx->r1 != 0) {
        // 0x808023BC: nop
    
            goto L_808023C4;
    }
    // 0x808023BC: nop

    // 0x808023C0: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
L_808023C4:
    // 0x808023C4: jal         0x80000000
    // 0x808023C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_2;
    // 0x808023C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x808023CC: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808023D0: jal         0x80000000
    // 0x808023D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_3;
    // 0x808023D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x808023D8: j           L_808025A0
    // 0x808023DC: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
        goto L_808025A0;
    // 0x808023DC: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_808023E0:
    // 0x808023E0: jal         0x80000000
    // 0x808023E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A3274(rdram, ctx);
        goto after_4;
    // 0x808023E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x808023E8: addiu       $at, $zero, 0x9
    ctx->r1 = ADD32(0, 0X9);
    // 0x808023EC: xor         $at, $v0, $at
    ctx->r1 = ctx->r2 ^ ctx->r1;
    // 0x808023F0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808023F4: lui         $v0, 0x8012
    ctx->r2 = S32(0X8012 << 16);
    // 0x808023F8: lbu         $v0, 0x7760($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X7760);
    // 0x808023FC: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x80802400: and         $s2, $at, $v0
    ctx->r18 = ctx->r1 & ctx->r2;
    // 0x80802404: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802408: bne         $s2, $at, L_80802470
    if (ctx->r18 != ctx->r1) {
        // 0x8080240C: nop
    
            goto L_80802470;
    }
    // 0x8080240C: nop

    // 0x80802410: bne         $s4, $zero, L_80802470
    if (ctx->r20 != 0) {
        // 0x80802414: nop
    
            goto L_80802470;
    }
    // 0x80802414: nop

    // 0x80802418: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x8080241C: jal         0x80801050
    // 0x80802420: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_aim_stick(rdram, ctx);
        goto after_5;
    // 0x80802420: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_5:
    // 0x80802424: jal         0x8F000004
    // 0x80802428: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    tooie_option(rdram, ctx);
        goto after_6;
    // 0x80802428: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    after_6:
    // 0x8080242C: beq         $v0, $zero, L_808024BC
    if (ctx->r2 == 0) {
        // 0x80802430: nop
    
            goto L_808024BC;
    }
    // 0x80802430: nop

    // 0x80802434: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802438: add.s       $f24, $f28, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f24.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x8080243C: jal         0x80000000
    // 0x80802440: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_7;
    // 0x80802440: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80802444: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802448: jal         0x80000000
    // 0x8080244C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_8;
    // 0x8080244C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80802450: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x80802454: j           L_8080251C
    // 0x80802458: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
        goto L_8080251C;
    // 0x80802458: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
L_8080245C:
    // 0x8080245C: mov.s       $f20, $f22
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 22);
    ctx->f20.fl = ctx->f22.fl;
    // 0x80802460: mov.s       $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    ctx->f26.fl = ctx->f22.fl;
    // 0x80802464: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
    // 0x80802468: j           L_808025A0
    // 0x8080246C: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
        goto L_808025A0;
    // 0x8080246C: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_80802470:
    // 0x80802470: beq         $s4, $zero, L_80802498
    if (ctx->r20 == 0) {
        // 0x80802474: nop
    
            goto L_80802498;
    }
    // 0x80802474: nop

    // 0x80802478: jal         0x80000000
    // 0x8080247C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x8080247C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x80802480: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802484: jal         0x80000000
    // 0x80802488: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_10;
    // 0x80802488: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_10:
    // 0x8080248C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x80802490: j           L_808025A0
    // 0x80802494: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_808025A0;
    // 0x80802494: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_80802498:
    // 0x80802498: jal         0x80000000
    // 0x8080249C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_11;
    // 0x8080249C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x808024A0: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808024A4: jal         0x80000000
    // 0x808024A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_12;
    // 0x808024A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x808024AC: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808024B0: mov.s       $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    ctx->f26.fl = ctx->f30.fl;
    // 0x808024B4: j           L_808025A0
    // 0x808024B8: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_808025A0;
    // 0x808024B8: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_808024BC:
    // 0x808024BC: jal         0x8F000004
    // 0x808024C0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x808024C0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_13:
    // 0x808024C4: or          $s2, $v0, $zero
    ctx->r18 = ctx->r2 | 0;
    // 0x808024C8: jal         0x80000000
    // 0x808024CC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_14;
    // 0x808024CC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_14:
    // 0x808024D0: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x808024D4: jal         0x80000000
    // 0x808024D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_15;
    // 0x808024D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x808024DC: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808024E0: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x808024E4: add.s       $f2, $f30, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808024E8: andi        $at, $s2, 0x2
    ctx->r1 = ctx->r18 & 0X2;
    // 0x808024EC: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808024F0: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808024F4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808024F8: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x808024FC: bne         $at, $zero, L_80802508
    if (ctx->r1 != 0) {
        // 0x80802500: sb          $v1, 0x57A8($v0)
        MEM_B(0X57A8, ctx->r2) = ctx->r3;
            goto L_80802508;
    }
    // 0x80802500: sb          $v1, 0x57A8($v0)
    MEM_B(0X57A8, ctx->r2) = ctx->r3;
    // 0x80802504: neg.s       $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = -ctx->f2.fl;
L_80802508:
    // 0x80802508: andi        $at, $s2, 0x1
    ctx->r1 = ctx->r18 & 0X1;
    // 0x8080250C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802510: bne         $at, $zero, L_8080251C
    if (ctx->r1 != 0) {
        // 0x80802514: add.s       $f0, $f28, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_8080251C;
    }
    // 0x80802514: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80802518: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_8080251C:
    // 0x8080251C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802520: lwc1        $f28, 0x5578($at)
    ctx->f28.u32l = MEM_W(ctx->r1, 0X5578);
    // 0x80802524: c.olt.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl < ctx->f28.fl;
    // 0x80802528: nop

    // 0x8080252C: bc1t        L_80802538
    if (c1cs) {
        // 0x80802530: mov.s       $f20, $f28
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
            goto L_80802538;
    }
    // 0x80802530: mov.s       $f20, $f28
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
    // 0x80802534: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_80802538:
    // 0x80802538: c.olt.s     $f2, $f28
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f2.fl < ctx->f28.fl;
    // 0x8080253C: nop

    // 0x80802540: bc1t        L_8080254C
    if (c1cs) {
        // 0x80802544: mov.s       $f26, $f28
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
            goto L_8080254C;
    }
    // 0x80802544: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80802548: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_8080254C:
    // 0x8080254C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802550: lwc1        $f0, 0x5598($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80802554: c.ole.s     $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f26.fl <= ctx->f0.fl;
    // 0x80802558: nop

    // 0x8080255C: bc1f        L_808026EC
    if (!c1cs) {
        // 0x80802560: nop
    
            goto L_808026EC;
    }
    // 0x80802560: nop

    // 0x80802564: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802568: nop

    // 0x8080256C: bc1f        L_808026FC
    if (!c1cs) {
        // 0x80802570: nop
    
            goto L_808026FC;
    }
    // 0x80802570: nop

L_80802574:
    // 0x80802574: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802578: nop

    // 0x8080257C: bc1f        L_8080270C
    if (!c1cs) {
        // 0x80802580: nop
    
            goto L_8080270C;
    }
    // 0x80802580: nop

L_80802584:
    // 0x80802584: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80802588: nop

    // 0x8080258C: bc1t        L_80802598
    if (c1cs) {
        // 0x80802590: nop
    
            goto L_80802598;
    }
    // 0x80802590: nop

L_80802594:
    // 0x80802594: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80802598:
    // 0x80802598: addiu       $s2, $zero, 0x1
    ctx->r18 = ADD32(0, 0X1);
    // 0x8080259C: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_808025A0:
    // 0x808025A0: addiu       $a0, $s3, 0x12C
    ctx->r4 = ADD32(ctx->r19, 0X12C);
    // 0x808025A4: jal         0x80000000
    // 0x808025A8: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_16;
    // 0x808025A8: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    after_16:
    // 0x808025AC: addiu       $a0, $s3, 0x148
    ctx->r4 = ADD32(ctx->r19, 0X148);
    // 0x808025B0: jal         0x80000000
    // 0x808025B4: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_17;
    // 0x808025B4: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    after_17:
    // 0x808025B8: addiu       $a0, $s3, 0x164
    ctx->r4 = ADD32(ctx->r19, 0X164);
    // 0x808025BC: jal         0x80000000
    // 0x808025C0: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_18;
    // 0x808025C0: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    after_18:
    // 0x808025C4: addiu       $a0, $s3, 0x180
    ctx->r4 = ADD32(ctx->r19, 0X180);
    // 0x808025C8: jal         0x80000000
    // 0x808025CC: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_19;
    // 0x808025CC: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    after_19:
    // 0x808025D0: bne         $s1, $zero, L_808026B4
    if (ctx->r17 != 0) {
        // 0x808025D4: nop
    
            goto L_808026B4;
    }
    // 0x808025D4: nop

    // 0x808025D8: beq         $s2, $zero, L_808026B4
    if (ctx->r18 == 0) {
        // 0x808025DC: nop
    
            goto L_808026B4;
    }
    // 0x808025DC: nop

    // 0x808025E0: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x808025E4: jal         0x8F000028
    // 0x808025E8: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_gyro(rdram, ctx);
        goto after_20;
    // 0x808025E8: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_20:
    // 0x808025EC: jal         0x8F000004
    // 0x808025F0: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    tooie_option(rdram, ctx);
        goto after_21;
    // 0x808025F0: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    after_21:
    // 0x808025F4: beq         $v0, $zero, L_80802600
    if (ctx->r2 == 0) {
        // 0x808025F8: nop
    
            goto L_80802600;
    }
    // 0x808025F8: nop

    // 0x808025FC: sw          $zero, 0x10($s3)
    MEM_W(0X10, ctx->r19) = 0;
L_80802600:
    // 0x80802600: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x80802604: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802608: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x8080260C: nop

    // 0x80802610: bc1t        L_80802648
    if (c1cs) {
        // 0x80802614: nop
    
            goto L_80802648;
    }
    // 0x80802614: nop

    // 0x80802618: jal         0x80000000
    // 0x8080261C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C984(rdram, ctx);
        goto after_22;
    // 0x8080261C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_22:
    // 0x80802620: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802624: jal         0x80000000
    // 0x80802628: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    func_800136E4(rdram, ctx);
        goto after_23;
    // 0x80802628: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    after_23:
    // 0x8080262C: mfc1        $s1, $f0
    ctx->r17 = (int32_t)ctx->f0.u32l;
    // 0x80802630: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802634: jal         0x80000000
    // 0x80802638: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C914(rdram, ctx);
        goto after_24;
    // 0x80802638: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_24:
    // 0x8080263C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802640: jal         0x80000000
    // 0x80802644: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C944(rdram, ctx);
        goto after_25;
    // 0x80802644: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_25:
L_80802648:
    // 0x80802648: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x8080264C: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802650: nop

    // 0x80802654: bc1t        L_808026B4
    if (c1cs) {
        // 0x80802658: nop
    
            goto L_808026B4;
    }
    // 0x80802658: nop

    // 0x8080265C: lwc1        $f2, 0x25C($s3)
    ctx->f2.u32l = MEM_W(ctx->r19, 0X25C);
    // 0x80802660: lwc1        $f4, 0x1EC($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1EC);
    // 0x80802664: add.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl + ctx->f2.fl;
    // 0x80802668: lwc1        $f4, 0x20C($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X20C);
    // 0x8080266C: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
    // 0x80802670: lwc1        $f4, 0x1E8($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1E8);
    // 0x80802674: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80802678: nop

    // 0x8080267C: bc1f        L_80802688
    if (!c1cs) {
        // 0x80802680: mov.s       $f8, $f4
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
            goto L_80802688;
    }
    // 0x80802680: mov.s       $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
    // 0x80802684: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80802688:
    // 0x80802688: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080268C: nop

    // 0x80802690: bc1t        L_8080269C
    if (c1cs) {
        // 0x80802694: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_8080269C;
    }
    // 0x80802694: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80802698: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_8080269C:
    // 0x8080269C: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x808026A0: nop

    // 0x808026A4: bc1t        L_808026B0
    if (c1cs) {
        // 0x808026A8: nop
    
            goto L_808026B0;
    }
    // 0x808026A8: nop

    // 0x808026AC: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_808026B0:
    // 0x808026B0: swc1        $f6, 0x20C($s3)
    MEM_W(0X20C, ctx->r19) = ctx->f6.u32l;
L_808026B4:
    // 0x808026B4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x808026B8: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x808026BC: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x808026C0: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x808026C4: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x808026C8: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x808026CC: ldc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X30);
    // 0x808026D0: ldc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X38);
    // 0x808026D4: ldc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X40);
    // 0x808026D8: ldc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X48);
    // 0x808026DC: ldc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X50);
    // 0x808026E0: ldc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X58);
    // 0x808026E4: jr          $ra
    // 0x808026E8: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    return;
    // 0x808026E8: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
L_808026EC:
    // 0x808026EC: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x808026F0: nop

    // 0x808026F4: bc1t        L_80802574
    if (c1cs) {
        // 0x808026F8: mov.s       $f26, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
            goto L_80802574;
    }
    // 0x808026F8: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_808026FC:
    // 0x808026FC: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802700: nop

    // 0x80802704: bc1t        L_80802584
    if (c1cs) {
        // 0x80802708: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_80802584;
    }
    // 0x80802708: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_8080270C:
    // 0x8080270C: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80802710: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80802714: nop

    // 0x80802718: bc1t        L_80802598
    if (c1cs) {
        // 0x8080271C: nop
    
            goto L_80802598;
    }
    // 0x8080271C: nop

    // 0x80802720: j           L_80802594
    // 0x80802724: nop

        goto L_80802594;
    // 0x80802724: nop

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
    // 0x80801014: lbu         $s0, 0x57A8($at)
    ctx->r16 = MEM_BU(ctx->r1, 0X57A8);
    // 0x80801018: sb          $zero, 0x57A8($at)
    MEM_B(0X57A8, ctx->r1) = 0;
    // 0x8080101C: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801020: lw          $at, 0x57AC($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X57AC);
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
    // 0x80801034: sw          $s0, 0x57AC($s1)
    MEM_W(0X57AC, ctx->r17) = ctx->r16;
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
    // 0x808011CC: lbu         $at, 0x57B0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X57B0);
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
    // 0x808011DC: lw          $at, 0x5870($at)
    ctx->r1 = MEM_W(ctx->r1, 0X5870);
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
    // 0x80801208: sb          $zero, 0x57B0($at)
    MEM_B(0X57B0, ctx->r1) = 0;
    // 0x8080120C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801210: sw          $zero, 0x5870($at)
    MEM_W(0X5870, ctx->r1) = 0;
    // 0x80801214: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801218: lw          $at, 0x57B4($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X57B4);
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
    // 0x8080122C: sw          $s0, 0x57B4($s1)
    MEM_W(0X57B4, ctx->r17) = ctx->r16;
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
    // 0x80802728: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x8080272C: sdc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X28, ctx->r29);
    // 0x80802730: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x80802734: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x80802738: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x8080273C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80802740: jal         0x80000000
    // 0x80802744: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x80802744: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    after_0:
    // 0x80802748: lw          $s2, 0x38($s1)
    ctx->r18 = MEM_W(ctx->r17, 0X38);
    // 0x8080274C: lbu         $at, 0x5($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X5);
    // 0x80802750: beq         $at, $zero, L_80802780
    if (ctx->r1 == 0) {
        // 0x80802754: nop
    
            goto L_80802780;
    }
    // 0x80802754: nop

    // 0x80802758: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8080275C: jal         0x80000000
    // 0x80802760: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_1;
    // 0x80802760: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
L_80802764:
    // 0x80802764: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80802768: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x8080276C: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80802770: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x80802774: ldc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X28);
    // 0x80802778: jr          $ra
    // 0x8080277C: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    return;
    // 0x8080277C: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
L_80802780:
    // 0x80802780: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80802784: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80802788: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x8080278C: jal         0x80000000
    // 0x80802790: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    func_800A4D40(rdram, ctx);
        goto after_2;
    // 0x80802790: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    after_2:
    // 0x80802794: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802798: beq         $at, $zero, L_80802764
    if (ctx->r1 == 0) {
        // 0x8080279C: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80802764;
    }
    // 0x8080279C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808027A0: jal         0x80000000
    // 0x808027A4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_8009CC68(rdram, ctx);
        goto after_3;
    // 0x808027A4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_3:
    // 0x808027A8: beq         $v0, $zero, L_808027B8
    if (ctx->r2 == 0) {
        // 0x808027AC: nop
    
            goto L_808027B8;
    }
    // 0x808027AC: nop

    // 0x808027B0: j           L_80802764
    // 0x808027B4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_80802764;
    // 0x808027B4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_808027B8:
    // 0x808027B8: lw          $a0, 0x184($s1)
    ctx->r4 = MEM_W(ctx->r17, 0X184);
    // 0x808027BC: jal         0x80000000
    // 0x808027C0: nop

    func_800F65D0(rdram, ctx);
        goto after_4;
    // 0x808027C0: nop

    after_4:
    // 0x808027C4: beq         $v0, $zero, L_80802804
    if (ctx->r2 == 0) {
        // 0x808027C8: nop
    
            goto L_80802804;
    }
    // 0x808027C8: nop

    // 0x808027CC: lbu         $at, 0x3B($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X3B);
    // 0x808027D0: bne         $at, $zero, L_80802764
    if (ctx->r1 != 0) {
        // 0x808027D4: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80802764;
    }
    // 0x808027D4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808027D8: jal         0x80000000
    // 0x808027DC: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B4C(rdram, ctx);
        goto after_5;
    // 0x808027DC: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_5:
    // 0x808027E0: beq         $v0, $zero, L_8080280C
    if (ctx->r2 == 0) {
        // 0x808027E4: nop
    
            goto L_8080280C;
    }
    // 0x808027E4: nop

    // 0x808027E8: jal         0x808019A0
    // 0x808027EC: nop

    tooie_free_camera_snap(rdram, ctx);
        goto after_6;
    // 0x808027EC: nop

    after_6:
    // 0x808027F0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808027F4: jal         0x80000000
    // 0x808027F8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_7;
    // 0x808027F8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_7:
    // 0x808027FC: j           L_80802764
    // 0x80802800: nop

        goto L_80802764;
    // 0x80802800: nop

L_80802804:
    // 0x80802804: j           L_80802764
    // 0x80802808: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_80802764;
    // 0x80802808: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_8080280C:
    // 0x8080280C: jal         0x8F000004
    // 0x80802810: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_8;
    // 0x80802810: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_8:
    // 0x80802814: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802818: bne         $v0, $at, L_808028D0
    if (ctx->r2 != ctx->r1) {
        // 0x8080281C: nop
    
            goto L_808028D0;
    }
    // 0x8080281C: nop

    // 0x80802820: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x80802824: jal         0x8080111C
    // 0x80802828: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    analog_stick_0000011C(rdram, ctx);
        goto after_9;
    // 0x80802828: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_9:
    // 0x8080282C: beq         $v0, $zero, L_808028D0
    if (ctx->r2 == 0) {
        // 0x80802830: nop
    
            goto L_808028D0;
    }
    // 0x80802830: nop

    // 0x80802834: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802838: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x8080283C: nop

    // 0x80802840: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802844: nop

    // 0x80802848: bc1t        L_808028D0
    if (c1cs) {
        // 0x8080284C: nop
    
            goto L_808028D0;
    }
    // 0x8080284C: nop

    // 0x80802850: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802854: addiu       $at, $at, 0x47A0
    ctx->r1 = ADD32(ctx->r1, 0X47A0);
    // 0x80802858: lw          $v0, 0x6C($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X6C);
    // 0x8080285C: sll         $v0, $v0, 4
    ctx->r2 = S32(ctx->r2 << 4);
    // 0x80802860: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80802864: lhu         $at, 0xC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0XC);
    // 0x80802868: beq         $at, $zero, L_808028D0
    if (ctx->r1 == 0) {
        // 0x8080286C: nop
    
            goto L_808028D0;
    }
    // 0x8080286C: nop

    // 0x80802870: jal         0x8F000004
    // 0x80802874: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80802874: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_10:
    // 0x80802878: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x8080287C: beq         $at, $zero, L_8080288C
    if (ctx->r1 == 0) {
        // 0x80802880: lwc1        $f0, 0x14($sp)
        ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
            goto L_8080288C;
    }
    // 0x80802880: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802884: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x80802888: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
L_8080288C:
    // 0x8080288C: c.ult.s     $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl < ctx->f20.fl;
    // 0x80802890: nop

    // 0x80802894: bc1t        L_808028A0
    if (c1cs) {
        // 0x80802898: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_808028A0;
    }
    // 0x80802898: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x8080289C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
L_808028A0:
    // 0x808028A0: jal         0x80000000
    // 0x808028A4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80114D98(rdram, ctx);
        goto after_11;
    // 0x808028A4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x808028A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808028AC: lwc1        $f0, 0x5510($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5510);
    // 0x808028B0: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808028B4: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808028B8: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x808028BC: nop

    // 0x808028C0: jal         0x80000000
    // 0x808028C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_801111D0(rdram, ctx);
        goto after_12;
    // 0x808028C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x808028C8: j           L_80802764
    // 0x808028CC: nop

        goto L_80802764;
    // 0x808028CC: nop

L_808028D0:
    // 0x808028D0: jal         0x8F000004
    // 0x808028D4: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x808028D4: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_13:
    // 0x808028D8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808028DC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x808028E0: sltu        $at, $zero, $at
    ctx->r1 = 0 < ctx->r1 ? 1 : 0;
    // 0x808028E4: andi        $v0, $v0, 0x1
    ctx->r2 = ctx->r2 & 0X1;
    // 0x808028E8: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x808028EC: or          $s2, $v0, $at
    ctx->r18 = ctx->r2 | ctx->r1;
    // 0x808028F0: jal         0x80000000
    // 0x808028F4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B70(rdram, ctx);
        goto after_14;
    // 0x808028F4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_14:
    // 0x808028F8: beq         $v0, $zero, L_80802914
    if (ctx->r2 == 0) {
        // 0x808028FC: nop
    
            goto L_80802914;
    }
    // 0x808028FC: nop

    // 0x80802900: xori        $a1, $s2, 0x1
    ctx->r5 = ctx->r18 ^ 0X1;
    // 0x80802904: jal         0x80000000
    // 0x80802908: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80110EFC(rdram, ctx);
        goto after_15;
    // 0x80802908: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080290C: j           L_80802764
    // 0x80802910: nop

        goto L_80802764;
    // 0x80802910: nop

L_80802914:
    // 0x80802914: jal         0x80000000
    // 0x80802918: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B94(rdram, ctx);
        goto after_16;
    // 0x80802918: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_16:
    // 0x8080291C: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802920: beq         $at, $zero, L_80802764
    if (ctx->r1 == 0) {
        // 0x80802924: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80802764;
    }
    // 0x80802924: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802928: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080292C: jal         0x80000000
    // 0x80802930: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_80110EFC(rdram, ctx);
        goto after_17;
    // 0x80802930: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_17:
    // 0x80802934: j           L_80802764
    // 0x80802938: nop

        goto L_80802764;
    // 0x80802938: nop

;}
RECOMP_FUNC void tooie_free_camera_snap(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808019A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019A4: lbu         $at, 0x5874($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5874);
    // 0x808019A8: beq         $at, $zero, L_808019BC
    if (ctx->r1 == 0) {
        // 0x808019AC: nop
    
            goto L_808019BC;
    }
    // 0x808019AC: nop

    // 0x808019B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019B4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808019B8: sb          $v0, 0x5884($at)
    MEM_B(0X5884, ctx->r1) = ctx->r2;
L_808019BC:
    // 0x808019BC: jr          $ra
    // 0x808019C0: nop

    return;
    // 0x808019C0: nop

;}
RECOMP_FUNC void func_808002A4_bafpctrl(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080293C: addiu       $sp, $sp, -0x70
    ctx->r29 = ADD32(ctx->r29, -0X70);
    // 0x80802940: sdc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X68, ctx->r29);
    // 0x80802944: sdc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X60, ctx->r29);
    // 0x80802948: sdc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X58, ctx->r29);
    // 0x8080294C: sdc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X50, ctx->r29);
    // 0x80802950: sdc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X48, ctx->r29);
    // 0x80802954: sdc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X40, ctx->r29);
    // 0x80802958: sw          $ra, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r31;
    // 0x8080295C: sw          $s2, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r18;
    // 0x80802960: sw          $s1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r17;
    // 0x80802964: sw          $s0, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r16;
    // 0x80802968: jal         0x80000000
    // 0x8080296C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x8080296C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80802970: jal         0x80000000
    // 0x80802974: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_10(rdram, ctx);
        goto after_1;
    // 0x80802974: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x80802978: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8080297C: bne         $v0, $at, L_80802BA4
    if (ctx->r2 != ctx->r1) {
        // 0x80802980: nop
    
            goto L_80802BA4;
    }
    // 0x80802980: nop

    // 0x80802984: jal         0x80000000
    // 0x80802988: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_2;
    // 0x80802988: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x8080298C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802990: jal         0x80000000
    // 0x80802994: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_3;
    // 0x80802994: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_3:
    // 0x80802998: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080299C: jal         0x80000000
    // 0x808029A0: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    func_80095738(rdram, ctx);
        goto after_4;
    // 0x808029A0: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    after_4:
    // 0x808029A4: bne         $v0, $zero, L_80802B70
    if (ctx->r2 != 0) {
        // 0x808029A8: nop
    
            goto L_80802B70;
    }
    // 0x808029A8: nop

    // 0x808029AC: jal         0x80000000
    // 0x808029B0: nop

    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x808029B0: nop

    after_5:
    // 0x808029B4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808029B8: jal         0x80000000
    // 0x808029BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    bafpctrl_entrypoint_3(rdram, ctx);
        goto after_6;
    // 0x808029BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x808029C0: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808029C4: jal         0x8F000004
    // 0x808029C8: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_7;
    // 0x808029C8: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_7:
    // 0x808029CC: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x808029D0: jal         0x80000000
    // 0x808029D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x808029D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x808029D8: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x808029DC: jal         0x80000000
    // 0x808029E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x808029E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x808029E4: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x808029E8: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x808029EC: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x808029F0: jal         0x8F000004
    // 0x808029F4: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x808029F4: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_10:
    // 0x808029F8: beq         $v0, $zero, L_80802A60
    if (ctx->r2 == 0) {
        // 0x808029FC: nop
    
            goto L_80802A60;
    }
    // 0x808029FC: nop

    // 0x80802A00: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802A04: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802A08: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x80802A0C: bne         $at, $zero, L_80802A54
    if (ctx->r1 != 0) {
        // 0x80802A10: nop
    
            goto L_80802A54;
    }
    // 0x80802A10: nop

    // 0x80802A14: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80802A18: jal         0x8F000020
    // 0x80802A1C: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_right_stick(rdram, ctx);
        goto after_11;
    // 0x80802A1C: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_11:
    // 0x80802A20: lwc1        $f28, 0x20($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80802A24: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802A28: nop

    // 0x80802A2C: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80802A30: nop

    // 0x80802A34: bc1t        L_80802A6C
    if (c1cs) {
        // 0x80802A38: lwc1        $f30, 0x1C($sp)
        ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
            goto L_80802A6C;
    }
    // 0x80802A38: lwc1        $f30, 0x1C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
L_80802A3C:
    // 0x80802A3C: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802A40: nop

    // 0x80802A44: bc1f        L_80802A84
    if (!c1cs) {
        // 0x80802A48: nop
    
            goto L_80802A84;
    }
    // 0x80802A48: nop

    // 0x80802A4C: j           L_80802A84
    // 0x80802A50: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
        goto L_80802A84;
    // 0x80802A50: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
L_80802A54:
    // 0x80802A54: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802A58: j           L_80802A84
    // 0x80802A5C: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802A84;
    // 0x80802A5C: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802A60:
    // 0x80802A60: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802A64: j           L_80802A84
    // 0x80802A68: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802A84;
    // 0x80802A68: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802A6C:
    // 0x80802A6C: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802A70: nop

    // 0x80802A74: bc1f        L_80802A3C
    if (!c1cs) {
        // 0x80802A78: mov.s       $f28, $f26
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
            goto L_80802A3C;
    }
    // 0x80802A78: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80802A7C: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802A80: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802A84:
    // 0x80802A84: lui         $s2, 0x8080
    ctx->r18 = S32(0X8080 << 16);
    // 0x80802A88: jal         0x8F000004
    // 0x80802A8C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_12;
    // 0x80802A8C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_12:
    // 0x80802A90: beq         $v0, $zero, L_80802AA4
    if (ctx->r2 == 0) {
        // 0x80802A94: nop
    
            goto L_80802AA4;
    }
    // 0x80802A94: nop

    // 0x80802A98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802A9C: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802AA0: sb          $v0, 0x57B0($at)
    MEM_B(0X57B0, ctx->r1) = ctx->r2;
L_80802AA4:
    // 0x80802AA4: lwc1        $f0, 0x5534($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X5534);
    // 0x80802AA8: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80802AAC: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802AB0: beq         $at, $zero, L_80802ABC
    if (ctx->r1 == 0) {
        // 0x80802AB4: nop
    
            goto L_80802ABC;
    }
    // 0x80802AB4: nop

    // 0x80802AB8: neg.s       $f30, $f30
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f30.fl); 
    ctx->f30.fl = -ctx->f30.fl;
L_80802ABC:
    // 0x80802ABC: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80802AC0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802AC4: beq         $at, $zero, L_80802AD0
    if (ctx->r1 == 0) {
        // 0x80802AC8: mul.s       $f0, $f22, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
            goto L_80802AD0;
    }
    // 0x80802AC8: mul.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
    // 0x80802ACC: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80802AD0:
    // 0x80802AD0: mul.s       $f2, $f0, $f30
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f30.fl);
    // 0x80802AD4: mul.s       $f2, $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f20.fl);
    // 0x80802AD8: lwc1        $f4, 0x24($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802ADC: add.s       $f12, $f2, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x80802AE0: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802AE4: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802AE8: mul.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f28.fl);
    // 0x80802AEC: mul.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
    // 0x80802AF0: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802AF4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802AF8: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
    // 0x80802AFC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802B00: bne         $at, $zero, L_80802B64
    if (ctx->r1 != 0) {
        // 0x80802B04: nop
    
            goto L_80802B64;
    }
    // 0x80802B04: nop

    // 0x80802B08: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802B0C: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802B10: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80802B14: beq         $at, $zero, L_80802B64
    if (ctx->r1 == 0) {
        // 0x80802B18: nop
    
            goto L_80802B64;
    }
    // 0x80802B18: nop

    // 0x80802B1C: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80802B20: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80802B24: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80802B28: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80802B2C: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80802B30: bne         $at, $s0, L_80802B64
    if (ctx->r1 != ctx->r16) {
        // 0x80802B34: nop
    
            goto L_80802B64;
    }
    // 0x80802B34: nop

    // 0x80802B38: addiu       $a0, $sp, 0x18
    ctx->r4 = ADD32(ctx->r29, 0X18);
    // 0x80802B3C: jal         0x8F000028
    // 0x80802B40: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    tooie_gyro(rdram, ctx);
        goto after_13;
    // 0x80802B40: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    after_13:
    // 0x80802B44: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802B48: lwc1        $f2, 0x24($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802B4C: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80802B50: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802B54: lwc1        $f0, 0x18($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X18);
    // 0x80802B58: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802B5C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802B60: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80802B64:
    // 0x80802B64: jal         0x80000000
    // 0x80802B68: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_14;
    // 0x80802B68: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    after_14:
    // 0x80802B6C: swc1        $f0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f0.u32l;
L_80802B70:
    // 0x80802B70: jal         0x80000000
    // 0x80802B74: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_15;
    // 0x80802B74: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80802B78: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802B7C: jal         0x80000000
    // 0x80802B80: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_16;
    // 0x80802B80: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_16:
    // 0x80802B84: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802B88: lwc1        $f0, 0x5574($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5574);
    // 0x80802B8C: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802B90: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80802B94: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x80802B98: nop

    // 0x80802B9C: jal         0x80000000
    // 0x80802BA0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C914(rdram, ctx);
        goto after_17;
    // 0x80802BA0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
L_80802BA4:
    // 0x80802BA4: lw          $s0, 0x30($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X30);
    // 0x80802BA8: lw          $s1, 0x34($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X34);
    // 0x80802BAC: lw          $s2, 0x38($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X38);
    // 0x80802BB0: lw          $ra, 0x3C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X3C);
    // 0x80802BB4: ldc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X40);
    // 0x80802BB8: ldc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X48);
    // 0x80802BBC: ldc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X50);
    // 0x80802BC0: ldc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X58);
    // 0x80802BC4: ldc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X60);
    // 0x80802BC8: ldc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X68);
    // 0x80802BCC: jr          $ra
    // 0x80802BD0: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
    return;
    // 0x80802BD0: addiu       $sp, $sp, 0x70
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
    // 0x808012C4: sb          $a2, 0x584C($a1)
    MEM_B(0X584C, ctx->r5) = ctx->r6;
    // 0x808012C8: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808012CC: sh          $at, 0x5828($a1)
    MEM_H(0X5828, ctx->r5) = ctx->r1;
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
    // 0x808012F8: sb          $a1, 0x5850($a0)
    MEM_B(0X5850, ctx->r4) = ctx->r5;
    // 0x808012FC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801300: sh          $v1, 0x582C($a0)
    MEM_H(0X582C, ctx->r4) = ctx->r3;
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
    // 0x80801328: sb          $a2, 0x5854($a1)
    MEM_B(0X5854, ctx->r5) = ctx->r6;
    // 0x8080132C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801330: sh          $at, 0x5830($a1)
    MEM_H(0X5830, ctx->r5) = ctx->r1;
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
    // 0x8080135C: sb          $a1, 0x5858($a0)
    MEM_B(0X5858, ctx->r4) = ctx->r5;
    // 0x80801360: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801364: sh          $v1, 0x5834($a0)
    MEM_H(0X5834, ctx->r4) = ctx->r3;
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
    // 0x8080138C: sb          $a2, 0x585C($a1)
    MEM_B(0X585C, ctx->r5) = ctx->r6;
    // 0x80801390: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801394: sh          $at, 0x5838($a1)
    MEM_H(0X5838, ctx->r5) = ctx->r1;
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
    // 0x808013C0: sb          $a1, 0x5860($a0)
    MEM_B(0X5860, ctx->r4) = ctx->r5;
    // 0x808013C4: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808013C8: sh          $v1, 0x583C($a0)
    MEM_H(0X583C, ctx->r4) = ctx->r3;
    // 0x808013CC: j           L_8080153C
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_8080153C;
    // 0x808013D0: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808013D4:
    // 0x808013D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808013D8: lbu         $at, 0x584C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X584C);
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
    // 0x80801400: lhu         $at, 0x5828($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5828);
    // 0x80801404: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801408:
    // 0x80801408: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080140C: sb          $zero, 0x584C($at)
    MEM_B(0X584C, ctx->r1) = 0;
L_80801410:
    // 0x80801410: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801414: lbu         $at, 0x5850($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5850);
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
    // 0x8080143C: lhu         $at, 0x582C($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X582C);
    // 0x80801440: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801444:
    // 0x80801444: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801448: sb          $zero, 0x5850($at)
    MEM_B(0X5850, ctx->r1) = 0;
L_8080144C:
    // 0x8080144C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801450: lbu         $at, 0x5854($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5854);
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
    // 0x80801478: lhu         $at, 0x5830($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5830);
    // 0x8080147C: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801480:
    // 0x80801480: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801484: sb          $zero, 0x5854($at)
    MEM_B(0X5854, ctx->r1) = 0;
L_80801488:
    // 0x80801488: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080148C: lbu         $at, 0x5858($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5858);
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
    // 0x808014B4: lhu         $at, 0x5834($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5834);
    // 0x808014B8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014BC:
    // 0x808014BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C0: sb          $zero, 0x5858($at)
    MEM_B(0X5858, ctx->r1) = 0;
L_808014C4:
    // 0x808014C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014C8: lbu         $at, 0x585C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X585C);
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
    // 0x808014F0: lhu         $at, 0x5838($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5838);
    // 0x808014F4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808014F8:
    // 0x808014F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014FC: sb          $zero, 0x585C($at)
    MEM_B(0X585C, ctx->r1) = 0;
L_80801500:
    // 0x80801500: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801504: lbu         $at, 0x5860($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5860);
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
    // 0x8080152C: lhu         $at, 0x583C($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X583C);
    // 0x80801530: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801534:
    // 0x80801534: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801538: sb          $zero, 0x5860($at)
    MEM_B(0X5860, ctx->r1) = 0;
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
    // 0x80801570: sb          $a2, 0x5864($a1)
    MEM_B(0X5864, ctx->r5) = ctx->r6;
    // 0x80801574: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801578: sh          $at, 0x5840($a1)
    MEM_H(0X5840, ctx->r5) = ctx->r1;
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
    // 0x808015A4: sb          $a1, 0x5868($a0)
    MEM_B(0X5868, ctx->r4) = ctx->r5;
    // 0x808015A8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808015AC: sh          $v1, 0x5844($a0)
    MEM_H(0X5844, ctx->r4) = ctx->r3;
    // 0x808015B0: j           L_80801630
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_80801630;
    // 0x808015B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808015B8:
    // 0x808015B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015BC: lbu         $at, 0x5864($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5864);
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
    // 0x808015E4: lhu         $at, 0x5840($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5840);
    // 0x808015E8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808015EC:
    // 0x808015EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F0: sb          $zero, 0x5864($at)
    MEM_B(0X5864, ctx->r1) = 0;
L_808015F4:
    // 0x808015F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015F8: lbu         $at, 0x5868($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5868);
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
    // 0x80801620: lhu         $at, 0x5844($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5844);
    // 0x80801624: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801628:
    // 0x80801628: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080162C: sb          $zero, 0x5868($at)
    MEM_B(0X5868, ctx->r1) = 0;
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
    // 0x80801664: sb          $a1, 0x586C($a0)
    MEM_B(0X586C, ctx->r4) = ctx->r5;
    // 0x80801668: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080166C: sh          $at, 0x5848($a0)
    MEM_H(0X5848, ctx->r4) = ctx->r1;
    // 0x80801670: j           L_808016B4
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
        goto L_808016B4;
    // 0x80801674: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
L_80801678:
    // 0x80801678: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080167C: lbu         $at, 0x586C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X586C);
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
    // 0x808016A4: lhu         $at, 0x5848($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5848);
    // 0x808016A8: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808016AC:
    // 0x808016AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016B0: sb          $zero, 0x586C($at)
    MEM_B(0X586C, ctx->r1) = 0;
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
    // 0x808016CC: beq         $v1, $at, L_80801864
    if (ctx->r3 == ctx->r1) {
        // 0x808016D0: nop
    
            goto L_80801864;
    }
    // 0x808016D0: nop

    // 0x808016D4: beq         $v1, $zero, L_80801864
    if (ctx->r3 == 0) {
        // 0x808016D8: nop
    
            goto L_80801864;
    }
    // 0x808016D8: nop

    // 0x808016DC: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x808016E0: beq         $v1, $at, L_80801864
    if (ctx->r3 == ctx->r1) {
        // 0x808016E4: nop
    
            goto L_80801864;
    }
    // 0x808016E4: nop

    // 0x808016E8: bltz        $v0, L_80801864
    if (SIGNED(ctx->r2) < 0) {
        // 0x808016EC: nop
    
            goto L_80801864;
    }
    // 0x808016EC: nop

    // 0x808016F0: slti        $at, $v0, 0x8
    ctx->r1 = SIGNED(ctx->r2) < 0X8 ? 1 : 0;
    // 0x808016F4: beq         $at, $zero, L_80801864
    if (ctx->r1 == 0) {
        // 0x808016F8: nop
    
            goto L_80801864;
    }
    // 0x808016F8: nop

    // 0x808016FC: lui         $v0, 0x8012
    ctx->r2 = S32(0X8012 << 16);
    // 0x80801700: ori         $at, $v0, 0xB3F2
    ctx->r1 = ctx->r2 | 0XB3F2;
    // 0x80801704: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801708: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x8080170C: beq         $at, $v1, L_80801864
    if (ctx->r1 == ctx->r3) {
        // 0x80801710: nop
    
            goto L_80801864;
    }
    // 0x80801710: nop

    // 0x80801714: ori         $at, $v0, 0xB3F1
    ctx->r1 = ctx->r2 | 0XB3F1;
    // 0x80801718: lb          $at, 0x0($at)
    ctx->r1 = MEM_B(ctx->r1, 0X0);
    // 0x8080171C: sll         $s1, $at, 1
    ctx->r17 = S32(ctx->r1 << 1);
    // 0x80801720: addu        $v0, $s1, $at
    ctx->r2 = ADD32(ctx->r17, ctx->r1);
    // 0x80801724: sll         $at, $at, 3
    ctx->r1 = S32(ctx->r1 << 3);
    // 0x80801728: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x8080172C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801730: addiu       $v0, $v0, 0x57C0
    ctx->r2 = ADD32(ctx->r2, 0X57C0);
    // 0x80801734: addu        $s2, $v0, $at
    ctx->r18 = ADD32(ctx->r2, ctx->r1);
    // 0x80801738: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080173C: addiu       $s3, $at, 0x55B0
    ctx->r19 = ADD32(ctx->r1, 0X55B0);
    // 0x80801740: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x80801744: j           L_8080175C
    // 0x80801748: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
        goto L_8080175C;
    // 0x80801748: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
L_8080174C:
    // 0x8080174C: sb          $s7, 0x0($s6)
    MEM_B(0X0, ctx->r22) = ctx->r23;
L_80801750:
    // 0x80801750: addiu       $s4, $s4, 0x1
    ctx->r20 = ADD32(ctx->r20, 0X1);
    // 0x80801754: beq         $s4, $s5, L_808017C0
    if (ctx->r20 == ctx->r21) {
        // 0x80801758: addiu       $s3, $s3, 0x2
        ctx->r19 = ADD32(ctx->r19, 0X2);
            goto L_808017C0;
    }
    // 0x80801758: addiu       $s3, $s3, 0x2
    ctx->r19 = ADD32(ctx->r19, 0X2);
L_8080175C:
    // 0x8080175C: addu        $s6, $s2, $s4
    ctx->r22 = ADD32(ctx->r18, ctx->r20);
    // 0x80801760: lh          $s0, 0x0($s3)
    ctx->r16 = MEM_H(ctx->r19, 0X0);
    // 0x80801764: jal         0x8F000004
    // 0x80801768: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801768: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    after_3:
    // 0x8080176C: beq         $v0, $zero, L_8080179C
    if (ctx->r2 == 0) {
        // 0x80801770: nop
    
            goto L_8080179C;
    }
    // 0x80801770: nop

    // 0x80801774: jal         0x80801890
    // 0x80801778: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    flag_get_raw_00000890(rdram, ctx);
        goto after_4;
    // 0x80801778: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x8080177C: bne         $v0, $zero, L_80801750
    if (ctx->r2 != 0) {
        // 0x80801780: nop
    
            goto L_80801750;
    }
    // 0x80801780: nop

    // 0x80801784: addiu       $s7, $zero, 0x1
    ctx->r23 = ADD32(0, 0X1);
    // 0x80801788: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080178C: jal         0x80000000
    // 0x80801790: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_800DA3B8(rdram, ctx);
        goto after_5;
    // 0x80801790: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_5:
    // 0x80801794: j           L_8080174C
    // 0x80801798: nop

        goto L_8080174C;
    // 0x80801798: nop

L_8080179C:
    // 0x8080179C: lbu         $at, 0x0($s6)
    ctx->r1 = MEM_BU(ctx->r22, 0X0);
    // 0x808017A0: beq         $at, $zero, L_80801750
    if (ctx->r1 == 0) {
        // 0x808017A4: nop
    
            goto L_80801750;
    }
    // 0x808017A4: nop

    // 0x808017A8: addiu       $s7, $zero, 0x0
    ctx->r23 = ADD32(0, 0X0);
    // 0x808017AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808017B0: jal         0x80000000
    // 0x808017B4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    func_800DA3B8(rdram, ctx);
        goto after_6;
    // 0x808017B4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    after_6:
    // 0x808017B8: j           L_8080174C
    // 0x808017BC: nop

        goto L_8080174C;
    // 0x808017BC: nop

L_808017C0:
    // 0x808017C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808017C4: addiu       $at, $at, 0x5818
    ctx->r1 = ADD32(ctx->r1, 0X5818);
    // 0x808017C8: addu        $s2, $at, $s1
    ctx->r18 = ADD32(ctx->r1, ctx->r17);
    // 0x808017CC: jal         0x8F000004
    // 0x808017D0: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_7;
    // 0x808017D0: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_7:
    // 0x808017D4: beq         $v0, $zero, L_808017F4
    if (ctx->r2 == 0) {
        // 0x808017D8: nop
    
            goto L_808017F4;
    }
    // 0x808017D8: nop

    // 0x808017DC: jal         0x80801890
    // 0x808017E0: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    flag_get_raw_00000890(rdram, ctx);
        goto after_8;
    // 0x808017E0: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    after_8:
    // 0x808017E4: bne         $v0, $zero, L_80801810
    if (ctx->r2 != 0) {
        // 0x808017E8: nop
    
            goto L_80801810;
    }
    // 0x808017E8: nop

    // 0x808017EC: j           L_80801800
    // 0x808017F0: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801800;
    // 0x808017F0: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_808017F4:
    // 0x808017F4: lbu         $at, 0x0($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X0);
    // 0x808017F8: beq         $at, $zero, L_80801810
    if (ctx->r1 == 0) {
        // 0x808017FC: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801810;
    }
    // 0x808017FC: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801800:
    // 0x80801800: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    // 0x80801804: jal         0x80000000
    // 0x80801808: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_9;
    // 0x80801808: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_9:
    // 0x8080180C: sb          $s0, 0x0($s2)
    MEM_B(0X0, ctx->r18) = ctx->r16;
L_80801810:
    // 0x80801810: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801814: addiu       $at, $at, 0x5818
    ctx->r1 = ADD32(ctx->r1, 0X5818);
    // 0x80801818: addu        $at, $at, $s1
    ctx->r1 = ADD32(ctx->r1, ctx->r17);
    // 0x8080181C: addiu       $s1, $at, 0x1
    ctx->r17 = ADD32(ctx->r1, 0X1);
    // 0x80801820: jal         0x8F000004
    // 0x80801824: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80801824: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_10:
    // 0x80801828: beq         $v0, $zero, L_80801848
    if (ctx->r2 == 0) {
        // 0x8080182C: nop
    
            goto L_80801848;
    }
    // 0x8080182C: nop

    // 0x80801830: jal         0x80801890
    // 0x80801834: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    flag_get_raw_00000890(rdram, ctx);
        goto after_11;
    // 0x80801834: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    after_11:
    // 0x80801838: bne         $v0, $zero, L_80801864
    if (ctx->r2 != 0) {
        // 0x8080183C: nop
    
            goto L_80801864;
    }
    // 0x8080183C: nop

    // 0x80801840: j           L_80801854
    // 0x80801844: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801854;
    // 0x80801844: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_80801848:
    // 0x80801848: lbu         $at, 0x0($s1)
    ctx->r1 = MEM_BU(ctx->r17, 0X0);
    // 0x8080184C: beq         $at, $zero, L_80801864
    if (ctx->r1 == 0) {
        // 0x80801850: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801864;
    }
    // 0x80801850: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801854:
    // 0x80801854: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    // 0x80801858: jal         0x80000000
    // 0x8080185C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_12;
    // 0x8080185C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_12:
    // 0x80801860: sb          $s0, 0x0($s1)
    MEM_B(0X0, ctx->r17) = ctx->r16;
L_80801864:
    // 0x80801864: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80801868: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x8080186C: lw          $s2, 0x1C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X1C);
    // 0x80801870: lw          $s3, 0x20($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X20);
    // 0x80801874: lw          $s4, 0x24($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X24);
    // 0x80801878: lw          $s5, 0x28($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X28);
    // 0x8080187C: lw          $s6, 0x2C($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X2C);
    // 0x80801880: lw          $s7, 0x30($sp)
    ctx->r23 = MEM_W(ctx->r29, 0X30);
    // 0x80801884: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x80801888: jr          $ra
    // 0x8080188C: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    return;
    // 0x8080188C: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_800DA298(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802BD4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80802BD8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80802BDC: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80802BE0: addiu       $at, $a0, -0xED
    ctx->r1 = ADD32(ctx->r4, -0XED);
    // 0x80802BE4: sltiu       $at, $at, 0x3C
    ctx->r1 = ctx->r1 < 0X3C ? 1 : 0;
    // 0x80802BE8: beq         $at, $zero, L_80802C0C
    if (ctx->r1 == 0) {
        // 0x80802BEC: nop
    
            goto L_80802C0C;
    }
    // 0x80802BEC: nop

    // 0x80802BF0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802BF4: jal         0x8F000004
    // 0x80802BF8: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80802BF8: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    after_0:
    // 0x80802BFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802C00: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802C04: bne         $at, $zero, L_80802C14
    if (ctx->r1 != 0) {
        // 0x80802C08: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_80802C14;
    }
    // 0x80802C08: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80802C0C:
    // 0x80802C0C: jal         0x80801890
    // 0x80802C10: nop

    flag_get_raw_00000890(rdram, ctx);
        goto after_1;
    // 0x80802C10: nop

    after_1:
L_80802C14:
    // 0x80802C14: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80802C18: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80802C1C: jr          $ra
    // 0x80802C20: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80802C20: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8010FC38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802C24: addiu       $sp, $sp, -0xC8
    ctx->r29 = ADD32(ctx->r29, -0XC8);
    // 0x80802C28: sdc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0XC0, ctx->r29);
    // 0x80802C2C: sdc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0XB8, ctx->r29);
    // 0x80802C30: sdc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0XB0, ctx->r29);
    // 0x80802C34: sdc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0XA8, ctx->r29);
    // 0x80802C38: sdc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0XA0, ctx->r29);
    // 0x80802C3C: sdc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X98, ctx->r29);
    // 0x80802C40: sw          $ra, 0x94($sp)
    MEM_W(0X94, ctx->r29) = ctx->r31;
    // 0x80802C44: sw          $s6, 0x90($sp)
    MEM_W(0X90, ctx->r29) = ctx->r22;
    // 0x80802C48: sw          $s5, 0x8C($sp)
    MEM_W(0X8C, ctx->r29) = ctx->r21;
    // 0x80802C4C: sw          $s4, 0x88($sp)
    MEM_W(0X88, ctx->r29) = ctx->r20;
    // 0x80802C50: sw          $s3, 0x84($sp)
    MEM_W(0X84, ctx->r29) = ctx->r19;
    // 0x80802C54: sw          $s2, 0x80($sp)
    MEM_W(0X80, ctx->r29) = ctx->r18;
    // 0x80802C58: sw          $s1, 0x7C($sp)
    MEM_W(0X7C, ctx->r29) = ctx->r17;
    // 0x80802C5C: sw          $s0, 0x78($sp)
    MEM_W(0X78, ctx->r29) = ctx->r16;
    // 0x80802C60: lhu         $v0, 0x16($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X16);
    // 0x80802C64: lbu         $at, 0x18($a0)
    ctx->r1 = MEM_BU(ctx->r4, 0X18);
    // 0x80802C68: bne         $at, $zero, L_80802C7C
    if (ctx->r1 != 0) {
        // 0x80802C6C: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80802C7C;
    }
    // 0x80802C6C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802C70: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80802C74: beq         $at, $zero, L_80802CD4
    if (ctx->r1 == 0) {
        // 0x80802C78: nop
    
            goto L_80802CD4;
    }
    // 0x80802C78: nop

L_80802C7C:
    // 0x80802C7C: addiu       $at, $zero, 0x8
    ctx->r1 = ADD32(0, 0X8);
    // 0x80802C80: beq         $v0, $at, L_80802CC8
    if (ctx->r2 == ctx->r1) {
        // 0x80802C84: nop
    
            goto L_80802CC8;
    }
    // 0x80802C84: nop

    // 0x80802C88: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80802C8C: beq         $v0, $at, L_80802CB4
    if (ctx->r2 == ctx->r1) {
        // 0x80802C90: nop
    
            goto L_80802CB4;
    }
    // 0x80802C90: nop

    // 0x80802C94: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802C98: bne         $v0, $at, L_80802CD4
    if (ctx->r2 != ctx->r1) {
        // 0x80802C9C: nop
    
            goto L_80802CD4;
    }
    // 0x80802C9C: nop

    // 0x80802CA0: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80802CA4: jal         0x80000000
    // 0x80802CA8: nop

    func_80110588(rdram, ctx);
        goto after_0;
    // 0x80802CA8: nop

    after_0:
    // 0x80802CAC: j           L_80802CD4
    // 0x80802CB0: nop

        goto L_80802CD4;
    // 0x80802CB0: nop

L_80802CB4:
    // 0x80802CB4: lw          $a0, 0x8($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X8);
    // 0x80802CB8: jal         0x80000000
    // 0x80802CBC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncfixposrot_entrypoint_6(rdram, ctx);
        goto after_1;
    // 0x80802CBC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
    // 0x80802CC0: j           L_80802CD4
    // 0x80802CC4: nop

        goto L_80802CD4;
    // 0x80802CC4: nop

L_80802CC8:
    // 0x80802CC8: lh          $a0, 0x14($s0)
    ctx->r4 = MEM_H(ctx->r16, 0X14);
    // 0x80802CCC: jal         0x80000000
    // 0x80802CD0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncpod_entrypoint_14(rdram, ctx);
        goto after_2;
    // 0x80802CD0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
L_80802CD4:
    // 0x80802CD4: lbu         $at, 0x18($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X18);
    // 0x80802CD8: bne         $at, $zero, L_80802CE8
    if (ctx->r1 != 0) {
        // 0x80802CDC: addiu       $s4, $zero, 0x1
        ctx->r20 = ADD32(0, 0X1);
            goto L_80802CE8;
    }
    // 0x80802CDC: addiu       $s4, $zero, 0x1
    ctx->r20 = ADD32(0, 0X1);
    // 0x80802CE0: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80802CE4: sltu        $s4, $zero, $at
    ctx->r20 = 0 < ctx->r1 ? 1 : 0;
L_80802CE8:
    // 0x80802CE8: lhu         $s5, 0x16($s0)
    ctx->r21 = MEM_HU(ctx->r16, 0X16);
    // 0x80802CEC: lw          $s3, 0x4($s0)
    ctx->r19 = MEM_W(ctx->r16, 0X4);
    // 0x80802CF0: lw          $s2, 0x0($s0)
    ctx->r18 = MEM_W(ctx->r16, 0X0);
    // 0x80802CF4: lw          $s6, 0x1C($s0)
    ctx->r22 = MEM_W(ctx->r16, 0X1C);
    // 0x80802CF8: jal         0x8F000004
    // 0x80802CFC: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80802CFC: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_3:
    // 0x80802D00: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802D04: jal         0x8F000004
    // 0x80802D08: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_4;
    // 0x80802D08: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_4:
    // 0x80802D0C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802D10: sw          $zero, 0x50($sp)
    MEM_W(0X50, ctx->r29) = 0;
    // 0x80802D14: lw          $a0, 0x54DC($at)
    ctx->r4 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802D18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D1C: lw          $v1, 0x577C($at)
    ctx->r3 = MEM_W(ctx->r1, 0X577C);
    // 0x80802D20: sltiu       $at, $s6, 0x8
    ctx->r1 = ctx->r22 < 0X8 ? 1 : 0;
    // 0x80802D24: beq         $at, $zero, L_80802EA0
    if (ctx->r1 == 0) {
        // 0x80802D28: sw          $zero, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = 0;
            goto L_80802EA0;
    }
    // 0x80802D28: sw          $zero, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = 0;
    // 0x80802D2C: bne         $s6, $a0, L_80802EA0
    if (ctx->r22 != ctx->r4) {
        // 0x80802D30: nop
    
            goto L_80802EA0;
    }
    // 0x80802D30: nop

    // 0x80802D34: beq         $s6, $v1, L_80802D60
    if (ctx->r22 == ctx->r3) {
        // 0x80802D38: nop
    
            goto L_80802D60;
    }
    // 0x80802D38: nop

    // 0x80802D3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D40: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80802D44: sb          $zero, 0x5884($v1)
    MEM_B(0X5884, ctx->r3) = 0;
    // 0x80802D48: sb          $zero, 0x5874($at)
    MEM_B(0X5874, ctx->r1) = 0;
    // 0x80802D4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D50: sw          $s6, 0x577C($at)
    MEM_W(0X577C, ctx->r1) = ctx->r22;
    // 0x80802D54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D58: lui         $v1, 0x3F80
    ctx->r3 = S32(0X3F80 << 16);
    // 0x80802D5C: sw          $v1, 0x5780($at)
    MEM_W(0X5780, ctx->r1) = ctx->r3;
L_80802D60:
    // 0x80802D60: sll         $at, $s6, 2
    ctx->r1 = S32(ctx->r22 << 2);
    // 0x80802D64: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80802D68: addiu       $v1, $v1, 0x5490
    ctx->r3 = ADD32(ctx->r3, 0X5490);
    // 0x80802D6C: addu        $at, $v1, $at
    ctx->r1 = ADD32(ctx->r3, ctx->r1);
    // 0x80802D70: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80802D74: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80802D78: bgez        $a2, L_80802D98
    if (SIGNED(ctx->r6) >= 0) {
        // 0x80802D7C: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802D98;
    }
    // 0x80802D7C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802D80: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802D84: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802D88: sltu        $at, $at, $a2
    ctx->r1 = ctx->r1 < ctx->r6 ? 1 : 0;
    // 0x80802D8C: bne         $at, $zero, L_80802D98
    if (ctx->r1 != 0) {
        // 0x80802D90: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802D98;
    }
    // 0x80802D90: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802D94: lw          $v1, 0xE4($a2)
    ctx->r3 = MEM_W(ctx->r6, 0XE4);
L_80802D98:
    // 0x80802D98: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80802D9C: xor         $at, $s1, $a1
    ctx->r1 = ctx->r17 ^ ctx->r5;
    // 0x80802DA0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802DA4: and         $at, $at, $s4
    ctx->r1 = ctx->r1 & ctx->r20;
    // 0x80802DA8: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x80802DAC: bne         $at, $a3, L_80802EC0
    if (ctx->r1 != ctx->r7) {
        // 0x80802DB0: nop
    
            goto L_80802EC0;
    }
    // 0x80802DB0: nop

    // 0x80802DB4: andi        $at, $s5, 0xFFFF
    ctx->r1 = ctx->r21 & 0XFFFF;
    // 0x80802DB8: bne         $at, $a1, L_80802EB8
    if (ctx->r1 != ctx->r5) {
        // 0x80802DBC: nop
    
            goto L_80802EB8;
    }
    // 0x80802DBC: nop

    // 0x80802DC0: bgez        $s2, L_80802ED0
    if (SIGNED(ctx->r18) >= 0) {
        // 0x80802DC4: nop
    
            goto L_80802ED0;
    }
    // 0x80802DC4: nop

    // 0x80802DC8: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802DCC: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802DD0: sltu        $at, $at, $s2
    ctx->r1 = ctx->r1 < ctx->r18 ? 1 : 0;
    // 0x80802DD4: bne         $at, $zero, L_80802EC8
    if (ctx->r1 != 0) {
        // 0x80802DD8: nop
    
            goto L_80802EC8;
    }
    // 0x80802DD8: nop

    // 0x80802DDC: bgez        $s3, L_80802EE0
    if (SIGNED(ctx->r19) >= 0) {
        // 0x80802DE0: nop
    
            goto L_80802EE0;
    }
    // 0x80802DE0: nop

    // 0x80802DE4: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802DE8: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802DEC: sltu        $at, $at, $s3
    ctx->r1 = ctx->r1 < ctx->r19 ? 1 : 0;
    // 0x80802DF0: bne         $at, $zero, L_80802ED8
    if (ctx->r1 != 0) {
        // 0x80802DF4: nop
    
            goto L_80802ED8;
    }
    // 0x80802DF4: nop

    // 0x80802DF8: bgez        $v1, L_80802EE8
    if (SIGNED(ctx->r3) >= 0) {
        // 0x80802DFC: nop
    
            goto L_80802EE8;
    }
    // 0x80802DFC: nop

    // 0x80802E00: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E04: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E08: sltu        $at, $at, $v1
    ctx->r1 = ctx->r1 < ctx->r3 ? 1 : 0;
    // 0x80802E0C: bne         $at, $zero, L_80802EEC
    if (ctx->r1 != 0) {
        // 0x80802E10: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_80802EEC;
    }
    // 0x80802E10: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802E14: lw          $a0, 0x120($a2)
    ctx->r4 = MEM_W(ctx->r6, 0X120);
    // 0x80802E18: bgez        $a0, L_80802E38
    if (SIGNED(ctx->r4) >= 0) {
        // 0x80802E1C: addiu       $a2, $zero, 0x0
        ctx->r6 = ADD32(0, 0X0);
            goto L_80802E38;
    }
    // 0x80802E1C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80802E20: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80802E24: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80802E28: sltu        $at, $at, $a0
    ctx->r1 = ctx->r1 < ctx->r4 ? 1 : 0;
    // 0x80802E2C: bne         $at, $zero, L_80802E38
    if (ctx->r1 != 0) {
        // 0x80802E30: nop
    
            goto L_80802E38;
    }
    // 0x80802E30: nop

    // 0x80802E34: lw          $a2, 0x4($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X4);
L_80802E38:
    // 0x80802E38: lbu         $at, 0x71($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X71);
    // 0x80802E3C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802E40: bne         $at, $zero, L_80802EEC
    if (ctx->r1 != 0) {
        // 0x80802E44: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80802EEC;
    }
    // 0x80802E44: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80802E48: lbu         $at, 0x72($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X72);
    // 0x80802E4C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80802E50: bne         $at, $zero, L_80802E80
    if (ctx->r1 != 0) {
        // 0x80802E54: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802E80;
    }
    // 0x80802E54: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80802E58: addiu       $a0, $a2, -0x41
    ctx->r4 = ADD32(ctx->r6, -0X41);
    // 0x80802E5C: sltiu       $at, $a0, 0x5A
    ctx->r1 = ctx->r4 < 0X5A ? 1 : 0;
    // 0x80802E60: beq         $at, $zero, L_80804C54
    if (ctx->r1 == 0) {
        // 0x80802E64: nop
    
            goto L_80804C54;
    }
    // 0x80802E64: nop

    // 0x80802E68: sll         $at, $a0, 2
    ctx->r1 = S32(ctx->r4 << 2);
    // 0x80802E6C: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80802E70: addu        $at, $at, $a0
    gpr jr_addend_80802E78 = ctx->r1;
    ctx->r1 = ADD32(ctx->r1, ctx->r4);
    // 0x80802E74: lw          $at, 0x55C8($at)
    ctx->r1 = ADD32(ctx->r1, 0X55C8);
    // 0x80802E78: jr          $at
    // 0x80802E7C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    switch (jr_addend_80802E78 >> 2) {
        case 0: goto L_80802E80; break;
        case 1: goto L_80804C68; break;
        case 2: goto L_80804C68; break;
        case 3: goto L_80804C68; break;
        case 4: goto L_80804C68; break;
        case 5: goto L_80804C68; break;
        case 6: goto L_80804C68; break;
        case 7: goto L_80804C68; break;
        case 8: goto L_80804C68; break;
        case 9: goto L_80804C68; break;
        case 10: goto L_80804C68; break;
        case 11: goto L_80804C68; break;
        case 12: goto L_80804C68; break;
        case 13: goto L_80804C68; break;
        case 14: goto L_80804C68; break;
        case 15: goto L_80804C68; break;
        case 16: goto L_80804C68; break;
        case 17: goto L_80804C68; break;
        case 18: goto L_80804C68; break;
        case 19: goto L_80804C68; break;
        case 20: goto L_80804C68; break;
        case 21: goto L_80804C68; break;
        case 22: goto L_80804C68; break;
        case 23: goto L_80804C68; break;
        case 24: goto L_80804C68; break;
        case 25: goto L_80804C68; break;
        case 26: goto L_80804C68; break;
        case 27: goto L_80804C68; break;
        case 28: goto L_80802E80; break;
        case 29: goto L_80804C68; break;
        case 30: goto L_80804C68; break;
        case 31: goto L_80804C68; break;
        case 32: goto L_80804C68; break;
        case 33: goto L_80804C68; break;
        case 34: goto L_80804C68; break;
        case 35: goto L_80804C68; break;
        case 36: goto L_80804C68; break;
        case 37: goto L_80804C68; break;
        case 38: goto L_80804C68; break;
        case 39: goto L_80804C68; break;
        case 40: goto L_80804C68; break;
        case 41: goto L_80804C68; break;
        case 42: goto L_80804C68; break;
        case 43: goto L_80804C68; break;
        case 44: goto L_80804C68; break;
        case 45: goto L_80804C68; break;
        case 46: goto L_80804C68; break;
        case 47: goto L_80804C68; break;
        case 48: goto L_80804C68; break;
        case 49: goto L_80804C68; break;
        case 50: goto L_80804C68; break;
        case 51: goto L_80804C68; break;
        case 52: goto L_80802E80; break;
        case 53: goto L_80804C68; break;
        case 54: goto L_80804C68; break;
        case 55: goto L_80804C68; break;
        case 56: goto L_80804C68; break;
        case 57: goto L_80804C68; break;
        case 58: goto L_80804C68; break;
        case 59: goto L_80804C68; break;
        case 60: goto L_80804C68; break;
        case 61: goto L_80804C68; break;
        case 62: goto L_80804C68; break;
        case 63: goto L_80804C68; break;
        case 64: goto L_80804C68; break;
        case 65: goto L_80804C68; break;
        case 66: goto L_80804C68; break;
        case 67: goto L_80804C68; break;
        case 68: goto L_80804C68; break;
        case 69: goto L_80804C68; break;
        case 70: goto L_80804C68; break;
        case 71: goto L_80804C68; break;
        case 72: goto L_80804C68; break;
        case 73: goto L_80804C68; break;
        case 74: goto L_80804C68; break;
        case 75: goto L_80804C68; break;
        case 76: goto L_80804C68; break;
        case 77: goto L_80804C68; break;
        case 78: goto L_80802E80; break;
        case 79: goto L_80804C68; break;
        case 80: goto L_80804C68; break;
        case 81: goto L_80802E80; break;
        case 82: goto L_80802E80; break;
        case 83: goto L_80804C68; break;
        case 84: goto L_80804C68; break;
        case 85: goto L_80804C68; break;
        case 86: goto L_80802E80; break;
        case 87: goto L_80802E80; break;
        case 88: goto L_80804C68; break;
        case 89: goto L_80802E80; break;
        default: switch_error(__func__, 0x80802E78, 0x808055C8);
    }
    // 0x80802E7C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80802E80:
    // 0x80802E80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802E84: lhu         $at, 0x5778($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X5778);
    // 0x80802E88: lui         $a2, 0x8013
    ctx->r6 = S32(0X8013 << 16);
    // 0x80802E8C: lhu         $a2, 0x2DC2($a2)
    ctx->r6 = MEM_HU(ctx->r6, 0X2DC2);
    // 0x80802E90: beq         $a2, $at, L_80802F04
    if (ctx->r6 == ctx->r1) {
        // 0x80802E94: nop
    
            goto L_80802F04;
    }
    // 0x80802E94: nop

    // 0x80802E98: j           L_80802EEC
    // 0x80802E9C: nop

        goto L_80802EEC;
    // 0x80802E9C: nop

L_80802EA0:
    // 0x80802EA0: bne         $s6, $v1, L_80804BB4
    if (ctx->r22 != ctx->r3) {
        // 0x80802EA4: nop
    
            goto L_80804BB4;
    }
    // 0x80802EA4: nop

    // 0x80802EA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802EAC: lwc1        $f22, 0x5598($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80802EB0: j           L_80804BAC
    // 0x80802EB4: nop

        goto L_80804BAC;
    // 0x80802EB4: nop

L_80802EB8:
    // 0x80802EB8: j           L_80802EEC
    // 0x80802EBC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802EEC;
    // 0x80802EBC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802EC0:
    // 0x80802EC0: j           L_80802EEC
    // 0x80802EC4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802EEC;
    // 0x80802EC4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802EC8:
    // 0x80802EC8: j           L_80802EEC
    // 0x80802ECC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802EEC;
    // 0x80802ECC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802ED0:
    // 0x80802ED0: j           L_80802EEC
    // 0x80802ED4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802EEC;
    // 0x80802ED4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802ED8:
    // 0x80802ED8: j           L_80802EEC
    // 0x80802EDC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802EEC;
    // 0x80802EDC: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802EE0:
    // 0x80802EE0: j           L_80802EEC
    // 0x80802EE4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80802EEC;
    // 0x80802EE4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802EE8:
    // 0x80802EE8: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80802EEC:
    // 0x80802EEC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802EF0: sb          $zero, 0x5874($at)
    MEM_B(0X5874, ctx->r1) = 0;
    // 0x80802EF4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802EF8: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80802EFC: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80802F00: sh          $at, 0x5778($a2)
    MEM_H(0X5778, ctx->r6) = ctx->r1;
L_80802F04:
    // 0x80802F04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F08: lwc1        $f22, 0x5598($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80802F0C: beq         $a1, $zero, L_80804BAC
    if (ctx->r5 == 0) {
        // 0x80802F10: nop
    
            goto L_80804BAC;
    }
    // 0x80802F10: nop

    // 0x80802F14: bne         $a0, $zero, L_80804BAC
    if (ctx->r4 != 0) {
        // 0x80802F18: nop
    
            goto L_80804BAC;
    }
    // 0x80802F18: nop

    // 0x80802F1C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802F20: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F24: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802F28: sw          $v0, 0x5870($at)
    MEM_W(0X5870, ctx->r1) = ctx->r2;
    // 0x80802F2C: lwc1        $f22, 0x8($v1)
    ctx->f22.u32l = MEM_W(ctx->r3, 0X8);
    // 0x80802F30: lwc1        $f26, 0x8($s2)
    ctx->f26.u32l = MEM_W(ctx->r18, 0X8);
    // 0x80802F34: lwc1        $f30, 0x4($v1)
    ctx->f30.u32l = MEM_W(ctx->r3, 0X4);
    // 0x80802F38: lwc1        $f0, 0x1C($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X1C);
    // 0x80802F3C: swc1        $f0, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f0.u32l;
    // 0x80802F40: lwc1        $f0, 0x4($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X4);
    // 0x80802F44: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x80802F48: lwc1        $f0, 0x0($v1)
    ctx->f0.u32l = MEM_W(ctx->r3, 0X0);
    // 0x80802F4C: swc1        $f0, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->f0.u32l;
    // 0x80802F50: lwc1        $f28, 0x18($s2)
    ctx->f28.u32l = MEM_W(ctx->r18, 0X18);
    // 0x80802F54: lwc1        $f0, 0x0($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X0);
    // 0x80802F58: jal         0x80000000
    // 0x80802F5C: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x80802F5C: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    after_5:
    // 0x80802F60: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802F64: addiu       $a0, $sp, 0x50
    ctx->r4 = ADD32(ctx->r29, 0X50);
    // 0x80802F68: jal         0x8F000020
    // 0x80802F6C: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    tooie_right_stick(rdram, ctx);
        goto after_6;
    // 0x80802F6C: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    after_6:
    // 0x80802F70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F74: lwc1        $f0, 0x5570($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5570);
    // 0x80802F78: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802F7C: nop

    // 0x80802F80: bc1f        L_80802F8C
    if (!c1cs) {
        // 0x80802F84: nop
    
            goto L_80802F8C;
    }
    // 0x80802F84: nop

    // 0x80802F88: mov.s       $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.fl = ctx->f20.fl;
L_80802F8C:
    // 0x80802F8C: mtc1        $zero, $f24
    ctx->f24.u32l = 0;
    // 0x80802F90: nop

    // 0x80802F94: c.olt.s     $f20, $f24
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f20.fl < ctx->f24.fl;
    // 0x80802F98: nop

    // 0x80802F9C: bc1t        L_80802FA8
    if (c1cs) {
        // 0x80802FA0: nop
    
            goto L_80802FA8;
    }
    // 0x80802FA0: nop

    // 0x80802FA4: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
L_80802FA8:
    // 0x80802FA8: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80802FAC: beq         $at, $zero, L_80802FC0
    if (ctx->r1 == 0) {
        // 0x80802FB0: nop
    
            goto L_80802FC0;
    }
    // 0x80802FB0: nop

    // 0x80802FB4: lwc1        $f0, 0x50($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80802FB8: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x80802FBC: swc1        $f0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->f0.u32l;
L_80802FC0:
    // 0x80802FC0: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80802FC4: beq         $at, $zero, L_80802FD4
    if (ctx->r1 == 0) {
        // 0x80802FC8: lwc1        $f20, 0x4C($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
            goto L_80802FD4;
    }
    // 0x80802FC8: lwc1        $f20, 0x4C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
    // 0x80802FCC: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
    // 0x80802FD0: swc1        $f20, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->f20.u32l;
L_80802FD4:
    // 0x80802FD4: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80802FD8: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802FDC: c.ueq.s     $f20, $f6
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f20.fl == ctx->f6.fl;
    // 0x80802FE0: nop

    // 0x80802FE4: bc1t        L_80802FF0
    if (c1cs) {
        // 0x80802FE8: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80802FF0;
    }
    // 0x80802FE8: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80802FEC: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80802FF0:
    // 0x80802FF0: lwc1        $f16, 0x50($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80802FF4: c.ueq.s     $f16, $f6
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f16.fl == ctx->f6.fl;
    // 0x80802FF8: nop

    // 0x80802FFC: bc1t        L_80803008
    if (c1cs) {
        // 0x80803000: nop
    
            goto L_80803008;
    }
    // 0x80803000: nop

    // 0x80803004: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80803008:
    // 0x80803008: or          $at, $v0, $v1
    ctx->r1 = ctx->r2 | ctx->r3;
    // 0x8080300C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803010: lbu         $v1, 0x5874($v0)
    ctx->r3 = MEM_BU(ctx->r2, 0X5874);
    // 0x80803014: bne         $v1, $zero, L_8080337C
    if (ctx->r3 != 0) {
        // 0x80803018: andi        $v0, $at, 0x1
        ctx->r2 = ctx->r1 & 0X1;
            goto L_8080337C;
    }
    // 0x80803018: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
    // 0x8080301C: beq         $v0, $zero, L_8080337C
    if (ctx->r2 == 0) {
        // 0x80803020: nop
    
            goto L_8080337C;
    }
    // 0x80803020: nop

    // 0x80803024: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x80803028: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080302C: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80803030: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803034: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x80803038: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x8080303C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803040: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803044: nop

    // 0x80803048: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x8080304C: nop

    // 0x80803050: bc1f        L_80803060
    if (!c1cs) {
        // 0x80803054: nop
    
            goto L_80803060;
    }
    // 0x80803054: nop

    // 0x80803058: j           L_80803064
    // 0x8080305C: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
        goto L_80803064;
    // 0x8080305C: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_80803060:
    // 0x80803060: sqrt.s      $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = sqrtf(ctx->f0.fl);
L_80803064:
    // 0x80803064: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803068: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080306C: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80803070: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803074: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803078: swc1        $f0, 0x5878($a1)
    MEM_W(0X5878, ctx->r5) = ctx->f0.u32l;
    // 0x8080307C: sb          $a0, 0x5874($at)
    MEM_B(0X5874, ctx->r1) = ctx->r4;
    // 0x80803080: c.eq.s      $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f8.fl == ctx->f10.fl;
    // 0x80803084: nop

    // 0x80803088: bc1f        L_80803094
    if (!c1cs) {
        // 0x8080308C: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80803094;
    }
    // 0x8080308C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803090: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80803094:
    // 0x80803094: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803098: lwc1        $f0, 0x5588($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x8080309C: add.s       $f0, $f30, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808030A0: lwc1        $f2, 0x3C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808030A4: sub.s       $f4, $f2, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x808030A8: c.eq.s      $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f4.fl == ctx->f10.fl;
    // 0x808030AC: nop

    // 0x808030B0: bc1f        L_808030BC
    if (!c1cs) {
        // 0x808030B4: nop
    
            goto L_808030BC;
    }
    // 0x808030B4: nop

    // 0x808030B8: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808030BC:
    // 0x808030BC: and         $v1, $a0, $v1
    ctx->r3 = ctx->r4 & ctx->r3;
    // 0x808030C0: bne         $v1, $zero, L_80803200
    if (ctx->r3 != 0) {
        // 0x808030C4: nop
    
            goto L_80803200;
    }
    // 0x808030C4: nop

    // 0x808030C8: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x808030CC: nop

    // 0x808030D0: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808030D4: nop

    // 0x808030D8: bc1t        L_8080314C
    if (c1cs) {
        // 0x808030DC: nop
    
            goto L_8080314C;
    }
    // 0x808030DC: nop

    // 0x808030E0: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x808030E4: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x808030E8: nop

    // 0x808030EC: bc1t        L_80803160
    if (c1cs) {
        // 0x808030F0: nop
    
            goto L_80803160;
    }
    // 0x808030F0: nop

L_808030F4:
    // 0x808030F4: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x808030F8: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808030FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803100: lwc1        $f10, 0x5514($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x80803104: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803108: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080310C: lwc1        $f12, 0x54BC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x80803110: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x80803114: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803118: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080311C: lwc1        $f12, 0x54E0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x80803120: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x80803124: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803128: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x8080312C: lwc1        $f12, 0x559C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80803130: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803134: lwc1        $f14, 0x55A0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x80803138: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x8080313C: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803140: add.s       $f2, $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x80803144: j           L_80803200
    // 0x80803148: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803200;
    // 0x80803148: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_8080314C:
    // 0x8080314C: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803150: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803154: nop

    // 0x80803158: bc1f        L_808030F4
    if (!c1cs) {
        // 0x8080315C: nop
    
            goto L_808030F4;
    }
    // 0x8080315C: nop

L_80803160:
    // 0x80803160: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x80803164: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80803168: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x8080316C: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803170: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803174: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803178: lwc1        $f10, 0x5514($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x8080317C: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803180: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803184: lwc1        $f14, 0x54BC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x80803188: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x8080318C: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803190: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803194: lwc1        $f14, 0x54E0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x80803198: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x8080319C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031A0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808031A4: lwc1        $f14, 0x555C($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X555C);
    // 0x808031A8: lwc1        $f16, 0x559C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x808031AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031B0: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031B4: lwc1        $f18, 0x55A0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x808031B8: add.s       $f10, $f10, $f18
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f18.fl;
    // 0x808031BC: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808031C0: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x808031C4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808031C8: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808031CC: nop

    // 0x808031D0: bc1f        L_808031F4
    if (!c1cs) {
        // 0x808031D4: sub.s       $f10, $f14, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_808031F4;
    }
    // 0x808031D4: sub.s       $f10, $f14, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x808031D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031DC: lwc1        $f0, 0x54FC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808031E0: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808031E4: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808031E8: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808031EC: j           L_80803200
    // 0x808031F0: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
        goto L_80803200;
    // 0x808031F0: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
L_808031F4:
    // 0x808031F4: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808031F8: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808031FC: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
L_80803200:
    // 0x80803200: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803204: lwc1        $f0, 0x5590($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x80803208: div.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = DIV_S(ctx->f10.fl, ctx->f0.fl);
    // 0x8080320C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803210: lwc1        $f0, 0x55AC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x80803214: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x80803218: nop

    // 0x8080321C: bc1f        L_80803228
    if (!c1cs) {
        // 0x80803220: nop
    
            goto L_80803228;
    }
    // 0x80803220: nop

    // 0x80803224: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803228:
    // 0x80803228: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080322C: lwc1        $f2, 0x5538($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80803230: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803234: nop

    // 0x80803238: bc1f        L_80803244
    if (!c1cs) {
        // 0x8080323C: nop
    
            goto L_80803244;
    }
    // 0x8080323C: nop

    // 0x80803240: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803244:
    // 0x80803244: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803248: swc1        $f0, 0x587C($at)
    MEM_W(0X587C, ctx->r1) = ctx->f0.u32l;
    // 0x8080324C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803250: lwc1        $f0, 0x5574($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5574);
    // 0x80803254: c.ule.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80803258: nop

    // 0x8080325C: bc1f        L_808032F4
    if (!c1cs) {
        // 0x80803260: nop
    
            goto L_808032F4;
    }
    // 0x80803260: nop

    // 0x80803264: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x80803268: bne         $at, $zero, L_80803308
    if (ctx->r1 != 0) {
        // 0x8080326C: mov.s       $f10, $f28
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
            goto L_80803308;
    }
    // 0x8080326C: mov.s       $f10, $f28
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
L_80803270:
    // 0x80803270: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80803274: nop

    // 0x80803278: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x8080327C: nop

    // 0x80803280: bc1t        L_80803400
    if (c1cs) {
        // 0x80803284: nop
    
            goto L_80803400;
    }
    // 0x80803284: nop

    // 0x80803288: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x8080328C: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803290: nop

    // 0x80803294: bc1t        L_80803414
    if (c1cs) {
        // 0x80803298: nop
    
            goto L_80803414;
    }
    // 0x80803298: nop

L_8080329C:
    // 0x8080329C: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x808032A0: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808032A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032A8: lwc1        $f4, 0x5514($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x808032AC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808032B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032B4: lwc1        $f8, 0x54BC($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x808032B8: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808032BC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808032C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032C4: lwc1        $f8, 0x54E0($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x808032C8: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808032CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032D0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808032D4: lwc1        $f8, 0x559C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x808032D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032DC: lwc1        $f12, 0x55A0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x808032E0: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x808032E4: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808032E8: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x808032EC: j           L_8080330C
    // 0x808032F0: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_8080330C;
    // 0x808032F0: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808032F4:
    // 0x808032F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808032F8: lwc1        $f0, 0x551C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x808032FC: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x80803300: beq         $at, $zero, L_80803270
    if (ctx->r1 == 0) {
        // 0x80803304: add.s       $f10, $f28, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_80803270;
    }
    // 0x80803304: add.s       $f10, $f28, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
L_80803308:
    // 0x80803308: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_8080330C:
    // 0x8080330C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803310: lwc1        $f2, 0x5590($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x80803314: div.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803318: add.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f10.fl + ctx->f0.fl;
    // 0x8080331C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803320: lwc1        $f0, 0x54EC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54EC);
    // 0x80803324: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x80803328: nop

    // 0x8080332C: bc1f        L_80803338
    if (!c1cs) {
        // 0x80803330: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80803338;
    }
    // 0x80803330: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803334: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803338:
    // 0x80803338: lwc1        $f2, 0x5500($v1)
    ctx->f2.u32l = MEM_W(ctx->r3, 0X5500);
    // 0x8080333C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803340: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803344: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803348: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    // 0x8080334C: sw          $a1, 0x5770($a0)
    MEM_W(0X5770, ctx->r4) = ctx->r5;
    // 0x80803350: sb          $zero, 0x5890($v1)
    MEM_B(0X5890, ctx->r3) = 0;
    // 0x80803354: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803358: nop

    // 0x8080335C: bc1f        L_80803368
    if (!c1cs) {
        // 0x80803360: sw          $a1, 0x5774($at)
        MEM_W(0X5774, ctx->r1) = ctx->r5;
            goto L_80803368;
    }
    // 0x80803360: sw          $a1, 0x5774($at)
    MEM_W(0X5774, ctx->r1) = ctx->r5;
    // 0x80803364: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803368:
    // 0x80803368: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080336C: swc1        $f0, 0x5880($at)
    MEM_W(0X5880, ctx->r1) = ctx->f0.u32l;
    // 0x80803370: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803374: sw          $zero, 0x5894($at)
    MEM_W(0X5894, ctx->r1) = 0;
    // 0x80803378: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_8080337C:
    // 0x8080337C: beq         $v0, $zero, L_80803390
    if (ctx->r2 == 0) {
        // 0x80803380: swc1        $f22, 0x44($sp)
        MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
            goto L_80803390;
    }
    // 0x80803380: swc1        $f22, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
    // 0x80803384: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803388: j           L_808033E0
    // 0x8080338C: sb          $zero, 0x5884($at)
    MEM_B(0X5884, ctx->r1) = 0;
        goto L_808033E0;
    // 0x8080338C: sb          $zero, 0x5884($at)
    MEM_B(0X5884, ctx->r1) = 0;
L_80803390:
    // 0x80803390: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803394: lbu         $at, 0x5884($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X5884);
    // 0x80803398: and         $at, $v1, $at
    ctx->r1 = ctx->r3 & ctx->r1;
    // 0x8080339C: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808033A0: bne         $at, $v0, L_808033E0
    if (ctx->r1 != ctx->r2) {
        // 0x808033A4: nop
    
            goto L_808033E0;
    }
    // 0x808033A4: nop

    // 0x808033A8: add.s       $f0, $f24, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f24.fl + ctx->f24.fl;
    // 0x808033AC: c.ole.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x808033B0: nop

    // 0x808033B4: bc1t        L_80803510
    if (c1cs) {
        // 0x808033B8: mov.s       $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
            goto L_80803510;
    }
    // 0x808033B8: mov.s       $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
    // 0x808033BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033C0: lwc1        $f2, 0x5558($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x808033C4: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x808033C8: nop

    // 0x808033CC: bc1t        L_808034A8
    if (c1cs) {
        // 0x808033D0: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808034A8;
    }
    // 0x808033D0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808033D4: lwc1        $f8, 0x5598($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x808033D8: j           L_80803510
    // 0x808033DC: nop

        goto L_80803510;
    // 0x808033DC: nop

L_808033E0:
    // 0x808033E0: beq         $v1, $zero, L_80803C10
    if (ctx->r3 == 0) {
        // 0x808033E4: nop
    
            goto L_80803C10;
    }
    // 0x808033E4: nop

    // 0x808033E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033EC: lwc1        $f0, 0x5588($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x808033F0: add.s       $f18, $f30, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f18.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808033F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033F8: j           L_80803C3C
    // 0x808033FC: lwc1        $f8, 0x5878($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5878);
        goto L_80803C3C;
    // 0x808033FC: lwc1        $f8, 0x5878($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5878);
L_80803400:
    // 0x80803400: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803404: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803408: nop

    // 0x8080340C: bc1f        L_8080329C
    if (!c1cs) {
        // 0x80803410: nop
    
            goto L_8080329C;
    }
    // 0x80803410: nop

L_80803414:
    // 0x80803414: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x80803418: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x8080341C: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x80803420: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803424: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803428: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080342C: lwc1        $f8, 0x5514($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x80803430: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803434: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803438: lwc1        $f14, 0x54BC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x8080343C: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803440: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803444: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803448: lwc1        $f14, 0x54E0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x8080344C: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803450: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803454: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803458: lwc1        $f14, 0x555C($v1)
    ctx->f14.u32l = MEM_W(ctx->r3, 0X555C);
    // 0x8080345C: lwc1        $f16, 0x559C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80803460: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803464: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803468: lwc1        $f18, 0x55A0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x8080346C: add.s       $f8, $f8, $f18
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f18.fl;
    // 0x80803470: mul.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803474: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803478: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x8080347C: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803480: nop

    // 0x80803484: bc1f        L_808036A4
    if (!c1cs) {
        // 0x80803488: sub.s       $f0, $f14, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_808036A4;
    }
    // 0x80803488: sub.s       $f0, $f14, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x8080348C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803490: lwc1        $f2, 0x54FC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x80803494: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803498: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x8080349C: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808034A0: j           L_8080330C
    // 0x808034A4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_8080330C;
    // 0x808034A4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_808034A8:
    // 0x808034A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034AC: lwc1        $f2, 0x54F8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X54F8);
    // 0x808034B0: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808034B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034B8: lwc1        $f2, 0x5518($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x808034BC: div.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808034C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034C4: lwc1        $f4, 0x54D0($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X54D0);
    // 0x808034C8: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808034CC: lwc1        $f8, 0x5598($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x808034D0: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x808034D4: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808034D8: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x808034DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808034E0: lwc1        $f4, 0x5504($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x808034E4: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808034E8: mul.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x808034EC: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x808034F0: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808034F4: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x808034F8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808034FC: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803500: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803504: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803508: div.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f0.fl);
    // 0x8080350C: sub.s       $f8, $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f0.fl;
L_80803510:
    // 0x80803510: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x80803514: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803518: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080351C: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803520: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x80803524: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80803528: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x8080352C: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803530: nop

    // 0x80803534: bc1f        L_80803544
    if (!c1cs) {
        // 0x80803538: nop
    
            goto L_80803544;
    }
    // 0x80803538: nop

    // 0x8080353C: j           L_80803548
    // 0x80803540: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
        goto L_80803548;
    // 0x80803540: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
L_80803544:
    // 0x80803544: sqrt.s      $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = sqrtf(ctx->f0.fl);
L_80803548:
    // 0x80803548: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x8080354C: c.eq.s      $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f14.fl == ctx->f6.fl;
    // 0x80803550: nop

    // 0x80803554: bc1f        L_80803560
    if (!c1cs) {
        // 0x80803558: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80803560;
    }
    // 0x80803558: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x8080355C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803560:
    // 0x80803560: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803564: lwc1        $f0, 0x5588($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5588);
    // 0x80803568: add.s       $f30, $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x8080356C: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803570: sub.s       $f12, $f0, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80803574: c.eq.s      $f12, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f12.fl == ctx->f6.fl;
    // 0x80803578: nop

    // 0x8080357C: bc1f        L_80803588
    if (!c1cs) {
        // 0x80803580: nop
    
            goto L_80803588;
    }
    // 0x80803580: nop

    // 0x80803584: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80803588:
    // 0x80803588: and         $v0, $v1, $v0
    ctx->r2 = ctx->r3 & ctx->r2;
    // 0x8080358C: bne         $v0, $zero, L_808036BC
    if (ctx->r2 != 0) {
        // 0x80803590: nop
    
            goto L_808036BC;
    }
    // 0x80803590: nop

    // 0x80803594: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803598: nop

    // 0x8080359C: c.olt.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x808035A0: nop

    // 0x808035A4: bc1t        L_808035B4
    if (c1cs) {
        // 0x808035A8: nop
    
            goto L_808035B4;
    }
    // 0x808035A8: nop

    // 0x808035AC: j           L_808035B8
    // 0x808035B0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_808035B8;
    // 0x808035B0: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_808035B4:
    // 0x808035B4: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_808035B8:
    // 0x808035B8: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x808035BC: nop

    // 0x808035C0: bc1f        L_8080364C
    if (!c1cs) {
        // 0x808035C4: nop
    
            goto L_8080364C;
    }
    // 0x808035C4: nop

    // 0x808035C8: mov.s       $f22, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 16);
    ctx->f22.fl = ctx->f16.fl;
    // 0x808035CC: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808035D0: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808035D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035D8: lwc1        $f4, 0x5514($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x808035DC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808035E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035E4: lwc1        $f6, 0x54BC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x808035E8: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808035EC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808035F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035F4: lwc1        $f6, 0x54E0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x808035F8: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808035FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803600: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803604: lwc1        $f6, 0x555C($v1)
    ctx->f6.u32l = MEM_W(ctx->r3, 0X555C);
    // 0x80803608: lwc1        $f16, 0x559C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x8080360C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803610: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803614: lwc1        $f18, 0x55A0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x80803618: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x8080361C: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803620: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803624: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803628: c.ult.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x8080362C: nop

    // 0x80803630: bc1f        L_808036B8
    if (!c1cs) {
        // 0x80803634: sub.s       $f6, $f6, $f0
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_808036B8;
    }
    // 0x80803634: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803638: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080363C: lwc1        $f0, 0x54FC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x80803640: add.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f0.fl;
    // 0x80803644: j           L_808036BC
    // 0x80803648: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
        goto L_808036BC;
    // 0x80803648: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_8080364C:
    // 0x8080364C: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803650: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803654: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803658: lwc1        $f4, 0x5514($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x8080365C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803660: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803664: lwc1        $f6, 0x54BC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x80803668: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080366C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803670: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803674: lwc1        $f6, 0x54E0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x80803678: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080367C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803680: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803684: lwc1        $f6, 0x559C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80803688: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080368C: lwc1        $f10, 0x55A0($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x80803690: add.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f10.fl;
    // 0x80803694: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803698: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x8080369C: j           L_808036BC
    // 0x808036A0: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_808036BC;
    // 0x808036A0: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808036A4:
    // 0x808036A4: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x808036A8: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x808036AC: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808036B0: j           L_8080330C
    // 0x808036B4: nop

        goto L_8080330C;
    // 0x808036B4: nop

L_808036B8:
    // 0x808036B8: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_808036BC:
    // 0x808036BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036C0: lwc1        $f0, 0x5590($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x808036C4: div.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f6.fl, ctx->f0.fl);
    // 0x808036C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036CC: lwc1        $f6, 0x55AC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x808036D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036D4: lwc1        $f2, 0x5574($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5574);
    // 0x808036D8: c.ule.s     $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f28.fl <= ctx->f2.fl;
    // 0x808036DC: nop

    // 0x808036E0: bc1t        L_808036F8
    if (c1cs) {
        // 0x808036E4: nop
    
            goto L_808036F8;
    }
    // 0x808036E4: nop

    // 0x808036E8: mov.s       $f4, $f28
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 28);
    ctx->f4.fl = ctx->f28.fl;
    // 0x808036EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808036F0: lwc1        $f2, 0x551C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x808036F4: add.s       $f28, $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f2.fl;
L_808036F8:
    // 0x808036F8: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x808036FC: nop

    // 0x80803700: bc1f        L_8080370C
    if (!c1cs) {
        // 0x80803704: nop
    
            goto L_8080370C;
    }
    // 0x80803704: nop

    // 0x80803708: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_8080370C:
    // 0x8080370C: swc1        $f26, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f26.u32l;
    // 0x80803710: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803714: lwc1        $f0, 0x5538($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80803718: c.ult.s     $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f6.fl < ctx->f0.fl;
    // 0x8080371C: nop

    // 0x80803720: bc1f        L_8080372C
    if (!c1cs) {
        // 0x80803724: nop
    
            goto L_8080372C;
    }
    // 0x80803724: nop

    // 0x80803728: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_8080372C:
    // 0x8080372C: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803730: swc1        $f16, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->f16.u32l;
    // 0x80803734: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x80803738: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x8080373C: bne         $at, $zero, L_80803848
    if (ctx->r1 != 0) {
        // 0x80803740: mov.s       $f26, $f10
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
            goto L_80803848;
    }
    // 0x80803740: mov.s       $f26, $f10
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
    // 0x80803744: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x80803748: nop

    // 0x8080374C: c.olt.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803750: nop

    // 0x80803754: bc1t        L_80803764
    if (c1cs) {
        // 0x80803758: nop
    
            goto L_80803764;
    }
    // 0x80803758: nop

    // 0x8080375C: j           L_80803768
    // 0x80803760: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_80803768;
    // 0x80803760: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80803764:
    // 0x80803764: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_80803768:
    // 0x80803768: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x8080376C: nop

    // 0x80803770: bc1f        L_808037F4
    if (!c1cs) {
        // 0x80803774: nop
    
            goto L_808037F4;
    }
    // 0x80803774: nop

    // 0x80803778: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x8080377C: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803780: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803784: lwc1        $f4, 0x5514($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x80803788: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080378C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803790: lwc1        $f6, 0x54BC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x80803794: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803798: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080379C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037A0: lwc1        $f6, 0x54E0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x808037A4: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808037A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037AC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808037B0: lwc1        $f6, 0x555C($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X555C);
    // 0x808037B4: lwc1        $f14, 0x559C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x808037B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037BC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808037C0: lwc1        $f18, 0x55A0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x808037C4: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x808037C8: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808037CC: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x808037D0: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808037D4: c.ult.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x808037D8: nop

    // 0x808037DC: bc1f        L_80803848
    if (!c1cs) {
        // 0x808037E0: sub.s       $f26, $f6, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_80803848;
    }
    // 0x808037E0: sub.s       $f26, $f6, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x808037E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037E8: lwc1        $f0, 0x54FC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808037EC: j           L_80803848
    // 0x808037F0: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
        goto L_80803848;
    // 0x808037F0: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
L_808037F4:
    // 0x808037F4: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808037F8: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808037FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803800: lwc1        $f4, 0x5514($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5514);
    // 0x80803804: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803808: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080380C: lwc1        $f6, 0x54BC($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54BC);
    // 0x80803810: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803814: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803818: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080381C: lwc1        $f6, 0x54E0($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X54E0);
    // 0x80803820: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803824: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803828: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080382C: lwc1        $f6, 0x559C($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X559C);
    // 0x80803830: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803834: lwc1        $f12, 0x55A0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55A0);
    // 0x80803838: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x8080383C: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803840: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x80803844: mul.s       $f26, $f0, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f26.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803848:
    // 0x80803848: swc1        $f30, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f30.u32l;
    // 0x8080384C: swc1        $f20, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f20.u32l;
    // 0x80803850: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80803854: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803858: lwc1        $f30, 0x5878($v0)
    ctx->f30.u32l = MEM_W(ctx->r2, 0X5878);
    // 0x8080385C: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803860: sub.s       $f14, $f0, $f30
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f14.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80803864: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803868: lwc1        $f22, 0x5584($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5584);
    // 0x8080386C: div.s       $f4, $f14, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f14.fl, ctx->f22.fl);
    // 0x80803870: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803874: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803878: lwc1        $f24, 0x5770($v1)
    ctx->f24.u32l = MEM_W(ctx->r3, 0X5770);
    // 0x8080387C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803880: lwc1        $f16, 0x5598($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803884: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803888: sub.s       $f0, $f16, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f16.fl - ctx->f24.fl;
    // 0x8080388C: mfc1        $a3, $f2
    ctx->r7 = (int32_t)ctx->f2.u32l;
    // 0x80803890: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803894: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803898: lwc1        $f6, 0x5590($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x8080389C: lwc1        $f20, 0x587C($a0)
    ctx->f20.u32l = MEM_W(ctx->r4, 0X587C);
    // 0x808038A0: lwc1        $f18, 0x5774($a1)
    ctx->f18.u32l = MEM_W(ctx->r5, 0X5774);
    // 0x808038A4: mtc1        $a3, $f2
    ctx->f2.u32l = ctx->r7;
    // 0x808038A8: nop

    // 0x808038AC: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x808038B0: div.s       $f6, $f26, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = DIV_S(ctx->f26.fl, ctx->f6.fl);
    // 0x808038B4: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808038B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808038BC: lwc1        $f12, 0x54EC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54EC);
    // 0x808038C0: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x808038C4: nop

    // 0x808038C8: bc1f        L_808038E0
    if (!c1cs) {
        // 0x808038CC: add.s       $f28, $f28, $f6
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_808038E0;
    }
    // 0x808038CC: add.s       $f28, $f28, $f6
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x808038D0: addiu       $at, $a3, -0x1
    ctx->r1 = ADD32(ctx->r7, -0X1);
    // 0x808038D4: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x808038D8: nop

    // 0x808038DC: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_808038E0:
    // 0x808038E0: mul.s       $f6, $f0, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808038E4: sub.s       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x808038E8: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808038EC: lwc1        $f26, 0x551C($a2)
    ctx->f26.u32l = MEM_W(ctx->r6, 0X551C);
    // 0x808038F0: c.ule.s     $f28, $f12
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f28.fl <= ctx->f12.fl;
    // 0x808038F4: nop

    // 0x808038F8: bc1f        L_80803904
    if (!c1cs) {
        // 0x808038FC: sub.s       $f0, $f0, $f20
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
            goto L_80803904;
    }
    // 0x808038FC: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80803900: mov.s       $f12, $f28
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 28);
    ctx->f12.fl = ctx->f28.fl;
L_80803904:
    // 0x80803904: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803908: mul.s       $f28, $f4, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x8080390C: add.s       $f4, $f6, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f6.fl + ctx->f24.fl;
    // 0x80803910: swc1        $f4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f4.u32l;
    // 0x80803914: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803918: lwc1        $f4, 0x5500($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5500);
    // 0x8080391C: c.ult.s     $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f12.fl < ctx->f4.fl;
    // 0x80803920: nop

    // 0x80803924: bc1f        L_80803930
    if (!c1cs) {
        // 0x80803928: mul.s       $f2, $f2, $f26
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
            goto L_80803930;
    }
    // 0x80803928: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x8080392C: mov.s       $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    ctx->f12.fl = ctx->f4.fl;
L_80803930:
    // 0x80803930: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803934: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803938: lwc1        $f4, 0x5880($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5880);
    // 0x8080393C: sub.s       $f6, $f12, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f4.fl;
    // 0x80803940: mul.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f8.fl);
    // 0x80803944: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80803948: add.s       $f24, $f6, $f4
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f24.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x8080394C: add.s       $f6, $f28, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f6.fl = ctx->f28.fl + ctx->f18.fl;
    // 0x80803950: add.s       $f28, $f0, $f20
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f28.fl = ctx->f0.fl + ctx->f20.fl;
    // 0x80803954: lui         $a3, 0x8080
    ctx->r7 = S32(0X8080 << 16);
    // 0x80803958: lwc1        $f0, 0x5894($a3)
    ctx->f0.u32l = MEM_W(ctx->r7, 0X5894);
    // 0x8080395C: mul.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803960: sub.s       $f20, $f0, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f0.fl - ctx->f4.fl;
    // 0x80803964: swc1        $f20, 0x5894($a3)
    MEM_W(0X5894, ctx->r7) = ctx->f20.u32l;
    // 0x80803968: swc1        $f28, 0x587C($a0)
    MEM_W(0X587C, ctx->r4) = ctx->f28.u32l;
    // 0x8080396C: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803970: swc1        $f0, 0x5770($v1)
    MEM_W(0X5770, ctx->r3) = ctx->f0.u32l;
    // 0x80803974: swc1        $f6, 0x5774($a1)
    MEM_W(0X5774, ctx->r5) = ctx->f6.u32l;
    // 0x80803978: c.olt.s     $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f2.fl < ctx->f10.fl;
    // 0x8080397C: nop

    // 0x80803980: bc1t        L_80803990
    if (c1cs) {
        // 0x80803984: swc1        $f24, 0x5880($at)
        MEM_W(0X5880, ctx->r1) = ctx->f24.u32l;
            goto L_80803990;
    }
    // 0x80803984: swc1        $f24, 0x5880($at)
    MEM_W(0X5880, ctx->r1) = ctx->f24.u32l;
    // 0x80803988: j           L_80803994
    // 0x8080398C: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
        goto L_80803994;
    // 0x8080398C: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803990:
    // 0x80803990: add.s       $f0, $f2, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f22.fl;
L_80803994:
    // 0x80803994: lwc1        $f14, 0x5574($a2)
    ctx->f14.u32l = MEM_W(ctx->r6, 0X5574);
    // 0x80803998: c.olt.s     $f2, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f2.fl < ctx->f22.fl;
    // 0x8080399C: nop

    // 0x808039A0: bc1t        L_808039AC
    if (c1cs) {
        // 0x808039A4: nop
    
            goto L_808039AC;
    }
    // 0x808039A4: nop

    // 0x808039A8: add.s       $f0, $f2, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f26.fl;
L_808039AC:
    // 0x808039AC: c.ule.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x808039B0: nop

    // 0x808039B4: bc1t        L_808039C0
    if (c1cs) {
        // 0x808039B8: nop
    
            goto L_808039C0;
    }
    // 0x808039B8: nop

    // 0x808039BC: add.s       $f0, $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f26.fl;
L_808039C0:
    // 0x808039C0: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808039C4: add.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f30.fl;
    // 0x808039C8: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x808039CC: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x808039D0: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x808039D4: nop

    // 0x808039D8: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x808039DC: nop

    // 0x808039E0: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x808039E4: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x808039E8: nop

    // 0x808039EC: bc1f        L_80803A04
    if (!c1cs) {
        // 0x808039F0: nop
    
            goto L_80803A04;
    }
    // 0x808039F0: nop

    // 0x808039F4: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x808039F8: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x808039FC: nop

    // 0x80803A00: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803A04:
    // 0x80803A04: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803A08: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803A0C: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803A10: nop

    // 0x80803A14: bc1t        L_80803A24
    if (c1cs) {
        // 0x80803A18: nop
    
            goto L_80803A24;
    }
    // 0x80803A18: nop

    // 0x80803A1C: j           L_80803A28
    // 0x80803A20: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803A28;
    // 0x80803A20: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803A24:
    // 0x80803A24: add.s       $f8, $f0, $f22
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f22.fl;
L_80803A28:
    // 0x80803A28: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803A2C: nop

    // 0x80803A30: bc1t        L_80803A3C
    if (c1cs) {
        // 0x80803A34: nop
    
            goto L_80803A3C;
    }
    // 0x80803A34: nop

    // 0x80803A38: add.s       $f8, $f0, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f26.fl;
L_80803A3C:
    // 0x80803A3C: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803A40: sub.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f8.fl;
    // 0x80803A44: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80803A48: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803A4C: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80803A50: nop

    // 0x80803A54: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80803A58: nop

    // 0x80803A5C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80803A60: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80803A64: nop

    // 0x80803A68: bc1f        L_80803A80
    if (!c1cs) {
        // 0x80803A6C: nop
    
            goto L_80803A80;
    }
    // 0x80803A6C: nop

    // 0x80803A70: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80803A74: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80803A78: nop

    // 0x80803A7C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80803A80:
    // 0x80803A80: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80803A84: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803A88: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803A8C: nop

    // 0x80803A90: bc1t        L_80803AA0
    if (c1cs) {
        // 0x80803A94: swc1        $f8, 0x5878($v0)
        MEM_W(0X5878, ctx->r2) = ctx->f8.u32l;
            goto L_80803AA0;
    }
    // 0x80803A94: swc1        $f8, 0x5878($v0)
    MEM_W(0X5878, ctx->r2) = ctx->f8.u32l;
    // 0x80803A98: j           L_80803AA4
    // 0x80803A9C: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
        goto L_80803AA4;
    // 0x80803A9C: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
L_80803AA0:
    // 0x80803AA0: add.s       $f18, $f0, $f22
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f22.fl;
L_80803AA4:
    // 0x80803AA4: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80803AA8: nop

    // 0x80803AAC: bc1t        L_80803AB8
    if (c1cs) {
        // 0x80803AB0: nop
    
            goto L_80803AB8;
    }
    // 0x80803AB0: nop

    // 0x80803AB4: add.s       $f18, $f0, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f26.fl;
L_80803AB8:
    // 0x80803AB8: c.ule.s     $f18, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f18.fl <= ctx->f14.fl;
    // 0x80803ABC: nop

    // 0x80803AC0: bc1f        L_80803B0C
    if (!c1cs) {
        // 0x80803AC4: nop
    
            goto L_80803B0C;
    }
    // 0x80803AC4: nop

    // 0x80803AC8: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803ACC: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803AD0: nop

    // 0x80803AD4: bc1f        L_80803B24
    if (!c1cs) {
        // 0x80803AD8: nop
    
            goto L_80803B24;
    }
    // 0x80803AD8: nop

L_80803ADC:
    // 0x80803ADC: neg.s       $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = -ctx->f18.fl;
    // 0x80803AE0: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803AE4: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803AE8: nop

    // 0x80803AEC: bc1t        L_80803B38
    if (c1cs) {
        // 0x80803AF0: nop
    
            goto L_80803B38;
    }
    // 0x80803AF0: nop

L_80803AF4:
    // 0x80803AF4: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803AF8: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803AFC: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803B00: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803B04: j           L_80803C3C
    // 0x80803B08: nop

        goto L_80803C3C;
    // 0x80803B08: nop

L_80803B0C:
    // 0x80803B0C: add.s       $f18, $f18, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f26.fl;
    // 0x80803B10: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803B14: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80803B18: nop

    // 0x80803B1C: bc1t        L_80803ADC
    if (c1cs) {
        // 0x80803B20: nop
    
            goto L_80803ADC;
    }
    // 0x80803B20: nop

L_80803B24:
    // 0x80803B24: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80803B28: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x80803B2C: nop

    // 0x80803B30: bc1f        L_80803AF4
    if (!c1cs) {
        // 0x80803B34: nop
    
            goto L_80803AF4;
    }
    // 0x80803B34: nop

L_80803B38:
    // 0x80803B38: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
    // 0x80803B3C: sub.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f28.fl;
    // 0x80803B40: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803B44: nop

    // 0x80803B48: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803B4C: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80803B50: bc1f        L_80803B5C
    if (!c1cs) {
        // 0x80803B54: nop
    
            goto L_80803B5C;
    }
    // 0x80803B54: nop

    // 0x80803B58: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803B5C:
    // 0x80803B5C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B60: lwc1        $f2, 0x5598($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803B64: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803B68: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80803B6C: bc1f        L_80803C28
    if (!c1cs) {
        // 0x80803B70: nop
    
            goto L_80803C28;
    }
    // 0x80803B70: nop

    // 0x80803B74: sub.s       $f0, $f12, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f12.fl - ctx->f24.fl;
    // 0x80803B78: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803B7C: nop

    // 0x80803B80: bc1f        L_80803B8C
    if (!c1cs) {
        // 0x80803B84: nop
    
            goto L_80803B8C;
    }
    // 0x80803B84: nop

    // 0x80803B88: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803B8C:
    // 0x80803B8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B90: lwc1        $f2, 0x5598($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803B94: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803B98: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803B9C: bc1f        L_80803C38
    if (!c1cs) {
        // 0x80803BA0: nop
    
            goto L_80803C38;
    }
    // 0x80803BA0: nop

    // 0x80803BA4: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80803BA8: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80803BAC: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803BB0: nop

    // 0x80803BB4: bc1f        L_80803BC0
    if (!c1cs) {
        // 0x80803BB8: nop
    
            goto L_80803BC0;
    }
    // 0x80803BB8: nop

    // 0x80803BBC: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803BC0:
    // 0x80803BC0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BC4: lwc1        $f2, 0x54F0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X54F0);
    // 0x80803BC8: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803BCC: nop

    // 0x80803BD0: bc1f        L_80804C3C
    if (!c1cs) {
        // 0x80803BD4: nop
    
            goto L_80804C3C;
    }
    // 0x80803BD4: nop

    // 0x80803BD8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BDC: lwc1        $f0, 0x5598($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803BE0: c.ult.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80803BE4: nop

    // 0x80803BE8: bc1f        L_80804C48
    if (!c1cs) {
        // 0x80803BEC: nop
    
            goto L_80804C48;
    }
    // 0x80803BEC: nop

    // 0x80803BF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BF4: lwc1        $f0, 0x553C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X553C);
    // 0x80803BF8: c.ole.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl <= ctx->f0.fl;
    // 0x80803BFC: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803C00: bc1t        L_80803C3C
    if (c1cs) {
        // 0x80803C04: nop
    
            goto L_80803C3C;
    }
    // 0x80803C04: nop

    // 0x80803C08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C0C: sb          $zero, 0x5874($at)
    MEM_B(0X5874, ctx->r1) = 0;
L_80803C10:
    // 0x80803C10: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C14: sb          $zero, 0x5884($at)
    MEM_B(0X5884, ctx->r1) = 0;
    // 0x80803C18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C1C: lwc1        $f22, 0x5598($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803C20: j           L_80804BAC
    // 0x80803C24: nop

        goto L_80804BAC;
    // 0x80803C24: nop

L_80803C28:
    // 0x80803C28: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80803C2C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80803C30: j           L_80803C3C
    // 0x80803C34: nop

        goto L_80803C3C;
    // 0x80803C34: nop

L_80803C38:
    // 0x80803C38: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
L_80803C3C:
    // 0x80803C3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C40: lwc1        $f0, 0x54E4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54E4);
    // 0x80803C44: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x80803C48: mul.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80803C4C: mul.s       $f0, $f0, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f24.fl);
    // 0x80803C50: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803C54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C58: lwc1        $f10, 0x5584($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5584);
    // 0x80803C5C: div.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = DIV_S(ctx->f0.fl, ctx->f10.fl);
    // 0x80803C60: trunc.w.s   $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    ctx->f4.u32l = TRUNC_W_S(ctx->f8.fl);
    // 0x80803C64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C68: lwc1        $f12, 0x551C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x80803C6C: mfc1        $v0, $f4
    ctx->r2 = (int32_t)ctx->f4.u32l;
    // 0x80803C70: nop

    // 0x80803C74: mtc1        $v0, $f4
    ctx->f4.u32l = ctx->r2;
    // 0x80803C78: nop

    // 0x80803C7C: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
    // 0x80803C80: c.olt.s     $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f8.fl < ctx->f4.fl;
    // 0x80803C84: nop

    // 0x80803C88: bc1f        L_80803CA0
    if (!c1cs) {
        // 0x80803C8C: mtc1        $zero, $f6
        ctx->f6.u32l = 0;
            goto L_80803CA0;
    }
    // 0x80803C8C: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80803C90: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803C94: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x80803C98: nop

    // 0x80803C9C: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
L_80803CA0:
    // 0x80803CA0: mul.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x80803CA4: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80803CA8: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803CAC: nop

    // 0x80803CB0: bc1t        L_80803CC0
    if (c1cs) {
        // 0x80803CB4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803CC0;
    }
    // 0x80803CB4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803CB8: j           L_80803CC4
    // 0x80803CBC: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80803CC4;
    // 0x80803CBC: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80803CC0:
    // 0x80803CC0: add.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f10.fl;
L_80803CC4:
    // 0x80803CC4: lbu         $v0, 0x5890($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X5890);
    // 0x80803CC8: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803CCC: nop

    // 0x80803CD0: bc1t        L_80803CDC
    if (c1cs) {
        // 0x80803CD4: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80803CDC;
    }
    // 0x80803CD4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803CD8: add.s       $f8, $f0, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f12.fl;
L_80803CDC:
    // 0x80803CDC: swc1        $f8, 0x5878($v1)
    MEM_W(0X5878, ctx->r3) = ctx->f8.u32l;
    // 0x80803CE0: beq         $v0, $zero, L_80803E20
    if (ctx->r2 == 0) {
        // 0x80803CE4: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80803E20;
    }
    // 0x80803CE4: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x80803CE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CEC: lwc1        $f0, 0x588C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X588C);
    // 0x80803CF0: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x80803CF4: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x80803CF8: nop

    // 0x80803CFC: c.olt.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl < ctx->f14.fl;
    // 0x80803D00: nop

    // 0x80803D04: bc1f        L_80803D10
    if (!c1cs) {
        // 0x80803D08: nop
    
            goto L_80803D10;
    }
    // 0x80803D08: nop

    // 0x80803D0C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80803D10:
    // 0x80803D10: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D14: lwc1        $f4, 0x5520($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x80803D18: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80803D1C: nop

    // 0x80803D20: bc1f        L_80803E20
    if (!c1cs) {
        // 0x80803D24: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_80803E20;
    }
    // 0x80803D24: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x80803D28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D2C: lwc1        $f0, 0x54D8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54D8);
    // 0x80803D30: mul.s       $f0, $f24, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f0.fl);
    // 0x80803D34: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D38: lwc1        $f10, 0x5888($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5888);
    // 0x80803D3C: c.ole.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80803D40: nop

    // 0x80803D44: bc1t        L_80803DD8
    if (c1cs) {
        // 0x80803D48: sub.s       $f12, $f18, $f10
        CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
            goto L_80803DD8;
    }
    // 0x80803D48: sub.s       $f12, $f18, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
    // 0x80803D4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D50: lwc1        $f4, 0x5558($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80803D54: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80803D58: nop

    // 0x80803D5C: bc1t        L_80803D70
    if (c1cs) {
        // 0x80803D60: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803D70;
    }
    // 0x80803D60: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803D64: lwc1        $f14, 0x5598($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x80803D68: j           L_80803DD8
    // 0x80803D6C: nop

        goto L_80803DD8;
    // 0x80803D6C: nop

L_80803D70:
    // 0x80803D70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D74: lwc1        $f4, 0x54F8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X54F8);
    // 0x80803D78: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803D7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D80: lwc1        $f4, 0x5518($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x80803D84: div.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803D88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D8C: lwc1        $f14, 0x54D0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54D0);
    // 0x80803D90: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80803D94: lwc1        $f16, 0x5598($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x80803D98: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80803D9C: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80803DA0: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80803DA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DA8: lwc1        $f14, 0x5504($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x80803DAC: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80803DB0: mul.s       $f4, $f14, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f14.fl, ctx->f4.fl);
    // 0x80803DB4: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80803DB8: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803DBC: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x80803DC0: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803DC4: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803DC8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803DCC: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803DD0: div.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80803DD4: sub.s       $f14, $f16, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = ctx->f16.fl - ctx->f0.fl;
L_80803DD8:
    // 0x80803DD8: mul.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803DDC: add.s       $f0, $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f10.fl;
    // 0x80803DE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DE4: lwc1        $f4, 0x5520($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5520);
    // 0x80803DE8: add.s       $f10, $f18, $f4
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f10.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80803DEC: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x80803DF0: nop

    // 0x80803DF4: bc1f        L_80803E00
    if (!c1cs) {
        // 0x80803DF8: nop
    
            goto L_80803E00;
    }
    // 0x80803DF8: nop

    // 0x80803DFC: mov.s       $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    ctx->f10.fl = ctx->f0.fl;
L_80803E00:
    // 0x80803E00: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E04: lwc1        $f4, 0x5548($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5548);
    // 0x80803E08: add.s       $f2, $f18, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80803E0C: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803E10: nop

    // 0x80803E14: bc1t        L_80803E20
    if (c1cs) {
        // 0x80803E18: nop
    
            goto L_80803E20;
    }
    // 0x80803E18: nop

    // 0x80803E1C: mov.s       $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    ctx->f2.fl = ctx->f10.fl;
L_80803E20:
    // 0x80803E20: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80803E24: sub.s       $f12, $f8, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80803E28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E2C: lwc1        $f10, 0x5584($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5584);
    // 0x80803E30: div.s       $f4, $f12, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80803E34: trunc.w.s   $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80803E38: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
    // 0x80803E3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E40: mtc1        $v0, $f0
    ctx->f0.u32l = ctx->r2;
    // 0x80803E44: nop

    // 0x80803E48: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
    // 0x80803E4C: lwc1        $f8, 0x551C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X551C);
    // 0x80803E50: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803E54: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803E58: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803E5C: c.olt.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl < ctx->f0.fl;
    // 0x80803E60: nop

    // 0x80803E64: bc1f        L_80803E7C
    if (!c1cs) {
        // 0x80803E68: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80803E7C;
    }
    // 0x80803E68: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80803E6C: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803E70: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x80803E74: nop

    // 0x80803E78: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
L_80803E7C:
    // 0x80803E7C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803E80: swc1        $f18, 0x588C($a2)
    MEM_W(0X588C, ctx->r6) = ctx->f18.u32l;
    // 0x80803E84: swc1        $f2, 0x5888($a0)
    MEM_W(0X5888, ctx->r4) = ctx->f2.u32l;
    // 0x80803E88: sb          $a1, 0x5890($v1)
    MEM_B(0X5890, ctx->r3) = ctx->r5;
    // 0x80803E8C: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803E90: add.s       $f0, $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f12.fl;
    // 0x80803E94: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80803E98: nop

    // 0x80803E9C: bc1t        L_80803EAC
    if (c1cs) {
        // 0x80803EA0: swc1        $f2, 0x40($sp)
        MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
            goto L_80803EAC;
    }
    // 0x80803EA0: swc1        $f2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
    // 0x80803EA4: j           L_80803EB0
    // 0x80803EA8: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
        goto L_80803EB0;
    // 0x80803EA8: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
L_80803EAC:
    // 0x80803EAC: add.s       $f4, $f0, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f10.fl;
L_80803EB0:
    // 0x80803EB0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803EB4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803EB8: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803EBC: lwc1        $f16, 0x5574($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5574);
    // 0x80803EC0: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80803EC4: nop

    // 0x80803EC8: bc1t        L_80803ED4
    if (c1cs) {
        // 0x80803ECC: lui         $a2, 0x8080
        ctx->r6 = S32(0X8080 << 16);
            goto L_80803ED4;
    }
    // 0x80803ECC: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803ED0: add.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f8.fl;
L_80803ED4:
    // 0x80803ED4: lwc1        $f10, 0x54DC($a2)
    ctx->f10.u32l = MEM_W(ctx->r6, 0X54DC);
    // 0x80803ED8: lwc1        $f14, 0x54C8($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X54C8);
    // 0x80803EDC: lwc1        $f12, 0x555C($a1)
    ctx->f12.u32l = MEM_W(ctx->r5, 0X555C);
    // 0x80803EE0: lwc1        $f18, 0x5590($v1)
    ctx->f18.u32l = MEM_W(ctx->r3, 0X5590);
    // 0x80803EE4: c.ule.s     $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f4.fl <= ctx->f16.fl;
    // 0x80803EE8: nop

    // 0x80803EEC: bc1t        L_80803EF8
    if (c1cs) {
        // 0x80803EF0: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803EF8;
    }
    // 0x80803EF0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803EF4: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
L_80803EF8:
    // 0x80803EF8: lwc1        $f0, 0x54C0($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X54C0);
    // 0x80803EFC: mul.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f18.fl);
    // 0x80803F00: add.s       $f8, $f4, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803F04: add.s       $f14, $f8, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803F08: div.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f14.fl, ctx->f10.fl);
    // 0x80803F0C: trunc.w.s   $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    ctx->f10.u32l = TRUNC_W_S(ctx->f14.fl);
    // 0x80803F10: mfc1        $v0, $f10
    ctx->r2 = (int32_t)ctx->f10.u32l;
    // 0x80803F14: nop

    // 0x80803F18: mtc1        $v0, $f10
    ctx->f10.u32l = ctx->r2;
    // 0x80803F1C: nop

    // 0x80803F20: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
    // 0x80803F24: c.olt.s     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f14.fl < ctx->f10.fl;
    // 0x80803F28: nop

    // 0x80803F2C: bc1f        L_80803F44
    if (!c1cs) {
        // 0x80803F30: nop
    
            goto L_80803F44;
    }
    // 0x80803F30: nop

    // 0x80803F34: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80803F38: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80803F3C: nop

    // 0x80803F40: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
L_80803F44:
    // 0x80803F44: mul.s       $f0, $f10, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f10.fl, ctx->f0.fl);
    // 0x80803F48: add.s       $f10, $f0, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803F4C: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80803F50: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x80803F54: bc1t        L_80803F74
    if (c1cs) {
        // 0x80803F58: swc1        $f6, 0x30($sp)
        MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
            goto L_80803F74;
    }
    // 0x80803F58: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803F5C: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803F60: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80803F64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F68: lwc1        $f0, 0x54C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x80803F6C: j           L_80803FAC
    // 0x80803F70: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80803FAC;
    // 0x80803F70: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80803F74:
    // 0x80803F74: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F78: lwc1        $f0, 0x55A4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x80803F7C: c.ult.s     $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f10.fl < ctx->f0.fl;
    // 0x80803F80: nop

    // 0x80803F84: bc1f        L_80803FA4
    if (!c1cs) {
        // 0x80803F88: nop
    
            goto L_80803FA4;
    }
    // 0x80803F88: nop

    // 0x80803F8C: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803F90: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80803F94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F98: lwc1        $f0, 0x54FC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x80803F9C: j           L_80803FAC
    // 0x80803FA0: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80803FAC;
    // 0x80803FA0: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80803FA4:
    // 0x80803FA4: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80803FA8: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
L_80803FAC:
    // 0x80803FAC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803FB0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FB4: lwc1        $f0, 0x54C8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x80803FB8: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80803FBC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FC0: lwc1        $f8, 0x54DC($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X54DC);
    // 0x80803FC4: div.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80803FC8: trunc.w.s   $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80803FCC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FD0: lwc1        $f12, 0x54C4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54C4);
    // 0x80803FD4: mul.s       $f14, $f10, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80803FD8: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x80803FDC: div.s       $f8, $f14, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80803FE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FE4: lwc1        $f12, 0x5598($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80803FE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FEC: lwc1        $f16, 0x5538($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80803FF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FF4: add.s       $f18, $f8, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f8.fl + ctx->f12.fl;
    // 0x80803FF8: mtc1        $v1, $f26
    ctx->f26.u32l = ctx->r3;
    // 0x80803FFC: nop

    // 0x80804000: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804004: lwc1        $f8, 0x5594($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x80804008: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080400C: lwc1        $f20, 0x5568($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x80804010: div.s       $f20, $f14, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = DIV_S(ctx->f14.fl, ctx->f20.fl);
    // 0x80804014: div.s       $f22, $f14, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f22.fl = DIV_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804018: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080401C: lwc1        $f30, 0x54C0($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X54C0);
    // 0x80804020: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804024: lwc1        $f24, 0x555C($at)
    ctx->f24.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80804028: c.olt.s     $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f0.fl < ctx->f26.fl;
    // 0x8080402C: nop

    // 0x80804030: bc1t        L_80804044
    if (c1cs) {
        // 0x80804034: div.s       $f28, $f14, $f8
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
            goto L_80804044;
    }
    // 0x80804034: div.s       $f28, $f14, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
    // 0x80804038: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080403C: j           L_80804058
    // 0x80804040: nop

        goto L_80804058;
    // 0x80804040: nop

L_80804044:
    // 0x80804044: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804048: mtc1        $at, $f26
    ctx->f26.u32l = ctx->r1;
    // 0x8080404C: nop

    // 0x80804050: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804054: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
L_80804058:
    // 0x80804058: mul.s       $f14, $f2, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x8080405C: lwc1        $f16, 0x5504($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5504);
    // 0x80804060: lwc1        $f0, 0x44($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804064: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80804068: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x8080406C: lwc1        $f2, 0x40($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804070: sub.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f2.fl;
    // 0x80804074: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x80804078: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080407C: lwc1        $f8, 0x38($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80804080: sub.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80804084: mul.s       $f26, $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f26.fl = MUL_S(ctx->f26.fl, ctx->f30.fl);
    // 0x80804088: add.s       $f4, $f26, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f26.fl + ctx->f4.fl;
    // 0x8080408C: mul.s       $f18, $f28, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f28.fl, ctx->f18.fl);
    // 0x80804090: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804094: mul.s       $f18, $f22, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f22.fl, ctx->f18.fl);
    // 0x80804098: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x8080409C: mul.s       $f18, $f20, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f20.fl, ctx->f18.fl);
    // 0x808040A0: add.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x808040A4: c.ole.s     $f4, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f4.fl <= ctx->f24.fl;
    // 0x808040A8: nop

    // 0x808040AC: bc1t        L_808040D0
    if (c1cs) {
        // 0x808040B0: mul.s       $f10, $f10, $f12
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
            goto L_808040D0;
    }
    // 0x808040B0: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808040B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040B8: lwc1        $f12, 0x54C8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x808040BC: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808040C0: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808040C4: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808040C8: j           L_80804108
    // 0x808040CC: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_80804108;
    // 0x808040CC: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_808040D0:
    // 0x808040D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040D4: lwc1        $f12, 0x55A4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x808040D8: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x808040DC: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808040E0: bc1f        L_80804100
    if (!c1cs) {
        // 0x808040E4: nop
    
            goto L_80804100;
    }
    // 0x808040E4: nop

    // 0x808040E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040EC: lwc1        $f12, 0x54FC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808040F0: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808040F4: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808040F8: j           L_80804108
    // 0x808040FC: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_80804108;
    // 0x808040FC: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804100:
    // 0x80804100: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804104: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
L_80804108:
    // 0x80804108: mul.s       $f12, $f14, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x8080410C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804110: lwc1        $f14, 0x5594($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x80804114: mul.s       $f16, $f4, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804118: div.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f16.fl, ctx->f14.fl);
    // 0x8080411C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804120: lwc1        $f18, 0x54C4($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X54C4);
    // 0x80804124: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804128: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080412C: lwc1        $f20, 0x5598($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80804130: add.s       $f18, $f18, $f20
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f20.fl;
    // 0x80804134: mul.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f18.fl);
    // 0x80804138: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080413C: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804140: lwc1        $f18, 0x5538($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80804144: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804148: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080414C: lwc1        $f22, 0x5568($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x80804150: mul.s       $f14, $f18, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f18.fl, ctx->f14.fl);
    // 0x80804154: mul.s       $f18, $f6, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f18.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x80804158: div.s       $f16, $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f16.fl = DIV_S(ctx->f16.fl, ctx->f22.fl);
    // 0x8080415C: mul.s       $f22, $f0, $f10
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f10.fl);
    // 0x80804160: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804164: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804168: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x8080416C: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804170: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80804174: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804178: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x8080417C: mul.s       $f14, $f0, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804180: mul.s       $f4, $f6, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804184: add.s       $f6, $f22, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f22.fl + ctx->f4.fl;
    // 0x80804188: mul.s       $f4, $f6, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x8080418C: add.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f14.fl;
    // 0x80804190: c.ule.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804194: nop

    // 0x80804198: bc1f        L_808041A8
    if (!c1cs) {
        // 0x8080419C: mul.s       $f10, $f8, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
            goto L_808041A8;
    }
    // 0x8080419C: mul.s       $f10, $f8, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x808041A0: j           L_808041AC
    // 0x808041A4: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
        goto L_808041AC;
    // 0x808041A4: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
L_808041A8:
    // 0x808041A8: sqrt.s      $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = sqrtf(ctx->f4.fl);
L_808041AC:
    // 0x808041AC: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x808041B0: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808041B4: mul.s       $f14, $f4, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x808041B8: add.s       $f10, $f14, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x808041BC: c.ule.s     $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f10.fl <= ctx->f2.fl;
    // 0x808041C0: nop

    // 0x808041C4: bc1f        L_808041D4
    if (!c1cs) {
        // 0x808041C8: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808041D4;
    }
    // 0x808041C8: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808041CC: j           L_808041D8
    // 0x808041D0: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
        goto L_808041D8;
    // 0x808041D0: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
L_808041D4:
    // 0x808041D4: sqrt.s      $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = sqrtf(ctx->f10.fl);
L_808041D8:
    // 0x808041D8: c.ole.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x808041DC: nop

    // 0x808041E0: bc1t        L_80804224
    if (c1cs) {
        // 0x808041E4: lwc1        $f14, 0x5894($v0)
        ctx->f14.u32l = MEM_W(ctx->r2, 0X5894);
            goto L_80804224;
    }
    // 0x808041E4: lwc1        $f14, 0x5894($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5894);
    // 0x808041E8: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x808041EC: nop

    // 0x808041F0: c.ole.s     $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f14.fl <= ctx->f2.fl;
    // 0x808041F4: nop

    // 0x808041F8: bc1t        L_80804224
    if (c1cs) {
        // 0x808041FC: nop
    
            goto L_80804224;
    }
    // 0x808041FC: nop

    // 0x80804200: c.olt.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x80804204: nop

    // 0x80804208: bc1t        L_80804214
    if (c1cs) {
        // 0x8080420C: mov.s       $f2, $f12
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
            goto L_80804214;
    }
    // 0x8080420C: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
    // 0x80804210: mov.s       $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    ctx->f2.fl = ctx->f14.fl;
L_80804214:
    // 0x80804214: sub.s       $f14, $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f14.fl - ctx->f2.fl;
    // 0x80804218: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080421C: swc1        $f14, 0x5894($at)
    MEM_W(0X5894, ctx->r1) = ctx->f14.u32l;
    // 0x80804220: sub.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f2.fl;
L_80804224:
    // 0x80804224: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804228: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x8080422C: nop

    // 0x80804230: c.ult.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl < ctx->f8.fl;
    // 0x80804234: nop

    // 0x80804238: bc1f        L_80804280
    if (!c1cs) {
        // 0x8080423C: lwc1        $f2, 0x5770($at)
        ctx->f2.u32l = MEM_W(ctx->r1, 0X5770);
            goto L_80804280;
    }
    // 0x8080423C: lwc1        $f2, 0x5770($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5770);
    // 0x80804240: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804244: lwc1        $f16, 0x5598($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80804248: c.ole.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl <= ctx->f16.fl;
    // 0x8080424C: nop

    // 0x80804250: bc1t        L_80804280
    if (c1cs) {
        // 0x80804254: nop
    
            goto L_80804280;
    }
    // 0x80804254: nop

    // 0x80804258: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x8080425C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804260: lwc1        $f18, 0x5528($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5528);
    // 0x80804264: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804268: c.ule.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl <= ctx->f18.fl;
    // 0x8080426C: nop

    // 0x80804270: bc1f        L_808042CC
    if (!c1cs) {
        // 0x80804274: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_808042CC;
    }
    // 0x80804274: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x80804278: j           L_808042CC
    // 0x8080427C: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
        goto L_808042CC;
    // 0x8080427C: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_80804280:
    // 0x80804280: c.ole.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl <= ctx->f8.fl;
    // 0x80804284: nop

    // 0x80804288: bc1t        L_808042E8
    if (c1cs) {
        // 0x8080428C: nop
    
            goto L_808042E8;
    }
    // 0x8080428C: nop

    // 0x80804290: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804294: lwc1        $f16, 0x5598($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80804298: c.ult.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl < ctx->f16.fl;
    // 0x8080429C: nop

    // 0x808042A0: bc1f        L_808042E8
    if (!c1cs) {
        // 0x808042A4: nop
    
            goto L_808042E8;
    }
    // 0x808042A4: nop

    // 0x808042A8: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x808042AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042B0: lwc1        $f18, 0x5528($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5528);
    // 0x808042B4: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808042B8: c.olt.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl < ctx->f18.fl;
    // 0x808042BC: nop

    // 0x808042C0: bc1t        L_808042CC
    if (c1cs) {
        // 0x808042C4: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_808042CC;
    }
    // 0x808042C4: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x808042C8: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_808042CC:
    // 0x808042CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042D0: lwc1        $f18, 0x5528($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5528);
    // 0x808042D4: mul.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808042D8: add.s       $f2, $f18, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f2.fl;
    // 0x808042DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042E0: swc1        $f2, 0x5770($at)
    MEM_W(0X5770, ctx->r1) = ctx->f2.u32l;
    // 0x808042E4: sub.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f16.fl;
L_808042E8:
    // 0x808042E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042EC: lwc1        $f16, 0x587C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X587C);
    // 0x808042F0: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x808042F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808042F8: lwc1        $f30, 0x557C($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X557C);
    // 0x808042FC: c.ult.s     $f12, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f12.fl < ctx->f30.fl;
    // 0x80804300: nop

    // 0x80804304: bc1f        L_80804328
    if (!c1cs) {
        // 0x80804308: swc1        $f8, 0x38($sp)
        MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
            goto L_80804328;
    }
    // 0x80804308: swc1        $f8, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
    // 0x8080430C: sub.s       $f12, $f30, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f30.fl - ctx->f12.fl;
    // 0x80804310: add.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x80804314: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804318: swc1        $f12, 0x5894($at)
    MEM_W(0X5894, ctx->r1) = ctx->f12.u32l;
    // 0x8080431C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804320: j           L_808043B0
    // 0x80804324: nop

        goto L_808043B0;
    // 0x80804324: nop

L_80804328:
    // 0x80804328: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080432C: lwc1        $f14, 0x55AC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x80804330: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804334: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804338: bc1t        L_808043AC
    if (c1cs) {
        // 0x8080433C: nop
    
            goto L_808043AC;
    }
    // 0x8080433C: nop

    // 0x80804340: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804344: lwc1        $f14, 0x558C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X558C);
    // 0x80804348: add.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f14.fl;
    // 0x8080434C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804350: lwc1        $f14, 0x5528($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5528);
    // 0x80804354: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804358: add.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f2.fl;
    // 0x8080435C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804360: lwc1        $f2, 0x54E8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X54E8);
    // 0x80804364: c.ule.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x80804368: nop

    // 0x8080436C: bc1f        L_80804378
    if (!c1cs) {
        // 0x80804370: nop
    
            goto L_80804378;
    }
    // 0x80804370: nop

    // 0x80804374: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804378:
    // 0x80804378: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080437C: lwc1        $f12, 0x54D0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54D0);
    // 0x80804380: c.ult.s     $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f2.fl < ctx->f12.fl;
    // 0x80804384: nop

    // 0x80804388: bc1f        L_80804394
    if (!c1cs) {
        // 0x8080438C: nop
    
            goto L_80804394;
    }
    // 0x8080438C: nop

    // 0x80804390: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804394:
    // 0x80804394: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804398: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080439C: swc1        $f2, 0x5770($v0)
    MEM_W(0X5770, ctx->r2) = ctx->f2.u32l;
    // 0x808043A0: lwc1        $f30, 0x55AC($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X55AC);
    // 0x808043A4: j           L_808043B0
    // 0x808043A8: nop

        goto L_808043B0;
    // 0x808043A8: nop

L_808043AC:
    // 0x808043AC: mov.s       $f30, $f12
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    ctx->f30.fl = ctx->f12.fl;
L_808043B0:
    // 0x808043B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043B4: swc1        $f30, 0x587C($at)
    MEM_W(0X587C, ctx->r1) = ctx->f30.u32l;
    // 0x808043B8: add.s       $f26, $f24, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f24.fl + ctx->f0.fl;
    // 0x808043BC: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808043C0: add.s       $f24, $f16, $f8
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f24.fl = ctx->f16.fl + ctx->f8.fl;
    // 0x808043C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043C8: lwc1        $f8, 0x5598($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808043CC: c.ole.s     $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f4.fl <= ctx->f8.fl;
    // 0x808043D0: nop

    // 0x808043D4: bc1t        L_8080462C
    if (c1cs) {
        // 0x808043D8: add.s       $f22, $f28, $f6
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_8080462C;
    }
    // 0x808043D8: add.s       $f22, $f28, $f6
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x808043DC: c.ole.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x808043E0: nop

    // 0x808043E4: bc1t        L_8080462C
    if (c1cs) {
        // 0x808043E8: nop
    
            goto L_8080462C;
    }
    // 0x808043E8: nop

    // 0x808043EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043F0: lwc1        $f8, 0x5590($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5590);
    // 0x808043F4: mul.s       $f8, $f30, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f30.fl, ctx->f8.fl);
    // 0x808043F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043FC: lwc1        $f14, 0x555C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80804400: add.s       $f12, $f8, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80804404: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804408: lwc1        $f16, 0x54C8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x8080440C: add.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804410: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804414: lwc1        $f18, 0x54DC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X54DC);
    // 0x80804418: div.s       $f20, $f16, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f20.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x8080441C: trunc.w.s   $f16, $f20
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    ctx->f16.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804420: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804424: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x80804428: lwc1        $f16, 0x54C0($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X54C0);
    // 0x8080442C: mtc1        $v0, $f18
    ctx->f18.u32l = ctx->r2;
    // 0x80804430: nop

    // 0x80804434: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
    // 0x80804438: c.olt.s     $f20, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f20.fl < ctx->f18.fl;
    // 0x8080443C: nop

    // 0x80804440: bc1f        L_80804458
    if (!c1cs) {
        // 0x80804444: nop
    
            goto L_80804458;
    }
    // 0x80804444: nop

    // 0x80804448: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x8080444C: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80804450: nop

    // 0x80804454: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
L_80804458:
    // 0x80804458: mul.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f18.fl, ctx->f16.fl);
    // 0x8080445C: add.s       $f12, $f16, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f12.fl;
    // 0x80804460: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804464: nop

    // 0x80804468: bc1t        L_80804480
    if (c1cs) {
        // 0x8080446C: nop
    
            goto L_80804480;
    }
    // 0x8080446C: nop

    // 0x80804470: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804474: lwc1        $f14, 0x54C8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x80804478: j           L_808044A4
    // 0x8080447C: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
        goto L_808044A4;
    // 0x8080447C: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804480:
    // 0x80804480: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804484: lwc1        $f14, 0x55A4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x80804488: c.ult.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x8080448C: nop

    // 0x80804490: bc1f        L_808044A4
    if (!c1cs) {
        // 0x80804494: nop
    
            goto L_808044A4;
    }
    // 0x80804494: nop

    // 0x80804498: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080449C: lwc1        $f14, 0x54FC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808044A0: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_808044A4:
    // 0x808044A4: mul.s       $f2, $f10, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f10.fl, ctx->f2.fl);
    // 0x808044A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044AC: lwc1        $f10, 0x5594($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x808044B0: mul.s       $f18, $f12, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808044B4: div.s       $f14, $f18, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x808044B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044BC: lwc1        $f10, 0x54C4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X54C4);
    // 0x808044C0: div.s       $f16, $f18, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x808044C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044C8: lwc1        $f10, 0x5598($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808044CC: add.s       $f16, $f16, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f10.fl;
    // 0x808044D0: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808044D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044D8: lwc1        $f16, 0x54C8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x808044DC: add.s       $f16, $f8, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f8.fl + ctx->f16.fl;
    // 0x808044E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044E4: lwc1        $f20, 0x54DC($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X54DC);
    // 0x808044E8: div.s       $f26, $f16, $f20
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f26.fl = DIV_S(ctx->f16.fl, ctx->f20.fl);
    // 0x808044EC: add.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x808044F0: trunc.w.s   $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.u32l = TRUNC_W_S(ctx->f26.fl);
    // 0x808044F4: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x808044F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044FC: lwc1        $f16, 0x5538($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x80804500: div.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f16.fl);
    // 0x80804504: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804508: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080450C: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804510: mtc1        $v0, $f24
    ctx->f24.u32l = ctx->r2;
    // 0x80804514: nop

    // 0x80804518: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
    // 0x8080451C: lwc1        $f20, 0x54C0($v1)
    ctx->f20.u32l = MEM_W(ctx->r3, 0X54C0);
    // 0x80804520: lwc1        $f22, 0x5568($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x80804524: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804528: div.s       $f22, $f18, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = DIV_S(ctx->f18.fl, ctx->f22.fl);
    // 0x8080452C: lwc1        $f18, 0x555C($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X555C);
    // 0x80804530: c.olt.s     $f26, $f24
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f26.fl < ctx->f24.fl;
    // 0x80804534: nop

    // 0x80804538: bc1f        L_80804550
    if (!c1cs) {
        // 0x8080453C: div.s       $f16, $f6, $f4
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
            goto L_80804550;
    }
    // 0x8080453C: div.s       $f16, $f6, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804540: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804544: mtc1        $at, $f24
    ctx->f24.u32l = ctx->r1;
    // 0x80804548: nop

    // 0x8080454C: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
L_80804550:
    // 0x80804550: mul.s       $f6, $f24, $f20
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f6.fl = MUL_S(ctx->f24.fl, ctx->f20.fl);
    // 0x80804554: add.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f8.fl;
    // 0x80804558: add.s       $f8, $f14, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x8080455C: mul.s       $f8, $f22, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f22.fl, ctx->f8.fl);
    // 0x80804560: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804564: mul.s       $f8, $f12, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f12.fl, ctx->f8.fl);
    // 0x80804568: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x8080456C: c.ole.s     $f6, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f6.fl <= ctx->f18.fl;
    // 0x80804570: nop

    // 0x80804574: bc1t        L_80804590
    if (c1cs) {
        // 0x80804578: mul.s       $f10, $f16, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
            goto L_80804590;
    }
    // 0x80804578: mul.s       $f10, $f16, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
    // 0x8080457C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804580: lwc1        $f12, 0x54C8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54C8);
    // 0x80804584: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804588: j           L_808045B4
    // 0x8080458C: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
        goto L_808045B4;
    // 0x8080458C: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804590:
    // 0x80804590: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804594: lwc1        $f12, 0x55A4($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X55A4);
    // 0x80804598: c.ult.s     $f6, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f6.fl < ctx->f12.fl;
    // 0x8080459C: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808045A0: bc1f        L_808045B4
    if (!c1cs) {
        // 0x808045A4: nop
    
            goto L_808045B4;
    }
    // 0x808045A4: nop

    // 0x808045A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045AC: lwc1        $f12, 0x54FC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54FC);
    // 0x808045B0: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_808045B4:
    // 0x808045B4: add.s       $f22, $f10, $f28
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f22.fl = ctx->f10.fl + ctx->f28.fl;
    // 0x808045B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045BC: lwc1        $f10, 0x5594($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5594);
    // 0x808045C0: mul.s       $f12, $f6, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f12.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x808045C4: div.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x808045C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045CC: lwc1        $f14, 0x54C4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54C4);
    // 0x808045D0: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808045D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045D8: lwc1        $f16, 0x5598($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808045DC: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x808045E0: mul.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x808045E4: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x808045E8: div.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808045EC: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808045F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045F4: lwc1        $f4, 0x5538($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5538);
    // 0x808045F8: div.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f4.fl);
    // 0x808045FC: mul.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f10.fl);
    // 0x80804600: add.s       $f26, $f0, $f18
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f26.fl = ctx->f0.fl + ctx->f18.fl;
    // 0x80804604: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804608: lwc1        $f0, 0x5568($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5568);
    // 0x8080460C: div.s       $f0, $f12, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f0.fl);
    // 0x80804610: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80804614: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804618: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x8080461C: mul.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80804620: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80804624: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804628: add.s       $f24, $f0, $f16
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f24.fl = ctx->f0.fl + ctx->f16.fl;
L_8080462C:
    // 0x8080462C: swc1        $f30, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f30.u32l;
    // 0x80804630: swc1        $f28, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f28.u32l;
    // 0x80804634: swc1        $f16, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f16.u32l;
    // 0x80804638: lwc1        $f20, 0x44($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080463C: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x80804640: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804644: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804648: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x8080464C: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804650: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804654: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804658: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x8080465C: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804660: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804664: ori         $s1, $at, 0x20
    ctx->r17 = ctx->r1 | 0X20;
    // 0x80804668: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x8080466C: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804670: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804674: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    // 0x80804678: jal         0x80000000
    // 0x8080467C: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    func_800FAB50(rdram, ctx);
        goto after_7;
    // 0x8080467C: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    after_7:
    // 0x80804680: beq         $v0, $zero, L_808046FC
    if (ctx->r2 == 0) {
        // 0x80804684: nop
    
            goto L_808046FC;
    }
    // 0x80804684: nop

    // 0x80804688: mov.s       $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    ctx->f0.fl = ctx->f28.fl;
    // 0x8080468C: lwc1        $f2, 0x68($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X68);
    // 0x80804690: swc1        $f2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f2.u32l;
    // 0x80804694: lwc1        $f28, 0x64($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804698: lwc1        $f2, 0x60($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X60);
    // 0x8080469C: swc1        $f2, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f2.u32l;
    // 0x808046A0: swc1        $f0, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f0.u32l;
    // 0x808046A4: swc1        $f30, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f30.u32l;
    // 0x808046A8: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x808046AC: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x808046B0: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x808046B4: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x808046B8: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x808046BC: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x808046C0: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x808046C4: lui         $at, 0x4140
    ctx->r1 = S32(0X4140 << 16);
    // 0x808046C8: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x808046CC: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x808046D0: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x808046D4: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x808046D8: jal         0x80000000
    // 0x808046DC: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    func_800FAB50(rdram, ctx);
        goto after_8;
    // 0x808046DC: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    after_8:
    // 0x808046E0: bne         $v0, $zero, L_8080470C
    if (ctx->r2 != 0) {
        // 0x808046E4: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080470C;
    }
    // 0x808046E4: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808046E8: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x808046EC: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x808046F0: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x808046F4: j           L_8080470C
    // 0x808046F8: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
        goto L_8080470C;
    // 0x808046F8: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_808046FC:
    // 0x808046FC: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804700: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804704: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804708: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_8080470C:
    // 0x8080470C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804710: sub.s       $f2, $f24, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f24.fl - ctx->f16.fl;
    // 0x80804714: mul.s       $f4, $f2, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80804718: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080471C: sub.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f22.fl - ctx->f0.fl;
    // 0x80804720: mul.s       $f6, $f0, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804724: add.s       $f6, $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x80804728: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x8080472C: sub.s       $f4, $f26, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f26.fl - ctx->f24.fl;
    // 0x80804730: mul.s       $f8, $f4, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f8.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804734: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804738: lwc1        $f26, 0x38($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X38);
    // 0x8080473C: c.ule.s     $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f6.fl <= ctx->f26.fl;
    // 0x80804740: lwc1        $f30, 0x3C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804744: bc1t        L_80804750
    if (c1cs) {
        // 0x80804748: nop
    
            goto L_80804750;
    }
    // 0x80804748: nop

    // 0x8080474C: sqrt.s      $f26, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = sqrtf(ctx->f6.fl);
L_80804750:
    // 0x80804750: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804754: lwc1        $f22, 0x5598($v0)
    ctx->f22.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x80804758: c.ule.s     $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f26.fl <= ctx->f22.fl;
    // 0x8080475C: nop

    // 0x80804760: bc1t        L_80804780
    if (c1cs) {
        // 0x80804764: nop
    
            goto L_80804780;
    }
    // 0x80804764: nop

    // 0x80804768: beq         $v1, $zero, L_8080479C
    if (ctx->r3 == 0) {
        // 0x8080476C: nop
    
            goto L_8080479C;
    }
    // 0x8080476C: nop

    // 0x80804770: lwc1        $f10, 0x5598($v0)
    ctx->f10.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x80804774: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804778: j           L_80804804
    // 0x8080477C: nop

        goto L_80804804;
    // 0x8080477C: nop

L_80804780:
    // 0x80804780: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804784: lui         $v0, 0x3F80
    ctx->r2 = S32(0X3F80 << 16);
    // 0x80804788: sw          $v0, 0x5774($at)
    MEM_W(0X5774, ctx->r1) = ctx->r2;
    // 0x8080478C: lwc1        $f24, 0x30($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804790: lwc1        $f20, 0x2C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80804794: j           L_80804A30
    // 0x80804798: nop

        goto L_80804A30;
    // 0x80804798: nop

L_8080479C:
    // 0x8080479C: sub.s       $f6, $f28, $f16
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f6.fl = ctx->f28.fl - ctx->f16.fl;
    // 0x808047A0: mul.s       $f6, $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x808047A4: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808047A8: lwc1        $f8, 0x2C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808047AC: sub.s       $f8, $f8, $f20
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f20.fl;
    // 0x808047B0: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x808047B4: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x808047B8: lwc1        $f8, 0x30($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808047BC: sub.s       $f8, $f8, $f24
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f24.fl;
    // 0x808047C0: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x808047C4: add.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x808047C8: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x808047CC: nop

    // 0x808047D0: c.ule.s     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f8.fl <= ctx->f6.fl;
    // 0x808047D4: nop

    // 0x808047D8: bc1t        L_808047E4
    if (c1cs) {
        // 0x808047DC: nop
    
            goto L_808047E4;
    }
    // 0x808047DC: nop

    // 0x808047E0: sqrt.s      $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = sqrtf(ctx->f8.fl);
L_808047E4:
    // 0x808047E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047E8: div.s       $f6, $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f6.fl = DIV_S(ctx->f6.fl, ctx->f26.fl);
    // 0x808047EC: lwc1        $f10, 0x5598($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808047F0: c.ule.s     $f6, $f10
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f6.fl <= ctx->f10.fl;
    // 0x808047F4: nop

    // 0x808047F8: bc1f        L_80804804
    if (!c1cs) {
        // 0x808047FC: nop
    
            goto L_80804804;
    }
    // 0x808047FC: nop

    // 0x80804800: mov.s       $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    ctx->f10.fl = ctx->f6.fl;
L_80804804:
    // 0x80804804: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804808: lwc1        $f6, 0x5774($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5774);
    // 0x8080480C: c.ult.s     $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f10.fl < ctx->f6.fl;
    // 0x80804810: nop

    // 0x80804814: bc1f        L_80804868
    if (!c1cs) {
        // 0x80804818: sub.s       $f8, $f10, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
            goto L_80804868;
    }
    // 0x80804818: sub.s       $f8, $f10, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
    // 0x8080481C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804820: lwc1        $f12, 0x5580($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5580);
    // 0x80804824: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804828: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x8080482C: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x80804830: nop

    // 0x80804834: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804838: nop

    // 0x8080483C: bc1t        L_80804920
    if (c1cs) {
        // 0x80804840: nop
    
            goto L_80804920;
    }
    // 0x80804840: nop

    // 0x80804844: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804848: lwc1        $f14, 0x5558($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x8080484C: c.ule.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804850: nop

    // 0x80804854: bc1t        L_808048B4
    if (c1cs) {
        // 0x80804858: nop
    
            goto L_808048B4;
    }
    // 0x80804858: nop

    // 0x8080485C: lwc1        $f14, 0x5598($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x80804860: j           L_80804920
    // 0x80804864: nop

        goto L_80804920;
    // 0x80804864: nop

L_80804868:
    // 0x80804868: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080486C: lwc1        $f10, 0x5518($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x80804870: lwc1        $f12, 0x34($sp)
    ctx->f12.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804874: mul.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804878: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x8080487C: nop

    // 0x80804880: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80804884: nop

    // 0x80804888: bc1t        L_808049BC
    if (c1cs) {
        // 0x8080488C: nop
    
            goto L_808049BC;
    }
    // 0x8080488C: nop

    // 0x80804890: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804894: lwc1        $f12, 0x5558($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5558);
    // 0x80804898: c.ule.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x8080489C: nop

    // 0x808048A0: bc1t        L_80804950
    if (c1cs) {
        // 0x808048A4: nop
    
            goto L_80804950;
    }
    // 0x808048A4: nop

    // 0x808048A8: lwc1        $f12, 0x5598($v0)
    ctx->f12.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x808048AC: j           L_808049BC
    // 0x808048B0: nop

        goto L_808049BC;
    // 0x808048B0: nop

L_808048B4:
    // 0x808048B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048B8: lwc1        $f14, 0x54F8($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54F8);
    // 0x808048BC: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808048C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048C4: lwc1        $f14, 0x5518($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x808048C8: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x808048CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048D0: lwc1        $f16, 0x54D0($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X54D0);
    // 0x808048D4: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x808048D8: lwc1        $f18, 0x5598($v0)
    ctx->f18.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x808048DC: add.s       $f16, $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f18.fl;
    // 0x808048E0: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808048E4: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x808048E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048EC: lwc1        $f16, 0x5504($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x808048F0: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x808048F4: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808048F8: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808048FC: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80804900: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804904: add.s       $f12, $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f18.fl;
    // 0x80804908: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x8080490C: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804910: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804914: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804918: div.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f18.fl, ctx->f12.fl);
    // 0x8080491C: sub.s       $f14, $f18, $f12
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f14.fl = ctx->f18.fl - ctx->f12.fl;
L_80804920:
    // 0x80804920: mul.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f14.fl);
    // 0x80804924: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804928: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080492C: lwc1        $f8, 0x54F4($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X54F4);
    // 0x80804930: div.s       $f8, $f8, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = DIV_S(ctx->f8.fl, ctx->f26.fl);
    // 0x80804934: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804938: c.ule.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl <= ctx->f8.fl;
    // 0x8080493C: nop

    // 0x80804940: bc1t        L_808049C4
    if (c1cs) {
        // 0x80804944: nop
    
            goto L_808049C4;
    }
    // 0x80804944: nop

    // 0x80804948: j           L_808049C4
    // 0x8080494C: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
        goto L_808049C4;
    // 0x8080494C: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804950:
    // 0x80804950: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804954: lwc1        $f12, 0x54F8($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X54F8);
    // 0x80804958: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x8080495C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804960: lwc1        $f12, 0x5518($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x80804964: div.s       $f12, $f10, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804968: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080496C: lwc1        $f14, 0x54D0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X54D0);
    // 0x80804970: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804974: lwc1        $f16, 0x5598($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5598);
    // 0x80804978: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x8080497C: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804980: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804984: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804988: lwc1        $f14, 0x5504($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5504);
    // 0x8080498C: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804990: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804994: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804998: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x8080499C: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x808049A0: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049A4: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049A8: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049AC: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x808049B0: div.s       $f10, $f16, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f16.fl, ctx->f10.fl);
    // 0x808049B4: sub.s       $f12, $f16, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f16.fl - ctx->f10.fl;
    // 0x808049B8: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
L_808049BC:
    // 0x808049BC: mul.s       $f8, $f8, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f12.fl);
    // 0x808049C0: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
L_808049C4:
    // 0x808049C4: mul.s       $f8, $f26, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f26.fl, ctx->f6.fl);
    // 0x808049C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049CC: lwc1        $f10, 0x5508($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5508);
    // 0x808049D0: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x808049D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049D8: lwc1        $f10, 0x5560($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5560);
    // 0x808049DC: div.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f10.fl);
    // 0x808049E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049E4: lwc1        $f8, 0x5598($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x808049E8: c.ule.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x808049EC: nop

    // 0x808049F0: bc1f        L_808049FC
    if (!c1cs) {
        // 0x808049F4: nop
    
            goto L_808049FC;
    }
    // 0x808049F4: nop

    // 0x808049F8: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_808049FC:
    // 0x808049FC: mul.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
    // 0x80804A00: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80804A04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A08: c.olt.s     $f10, $f22
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f10.fl < ctx->f22.fl;
    // 0x80804A0C: nop

    // 0x80804A10: bc1t        L_80804A1C
    if (c1cs) {
        // 0x80804A14: swc1        $f6, 0x5774($at)
        MEM_W(0X5774, ctx->r1) = ctx->f6.u32l;
            goto L_80804A1C;
    }
    // 0x80804A14: swc1        $f6, 0x5774($at)
    MEM_W(0X5774, ctx->r1) = ctx->f6.u32l;
    // 0x80804A18: mov.s       $f22, $f8
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    ctx->f22.fl = ctx->f8.fl;
L_80804A1C:
    // 0x80804A1C: add.s       $f24, $f4, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = ctx->f4.fl + ctx->f24.fl;
    // 0x80804A20: mul.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f6.fl);
    // 0x80804A24: add.s       $f28, $f2, $f16
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f28.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80804A28: mul.s       $f0, $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f6.fl);
    // 0x80804A2C: add.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f20.fl;
L_80804A30:
    // 0x80804A30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A34: lwc1        $f0, 0x552C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X552C);
    // 0x80804A38: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804A3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804A40: swc1        $f20, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f20.u32l;
    // 0x80804A44: swc1        $f24, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f24.u32l;
    // 0x80804A48: swc1        $f20, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f20.u32l;
    // 0x80804A4C: swc1        $f24, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f24.u32l;
    // 0x80804A50: swc1        $f0, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f0.u32l;
    // 0x80804A54: lwc1        $f0, 0x55A8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X55A8);
    // 0x80804A58: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80804A5C: swc1        $f0, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f0.u32l;
    // 0x80804A60: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804A64: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804A68: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804A6C: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80804A70: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804A74: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804A78: ori         $a3, $at, 0x20
    ctx->r7 = ctx->r1 | 0X20;
    // 0x80804A7C: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804A80: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804A84: jal         0x80000000
    // 0x80804A88: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    func_800FAB50(rdram, ctx);
        goto after_9;
    // 0x80804A88: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    after_9:
    // 0x80804A8C: beq         $v0, $zero, L_80804AAC
    if (ctx->r2 == 0) {
        // 0x80804A90: nop
    
            goto L_80804AAC;
    }
    // 0x80804A90: nop

    // 0x80804A94: lwc1        $f0, 0x64($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804A98: c.ole.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl <= ctx->f28.fl;
    // 0x80804A9C: nop

    // 0x80804AA0: bc1t        L_80804AAC
    if (c1cs) {
        // 0x80804AA4: nop
    
            goto L_80804AAC;
    }
    // 0x80804AA4: nop

    // 0x80804AA8: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80804AAC:
    // 0x80804AAC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AB0: lwc1        $f0, 0x5880($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5880);
    // 0x80804AB4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AB8: lwc1        $f4, 0x5894($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5894);
    // 0x80804ABC: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x80804AC0: nop

    // 0x80804AC4: c.ole.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804AC8: nop

    // 0x80804ACC: bc1t        L_80804B14
    if (c1cs) {
        // 0x80804AD0: sub.s       $f0, $f0, $f30
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
            goto L_80804B14;
    }
    // 0x80804AD0: sub.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80804AD4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AD8: lwc1        $f6, 0x5550($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5550);
    // 0x80804ADC: sub.s       $f8, $f6, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80804AE0: c.olt.s     $f8, $f2
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f8.fl < ctx->f2.fl;
    // 0x80804AE4: nop

    // 0x80804AE8: bc1t        L_80804AF4
    if (c1cs) {
        // 0x80804AEC: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_80804AF4;
    }
    // 0x80804AEC: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80804AF0: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80804AF4:
    // 0x80804AF4: c.ole.s     $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f4.fl <= ctx->f6.fl;
    // 0x80804AF8: nop

    // 0x80804AFC: bc1t        L_80804B10
    if (c1cs) {
        // 0x80804B00: nop
    
            goto L_80804B10;
    }
    // 0x80804B00: nop

    // 0x80804B04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B08: swc1        $f6, 0x5894($at)
    MEM_W(0X5894, ctx->r1) = ctx->f6.u32l;
    // 0x80804B0C: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
L_80804B10:
    // 0x80804B10: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_80804B14:
    // 0x80804B14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B18: lwc1        $f4, 0x5584($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5584);
    // 0x80804B1C: div.s       $f6, $f0, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804B20: trunc.w.s   $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.u32l = TRUNC_W_S(ctx->f6.fl);
    // 0x80804B24: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x80804B28: nop

    // 0x80804B2C: mtc1        $v1, $f8
    ctx->f8.u32l = ctx->r3;
    // 0x80804B30: nop

    // 0x80804B34: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
    // 0x80804B38: swc1        $f24, 0x8($s2)
    MEM_W(0X8, ctx->r18) = ctx->f24.u32l;
    // 0x80804B3C: swc1        $f28, 0x4($s2)
    MEM_W(0X4, ctx->r18) = ctx->f28.u32l;
    // 0x80804B40: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x80804B44: c.olt.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl < ctx->f8.fl;
    // 0x80804B48: nop

    // 0x80804B4C: bc1f        L_80804B64
    if (!c1cs) {
        // 0x80804B50: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804B64;
    }
    // 0x80804B50: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804B54: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804B58: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x80804B5C: nop

    // 0x80804B60: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
L_80804B64:
    // 0x80804B64: lwc1        $f6, 0x551C($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X551C);
    // 0x80804B68: mul.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f6.fl);
    // 0x80804B6C: add.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f0.fl;
    // 0x80804B70: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804B74: nop

    // 0x80804B78: bc1t        L_80804B88
    if (c1cs) {
        // 0x80804B7C: nop
    
            goto L_80804B88;
    }
    // 0x80804B7C: nop

    // 0x80804B80: j           L_80804B8C
    // 0x80804B84: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
        goto L_80804B8C;
    // 0x80804B84: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_80804B88:
    // 0x80804B88: add.s       $f2, $f0, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f4.fl;
L_80804B8C:
    // 0x80804B8C: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80804B90: nop

    // 0x80804B94: bc1t        L_80804BA0
    if (c1cs) {
        // 0x80804B98: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804BA0;
    }
    // 0x80804B98: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804B9C: add.s       $f2, $f0, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f6.fl;
L_80804BA0:
    // 0x80804BA0: swc1        $f2, 0x18($s2)
    MEM_W(0X18, ctx->r18) = ctx->f2.u32l;
    // 0x80804BA4: lwc1        $f0, 0x5878($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5878);
    // 0x80804BA8: swc1        $f0, 0x1C($s2)
    MEM_W(0X1C, ctx->r18) = ctx->f0.u32l;
L_80804BAC:
    // 0x80804BAC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BB0: swc1        $f22, 0x5780($at)
    MEM_W(0X5780, ctx->r1) = ctx->f22.u32l;
L_80804BB4:
    // 0x80804BB4: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804BB8: addiu       $s1, $sp, 0x6C
    ctx->r17 = ADD32(ctx->r29, 0X6C);
    // 0x80804BBC: addiu       $s2, $sp, 0x60
    ctx->r18 = ADD32(ctx->r29, 0X60);
    // 0x80804BC0: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804BC4: jal         0x80000000
    // 0x80804BC8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA8B4(rdram, ctx);
        goto after_10;
    // 0x80804BC8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_10:
    // 0x80804BCC: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80804BD0: jal         0x80000000
    // 0x80804BD4: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_800E1A58(rdram, ctx);
        goto after_11;
    // 0x80804BD4: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_11:
    // 0x80804BD8: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80804BDC: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804BE0: jal         0x80000000
    // 0x80804BE4: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA628(rdram, ctx);
        goto after_12;
    // 0x80804BE4: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_12:
    // 0x80804BE8: lw          $a0, 0xC($s0)
    ctx->r4 = MEM_W(ctx->r16, 0XC);
    // 0x80804BEC: beq         $a0, $zero, L_80804BFC
    if (ctx->r4 == 0) {
        // 0x80804BF0: nop
    
            goto L_80804BFC;
    }
    // 0x80804BF0: nop

    // 0x80804BF4: jal         0x80000000
    // 0x80804BF8: nop

    func_801151C4(rdram, ctx);
        goto after_13;
    // 0x80804BF8: nop

    after_13:
L_80804BFC:
    // 0x80804BFC: lw          $s0, 0x78($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X78);
    // 0x80804C00: lw          $s1, 0x7C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X7C);
    // 0x80804C04: lw          $s2, 0x80($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X80);
    // 0x80804C08: lw          $s3, 0x84($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X84);
    // 0x80804C0C: lw          $s4, 0x88($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X88);
    // 0x80804C10: lw          $s5, 0x8C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X8C);
    // 0x80804C14: lw          $s6, 0x90($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X90);
    // 0x80804C18: lw          $ra, 0x94($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X94);
    // 0x80804C1C: ldc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X98);
    // 0x80804C20: ldc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0XA0);
    // 0x80804C24: ldc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0XA8);
    // 0x80804C28: ldc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0XB0);
    // 0x80804C2C: ldc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0XB8);
    // 0x80804C30: ldc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0XC0);
    // 0x80804C34: jr          $ra
    // 0x80804C38: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
    return;
    // 0x80804C38: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
L_80804C3C:
    // 0x80804C3C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804C40: j           L_80803C3C
    // 0x80804C44: nop

        goto L_80803C3C;
    // 0x80804C44: nop

L_80804C48:
    // 0x80804C48: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804C4C: j           L_80803C3C
    // 0x80804C50: nop

        goto L_80803C3C;
    // 0x80804C50: nop

L_80804C54:
    // 0x80804C54: beq         $a2, $zero, L_80802E80
    if (ctx->r6 == 0) {
        // 0x80804C58: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802E80;
    }
    // 0x80804C58: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80804C5C: addiu       $at, $zero, 0x101
    ctx->r1 = ADD32(0, 0X101);
    // 0x80804C60: beq         $a2, $at, L_80802E80
    if (ctx->r6 == ctx->r1) {
        // 0x80804C64: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80802E80;
    }
    // 0x80804C64: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80804C68:
    // 0x80804C68: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80804C6C: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80804C70: j           L_80802E80
    // 0x80804C74: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
        goto L_80802E80;
    // 0x80804C74: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
;}
RECOMP_FUNC void func_80092258(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804C78: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80804C7C: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80804C80: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804C84: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80804C88: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80804C8C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80804C90: lw          $v0, 0x50($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X50);
    // 0x80804C94: lbu         $at, 0x88($v0)
    ctx->r1 = MEM_BU(ctx->r2, 0X88);
    // 0x80804C98: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80804C9C: bne         $at, $zero, L_80804CA8
    if (ctx->r1 != 0) {
        // 0x80804CA0: addiu       $v1, $zero, 0x14
        ctx->r3 = ADD32(0, 0X14);
            goto L_80804CA8;
    }
    // 0x80804CA0: addiu       $v1, $zero, 0x14
    ctx->r3 = ADD32(0, 0X14);
    // 0x80804CA4: addiu       $v1, $zero, 0x8C
    ctx->r3 = ADD32(0, 0X8C);
L_80804CA8:
    // 0x80804CA8: addu        $at, $v0, $v1
    ctx->r1 = ADD32(ctx->r2, ctx->r3);
    // 0x80804CAC: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80804CB0: mtc1        $at, $f20
    ctx->f20.u32l = ctx->r1;
    // 0x80804CB4: nop

    // 0x80804CB8: cvt.s.w     $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    ctx->f20.fl = CVT_S_W(ctx->f20.u32l);
    // 0x80804CBC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804CC0: jal         0x80000000
    // 0x80804CC4: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    func_8009AD78(rdram, ctx);
        goto after_0;
    // 0x80804CC4: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    after_0:
    // 0x80804CC8: beq         $v0, $zero, L_80804D14
    if (ctx->r2 == 0) {
        // 0x80804CCC: nop
    
            goto L_80804D14;
    }
    // 0x80804CCC: nop

    // 0x80804CD0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804CD4: jal         0x80000000
    // 0x80804CD8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80093DF4(rdram, ctx);
        goto after_1;
    // 0x80804CD8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
    // 0x80804CDC: beq         $v0, $zero, L_80804D04
    if (ctx->r2 == 0) {
        // 0x80804CE0: nop
    
            goto L_80804D04;
    }
    // 0x80804CE0: nop

    // 0x80804CE4: jal         0x80000000
    // 0x80804CE8: nop

    func_800A89F8(rdram, ctx);
        goto after_2;
    // 0x80804CE8: nop

    after_2:
    // 0x80804CEC: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80804CF0: jal         0x80000000
    // 0x80804CF4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_3;
    // 0x80804CF4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80804CF8: xor         $at, $v0, $s1
    ctx->r1 = ctx->r2 ^ ctx->r17;
    // 0x80804CFC: j           L_80804D08
    // 0x80804D00: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_80804D08;
    // 0x80804D00: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
L_80804D04:
    // 0x80804D04: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80804D08:
    // 0x80804D08: jal         0x80000000
    // 0x80804D0C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bainvisible_entrypoint_2(rdram, ctx);
        goto after_4;
    // 0x80804D0C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80804D10: mul.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
L_80804D14:
    // 0x80804D14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D18: lwc1        $f0, 0x5530($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5530);
    // 0x80804D1C: c.olt.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80804D20: nop

    // 0x80804D24: bc1t        L_80804D44
    if (c1cs) {
        // 0x80804D28: nop
    
            goto L_80804D44;
    }
    // 0x80804D28: nop

    // 0x80804D2C: sub.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80804D30: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804D34: mfc1        $at, $f0
    ctx->r1 = (int32_t)ctx->f0.u32l;
    // 0x80804D38: lui         $v0, 0x8000
    ctx->r2 = S32(0X8000 << 16);
    // 0x80804D3C: j           L_80804D4C
    // 0x80804D40: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
        goto L_80804D4C;
    // 0x80804D40: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
L_80804D44:
    // 0x80804D44: trunc.w.s   $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804D48: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80804D4C:
    // 0x80804D4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D50: lwc1        $f0, 0x5780($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5780);
    // 0x80804D54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D58: lwc1        $f2, 0x5598($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5598);
    // 0x80804D5C: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804D60: nop

    // 0x80804D64: bc1f        L_80804D98
    if (!c1cs) {
        // 0x80804D68: andi        $v0, $v0, 0xFF
        ctx->r2 = ctx->r2 & 0XFF;
            goto L_80804D98;
    }
    // 0x80804D68: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80804D6C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D70: lw          $at, 0x577C($at)
    ctx->r1 = MEM_W(ctx->r1, 0X577C);
    // 0x80804D74: lw          $v1, 0x184($s0)
    ctx->r3 = MEM_W(ctx->r16, 0X184);
    // 0x80804D78: bne         $v1, $at, L_80804D98
    if (ctx->r3 != ctx->r1) {
        // 0x80804D7C: nop
    
            goto L_80804D98;
    }
    // 0x80804D7C: nop

    // 0x80804D80: mtc1        $v0, $f2
    ctx->f2.u32l = ctx->r2;
    // 0x80804D84: nop

    // 0x80804D88: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80804D8C: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80804D90: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804D94: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_80804D98:
    // 0x80804D98: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80804D9C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80804DA0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80804DA4: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x80804DA8: jr          $ra
    // 0x80804DAC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80804DAC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_80015178(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804DB0: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80804DB4: sw          $a0, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r4;
    // 0x80804DB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DBC: jr          $ra
    // 0x80804DC0: sw          $a0, 0x5790($at)
    MEM_W(0X5790, ctx->r1) = ctx->r4;
    return;
    // 0x80804DC0: sw          $a0, 0x5790($at)
    MEM_W(0X5790, ctx->r1) = ctx->r4;
;}
RECOMP_FUNC void tooie_game_tick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808019D0: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x808019D4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x808019D8: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x808019DC: jal         0x808011B8
    // 0x808019E0: nop

    tooie_analog_camera_frame(rdram, ctx);
        goto after_0;
    // 0x808019E0: nop

    after_0:
    // 0x808019E4: jal         0x80801000
    // 0x808019E8: nop

    tooie_aim_controls_frame(rdram, ctx);
        goto after_1;
    // 0x808019E8: nop

    after_1:
    // 0x808019EC: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x808019F0: lhu         $v0, -0x64C0($at)
    ctx->r2 = MEM_HU(ctx->r1, -0X64C0);
    // 0x808019F4: andi        $at, $v0, 0x1000
    ctx->r1 = ctx->r2 & 0X1000;
    // 0x808019F8: beq         $at, $zero, L_80801A28
    if (ctx->r1 == 0) {
        // 0x808019FC: nop
    
            goto L_80801A28;
    }
    // 0x808019FC: nop

    // 0x80801A00: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801A04: lbu         $at, 0x58A0($v1)
    ctx->r1 = MEM_BU(ctx->r3, 0X58A0);
    // 0x80801A08: andi        $at, $at, 0x10
    ctx->r1 = ctx->r1 & 0X10;
    // 0x80801A0C: bne         $at, $zero, L_80801A28
    if (ctx->r1 != 0) {
        // 0x80801A10: nop
    
            goto L_80801A28;
    }
    // 0x80801A10: nop

    // 0x80801A14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A18: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80801A1C: sw          $a0, 0x58A4($at)
    MEM_W(0X58A4, ctx->r1) = ctx->r4;
    // 0x80801A20: j           L_80801A94
    // 0x80801A24: sh          $v0, 0x58A0($v1)
    MEM_H(0X58A0, ctx->r3) = ctx->r2;
        goto L_80801A94;
    // 0x80801A24: sh          $v0, 0x58A0($v1)
    MEM_H(0X58A0, ctx->r3) = ctx->r2;
L_80801A28:
    // 0x80801A28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A2C: sh          $v0, 0x58A0($at)
    MEM_H(0X58A0, ctx->r1) = ctx->r2;
    // 0x80801A30: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801A34: lw          $v0, 0x58A4($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X58A4);
    // 0x80801A38: beq         $v0, $zero, L_80801A94
    if (ctx->r2 == 0) {
        // 0x80801A3C: nop
    
            goto L_80801A94;
    }
    // 0x80801A3C: nop

    // 0x80801A40: addiu       $at, $v0, 0x1
    ctx->r1 = ADD32(ctx->r2, 0X1);
    // 0x80801A44: sw          $at, 0x58A4($v1)
    MEM_W(0X58A4, ctx->r3) = ctx->r1;
    // 0x80801A48: slti        $at, $v0, 0x2
    ctx->r1 = SIGNED(ctx->r2) < 0X2 ? 1 : 0;
    // 0x80801A4C: bne         $at, $zero, L_80801A94
    if (ctx->r1 != 0) {
        // 0x80801A50: nop
    
            goto L_80801A94;
    }
    // 0x80801A50: nop

    // 0x80801A54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A58: sw          $zero, 0x58A4($at)
    MEM_W(0X58A4, ctx->r1) = 0;
    // 0x80801A5C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801A60: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80801A64: addiu       $v0, $zero, 0x18B
    ctx->r2 = ADD32(0, 0X18B);
    // 0x80801A68: bne         $at, $v0, L_80801A94
    if (ctx->r1 != ctx->r2) {
        // 0x80801A6C: nop
    
            goto L_80801A94;
    }
    // 0x80801A6C: nop

    // 0x80801A70: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801A74: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801A78: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801A7C: bne         $at, $zero, L_80801A94
    if (ctx->r1 != 0) {
        // 0x80801A80: nop
    
            goto L_80801A94;
    }
    // 0x80801A80: nop

    // 0x80801A84: addiu       $a0, $zero, 0x158
    ctx->r4 = ADD32(0, 0X158);
    // 0x80801A88: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801A8C: jal         0x80000000
    // 0x80801A90: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_2;
    // 0x80801A90: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_2:
L_80801A94:
    // 0x80801A94: jal         0x8F000004
    // 0x80801A98: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801A98: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_3:
    // 0x80801A9C: blez        $v0, L_80801B80
    if (SIGNED(ctx->r2) <= 0) {
        // 0x80801AA0: nop
    
            goto L_80801B80;
    }
    // 0x80801AA0: nop

    // 0x80801AA4: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80801AA8: jal         0x8F000008
    // 0x80801AAC: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option_clear(rdram, ctx);
        goto after_4;
    // 0x80801AAC: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_4:
    // 0x80801AB0: sltiu       $at, $s0, 0x12
    ctx->r1 = ctx->r16 < 0X12 ? 1 : 0;
    // 0x80801AB4: beq         $at, $zero, L_80801B80
    if (ctx->r1 == 0) {
        // 0x80801AB8: nop
    
            goto L_80801B80;
    }
    // 0x80801AB8: nop

    // 0x80801ABC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801AC0: ori         $v0, $at, 0x762C
    ctx->r2 = ctx->r1 | 0X762C;
    // 0x80801AC4: lbu         $v0, 0x0($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X0);
    // 0x80801AC8: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80801ACC: lhu         $a0, 0x2DC2($v1)
    ctx->r4 = MEM_HU(ctx->r3, 0X2DC2);
    // 0x80801AD0: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801AD4: lb          $v1, 0x0($at)
    ctx->r3 = MEM_B(ctx->r1, 0X0);
    // 0x80801AD8: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x80801ADC: beq         $a0, $at, L_80801B80
    if (ctx->r4 == ctx->r1) {
        // 0x80801AE0: nop
    
            goto L_80801B80;
    }
    // 0x80801AE0: nop

    // 0x80801AE4: beq         $a0, $zero, L_80801B80
    if (ctx->r4 == 0) {
        // 0x80801AE8: nop
    
            goto L_80801B80;
    }
    // 0x80801AE8: nop

    // 0x80801AEC: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x80801AF0: beq         $a0, $at, L_80801B80
    if (ctx->r4 == ctx->r1) {
        // 0x80801AF4: nop
    
            goto L_80801B80;
    }
    // 0x80801AF4: nop

    // 0x80801AF8: bltz        $v1, L_80801B80
    if (SIGNED(ctx->r3) < 0) {
        // 0x80801AFC: nop
    
            goto L_80801B80;
    }
    // 0x80801AFC: nop

    // 0x80801B00: slti        $at, $v1, 0x8
    ctx->r1 = SIGNED(ctx->r3) < 0X8 ? 1 : 0;
    // 0x80801B04: beq         $at, $zero, L_80801B80
    if (ctx->r1 == 0) {
        // 0x80801B08: nop
    
            goto L_80801B80;
    }
    // 0x80801B08: nop

    // 0x80801B0C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B10: ori         $at, $at, 0xB3F2
    ctx->r1 = ctx->r1 | 0XB3F2;
    // 0x80801B14: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801B18: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x80801B1C: beq         $at, $v1, L_80801B80
    if (ctx->r1 == ctx->r3) {
        // 0x80801B20: nop
    
            goto L_80801B80;
    }
    // 0x80801B20: nop

    // 0x80801B24: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80801B28: sltiu       $at, $v0, 0xF
    ctx->r1 = ctx->r2 < 0XF ? 1 : 0;
    // 0x80801B2C: bne         $at, $zero, L_80801B80
    if (ctx->r1 != 0) {
        // 0x80801B30: nop
    
            goto L_80801B80;
    }
    // 0x80801B30: nop

    // 0x80801B34: sltiu       $at, $v0, 0x1C
    ctx->r1 = ctx->r2 < 0X1C ? 1 : 0;
    // 0x80801B38: beq         $at, $zero, L_80801B80
    if (ctx->r1 == 0) {
        // 0x80801B3C: nop
    
            goto L_80801B80;
    }
    // 0x80801B3C: nop

    // 0x80801B40: addiu       $at, $zero, 0x11
    ctx->r1 = ADD32(0, 0X11);
    // 0x80801B44: beq         $v0, $at, L_80801B80
    if (ctx->r2 == ctx->r1) {
        // 0x80801B48: nop
    
            goto L_80801B80;
    }
    // 0x80801B48: nop

    // 0x80801B4C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B50: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801B54: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801B58: bne         $at, $zero, L_80801B80
    if (ctx->r1 != 0) {
        // 0x80801B5C: nop
    
            goto L_80801B80;
    }
    // 0x80801B5C: nop

    // 0x80801B60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801B64: addiu       $at, $at, 0x5730
    ctx->r1 = ADD32(ctx->r1, 0X5730);
    // 0x80801B68: sll         $v0, $s0, 1
    ctx->r2 = S32(ctx->r16 << 1);
    // 0x80801B6C: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801B70: lhu         $a0, -0x2($at)
    ctx->r4 = MEM_HU(ctx->r1, -0X2);
    // 0x80801B74: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801B78: jal         0x80000000
    // 0x80801B7C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_5;
    // 0x80801B7C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_5:
L_80801B80:
    // 0x80801B80: jal         0x80801250
    // 0x80801B84: nop

    tooie_cheats_tick(rdram, ctx);
        goto after_6;
    // 0x80801B84: nop

    after_6:
    // 0x80801B88: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B8C: lbu         $v0, 0x7760($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X7760);
    // 0x80801B90: beq         $v0, $zero, L_80801BC8
    if (ctx->r2 == 0) {
        // 0x80801B94: nop
    
            goto L_80801BC8;
    }
    // 0x80801B94: nop

    // 0x80801B98: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801B9C: lw          $v1, -0x389C($at)
    ctx->r3 = MEM_W(ctx->r1, -0X389C);
    // 0x80801BA0: slti        $at, $v1, 0xF
    ctx->r1 = SIGNED(ctx->r3) < 0XF ? 1 : 0;
    // 0x80801BA4: bne         $at, $zero, L_80801BB0
    if (ctx->r1 != 0) {
        // 0x80801BA8: nop
    
            goto L_80801BB0;
    }
    // 0x80801BA8: nop

    // 0x80801BAC: addiu       $v1, $zero, 0xF
    ctx->r3 = ADD32(0, 0XF);
L_80801BB0:
    // 0x80801BB0: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80801BB4: slt         $at, $at, $v1
    ctx->r1 = SIGNED(ctx->r1) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x80801BB8: bne         $at, $zero, L_80801BE0
    if (ctx->r1 != 0) {
        // 0x80801BBC: nop
    
            goto L_80801BE0;
    }
    // 0x80801BBC: nop

    // 0x80801BC0: j           L_80801BE0
    // 0x80801BC4: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
        goto L_80801BE0;
    // 0x80801BC4: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80801BC8:
    // 0x80801BC8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801BCC: lbu         $at, 0x58A8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58A8);
    // 0x80801BD0: beq         $at, $zero, L_80801BF4
    if (ctx->r1 == 0) {
        // 0x80801BD4: nop
    
            goto L_80801BF4;
    }
    // 0x80801BD4: nop

    // 0x80801BD8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801BDC: lw          $v1, 0x5790($at)
    ctx->r3 = MEM_W(ctx->r1, 0X5790);
L_80801BE0:
    // 0x80801BE0: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801BE4: sw          $v1, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r3;
    // 0x80801BE8: sltu        $at, $zero, $v0
    ctx->r1 = 0 < ctx->r2 ? 1 : 0;
    // 0x80801BEC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801BF0: sb          $at, 0x58A8($v0)
    MEM_B(0X58A8, ctx->r2) = ctx->r1;
L_80801BF4:
    // 0x80801BF4: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80801BF8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80801BFC: jr          $ra
    // 0x80801C00: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80801C00: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8009E5C8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804DC4: beq         $a1, $zero, L_80804F68
    if (ctx->r5 == 0) {
        // 0x80804DC8: nop
    
            goto L_80804F68;
    }
    // 0x80804DC8: nop

    // 0x80804DCC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80804DD0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804DD4: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80804DD8: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80804DDC: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80804DE0: lw          $at, 0x120($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X120);
    // 0x80804DE4: sw          $a1, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r5;
    // 0x80804DE8: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804DEC: jal         0x80000000
    // 0x80804DF0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_0;
    // 0x80804DF0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80804DF4: beq         $v0, $zero, L_80804E18
    if (ctx->r2 == 0) {
        // 0x80804DF8: nop
    
            goto L_80804E18;
    }
    // 0x80804DF8: nop

    // 0x80804DFC: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804E00: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804E04: jal         0x80000000
    // 0x80804E08: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_1;
    // 0x80804E08: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80804E0C: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80804E10: jalr        $t9
    // 0x80804E14: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_2;
    // 0x80804E14: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
L_80804E18:
    // 0x80804E18: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804E1C: lw          $v0, 0x4($at)
    ctx->r2 = MEM_W(ctx->r1, 0X4);
    // 0x80804E20: sw          $v0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r2;
    // 0x80804E24: lw          $v0, 0x8($at)
    ctx->r2 = MEM_W(ctx->r1, 0X8);
    // 0x80804E28: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
    // 0x80804E2C: sw          $zero, 0x8($at)
    MEM_W(0X8, ctx->r1) = 0;
    // 0x80804E30: jal         0x8F000004
    // 0x80804E34: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80804E34: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x80804E38: bne         $v0, $zero, L_80804E74
    if (ctx->r2 != 0) {
        // 0x80804E3C: nop
    
            goto L_80804E74;
    }
    // 0x80804E3C: nop

    // 0x80804E40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E44: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x80804E48: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804E4C: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
    // 0x80804E50: beq         $at, $zero, L_80804E74
    if (ctx->r1 == 0) {
        // 0x80804E54: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80804E74;
    }
    // 0x80804E54: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
L_80804E58:
    // 0x80804E58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E5C: sw          $s1, 0x58B4($at)
    MEM_W(0X58B4, ctx->r1) = ctx->r17;
    // 0x80804E60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E64: sw          $v1, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r3;
    // 0x80804E68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E6C: j           L_80804F20
    // 0x80804E70: sb          $a0, 0x58B8($at)
    MEM_B(0X58B8, ctx->r1) = ctx->r4;
        goto L_80804F20;
    // 0x80804E70: sb          $a0, 0x58B8($at)
    MEM_B(0X58B8, ctx->r1) = ctx->r4;
L_80804E74:
    // 0x80804E74: beq         $v0, $zero, L_80804F20
    if (ctx->r2 == 0) {
        // 0x80804E78: nop
    
            goto L_80804F20;
    }
    // 0x80804E78: nop

    // 0x80804E7C: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804E80: lw          $s2, 0x0($at)
    ctx->r18 = MEM_W(ctx->r1, 0X0);
    // 0x80804E84: lw          $s1, 0x4($at)
    ctx->r17 = MEM_W(ctx->r1, 0X4);
    // 0x80804E88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804E8C: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80804E90: jal         0x80000000
    // 0x80804E94: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_4;
    // 0x80804E94: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_4:
    // 0x80804E98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E9C: lw          $a0, 0x58B0($at)
    ctx->r4 = MEM_W(ctx->r1, 0X58B0);
    // 0x80804EA0: bne         $a0, $s0, L_80804ED0
    if (ctx->r4 != ctx->r16) {
        // 0x80804EA4: nop
    
            goto L_80804ED0;
    }
    // 0x80804EA4: nop

    // 0x80804EA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EAC: lw          $at, 0x58B4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B4);
    // 0x80804EB0: bne         $at, $s2, L_80804ED8
    if (ctx->r1 != ctx->r18) {
        // 0x80804EB4: nop
    
            goto L_80804ED8;
    }
    // 0x80804EB4: nop

    // 0x80804EB8: beq         $v0, $zero, L_80804ED8
    if (ctx->r2 == 0) {
        // 0x80804EBC: nop
    
            goto L_80804ED8;
    }
    // 0x80804EBC: nop

    // 0x80804EC0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EC4: sw          $s1, 0x58B4($at)
    MEM_W(0X58B4, ctx->r1) = ctx->r17;
    // 0x80804EC8: j           L_80804EF8
    // 0x80804ECC: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_80804EF8;
    // 0x80804ECC: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80804ED0:
    // 0x80804ED0: j           L_80804EF8
    // 0x80804ED4: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_80804EF8;
    // 0x80804ED4: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80804ED8:
    // 0x80804ED8: beq         $a0, $zero, L_80804EF8
    if (ctx->r4 == 0) {
        // 0x80804EDC: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80804EF8;
    }
    // 0x80804EDC: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804EE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EE4: sb          $zero, 0x58B8($at)
    MEM_B(0X58B8, ctx->r1) = 0;
    // 0x80804EE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EEC: sw          $zero, 0x58B4($at)
    MEM_W(0X58B4, ctx->r1) = 0;
    // 0x80804EF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804EF4: sw          $zero, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = 0;
L_80804EF8:
    // 0x80804EF8: bne         $v1, $zero, L_80804F20
    if (ctx->r3 != 0) {
        // 0x80804EFC: nop
    
            goto L_80804F20;
    }
    // 0x80804EFC: nop

    // 0x80804F00: beq         $v0, $zero, L_80804F20
    if (ctx->r2 == 0) {
        // 0x80804F04: nop
    
            goto L_80804F20;
    }
    // 0x80804F04: nop

    // 0x80804F08: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804F0C: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80804F10: jal         0x80000000
    // 0x80804F14: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_5;
    // 0x80804F14: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_5:
    // 0x80804F18: beq         $v0, $zero, L_80804F70
    if (ctx->r2 == 0) {
        // 0x80804F1C: nop
    
            goto L_80804F70;
    }
    // 0x80804F1C: nop

L_80804F20:
    // 0x80804F20: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804F24: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804F28: jal         0x80000000
    // 0x80804F2C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_6;
    // 0x80804F2C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80804F30: beq         $v0, $zero, L_80804F54
    if (ctx->r2 == 0) {
        // 0x80804F34: nop
    
            goto L_80804F54;
    }
    // 0x80804F34: nop

    // 0x80804F38: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80804F3C: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80804F40: jal         0x80000000
    // 0x80804F44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_7;
    // 0x80804F44: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80804F48: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x80804F4C: jalr        $t9
    // 0x80804F50: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_8;
    // 0x80804F50: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
L_80804F54:
    // 0x80804F54: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80804F58: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80804F5C: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80804F60: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80804F64: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
L_80804F68:
    // 0x80804F68: jr          $ra
    // 0x80804F6C: nop

    return;
    // 0x80804F6C: nop

L_80804F70:
    // 0x80804F70: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80804F74: j           L_80804E58
    // 0x80804F78: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
        goto L_80804E58;
    // 0x80804F78: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
;}
RECOMP_FUNC void func_8009819C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80804F7C: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80804F80: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80804F84: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80804F88: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80804F8C: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80804F90: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80804F94: lw          $at, 0xA4($a0)
    ctx->r1 = MEM_W(ctx->r4, 0XA4);
    // 0x80804F98: lwc1        $f20, 0x8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X8);
    // 0x80804F9C: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80804FA0: nop

    // 0x80804FA4: c.eq.s      $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x80804FA8: nop

    // 0x80804FAC: bc1t        L_80804FD0
    if (c1cs) {
        // 0x80804FB0: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80804FD0;
    }
    // 0x80804FB0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80804FB4: jal         0x80000000
    // 0x80804FB8: nop

    func_800D8FF8(rdram, ctx);
        goto after_0;
    // 0x80804FB8: nop

    after_0:
    // 0x80804FBC: sub.s       $f12, $f20, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80804FC0: jal         0x80000000
    // 0x80804FC4: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    func_800F0E00(rdram, ctx);
        goto after_1;
    // 0x80804FC4: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    after_1:
    // 0x80804FC8: lw          $at, 0xA4($s0)
    ctx->r1 = MEM_W(ctx->r16, 0XA4);
    // 0x80804FCC: swc1        $f0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->f0.u32l;
L_80804FD0:
    // 0x80804FD0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80804FD4: addiu       $a1, $zero, 0x6
    ctx->r5 = ADD32(0, 0X6);
    // 0x80804FD8: jal         0x80000000
    // 0x80804FDC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_80098140(rdram, ctx);
        goto after_2;
    // 0x80804FDC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80804FE0: jal         0x8F000004
    // 0x80804FE4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80804FE4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x80804FE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804FEC: bne         $v0, $zero, L_80805044
    if (ctx->r2 != 0) {
        // 0x80804FF0: lw          $v1, 0x58B0($at)
        ctx->r3 = MEM_W(ctx->r1, 0X58B0);
            goto L_80805044;
    }
    // 0x80804FF0: lw          $v1, 0x58B0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X58B0);
    // 0x80804FF4: beq         $v1, $zero, L_80805044
    if (ctx->r3 == 0) {
        // 0x80804FF8: nop
    
            goto L_80805044;
    }
    // 0x80804FF8: nop

L_80804FFC:
    // 0x80804FFC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805000: sw          $zero, 0x58B4($at)
    MEM_W(0X58B4, ctx->r1) = 0;
    // 0x80805004: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805008: sw          $zero, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = 0;
    // 0x8080500C: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
L_80805010:
    // 0x80805010: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805014: sb          $s1, 0x58B8($at)
    MEM_B(0X58B8, ctx->r1) = ctx->r17;
L_80805018:
    // 0x80805018: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080501C: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x80805020: jal         0x8F000030
    // 0x80805024: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    tooie_trot_active(rdram, ctx);
        goto after_4;
    // 0x80805024: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    after_4:
    // 0x80805028: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x8080502C: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x80805030: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x80805034: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805038: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x8080503C: jr          $ra
    // 0x80805040: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80805040: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
L_80805044:
    // 0x80805044: beq         $v0, $zero, L_80805018
    if (ctx->r2 == 0) {
        // 0x80805048: nop
    
            goto L_80805018;
    }
    // 0x80805048: nop

    // 0x8080504C: bne         $v1, $s0, L_80805018
    if (ctx->r3 != ctx->r16) {
        // 0x80805050: nop
    
            goto L_80805018;
    }
    // 0x80805050: nop

    // 0x80805054: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805058: lw          $at, 0x58B4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B4);
    // 0x8080505C: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x80805060: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x80805064: bne         $v0, $at, L_808050BC
    if (ctx->r2 != ctx->r1) {
        // 0x80805068: nop
    
            goto L_808050BC;
    }
    // 0x80805068: nop

    // 0x8080506C: addiu       $s2, $zero, 0x2
    ctx->r18 = ADD32(0, 0X2);
    // 0x80805070: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805074: jal         0x80000000
    // 0x80805078: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80091A58(rdram, ctx);
        goto after_5;
    // 0x80805078: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_5:
    // 0x8080507C: bne         $v0, $zero, L_80805010
    if (ctx->r2 != 0) {
        // 0x80805080: addiu       $s1, $zero, 0x3
        ctx->r17 = ADD32(0, 0X3);
            goto L_80805010;
    }
    // 0x80805080: addiu       $s1, $zero, 0x3
    ctx->r17 = ADD32(0, 0X3);
    // 0x80805084: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805088: lbu         $v0, 0x58B8($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X58B8);
    // 0x8080508C: beq         $v0, $s2, L_808050CC
    if (ctx->r2 == ctx->r18) {
        // 0x80805090: nop
    
            goto L_808050CC;
    }
    // 0x80805090: nop

    // 0x80805094: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80805098: bne         $v0, $at, L_80805018
    if (ctx->r2 != ctx->r1) {
        // 0x8080509C: nop
    
            goto L_80805018;
    }
    // 0x8080509C: nop

    // 0x808050A0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808050A4: jal         0x80000000
    // 0x808050A8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_6;
    // 0x808050A8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_6:
    // 0x808050AC: bne         $v0, $zero, L_80805010
    if (ctx->r2 != 0) {
        // 0x808050B0: addiu       $s1, $zero, 0x2
        ctx->r17 = ADD32(0, 0X2);
            goto L_80805010;
    }
    // 0x808050B0: addiu       $s1, $zero, 0x2
    ctx->r17 = ADD32(0, 0X2);
    // 0x808050B4: j           L_80805018
    // 0x808050B8: nop

        goto L_80805018;
    // 0x808050B8: nop

L_808050BC:
    // 0x808050BC: bne         $v1, $zero, L_80804FFC
    if (ctx->r3 != 0) {
        // 0x808050C0: nop
    
            goto L_80804FFC;
    }
    // 0x808050C0: nop

    // 0x808050C4: j           L_80805018
    // 0x808050C8: nop

        goto L_80805018;
    // 0x808050C8: nop

L_808050CC:
    // 0x808050CC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808050D0: jal         0x80000000
    // 0x808050D4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A58(rdram, ctx);
        goto after_7;
    // 0x808050D4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_7:
    // 0x808050D8: bne         $v0, $zero, L_80805010
    if (ctx->r2 != 0) {
        // 0x808050DC: nop
    
            goto L_80805010;
    }
    // 0x808050DC: nop

    // 0x808050E0: j           L_80805018
    // 0x808050E4: nop

        goto L_80805018;
    // 0x808050E4: nop

;}
RECOMP_FUNC void func_80800710_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808050E8: lw          $at, 0x164($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X164);
    // 0x808050EC: beq         $at, $zero, L_808050FC
    if (ctx->r1 == 0) {
        // 0x808050F0: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_808050FC;
    }
    // 0x808050F0: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808050F4: jr          $ra
    // 0x808050F8: nop

    return;
    // 0x808050F8: nop

L_808050FC:
    // 0x808050FC: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80805100: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80805104: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805108: jal         0x80000000
    // 0x8080510C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8008E39C(rdram, ctx);
        goto after_0;
    // 0x8080510C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80805110: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80805114: bne         $at, $zero, L_8080515C
    if (ctx->r1 != 0) {
        // 0x80805118: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_8080515C;
    }
    // 0x80805118: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x8080511C: jal         0x8F000004
    // 0x80805120: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x80805120: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_1:
    // 0x80805124: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805128: bne         $v0, $zero, L_8080516C
    if (ctx->r2 != 0) {
        // 0x8080512C: lw          $v1, 0x58B0($at)
        ctx->r3 = MEM_W(ctx->r1, 0X58B0);
            goto L_8080516C;
    }
    // 0x8080512C: lw          $v1, 0x58B0($at)
    ctx->r3 = MEM_W(ctx->r1, 0X58B0);
    // 0x80805130: beq         $v1, $zero, L_8080516C
    if (ctx->r3 == 0) {
        // 0x80805134: nop
    
            goto L_8080516C;
    }
    // 0x80805134: nop

L_80805138:
    // 0x80805138: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080513C: sb          $zero, 0x58B8($at)
    MEM_B(0X58B8, ctx->r1) = 0;
    // 0x80805140: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805144: sw          $zero, 0x58B4($at)
    MEM_W(0X58B4, ctx->r1) = 0;
    // 0x80805148: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080514C: sw          $zero, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = 0;
L_80805150:
    // 0x80805150: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805154: jal         0x80000000
    // 0x80805158: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_2;
    // 0x80805158: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_2:
L_8080515C:
    // 0x8080515C: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80805160: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80805164: jr          $ra
    // 0x80805168: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80805168: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
L_8080516C:
    // 0x8080516C: beq         $v0, $zero, L_80805150
    if (ctx->r2 == 0) {
        // 0x80805170: nop
    
            goto L_80805150;
    }
    // 0x80805170: nop

    // 0x80805174: bne         $v1, $s0, L_80805150
    if (ctx->r3 != ctx->r16) {
        // 0x80805178: nop
    
            goto L_80805150;
    }
    // 0x80805178: nop

    // 0x8080517C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805180: lw          $at, 0x58B4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B4);
    // 0x80805184: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x80805188: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x8080518C: bne         $v0, $at, L_808051AC
    if (ctx->r2 != ctx->r1) {
        // 0x80805190: nop
    
            goto L_808051AC;
    }
    // 0x80805190: nop

    // 0x80805194: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805198: lbu         $at, 0x58B8($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X58B8);
    // 0x8080519C: addiu       $v0, $zero, 0x3
    ctx->r2 = ADD32(0, 0X3);
    // 0x808051A0: xor         $at, $at, $v0
    ctx->r1 = ctx->r1 ^ ctx->r2;
    // 0x808051A4: j           L_8080515C
    // 0x808051A8: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_8080515C;
    // 0x808051A8: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
L_808051AC:
    // 0x808051AC: bne         $v1, $zero, L_80805138
    if (ctx->r3 != 0) {
        // 0x808051B0: nop
    
            goto L_80805138;
    }
    // 0x808051B0: nop

    // 0x808051B4: j           L_80805150
    // 0x808051B8: nop

        goto L_80805150;
    // 0x808051B8: nop

;}
RECOMP_FUNC void func_800F86D8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808051BC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808051C0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808051C4: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808051C8: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808051CC: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x808051D0: lw          $s0, 0x5490($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X5490);
    // 0x808051D4: beq         $s0, $zero, L_8080520C
    if (ctx->r16 == 0) {
        // 0x808051D8: nop
    
            goto L_8080520C;
    }
    // 0x808051D8: nop

    // 0x808051DC: jal         0x80000000
    // 0x808051E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_0;
    // 0x808051E0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
    // 0x808051E4: beq         $s0, $v0, L_80805204
    if (ctx->r16 == ctx->r2) {
        // 0x808051E8: nop
    
            goto L_80805204;
    }
    // 0x808051E8: nop

    // 0x808051EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051F0: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x808051F4: bne         $at, $s0, L_80805204
    if (ctx->r1 != ctx->r16) {
        // 0x808051F8: nop
    
            goto L_80805204;
    }
    // 0x808051F8: nop

    // 0x808051FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805200: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_80805204:
    // 0x80805204: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805208: sw          $v0, 0x5490($at)
    MEM_W(0X5490, ctx->r1) = ctx->r2;
L_8080520C:
    // 0x8080520C: addiu       $at, $s1, 0x5490
    ctx->r1 = ADD32(ctx->r17, 0X5490);
    // 0x80805210: lw          $s0, 0x4($at)
    ctx->r16 = MEM_W(ctx->r1, 0X4);
    // 0x80805214: beq         $s0, $zero, L_80805250
    if (ctx->r16 == 0) {
        // 0x80805218: nop
    
            goto L_80805250;
    }
    // 0x80805218: nop

    // 0x8080521C: jal         0x80000000
    // 0x80805220: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_1;
    // 0x80805220: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80805224: beq         $s0, $v0, L_80805244
    if (ctx->r16 == ctx->r2) {
        // 0x80805228: nop
    
            goto L_80805244;
    }
    // 0x80805228: nop

    // 0x8080522C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805230: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x80805234: bne         $at, $s0, L_80805244
    if (ctx->r1 != ctx->r16) {
        // 0x80805238: nop
    
            goto L_80805244;
    }
    // 0x80805238: nop

    // 0x8080523C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805240: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_80805244:
    // 0x80805244: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805248: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x8080524C: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
L_80805250:
    // 0x80805250: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805254: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805258: lw          $s0, 0x8($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X8);
    // 0x8080525C: beq         $s0, $zero, L_80805298
    if (ctx->r16 == 0) {
        // 0x80805260: nop
    
            goto L_80805298;
    }
    // 0x80805260: nop

    // 0x80805264: jal         0x80000000
    // 0x80805268: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_2;
    // 0x80805268: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x8080526C: beq         $s0, $v0, L_8080528C
    if (ctx->r16 == ctx->r2) {
        // 0x80805270: nop
    
            goto L_8080528C;
    }
    // 0x80805270: nop

    // 0x80805274: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805278: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x8080527C: bne         $at, $s0, L_8080528C
    if (ctx->r1 != ctx->r16) {
        // 0x80805280: nop
    
            goto L_8080528C;
    }
    // 0x80805280: nop

    // 0x80805284: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805288: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_8080528C:
    // 0x8080528C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805290: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805294: sw          $v0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r2;
L_80805298:
    // 0x80805298: lw          $s0, 0xC($s1)
    ctx->r16 = MEM_W(ctx->r17, 0XC);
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
        goto after_3;
    // 0x808052A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x808052AC: beq         $s0, $v0, L_808052CC
    if (ctx->r16 == ctx->r2) {
        // 0x808052B0: nop
    
            goto L_808052CC;
    }
    // 0x808052B0: nop

    // 0x808052B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052B8: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x808052BC: bne         $at, $s0, L_808052CC
    if (ctx->r1 != ctx->r16) {
        // 0x808052C0: nop
    
            goto L_808052CC;
    }
    // 0x808052C0: nop

    // 0x808052C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052C8: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_808052CC:
    // 0x808052CC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808052D0: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808052D4: sw          $v0, 0xC($at)
    MEM_W(0XC, ctx->r1) = ctx->r2;
L_808052D8:
    // 0x808052D8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808052DC: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x808052E0: lw          $s0, 0x10($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X10);
    // 0x808052E4: beq         $s0, $zero, L_80805320
    if (ctx->r16 == 0) {
        // 0x808052E8: nop
    
            goto L_80805320;
    }
    // 0x808052E8: nop

    // 0x808052EC: jal         0x80000000
    // 0x808052F0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_4;
    // 0x808052F0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x808052F4: beq         $s0, $v0, L_80805314
    if (ctx->r16 == ctx->r2) {
        // 0x808052F8: nop
    
            goto L_80805314;
    }
    // 0x808052F8: nop

    // 0x808052FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805300: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x80805304: bne         $at, $s0, L_80805314
    if (ctx->r1 != ctx->r16) {
        // 0x80805308: nop
    
            goto L_80805314;
    }
    // 0x80805308: nop

    // 0x8080530C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805310: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_80805314:
    // 0x80805314: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805318: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x8080531C: sw          $v0, 0x10($at)
    MEM_W(0X10, ctx->r1) = ctx->r2;
L_80805320:
    // 0x80805320: lw          $s0, 0x14($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X14);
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
        goto after_5;
    // 0x80805330: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80805334: beq         $s0, $v0, L_80805354
    if (ctx->r16 == ctx->r2) {
        // 0x80805338: nop
    
            goto L_80805354;
    }
    // 0x80805338: nop

    // 0x8080533C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805340: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x80805344: bne         $at, $s0, L_80805354
    if (ctx->r1 != ctx->r16) {
        // 0x80805348: nop
    
            goto L_80805354;
    }
    // 0x80805348: nop

    // 0x8080534C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805350: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_80805354:
    // 0x80805354: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805358: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x8080535C: sw          $v0, 0x14($at)
    MEM_W(0X14, ctx->r1) = ctx->r2;
L_80805360:
    // 0x80805360: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805364: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805368: lw          $s0, 0x18($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X18);
    // 0x8080536C: beq         $s0, $zero, L_808053A8
    if (ctx->r16 == 0) {
        // 0x80805370: nop
    
            goto L_808053A8;
    }
    // 0x80805370: nop

    // 0x80805374: jal         0x80000000
    // 0x80805378: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_6;
    // 0x80805378: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x8080537C: beq         $s0, $v0, L_8080539C
    if (ctx->r16 == ctx->r2) {
        // 0x80805380: nop
    
            goto L_8080539C;
    }
    // 0x80805380: nop

    // 0x80805384: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805388: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x8080538C: bne         $at, $s0, L_8080539C
    if (ctx->r1 != ctx->r16) {
        // 0x80805390: nop
    
            goto L_8080539C;
    }
    // 0x80805390: nop

    // 0x80805394: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805398: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_8080539C:
    // 0x8080539C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053A0: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808053A4: sw          $v0, 0x18($at)
    MEM_W(0X18, ctx->r1) = ctx->r2;
L_808053A8:
    // 0x808053A8: lw          $s0, 0x1C($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X1C);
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
        goto after_7;
    // 0x808053B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808053BC: beq         $s0, $v0, L_808053DC
    if (ctx->r16 == ctx->r2) {
        // 0x808053C0: nop
    
            goto L_808053DC;
    }
    // 0x808053C0: nop

    // 0x808053C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053C8: lw          $at, 0x58B0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X58B0);
    // 0x808053CC: bne         $at, $s0, L_808053DC
    if (ctx->r1 != ctx->r16) {
        // 0x808053D0: nop
    
            goto L_808053DC;
    }
    // 0x808053D0: nop

    // 0x808053D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053D8: sw          $v0, 0x58B0($at)
    MEM_W(0X58B0, ctx->r1) = ctx->r2;
L_808053DC:
    // 0x808053DC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808053E0: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x808053E4: sw          $v0, 0x1C($at)
    MEM_W(0X1C, ctx->r1) = ctx->r2;
L_808053E8:
    // 0x808053E8: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808053EC: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808053F0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808053F4: jr          $ra
    // 0x808053F8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808053F8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_808000DC_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808053FC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805400: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805404: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805408: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080540C: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805410: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805414: jal         0x8F000004
    // 0x80805418: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80805418: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x8080541C: bne         $v0, $zero, L_80805448
    if (ctx->r2 != 0) {
        // 0x80805420: nop
    
            goto L_80805448;
    }
    // 0x80805420: nop

    // 0x80805424: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805428: addiu       $at, $at, 0x575C
    ctx->r1 = ADD32(ctx->r1, 0X575C);
    // 0x8080542C: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805430: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805434: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80805438: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x8080543C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805440: jal         0x80000000
    // 0x80805444: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805444: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_80805448:
    // 0x80805448: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8080544C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805450: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805454: jr          $ra
    // 0x80805458: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805458: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_80800020_bsblongleg(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080545C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805460: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805464: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805468: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080546C: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805470: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805474: jal         0x8F000004
    // 0x80805478: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80805478: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x8080547C: bne         $v0, $zero, L_808054A8
    if (ctx->r2 != 0) {
        // 0x80805480: nop
    
            goto L_808054A8;
    }
    // 0x80805480: nop

    // 0x80805484: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805488: addiu       $at, $at, 0x5754
    ctx->r1 = ADD32(ctx->r1, 0X5754);
    // 0x8080548C: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805490: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805494: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80805498: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x8080549C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808054A0: jal         0x80000000
    // 0x808054A4: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x808054A4: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_808054A8:
    // 0x808054A8: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808054AC: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808054B0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808054B4: jr          $ra
    // 0x808054B8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808054B8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void tooie_text_timer_advanced(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801C10: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801C14: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80801C18: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80801C1C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80801C20: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80801C24: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80801C28: jal         0x8F000004
    // 0x80801C2C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801C2C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    after_0:
    // 0x80801C30: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80801C34: beq         $v0, $at, L_80801C78
    if (ctx->r2 == ctx->r1) {
        // 0x80801C38: nop
    
            goto L_80801C78;
    }
    // 0x80801C38: nop

    // 0x80801C3C: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80801C40: beq         $v0, $at, L_80801C60
    if (ctx->r2 == ctx->r1) {
        // 0x80801C44: mtc1        $s1, $f0
        ctx->f0.u32l = ctx->r17;
            goto L_80801C60;
    }
    // 0x80801C44: mtc1        $s1, $f0
    ctx->f0.u32l = ctx->r17;
    // 0x80801C48: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80801C4C: bne         $v0, $at, L_80801C8C
    if (ctx->r2 != ctx->r1) {
        // 0x80801C50: nop
    
            goto L_80801C8C;
    }
    // 0x80801C50: nop

    // 0x80801C54: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801C58: j           L_80801C88
    // 0x80801C5C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
        goto L_80801C88;
    // 0x80801C5C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80801C60:
    // 0x80801C60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C64: lwc1        $f2, 0x5518($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5518);
    // 0x80801C68: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80801C6C: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801C70: j           L_80801C88
    // 0x80801C74: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_80801C88;
    // 0x80801C74: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_80801C78:
    // 0x80801C78: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C7C: lwc1        $f0, 0x5564($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5564);
    // 0x80801C80: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80801C84: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80801C88:
    // 0x80801C88: swc1        $f0, 0x1D4($s0)
    MEM_W(0X1D4, ctx->r16) = ctx->f0.u32l;
L_80801C8C:
    // 0x80801C8C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80801C90: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80801C94: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80801C98: jr          $ra
    // 0x80801C9C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80801C9C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
