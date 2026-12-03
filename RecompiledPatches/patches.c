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
RECOMP_FUNC void flag_get_raw_00000D74(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801D74: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80801D78: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80801D7C: sltiu       $at, $a0, 0x20
    ctx->r1 = ctx->r4 < 0X20 ? 1 : 0;
    // 0x80801D80: beq         $at, $zero, L_80801D9C
    if (ctx->r1 == 0) {
        // 0x80801D84: nop
    
            goto L_80801D9C;
    }
    // 0x80801D84: nop

    // 0x80801D88: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801D8C: lw          $at, -0x4670($at)
    ctx->r1 = MEM_W(ctx->r1, -0X4670);
    // 0x80801D90: srlv        $at, $at, $a0
    ctx->r1 = S32(U32(ctx->r1) >> (ctx->r4 & 31));
    // 0x80801D94: j           L_80801E78
    // 0x80801D98: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
        goto L_80801E78;
    // 0x80801D98: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
L_80801D9C:
    // 0x80801D9C: addiu       $at, $a0, -0x29
    ctx->r1 = ADD32(ctx->r4, -0X29);
    // 0x80801DA0: sltiu       $at, $at, 0x57C
    ctx->r1 = ctx->r1 < 0X57C ? 1 : 0;
    // 0x80801DA4: beq         $at, $zero, L_80801DC8
    if (ctx->r1 == 0) {
        // 0x80801DA8: nop
    
            goto L_80801DC8;
    }
    // 0x80801DA8: nop

    // 0x80801DAC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801DB0: lw          $at, -0x3890($at)
    ctx->r1 = MEM_W(ctx->r1, -0X3890);
    // 0x80801DB4: addiu       $a1, $a0, -0x28
    ctx->r5 = ADD32(ctx->r4, -0X28);
    // 0x80801DB8: jal         0x80000000
    // 0x80801DBC: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_0;
    // 0x80801DBC: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_0:
    // 0x80801DC0: j           L_80801E78
    // 0x80801DC4: nop

        goto L_80801E78;
    // 0x80801DC4: nop

L_80801DC8:
    // 0x80801DC8: addiu       $at, $a0, -0x641
    ctx->r1 = ADD32(ctx->r4, -0X641);
    // 0x80801DCC: sltiu       $at, $at, 0xAC
    ctx->r1 = ctx->r1 < 0XAC ? 1 : 0;
    // 0x80801DD0: beq         $at, $zero, L_80801DF8
    if (ctx->r1 == 0) {
        // 0x80801DD4: nop
    
            goto L_80801DF8;
    }
    // 0x80801DD4: nop

    // 0x80801DD8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801DDC: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x80801DE0: lw          $at, 0x4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X4);
    // 0x80801DE4: addiu       $a1, $a0, -0x640
    ctx->r5 = ADD32(ctx->r4, -0X640);
    // 0x80801DE8: jal         0x80000000
    // 0x80801DEC: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_1;
    // 0x80801DEC: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_1:
    // 0x80801DF0: j           L_80801E78
    // 0x80801DF4: nop

        goto L_80801E78;
    // 0x80801DF4: nop

L_80801DF8:
    // 0x80801DF8: addiu       $at, $a0, -0x9C5
    ctx->r1 = ADD32(ctx->r4, -0X9C5);
    // 0x80801DFC: sltiu       $at, $at, 0xFF
    ctx->r1 = ctx->r1 < 0XFF ? 1 : 0;
    // 0x80801E00: beq         $at, $zero, L_80801E28
    if (ctx->r1 == 0) {
        // 0x80801E04: nop
    
            goto L_80801E28;
    }
    // 0x80801E04: nop

    // 0x80801E08: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801E0C: addiu       $at, $at, -0x3890
    ctx->r1 = ADD32(ctx->r1, -0X3890);
    // 0x80801E10: lw          $at, 0x8($at)
    ctx->r1 = MEM_W(ctx->r1, 0X8);
    // 0x80801E14: addiu       $a1, $a0, -0x9C4
    ctx->r5 = ADD32(ctx->r4, -0X9C4);
    // 0x80801E18: jal         0x80000000
    // 0x80801E1C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_2;
    // 0x80801E1C: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_2:
    // 0x80801E20: j           L_80801E78
    // 0x80801E24: nop

        goto L_80801E78;
    // 0x80801E24: nop

L_80801E28:
    // 0x80801E28: addiu       $at, $a0, -0xBB9
    ctx->r1 = ADD32(ctx->r4, -0XBB9);
    // 0x80801E2C: sltiu       $at, $at, 0x5D
    ctx->r1 = ctx->r1 < 0X5D ? 1 : 0;
    // 0x80801E30: beq         $at, $zero, L_80801E54
    if (ctx->r1 == 0) {
        // 0x80801E34: nop
    
            goto L_80801E54;
    }
    // 0x80801E34: nop

    // 0x80801E38: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801E3C: addiu       $at, $at, -0x3880
    ctx->r1 = ADD32(ctx->r1, -0X3880);
    // 0x80801E40: addiu       $a1, $a0, -0xBB8
    ctx->r5 = ADD32(ctx->r4, -0XBB8);
    // 0x80801E44: jal         0x80000000
    // 0x80801E48: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_3;
    // 0x80801E48: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_3:
    // 0x80801E4C: j           L_80801E78
    // 0x80801E50: nop

        goto L_80801E78;
    // 0x80801E50: nop

L_80801E54:
    // 0x80801E54: addiu       $at, $a0, -0xD49
    ctx->r1 = ADD32(ctx->r4, -0XD49);
    // 0x80801E58: sltiu       $at, $at, 0x2C
    ctx->r1 = ctx->r1 < 0X2C ? 1 : 0;
    // 0x80801E5C: beq         $at, $zero, L_80801E78
    if (ctx->r1 == 0) {
        // 0x80801E60: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80801E78;
    }
    // 0x80801E60: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80801E64: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801E68: addiu       $at, $at, -0x3874
    ctx->r1 = ADD32(ctx->r1, -0X3874);
    // 0x80801E6C: addiu       $a1, $a0, -0xD48
    ctx->r5 = ADD32(ctx->r4, -0XD48);
    // 0x80801E70: jal         0x80000000
    // 0x80801E74: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    func_800D9E60(rdram, ctx);
        goto after_4;
    // 0x80801E74: or          $a0, $at, $zero
    ctx->r4 = ctx->r1 | 0;
    after_4:
L_80801E78:
    // 0x80801E78: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80801E7C: jr          $ra
    // 0x80801E80: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80801E80: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_808000B4_baeggaim(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802190: addiu       $sp, $sp, -0x80
    ctx->r29 = ADD32(ctx->r29, -0X80);
    // 0x80802194: sdc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X78, ctx->r29);
    // 0x80802198: sdc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X70, ctx->r29);
    // 0x8080219C: sdc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X68, ctx->r29);
    // 0x808021A0: sdc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X60, ctx->r29);
    // 0x808021A4: sdc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X58, ctx->r29);
    // 0x808021A8: sdc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X50, ctx->r29);
    // 0x808021AC: sw          $ra, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r31;
    // 0x808021B0: sw          $s5, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->r21;
    // 0x808021B4: sw          $s4, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r20;
    // 0x808021B8: sw          $s3, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r19;
    // 0x808021BC: sw          $s2, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r18;
    // 0x808021C0: sw          $s1, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r17;
    // 0x808021C4: sw          $s0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r16;
    // 0x808021C8: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x808021CC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x808021D0: lw          $at, 0x68($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X68);
    // 0x808021D4: lbu         $s5, 0x9($at)
    ctx->r21 = MEM_BU(ctx->r1, 0X9);
    // 0x808021D8: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x808021DC: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x808021E0: addiu       $s2, $a1, 0x4
    ctx->r18 = ADD32(ctx->r5, 0X4);
    // 0x808021E4: jal         0x80000000
    // 0x808021E8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    _baeggcursor_entrypoint_3(rdram, ctx);
        goto after_0;
    // 0x808021E8: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_0:
    // 0x808021EC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808021F0: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x808021F4: bne         $at, $zero, L_808022BC
    if (ctx->r1 != 0) {
        // 0x808021F8: nop
    
            goto L_808022BC;
    }
    // 0x808021F8: nop

    // 0x808021FC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802200: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80802204: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80802208: beq         $at, $zero, L_808022BC
    if (ctx->r1 == 0) {
        // 0x8080220C: nop
    
            goto L_808022BC;
    }
    // 0x8080220C: nop

    // 0x80802210: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80802214: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80802218: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x8080221C: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80802220: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80802224: bne         $at, $s0, L_808022BC
    if (ctx->r1 != ctx->r16) {
        // 0x80802228: nop
    
            goto L_808022BC;
    }
    // 0x80802228: nop

    // 0x8080222C: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80802230: jal         0x8F000028
    // 0x80802234: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_gyro(rdram, ctx);
        goto after_1;
    // 0x80802234: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_1:
    // 0x80802238: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080223C: jal         0x80000000
    // 0x80802240: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    func_80095738(rdram, ctx);
        goto after_2;
    // 0x80802240: addiu       $a1, $zero, 0x2E
    ctx->r5 = ADD32(0, 0X2E);
    after_2:
    // 0x80802244: beq         $v0, $zero, L_80802374
    if (ctx->r2 == 0) {
        // 0x80802248: or          $s3, $v0, $zero
        ctx->r19 = ctx->r2 | 0;
            goto L_80802374;
    }
    // 0x80802248: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
L_8080224C:
    // 0x8080224C: jal         0x8F000004
    // 0x80802250: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80802250: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_3:
    // 0x80802254: or          $s4, $v0, $zero
    ctx->r20 = ctx->r2 | 0;
    // 0x80802258: jal         0x80000000
    // 0x8080225C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_4;
    // 0x8080225C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80802260: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802264: jal         0x80000000
    // 0x80802268: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_5;
    // 0x80802268: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x8080226C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802270: addiu       $a0, $sp, 0x28
    ctx->r4 = ADD32(ctx->r29, 0X28);
    // 0x80802274: jal         0x80801050
    // 0x80802278: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    tooie_aim_stick(rdram, ctx);
        goto after_6;
    // 0x80802278: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_6:
    // 0x8080227C: beq         $v0, $zero, L_80802394
    if (ctx->r2 == 0) {
        // 0x80802280: nop
    
            goto L_80802394;
    }
    // 0x80802280: nop

    // 0x80802284: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802288: lwc1        $f28, 0x28($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X28);
    // 0x8080228C: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80802290: nop

    // 0x80802294: bc1f        L_808022A0
    if (!c1cs) {
        // 0x80802298: nop
    
            goto L_808022A0;
    }
    // 0x80802298: nop

    // 0x8080229C: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_808022A0:
    // 0x808022A0: lwc1        $f24, 0x24($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X24);
    // 0x808022A4: c.eq.s      $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x808022A8: nop

    // 0x808022AC: bc1f        L_8080239C
    if (!c1cs) {
        // 0x808022B0: nop
    
            goto L_8080239C;
    }
    // 0x808022B0: nop

    // 0x808022B4: j           L_8080239C
    // 0x808022B8: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
        goto L_8080239C;
    // 0x808022B8: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_808022BC:
    // 0x808022BC: jal         0x80000000
    // 0x808022C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_7;
    // 0x808022C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808022C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022C8: lwc1        $f2, 0x5D60($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5D60);
    // 0x808022CC: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808022D0: add.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808022D4: jal         0x80000000
    // 0x808022D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x808022D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x808022DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022E0: lwc1        $f2, 0x5E00($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E00);
    // 0x808022E4: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x808022E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808022EC: lwc1        $f4, 0x5DB8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DB8);
    // 0x808022F0: add.s       $f22, $f0, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f22.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808022F4: add.s       $f14, $f20, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = ctx->f20.fl + ctx->f4.fl;
    // 0x808022F8: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x808022FC: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x80802300: jal         0x80000000
    // 0x80802304: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_9;
    // 0x80802304: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_9:
    // 0x80802308: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080230C: lwc1        $f2, 0x5DD4($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DD4);
    // 0x80802310: add.s       $f14, $f22, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f22.fl + ctx->f2.fl;
    // 0x80802314: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x80802318: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x8080231C: jal         0x80000000
    // 0x80802320: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_10;
    // 0x80802320: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_10:
    // 0x80802324: swc1        $f0, 0x4($s1)
    MEM_W(0X4, ctx->r17) = ctx->f0.u32l;
    // 0x80802328: mfc1        $a2, $f0
    ctx->r6 = (int32_t)ctx->f0.u32l;
    // 0x8080232C: lw          $a1, 0x0($s1)
    ctx->r5 = MEM_W(ctx->r17, 0X0);
    // 0x80802330: jal         0x80000000
    // 0x80802334: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_11;
    // 0x80802334: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
L_80802338:
    // 0x80802338: lw          $s0, 0x34($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X34);
    // 0x8080233C: lw          $s1, 0x38($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X38);
    // 0x80802340: lw          $s2, 0x3C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X3C);
    // 0x80802344: lw          $s3, 0x40($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X40);
    // 0x80802348: lw          $s4, 0x44($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X44);
    // 0x8080234C: lw          $s5, 0x48($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X48);
    // 0x80802350: lw          $ra, 0x4C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X4C);
    // 0x80802354: ldc1        $f20, 0x50($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X50);
    // 0x80802358: ldc1        $f22, 0x58($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X58);
    // 0x8080235C: ldc1        $f24, 0x60($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X60);
    // 0x80802360: ldc1        $f26, 0x68($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X68);
    // 0x80802364: ldc1        $f28, 0x70($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X70);
    // 0x80802368: ldc1        $f30, 0x78($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X78);
    // 0x8080236C: jr          $ra
    // 0x80802370: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
    return;
    // 0x80802370: addiu       $sp, $sp, 0x80
    ctx->r29 = ADD32(ctx->r29, 0X80);
L_80802374:
    // 0x80802374: jal         0x80000000
    // 0x80802378: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_1(rdram, ctx);
        goto after_12;
    // 0x80802378: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x8080237C: beq         $v0, $zero, L_8080224C
    if (ctx->r2 == 0) {
        // 0x80802380: nop
    
            goto L_8080224C;
    }
    // 0x80802380: nop

    // 0x80802384: mtc1        $zero, $f28
    ctx->f28.u32l = 0;
    // 0x80802388: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x8080238C: j           L_808023C8
    // 0x80802390: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
        goto L_808023C8;
    // 0x80802390: mov.s       $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    ctx->f24.fl = ctx->f28.fl;
L_80802394:
    // 0x80802394: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
    // 0x80802398: mov.s       $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    ctx->f24.fl = ctx->f20.fl;
L_8080239C:
    // 0x8080239C: andi        $at, $s4, 0x2
    ctx->r1 = ctx->r20 & 0X2;
    // 0x808023A0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808023A4: bne         $at, $zero, L_808023B0
    if (ctx->r1 != 0) {
        // 0x808023A8: nop
    
            goto L_808023B0;
    }
    // 0x808023A8: nop

    // 0x808023AC: neg.s       $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = -ctx->f24.fl;
L_808023B0:
    // 0x808023B0: andi        $at, $s4, 0x1
    ctx->r1 = ctx->r20 & 0X1;
    // 0x808023B4: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808023B8: bne         $at, $zero, L_808023C4
    if (ctx->r1 != 0) {
        // 0x808023BC: nop
    
            goto L_808023C4;
    }
    // 0x808023BC: nop

    // 0x808023C0: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_808023C4:
    // 0x808023C4: sltiu       $s4, $s3, 0x1
    ctx->r20 = ctx->r19 < 0X1 ? 1 : 0;
L_808023C8:
    // 0x808023C8: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808023CC: beq         $s5, $at, L_808023F0
    if (ctx->r21 == ctx->r1) {
        // 0x808023D0: nop
    
            goto L_808023F0;
    }
    // 0x808023D0: nop

    // 0x808023D4: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808023D8: beq         $s5, $at, L_808023F0
    if (ctx->r21 == ctx->r1) {
        // 0x808023DC: nop
    
            goto L_808023F0;
    }
    // 0x808023DC: nop

    // 0x808023E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808023E4: sw          $zero, 0x6030($at)
    MEM_W(0X6030, ctx->r1) = 0;
    // 0x808023E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808023EC: sw          $zero, 0x6034($at)
    MEM_W(0X6034, ctx->r1) = 0;
L_808023F0:
    // 0x808023F0: jal         0x80000000
    // 0x808023F4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_13;
    // 0x808023F4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_13:
    // 0x808023F8: jal         0x80000000
    // 0x808023FC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800A8984(rdram, ctx);
        goto after_14;
    // 0x808023FC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_14:
    // 0x80802400: beq         $v0, $zero, L_80802414
    if (ctx->r2 == 0) {
        // 0x80802404: nop
    
            goto L_80802414;
    }
    // 0x80802404: nop

    // 0x80802408: lwc1        $f0, 0xF4($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0XF4);
    // 0x8080240C: j           L_80802418
    // 0x80802410: nop

        goto L_80802418;
    // 0x80802410: nop

L_80802414:
    // 0x80802414: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_80802418:
    // 0x80802418: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080241C: lwc1        $f4, 0x5D68($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D68);
    // 0x80802420: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802424: lwc1        $f2, 0x5DA0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DA0);
    // 0x80802428: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x8080242C: nop

    // 0x80802430: bc1t        L_80802440
    if (c1cs) {
        // 0x80802434: nop
    
            goto L_80802440;
    }
    // 0x80802434: nop

    // 0x80802438: j           L_80802458
    // 0x8080243C: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
        goto L_80802458;
    // 0x8080243C: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80802440:
    // 0x80802440: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802444: lwc1        $f4, 0x5D60($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D60);
    // 0x80802448: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080244C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802450: lwc1        $f6, 0x5E24($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5E24);
    // 0x80802454: mul.s       $f26, $f4, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
L_80802458:
    // 0x80802458: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080245C: lwc1        $f4, 0x5E04($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5E04);
    // 0x80802460: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80802464: nop

    // 0x80802468: bc1f        L_80802474
    if (!c1cs) {
        // 0x8080246C: nop
    
            goto L_80802474;
    }
    // 0x8080246C: nop

    // 0x80802470: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80802474:
    // 0x80802474: jal         0x80000000
    // 0x80802478: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_15;
    // 0x80802478: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x8080247C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802480: lwc1        $f2, 0x5DC8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DC8);
    // 0x80802484: jal         0x80000000
    // 0x80802488: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    func_800D8FF8(rdram, ctx);
        goto after_16;
    // 0x80802488: mul.s       $f20, $f0, $f2
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    after_16:
    // 0x8080248C: mul.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f20.fl, ctx->f0.fl);
    // 0x80802490: beq         $s4, $zero, L_808025E8
    if (ctx->r20 == 0) {
        // 0x80802494: mul.s       $f22, $f0, $f26
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
            goto L_808025E8;
    }
    // 0x80802494: mul.s       $f22, $f0, $f26
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f26.fl);
    // 0x80802498: lwc1        $f2, 0x1C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x8080249C: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
    // 0x808024A0: nop

    // 0x808024A4: c.ueq.s     $f28, $f30
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f28.fl == ctx->f30.fl;
    // 0x808024A8: nop

    // 0x808024AC: bc1f        L_808024EC
    if (!c1cs) {
        // 0x808024B0: lwc1        $f20, 0x20($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
            goto L_808024EC;
    }
    // 0x808024B0: lwc1        $f20, 0x20($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X20);
    // 0x808024B4: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x808024B8: nop

    // 0x808024BC: c.ueq.s     $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f24.fl == ctx->f0.fl;
    // 0x808024C0: nop

    // 0x808024C4: bc1f        L_808024EC
    if (!c1cs) {
        // 0x808024C8: nop
    
            goto L_808024EC;
    }
    // 0x808024C8: nop

    // 0x808024CC: c.ueq.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x808024D0: nop

    // 0x808024D4: bc1f        L_808024EC
    if (!c1cs) {
        // 0x808024D8: nop
    
            goto L_808024EC;
    }
    // 0x808024D8: nop

    // 0x808024DC: c.eq.s      $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl == ctx->f0.fl;
    // 0x808024E0: nop

    // 0x808024E4: bc1t        L_8080258C
    if (c1cs) {
        // 0x808024E8: nop
    
            goto L_8080258C;
    }
    // 0x808024E8: nop

L_808024EC:
    // 0x808024EC: swc1        $f2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f2.u32l;
    // 0x808024F0: swc1        $f22, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f22.u32l;
    // 0x808024F4: jal         0x80000000
    // 0x808024F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bafpctrl_entrypoint_3(rdram, ctx);
        goto after_17;
    // 0x808024F8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
    // 0x808024FC: jal         0x80000000
    // 0x80802500: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_18;
    // 0x80802500: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
    after_18:
    // 0x80802504: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802508: jal         0x80000000
    // 0x8080250C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_19;
    // 0x8080250C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_19:
    // 0x80802510: or          $s3, $v0, $zero
    ctx->r19 = ctx->r2 | 0;
    // 0x80802514: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x80802518: jal         0x80000000
    // 0x8080251C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_20;
    // 0x8080251C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_20:
    // 0x80802520: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802524: lwc1        $f0, 0x5DC8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DC8);
    // 0x80802528: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x8080252C: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80802530: mul.s       $f22, $f0, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80802534: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x80802538: lwc1        $f2, 0x2C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080253C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802540: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80802544: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x80802548: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8080254C: jal         0x80000000
    // 0x80802550: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_21;
    // 0x80802550: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_21:
    // 0x80802554: bne         $v0, $zero, L_80802578
    if (ctx->r2 != 0) {
        // 0x80802558: nop
    
            goto L_80802578;
    }
    // 0x80802558: nop

    // 0x8080255C: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x80802560: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802564: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80802568: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x8080256C: jal         0x80000000
    // 0x80802570: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_22;
    // 0x80802570: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    after_22:
    // 0x80802574: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80802578:
    // 0x80802578: sw          $zero, 0x30($sp)
    MEM_W(0X30, ctx->r29) = 0;
    // 0x8080257C: addiu       $a1, $sp, 0x28
    ctx->r5 = ADD32(ctx->r29, 0X28);
    // 0x80802580: jal         0x80000000
    // 0x80802584: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_23;
    // 0x80802584: or          $a0, $s3, $zero
    ctx->r4 = ctx->r19 | 0;
    after_23:
    // 0x80802588: lwc1        $f22, 0x18($sp)
    ctx->f22.u32l = MEM_W(ctx->r29, 0X18);
L_8080258C:
    // 0x8080258C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802590: sw          $zero, 0x6030($at)
    MEM_W(0X6030, ctx->r1) = 0;
    // 0x80802594: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802598: jal         0x80000000
    // 0x8080259C: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    func_80095738(rdram, ctx);
        goto after_24;
    // 0x8080259C: addiu       $a1, $zero, 0x3A
    ctx->r5 = ADD32(0, 0X3A);
    after_24:
    // 0x808025A0: beq         $v0, $zero, L_808025DC
    if (ctx->r2 == 0) {
        // 0x808025A4: nop
    
            goto L_808025DC;
    }
    // 0x808025A4: nop

    // 0x808025A8: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808025AC: beq         $s5, $at, L_808025C0
    if (ctx->r21 == ctx->r1) {
        // 0x808025B0: nop
    
            goto L_808025C0;
    }
    // 0x808025B0: nop

    // 0x808025B4: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808025B8: bne         $s5, $at, L_8080262C
    if (ctx->r21 != ctx->r1) {
        // 0x808025BC: nop
    
            goto L_8080262C;
    }
    // 0x808025BC: nop

L_808025C0:
    // 0x808025C0: lwc1        $f0, 0x1C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x808025C4: mul.s       $f0, $f26, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f26.fl, ctx->f0.fl);
    // 0x808025C8: mul.s       $f2, $f24, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x808025CC: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x808025D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808025D4: lwc1        $f2, 0x6034($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X6034);
    // 0x808025D8: add.s       $f30, $f2, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f2.fl + ctx->f0.fl;
L_808025DC:
    // 0x808025DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808025E0: j           L_8080262C
    // 0x808025E4: swc1        $f30, 0x6034($at)
    MEM_W(0X6034, ctx->r1) = ctx->f30.u32l;
        goto L_8080262C;
    // 0x808025E4: swc1        $f30, 0x6034($at)
    MEM_W(0X6034, ctx->r1) = ctx->f30.u32l;
L_808025E8:
    // 0x808025E8: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808025EC: beq         $s5, $at, L_80802600
    if (ctx->r21 == ctx->r1) {
        // 0x808025F0: nop
    
            goto L_80802600;
    }
    // 0x808025F0: nop

    // 0x808025F4: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808025F8: bne         $s5, $at, L_8080262C
    if (ctx->r21 != ctx->r1) {
        // 0x808025FC: nop
    
            goto L_8080262C;
    }
    // 0x808025FC: nop

L_80802600:
    // 0x80802600: beq         $s3, $zero, L_80802638
    if (ctx->r19 == 0) {
        // 0x80802604: nop
    
            goto L_80802638;
    }
    // 0x80802604: nop

    // 0x80802608: mul.s       $f0, $f24, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f22.fl);
    // 0x8080260C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802610: lwc1        $f2, 0x6034($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X6034);
    // 0x80802614: add.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802618: mul.s       $f0, $f28, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f28.fl, ctx->f22.fl);
    // 0x8080261C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802620: lwc1        $f4, 0x6030($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X6030);
    // 0x80802624: j           L_808026E8
    // 0x80802628: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
        goto L_808026E8;
    // 0x80802628: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_8080262C:
    // 0x8080262C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802630: j           L_80802710
    // 0x80802634: lwc1        $f0, 0x6030($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X6030);
        goto L_80802710;
    // 0x80802634: lwc1        $f0, 0x6030($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X6030);
L_80802638:
    // 0x80802638: jal         0x80000000
    // 0x8080263C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_25;
    // 0x8080263C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_25:
    // 0x80802640: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80802644: nop

    // 0x80802648: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x8080264C: nop

    // 0x80802650: bc1f        L_8080265C
    if (!c1cs) {
        // 0x80802654: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_8080265C;
    }
    // 0x80802654: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802658: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
L_8080265C:
    // 0x8080265C: jal         0x80000000
    // 0x80802660: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_26;
    // 0x80802660: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_26:
    // 0x80802664: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x80802668: nop

    // 0x8080266C: bc1f        L_80802678
    if (!c1cs) {
        // 0x80802670: nop
    
            goto L_80802678;
    }
    // 0x80802670: nop

    // 0x80802674: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80802678:
    // 0x80802678: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x8080267C: nop

    // 0x80802680: bc1f        L_8080268C
    if (!c1cs) {
        // 0x80802684: nop
    
            goto L_8080268C;
    }
    // 0x80802684: nop

    // 0x80802688: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_8080268C:
    // 0x8080268C: jal         0x80000000
    // 0x80802690: nop

    func_800D8FF8(rdram, ctx);
        goto after_27;
    // 0x80802690: nop

    after_27:
    // 0x80802694: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802698: lwc1        $f2, 0x5E2C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x8080269C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808026A0: lwc1        $f4, 0x5DFC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DFC);
    // 0x808026A4: mul.s       $f4, $f20, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f20.fl, ctx->f4.fl);
    // 0x808026A8: mul.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f4.fl, ctx->f0.fl);
    // 0x808026AC: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808026B0: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x808026B4: nop

    // 0x808026B8: bc1f        L_808026C4
    if (!c1cs) {
        // 0x808026BC: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808026C4;
    }
    // 0x808026BC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808026C0: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_808026C4:
    // 0x808026C4: lwc1        $f4, 0x6034($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X6034);
    // 0x808026C8: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x808026CC: nop

    // 0x808026D0: bc1t        L_808026DC
    if (c1cs) {
        // 0x808026D4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808026DC;
    }
    // 0x808026D4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808026D8: mov.s       $f22, $f2
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 2);
    ctx->f22.fl = ctx->f2.fl;
L_808026DC:
    // 0x808026DC: mul.s       $f2, $f4, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f22.fl);
    // 0x808026E0: lwc1        $f0, 0x6030($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X6030);
    // 0x808026E4: mul.s       $f0, $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f22.fl);
L_808026E8:
    // 0x808026E8: lwc1        $f4, 0x20($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X20);
    // 0x808026EC: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x808026F0: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x808026F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808026F8: swc1        $f0, 0x6030($at)
    MEM_W(0X6030, ctx->r1) = ctx->f0.u32l;
    // 0x808026FC: lwc1        $f4, 0x1C($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80802700: mul.s       $f4, $f4, $f26
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f26.fl);
    // 0x80802704: sub.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f2.fl - ctx->f4.fl;
    // 0x80802708: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080270C: swc1        $f2, 0x6034($at)
    MEM_W(0X6034, ctx->r1) = ctx->f2.u32l;
L_80802710:
    // 0x80802710: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802714: lwc1        $f2, 0x5DE0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DE0);
    // 0x80802718: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080271C: nop

    // 0x80802720: bc1t        L_80802740
    if (c1cs) {
        // 0x80802724: nop
    
            goto L_80802740;
    }
    // 0x80802724: nop

    // 0x80802728: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080272C: lwc1        $f2, 0x5D60($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5D60);
    // 0x80802730: c.ole.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80802734: nop

    // 0x80802738: bc1t        L_8080274C
    if (c1cs) {
        // 0x8080273C: nop
    
            goto L_8080274C;
    }
    // 0x8080273C: nop

L_80802740:
    // 0x80802740: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802744: swc1        $f2, 0x6030($at)
    MEM_W(0X6030, ctx->r1) = ctx->f2.u32l;
    // 0x80802748: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_8080274C:
    // 0x8080274C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802750: lwc1        $f4, 0x5DE8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DE8);
    // 0x80802754: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80802758: lwc1        $f2, 0x6034($v0)
    ctx->f2.u32l = MEM_W(ctx->r2, 0X6034);
    // 0x8080275C: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x80802760: nop

    // 0x80802764: bc1t        L_80802784
    if (c1cs) {
        // 0x80802768: nop
    
            goto L_80802784;
    }
    // 0x80802768: nop

    // 0x8080276C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802770: lwc1        $f4, 0x5E00($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5E00);
    // 0x80802774: c.ole.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl <= ctx->f4.fl;
    // 0x80802778: nop

    // 0x8080277C: bc1t        L_8080278C
    if (c1cs) {
        // 0x80802780: nop
    
            goto L_8080278C;
    }
    // 0x80802780: nop

L_80802784:
    // 0x80802784: swc1        $f4, 0x6034($v0)
    MEM_W(0X6034, ctx->r2) = ctx->f4.u32l;
    // 0x80802788: mov.s       $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.fl = ctx->f4.fl;
L_8080278C:
    // 0x8080278C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802790: lwc1        $f4, 0x5D60($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D60);
    // 0x80802794: add.s       $f20, $f2, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x80802798: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080279C: lwc1        $f2, 0x5DD8($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DD8);
    // 0x808027A0: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x808027A4: beq         $s5, $at, L_808027B8
    if (ctx->r21 == ctx->r1) {
        // 0x808027A8: add.s       $f14, $f0, $f2
        CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
            goto L_808027B8;
    }
    // 0x808027A8: add.s       $f14, $f0, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x808027AC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x808027B0: bne         $s5, $at, L_808027C0
    if (ctx->r21 != ctx->r1) {
        // 0x808027B4: nop
    
            goto L_808027C0;
    }
    // 0x808027B4: nop

L_808027B8:
    // 0x808027B8: j           L_808027EC
    // 0x808027BC: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
        goto L_808027EC;
    // 0x808027BC: swc1        $f14, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f14.u32l;
L_808027C0:
    // 0x808027C0: lwc1        $f12, 0x0($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X0);
    // 0x808027C4: lui         $at, 0x40EC
    ctx->r1 = S32(0X40EC << 16);
    // 0x808027C8: jal         0x80000000
    // 0x808027CC: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    func_80800008_baeggaim(rdram, ctx);
        goto after_28;
    // 0x808027CC: ori         $a2, $at, 0xCCCD
    ctx->r6 = ctx->r1 | 0XCCCD;
    after_28:
    // 0x808027D0: swc1        $f0, 0x0($s1)
    MEM_W(0X0, ctx->r17) = ctx->f0.u32l;
    // 0x808027D4: lwc1        $f12, 0x4($s1)
    ctx->f12.u32l = MEM_W(ctx->r17, 0X4);
    // 0x808027D8: mov.s       $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    ctx->f14.fl = ctx->f20.fl;
    // 0x808027DC: jal         0x80000000
    // 0x808027E0: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    func_80800008_baeggaim(rdram, ctx);
        goto after_29;
    // 0x808027E0: lui         $a2, 0x40B0
    ctx->r6 = S32(0X40B0 << 16);
    after_29:
    // 0x808027E4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808027E8: lwc1        $f14, 0x0($s1)
    ctx->f14.u32l = MEM_W(ctx->r17, 0X0);
L_808027EC:
    // 0x808027EC: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x808027F0: mfc1        $a1, $f14
    ctx->r5 = (int32_t)ctx->f14.u32l;
    // 0x808027F4: nop

    // 0x808027F8: mfc1        $a2, $f20
    ctx->r6 = (int32_t)ctx->f20.u32l;
    // 0x808027FC: nop

    // 0x80802800: jal         0x80000000
    // 0x80802804: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _baeggcursor_entrypoint_10(rdram, ctx);
        goto after_30;
    // 0x80802804: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_30:
    // 0x80802808: j           L_80802338
    // 0x8080280C: nop

        goto L_80802338;
    // 0x8080280C: nop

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
    // 0x80801094: sb          $v0, 0x6040($at)
    MEM_B(0X6040, ctx->r1) = ctx->r2;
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
    // 0x80802810: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x80802814: sdc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X58, ctx->r29);
    // 0x80802818: sdc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X50, ctx->r29);
    // 0x8080281C: sdc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X48, ctx->r29);
    // 0x80802820: sdc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X40, ctx->r29);
    // 0x80802824: sdc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X38, ctx->r29);
    // 0x80802828: sdc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X30, ctx->r29);
    // 0x8080282C: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x80802830: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x80802834: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x80802838: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x8080283C: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x80802840: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80802844: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80802848: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8080284C: lw          $s3, 0x188($a0)
    ctx->r19 = MEM_W(ctx->r4, 0X188);
    // 0x80802850: addiu       $a3, $s3, 0x11C
    ctx->r7 = ADD32(ctx->r19, 0X11C);
    // 0x80802854: addiu       $a1, $zero, 0xA
    ctx->r5 = ADD32(0, 0XA);
    // 0x80802858: jal         0x80000000
    // 0x8080285C: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_0;
    // 0x8080285C: addiu       $a2, $zero, 0xD
    ctx->r6 = ADD32(0, 0XD);
    after_0:
    // 0x80802860: addiu       $a3, $s3, 0x124
    ctx->r7 = ADD32(ctx->r19, 0X124);
    // 0x80802864: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802868: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    // 0x8080286C: jal         0x80000000
    // 0x80802870: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    func_80804488_bsfirstp(rdram, ctx);
        goto after_1;
    // 0x80802870: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    after_1:
    // 0x80802874: addiu       $s2, $zero, 0x0
    ctx->r18 = ADD32(0, 0X0);
    // 0x80802878: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x8080287C: beq         $s1, $at, L_8080294C
    if (ctx->r17 == ctx->r1) {
        // 0x80802880: mtc1        $zero, $f22
        ctx->f22.u32l = 0;
            goto L_8080294C;
    }
    // 0x80802880: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80802884: lw          $s4, 0x118($s3)
    ctx->r20 = MEM_W(ctx->r19, 0X118);
    // 0x80802888: lwc1        $f30, 0x124($s3)
    ctx->f30.u32l = MEM_W(ctx->r19, 0X124);
    // 0x8080288C: lwc1        $f28, 0x11C($s3)
    ctx->f28.u32l = MEM_W(ctx->r19, 0X11C);
    // 0x80802890: beq         $s1, $zero, L_808028D0
    if (ctx->r17 == 0) {
        // 0x80802894: nop
    
            goto L_808028D0;
    }
    // 0x80802894: nop

    // 0x80802898: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8080289C: bne         $s1, $at, L_80802BA4
    if (ctx->r17 != ctx->r1) {
        // 0x808028A0: nop
    
            goto L_80802BA4;
    }
    // 0x808028A0: nop

    // 0x808028A4: sltiu       $at, $s4, 0x1
    ctx->r1 = ctx->r20 < 0X1 ? 1 : 0;
    // 0x808028A8: bne         $at, $zero, L_808028B4
    if (ctx->r1 != 0) {
        // 0x808028AC: nop
    
            goto L_808028B4;
    }
    // 0x808028AC: nop

    // 0x808028B0: mtc1        $zero, $f30
    ctx->f30.u32l = 0;
L_808028B4:
    // 0x808028B4: jal         0x80000000
    // 0x808028B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_2;
    // 0x808028B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x808028BC: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808028C0: jal         0x80000000
    // 0x808028C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_3;
    // 0x808028C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x808028C8: j           L_80802A90
    // 0x808028CC: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
        goto L_80802A90;
    // 0x808028CC: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_808028D0:
    // 0x808028D0: jal         0x80000000
    // 0x808028D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A3274(rdram, ctx);
        goto after_4;
    // 0x808028D4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x808028D8: addiu       $at, $zero, 0x9
    ctx->r1 = ADD32(0, 0X9);
    // 0x808028DC: xor         $at, $v0, $at
    ctx->r1 = ctx->r2 ^ ctx->r1;
    // 0x808028E0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808028E4: lui         $v0, 0x8012
    ctx->r2 = S32(0X8012 << 16);
    // 0x808028E8: lbu         $v0, 0x7760($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X7760);
    // 0x808028EC: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x808028F0: and         $s2, $at, $v0
    ctx->r18 = ctx->r1 & ctx->r2;
    // 0x808028F4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x808028F8: bne         $s2, $at, L_80802960
    if (ctx->r18 != ctx->r1) {
        // 0x808028FC: nop
    
            goto L_80802960;
    }
    // 0x808028FC: nop

    // 0x80802900: bne         $s4, $zero, L_80802960
    if (ctx->r20 != 0) {
        // 0x80802904: nop
    
            goto L_80802960;
    }
    // 0x80802904: nop

    // 0x80802908: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x8080290C: jal         0x80801050
    // 0x80802910: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_aim_stick(rdram, ctx);
        goto after_5;
    // 0x80802910: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_5:
    // 0x80802914: jal         0x8F000004
    // 0x80802918: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    tooie_option(rdram, ctx);
        goto after_6;
    // 0x80802918: addiu       $a0, $zero, 0x7
    ctx->r4 = ADD32(0, 0X7);
    after_6:
    // 0x8080291C: beq         $v0, $zero, L_808029AC
    if (ctx->r2 == 0) {
        // 0x80802920: nop
    
            goto L_808029AC;
    }
    // 0x80802920: nop

    // 0x80802924: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802928: add.s       $f24, $f28, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f24.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x8080292C: jal         0x80000000
    // 0x80802930: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_7;
    // 0x80802930: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80802934: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802938: jal         0x80000000
    // 0x8080293C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_8;
    // 0x8080293C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80802940: lwc1        $f2, 0x10($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X10);
    // 0x80802944: j           L_80802A0C
    // 0x80802948: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
        goto L_80802A0C;
    // 0x80802948: add.s       $f2, $f30, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f2.fl;
L_8080294C:
    // 0x8080294C: mov.s       $f20, $f22
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 22);
    ctx->f20.fl = ctx->f22.fl;
    // 0x80802950: mov.s       $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    ctx->f26.fl = ctx->f22.fl;
    // 0x80802954: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
    // 0x80802958: j           L_80802A90
    // 0x8080295C: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
        goto L_80802A90;
    // 0x8080295C: mov.s       $f28, $f22
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 22);
    ctx->f28.fl = ctx->f22.fl;
L_80802960:
    // 0x80802960: beq         $s4, $zero, L_80802988
    if (ctx->r20 == 0) {
        // 0x80802964: nop
    
            goto L_80802988;
    }
    // 0x80802964: nop

    // 0x80802968: jal         0x80000000
    // 0x8080296C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x8080296C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x80802970: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802974: jal         0x80000000
    // 0x80802978: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_10;
    // 0x80802978: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_10:
    // 0x8080297C: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x80802980: j           L_80802A90
    // 0x80802984: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_80802A90;
    // 0x80802984: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_80802988:
    // 0x80802988: jal         0x80000000
    // 0x8080298C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_11;
    // 0x8080298C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x80802990: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802994: jal         0x80000000
    // 0x80802998: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_12;
    // 0x80802998: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x8080299C: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808029A0: mov.s       $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    ctx->f26.fl = ctx->f30.fl;
    // 0x808029A4: j           L_80802A90
    // 0x808029A8: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
        goto L_80802A90;
    // 0x808029A8: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_808029AC:
    // 0x808029AC: jal         0x8F000004
    // 0x808029B0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x808029B0: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_13:
    // 0x808029B4: or          $s2, $v0, $zero
    ctx->r18 = ctx->r2 | 0;
    // 0x808029B8: jal         0x80000000
    // 0x808029BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_14;
    // 0x808029BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_14:
    // 0x808029C0: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x808029C4: jal         0x80000000
    // 0x808029C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_15;
    // 0x808029C8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x808029CC: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x808029D0: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x808029D4: add.s       $f2, $f30, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x808029D8: andi        $at, $s2, 0x2
    ctx->r1 = ctx->r18 & 0X2;
    // 0x808029DC: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x808029E0: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x808029E4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808029E8: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x808029EC: bne         $at, $zero, L_808029F8
    if (ctx->r1 != 0) {
        // 0x808029F0: sb          $v1, 0x6038($v0)
        MEM_B(0X6038, ctx->r2) = ctx->r3;
            goto L_808029F8;
    }
    // 0x808029F0: sb          $v1, 0x6038($v0)
    MEM_B(0X6038, ctx->r2) = ctx->r3;
    // 0x808029F4: neg.s       $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = -ctx->f2.fl;
L_808029F8:
    // 0x808029F8: andi        $at, $s2, 0x1
    ctx->r1 = ctx->r18 & 0X1;
    // 0x808029FC: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802A00: bne         $at, $zero, L_80802A0C
    if (ctx->r1 != 0) {
        // 0x80802A04: add.s       $f0, $f28, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_80802A0C;
    }
    // 0x80802A04: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x80802A08: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80802A0C:
    // 0x80802A0C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802A10: lwc1        $f28, 0x5E0C($at)
    ctx->f28.u32l = MEM_W(ctx->r1, 0X5E0C);
    // 0x80802A14: c.olt.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl < ctx->f28.fl;
    // 0x80802A18: nop

    // 0x80802A1C: bc1t        L_80802A28
    if (c1cs) {
        // 0x80802A20: mov.s       $f20, $f28
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
            goto L_80802A28;
    }
    // 0x80802A20: mov.s       $f20, $f28
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 28);
    ctx->f20.fl = ctx->f28.fl;
    // 0x80802A24: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_80802A28:
    // 0x80802A28: c.olt.s     $f2, $f28
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f2.fl < ctx->f28.fl;
    // 0x80802A2C: nop

    // 0x80802A30: bc1t        L_80802A3C
    if (c1cs) {
        // 0x80802A34: mov.s       $f26, $f28
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
            goto L_80802A3C;
    }
    // 0x80802A34: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80802A38: mov.s       $f26, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    ctx->f26.fl = ctx->f2.fl;
L_80802A3C:
    // 0x80802A3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802A40: lwc1        $f0, 0x5E2C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80802A44: c.ole.s     $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f26.fl <= ctx->f0.fl;
    // 0x80802A48: nop

    // 0x80802A4C: bc1f        L_80802BDC
    if (!c1cs) {
        // 0x80802A50: nop
    
            goto L_80802BDC;
    }
    // 0x80802A50: nop

    // 0x80802A54: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802A58: nop

    // 0x80802A5C: bc1f        L_80802BEC
    if (!c1cs) {
        // 0x80802A60: nop
    
            goto L_80802BEC;
    }
    // 0x80802A60: nop

L_80802A64:
    // 0x80802A64: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802A68: nop

    // 0x80802A6C: bc1f        L_80802BFC
    if (!c1cs) {
        // 0x80802A70: nop
    
            goto L_80802BFC;
    }
    // 0x80802A70: nop

L_80802A74:
    // 0x80802A74: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80802A78: nop

    // 0x80802A7C: bc1t        L_80802A88
    if (c1cs) {
        // 0x80802A80: nop
    
            goto L_80802A88;
    }
    // 0x80802A80: nop

L_80802A84:
    // 0x80802A84: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80802A88:
    // 0x80802A88: addiu       $s2, $zero, 0x1
    ctx->r18 = ADD32(0, 0X1);
    // 0x80802A8C: mov.s       $f30, $f22
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 22);
    ctx->f30.fl = ctx->f22.fl;
L_80802A90:
    // 0x80802A90: addiu       $a0, $s3, 0x12C
    ctx->r4 = ADD32(ctx->r19, 0X12C);
    // 0x80802A94: jal         0x80000000
    // 0x80802A98: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_16;
    // 0x80802A98: mfc1        $a1, $f28
    ctx->r5 = (int32_t)ctx->f28.u32l;
    after_16:
    // 0x80802A9C: addiu       $a0, $s3, 0x148
    ctx->r4 = ADD32(ctx->r19, 0X148);
    // 0x80802AA0: jal         0x80000000
    // 0x80802AA4: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_17;
    // 0x80802AA4: mfc1        $a1, $f30
    ctx->r5 = (int32_t)ctx->f30.u32l;
    after_17:
    // 0x80802AA8: addiu       $a0, $s3, 0x164
    ctx->r4 = ADD32(ctx->r19, 0X164);
    // 0x80802AAC: jal         0x80000000
    // 0x80802AB0: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_18;
    // 0x80802AB0: mfc1        $a1, $f20
    ctx->r5 = (int32_t)ctx->f20.u32l;
    after_18:
    // 0x80802AB4: addiu       $a0, $s3, 0x180
    ctx->r4 = ADD32(ctx->r19, 0X180);
    // 0x80802AB8: jal         0x80000000
    // 0x80802ABC: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    func_808045FC_bsfirstp(rdram, ctx);
        goto after_19;
    // 0x80802ABC: mfc1        $a1, $f26
    ctx->r5 = (int32_t)ctx->f26.u32l;
    after_19:
    // 0x80802AC0: bne         $s1, $zero, L_80802BA4
    if (ctx->r17 != 0) {
        // 0x80802AC4: nop
    
            goto L_80802BA4;
    }
    // 0x80802AC4: nop

    // 0x80802AC8: beq         $s2, $zero, L_80802BA4
    if (ctx->r18 == 0) {
        // 0x80802ACC: nop
    
            goto L_80802BA4;
    }
    // 0x80802ACC: nop

    // 0x80802AD0: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x80802AD4: jal         0x8F000028
    // 0x80802AD8: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    tooie_gyro(rdram, ctx);
        goto after_20;
    // 0x80802AD8: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_20:
    // 0x80802ADC: jal         0x8F000004
    // 0x80802AE0: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    tooie_option(rdram, ctx);
        goto after_21;
    // 0x80802AE0: addiu       $a0, $zero, 0x6
    ctx->r4 = ADD32(0, 0X6);
    after_21:
    // 0x80802AE4: beq         $v0, $zero, L_80802AF0
    if (ctx->r2 == 0) {
        // 0x80802AE8: nop
    
            goto L_80802AF0;
    }
    // 0x80802AE8: nop

    // 0x80802AEC: sw          $zero, 0x10($s3)
    MEM_W(0X10, ctx->r19) = 0;
L_80802AF0:
    // 0x80802AF0: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x80802AF4: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802AF8: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802AFC: nop

    // 0x80802B00: bc1t        L_80802B38
    if (c1cs) {
        // 0x80802B04: nop
    
            goto L_80802B38;
    }
    // 0x80802B04: nop

    // 0x80802B08: jal         0x80000000
    // 0x80802B0C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C984(rdram, ctx);
        goto after_22;
    // 0x80802B0C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_22:
    // 0x80802B10: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802B14: jal         0x80000000
    // 0x80802B18: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    func_800136E4(rdram, ctx);
        goto after_23;
    // 0x80802B18: sub.s       $f12, $f0, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f2.fl;
    after_23:
    // 0x80802B1C: mfc1        $s1, $f0
    ctx->r17 = (int32_t)ctx->f0.u32l;
    // 0x80802B20: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802B24: jal         0x80000000
    // 0x80802B28: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C914(rdram, ctx);
        goto after_24;
    // 0x80802B28: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_24:
    // 0x80802B2C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802B30: jal         0x80000000
    // 0x80802B34: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    func_8009C944(rdram, ctx);
        goto after_25;
    // 0x80802B34: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    after_25:
L_80802B38:
    // 0x80802B38: lwc1        $f0, 0x10($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X10);
    // 0x80802B3C: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802B40: nop

    // 0x80802B44: bc1t        L_80802BA4
    if (c1cs) {
        // 0x80802B48: nop
    
            goto L_80802BA4;
    }
    // 0x80802B48: nop

    // 0x80802B4C: lwc1        $f2, 0x25C($s3)
    ctx->f2.u32l = MEM_W(ctx->r19, 0X25C);
    // 0x80802B50: lwc1        $f4, 0x1EC($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1EC);
    // 0x80802B54: add.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl + ctx->f2.fl;
    // 0x80802B58: lwc1        $f4, 0x20C($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X20C);
    // 0x80802B5C: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
    // 0x80802B60: lwc1        $f4, 0x1E8($s3)
    ctx->f4.u32l = MEM_W(ctx->r19, 0X1E8);
    // 0x80802B64: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x80802B68: nop

    // 0x80802B6C: bc1f        L_80802B78
    if (!c1cs) {
        // 0x80802B70: mov.s       $f8, $f4
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
            goto L_80802B78;
    }
    // 0x80802B70: mov.s       $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    ctx->f8.fl = ctx->f4.fl;
    // 0x80802B74: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80802B78:
    // 0x80802B78: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80802B7C: nop

    // 0x80802B80: bc1t        L_80802B8C
    if (c1cs) {
        // 0x80802B84: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_80802B8C;
    }
    // 0x80802B84: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80802B88: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80802B8C:
    // 0x80802B8C: c.olt.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x80802B90: nop

    // 0x80802B94: bc1t        L_80802BA0
    if (c1cs) {
        // 0x80802B98: nop
    
            goto L_80802BA0;
    }
    // 0x80802B98: nop

    // 0x80802B9C: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_80802BA0:
    // 0x80802BA0: swc1        $f6, 0x20C($s3)
    MEM_W(0X20C, ctx->r19) = ctx->f6.u32l;
L_80802BA4:
    // 0x80802BA4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80802BA8: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x80802BAC: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80802BB0: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x80802BB4: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x80802BB8: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x80802BBC: ldc1        $f20, 0x30($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X30);
    // 0x80802BC0: ldc1        $f22, 0x38($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X38);
    // 0x80802BC4: ldc1        $f24, 0x40($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X40);
    // 0x80802BC8: ldc1        $f26, 0x48($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X48);
    // 0x80802BCC: ldc1        $f28, 0x50($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X50);
    // 0x80802BD0: ldc1        $f30, 0x58($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X58);
    // 0x80802BD4: jr          $ra
    // 0x80802BD8: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    return;
    // 0x80802BD8: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
L_80802BDC:
    // 0x80802BDC: c.ole.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80802BE0: nop

    // 0x80802BE4: bc1t        L_80802A64
    if (c1cs) {
        // 0x80802BE8: mov.s       $f26, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
            goto L_80802A64;
    }
    // 0x80802BE8: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
L_80802BEC:
    // 0x80802BEC: c.olt.s     $f24, $f28
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f24.fl < ctx->f28.fl;
    // 0x80802BF0: nop

    // 0x80802BF4: bc1t        L_80802A74
    if (c1cs) {
        // 0x80802BF8: mov.s       $f20, $f0
        CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
            goto L_80802A74;
    }
    // 0x80802BF8: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
L_80802BFC:
    // 0x80802BFC: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80802C00: c.ole.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80802C04: nop

    // 0x80802C08: bc1t        L_80802A88
    if (c1cs) {
        // 0x80802C0C: nop
    
            goto L_80802A88;
    }
    // 0x80802C0C: nop

    // 0x80802C10: j           L_80802A84
    // 0x80802C14: nop

        goto L_80802A84;
    // 0x80802C14: nop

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
    // 0x80801014: lbu         $s0, 0x6038($at)
    ctx->r16 = MEM_BU(ctx->r1, 0X6038);
    // 0x80801018: sb          $zero, 0x6038($at)
    MEM_B(0X6038, ctx->r1) = 0;
    // 0x8080101C: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801020: lw          $at, 0x603C($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X603C);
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
    // 0x80801034: sw          $s0, 0x603C($s1)
    MEM_W(0X603C, ctx->r17) = ctx->r16;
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
    // 0x808011CC: lbu         $at, 0x6040($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6040);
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
    // 0x808011DC: lw          $at, 0x6130($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6130);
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
    // 0x80801208: sb          $zero, 0x6040($at)
    MEM_B(0X6040, ctx->r1) = 0;
    // 0x8080120C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801210: sw          $zero, 0x6130($at)
    MEM_W(0X6130, ctx->r1) = 0;
    // 0x80801214: lui         $s1, 0x8080
    ctx->r17 = S32(0X8080 << 16);
    // 0x80801218: lw          $at, 0x6044($s1)
    ctx->r1 = MEM_W(ctx->r17, 0X6044);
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
    // 0x8080122C: sw          $s0, 0x6044($s1)
    MEM_W(0X6044, ctx->r17) = ctx->r16;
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
    // 0x80802C18: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x80802C1C: sdc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X28, ctx->r29);
    // 0x80802C20: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x80802C24: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x80802C28: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x80802C2C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80802C30: jal         0x80000000
    // 0x80802C34: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x80802C34: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    after_0:
    // 0x80802C38: lw          $s2, 0x38($s1)
    ctx->r18 = MEM_W(ctx->r17, 0X38);
    // 0x80802C3C: lbu         $at, 0x5($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X5);
    // 0x80802C40: beq         $at, $zero, L_80802C70
    if (ctx->r1 == 0) {
        // 0x80802C44: nop
    
            goto L_80802C70;
    }
    // 0x80802C44: nop

    // 0x80802C48: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802C4C: jal         0x80000000
    // 0x80802C50: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_1;
    // 0x80802C50: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
L_80802C54:
    // 0x80802C54: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80802C58: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x80802C5C: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80802C60: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x80802C64: ldc1        $f20, 0x28($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X28);
    // 0x80802C68: jr          $ra
    // 0x80802C6C: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    return;
    // 0x80802C6C: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
L_80802C70:
    // 0x80802C70: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80802C74: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80802C78: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80802C7C: jal         0x80000000
    // 0x80802C80: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    func_800A4D40(rdram, ctx);
        goto after_2;
    // 0x80802C80: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    after_2:
    // 0x80802C84: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802C88: beq         $at, $zero, L_80802C54
    if (ctx->r1 == 0) {
        // 0x80802C8C: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80802C54;
    }
    // 0x80802C8C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802C90: jal         0x80000000
    // 0x80802C94: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_8009CC68(rdram, ctx);
        goto after_3;
    // 0x80802C94: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_3:
    // 0x80802C98: beq         $v0, $zero, L_80802CA8
    if (ctx->r2 == 0) {
        // 0x80802C9C: nop
    
            goto L_80802CA8;
    }
    // 0x80802C9C: nop

    // 0x80802CA0: j           L_80802C54
    // 0x80802CA4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_80802C54;
    // 0x80802CA4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_80802CA8:
    // 0x80802CA8: lw          $a0, 0x184($s1)
    ctx->r4 = MEM_W(ctx->r17, 0X184);
    // 0x80802CAC: jal         0x80000000
    // 0x80802CB0: nop

    func_800F65D0(rdram, ctx);
        goto after_4;
    // 0x80802CB0: nop

    after_4:
    // 0x80802CB4: beq         $v0, $zero, L_80802CF4
    if (ctx->r2 == 0) {
        // 0x80802CB8: nop
    
            goto L_80802CF4;
    }
    // 0x80802CB8: nop

    // 0x80802CBC: lbu         $at, 0x3B($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X3B);
    // 0x80802CC0: bne         $at, $zero, L_80802C54
    if (ctx->r1 != 0) {
        // 0x80802CC4: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80802C54;
    }
    // 0x80802CC4: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802CC8: jal         0x80000000
    // 0x80802CCC: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B4C(rdram, ctx);
        goto after_5;
    // 0x80802CCC: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_5:
    // 0x80802CD0: beq         $v0, $zero, L_80802CFC
    if (ctx->r2 == 0) {
        // 0x80802CD4: nop
    
            goto L_80802CFC;
    }
    // 0x80802CD4: nop

    // 0x80802CD8: jal         0x80801E90
    // 0x80802CDC: nop

    tooie_free_camera_snap(rdram, ctx);
        goto after_6;
    // 0x80802CDC: nop

    after_6:
    // 0x80802CE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802CE4: jal         0x80000000
    // 0x80802CE8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80110EFC(rdram, ctx);
        goto after_7;
    // 0x80802CE8: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_7:
    // 0x80802CEC: j           L_80802C54
    // 0x80802CF0: nop

        goto L_80802C54;
    // 0x80802CF0: nop

L_80802CF4:
    // 0x80802CF4: j           L_80802C54
    // 0x80802CF8: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
        goto L_80802C54;
    // 0x80802CF8: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_80802CFC:
    // 0x80802CFC: jal         0x8F000004
    // 0x80802D00: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_8;
    // 0x80802D00: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_8:
    // 0x80802D04: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80802D08: bne         $v0, $at, L_80802DC0
    if (ctx->r2 != ctx->r1) {
        // 0x80802D0C: nop
    
            goto L_80802DC0;
    }
    // 0x80802D0C: nop

    // 0x80802D10: addiu       $a0, $sp, 0x14
    ctx->r4 = ADD32(ctx->r29, 0X14);
    // 0x80802D14: jal         0x8080111C
    // 0x80802D18: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    analog_stick_0000011C(rdram, ctx);
        goto after_9;
    // 0x80802D18: addiu       $a1, $sp, 0x10
    ctx->r5 = ADD32(ctx->r29, 0X10);
    after_9:
    // 0x80802D1C: beq         $v0, $zero, L_80802DC0
    if (ctx->r2 == 0) {
        // 0x80802D20: nop
    
            goto L_80802DC0;
    }
    // 0x80802D20: nop

    // 0x80802D24: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802D28: mtc1        $zero, $f20
    ctx->f20.u32l = 0;
    // 0x80802D2C: nop

    // 0x80802D30: c.eq.s      $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl == ctx->f20.fl;
    // 0x80802D34: nop

    // 0x80802D38: bc1t        L_80802DC0
    if (c1cs) {
        // 0x80802D3C: nop
    
            goto L_80802DC0;
    }
    // 0x80802D3C: nop

    // 0x80802D40: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802D44: addiu       $at, $at, 0x47A0
    ctx->r1 = ADD32(ctx->r1, 0X47A0);
    // 0x80802D48: lw          $v0, 0x6C($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X6C);
    // 0x80802D4C: sll         $v0, $v0, 4
    ctx->r2 = S32(ctx->r2 << 4);
    // 0x80802D50: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80802D54: lhu         $at, 0xC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0XC);
    // 0x80802D58: beq         $at, $zero, L_80802DC0
    if (ctx->r1 == 0) {
        // 0x80802D5C: nop
    
            goto L_80802DC0;
    }
    // 0x80802D5C: nop

    // 0x80802D60: jal         0x8F000004
    // 0x80802D64: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80802D64: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_10:
    // 0x80802D68: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x80802D6C: beq         $at, $zero, L_80802D7C
    if (ctx->r1 == 0) {
        // 0x80802D70: lwc1        $f0, 0x14($sp)
        ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
            goto L_80802D7C;
    }
    // 0x80802D70: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802D74: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x80802D78: swc1        $f0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->f0.u32l;
L_80802D7C:
    // 0x80802D7C: c.ult.s     $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    c1cs = ctx->f0.fl < ctx->f20.fl;
    // 0x80802D80: nop

    // 0x80802D84: bc1t        L_80802D90
    if (c1cs) {
        // 0x80802D88: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_80802D90;
    }
    // 0x80802D88: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802D8C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
L_80802D90:
    // 0x80802D90: jal         0x80000000
    // 0x80802D94: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80114D98(rdram, ctx);
        goto after_11;
    // 0x80802D94: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_11:
    // 0x80802D98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802D9C: lwc1        $f0, 0x5DA4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DA4);
    // 0x80802DA0: lwc1        $f2, 0x14($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80802DA4: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80802DA8: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x80802DAC: nop

    // 0x80802DB0: jal         0x80000000
    // 0x80802DB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_801111D0(rdram, ctx);
        goto after_12;
    // 0x80802DB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_12:
    // 0x80802DB8: j           L_80802C54
    // 0x80802DBC: nop

        goto L_80802C54;
    // 0x80802DBC: nop

L_80802DC0:
    // 0x80802DC0: jal         0x8F000004
    // 0x80802DC4: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80802DC4: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_13:
    // 0x80802DC8: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802DCC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802DD0: sltu        $at, $zero, $at
    ctx->r1 = 0 < ctx->r1 ? 1 : 0;
    // 0x80802DD4: andi        $v0, $v0, 0x1
    ctx->r2 = ctx->r2 & 0X1;
    // 0x80802DD8: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x80802DDC: or          $s2, $v0, $at
    ctx->r18 = ctx->r2 | ctx->r1;
    // 0x80802DE0: jal         0x80000000
    // 0x80802DE4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B70(rdram, ctx);
        goto after_14;
    // 0x80802DE4: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_14:
    // 0x80802DE8: beq         $v0, $zero, L_80802E04
    if (ctx->r2 == 0) {
        // 0x80802DEC: nop
    
            goto L_80802E04;
    }
    // 0x80802DEC: nop

    // 0x80802DF0: xori        $a1, $s2, 0x1
    ctx->r5 = ctx->r18 ^ 0X1;
    // 0x80802DF4: jal         0x80000000
    // 0x80802DF8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_80110EFC(rdram, ctx);
        goto after_15;
    // 0x80802DF8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80802DFC: j           L_80802C54
    // 0x80802E00: nop

        goto L_80802C54;
    // 0x80802E00: nop

L_80802E04:
    // 0x80802E04: jal         0x80000000
    // 0x80802E08: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    func_80097B94(rdram, ctx);
        goto after_16;
    // 0x80802E08: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    after_16:
    // 0x80802E0C: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80802E10: beq         $at, $zero, L_80802C54
    if (ctx->r1 == 0) {
        // 0x80802E14: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_80802C54;
    }
    // 0x80802E14: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80802E18: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802E1C: jal         0x80000000
    // 0x80802E20: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_80110EFC(rdram, ctx);
        goto after_17;
    // 0x80802E20: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_17:
    // 0x80802E24: j           L_80802C54
    // 0x80802E28: nop

        goto L_80802C54;
    // 0x80802E28: nop

;}
RECOMP_FUNC void tooie_free_camera_snap(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801E90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801E94: lbu         $at, 0x6134($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6134);
    // 0x80801E98: beq         $at, $zero, L_80801EAC
    if (ctx->r1 == 0) {
        // 0x80801E9C: nop
    
            goto L_80801EAC;
    }
    // 0x80801E9C: nop

    // 0x80801EA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801EA4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80801EA8: sb          $v0, 0x6144($at)
    MEM_B(0X6144, ctx->r1) = ctx->r2;
L_80801EAC:
    // 0x80801EAC: jr          $ra
    // 0x80801EB0: nop

    return;
    // 0x80801EB0: nop

;}
RECOMP_FUNC void func_808002A4_bafpctrl(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802E2C: addiu       $sp, $sp, -0x70
    ctx->r29 = ADD32(ctx->r29, -0X70);
    // 0x80802E30: sdc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0X68, ctx->r29);
    // 0x80802E34: sdc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0X60, ctx->r29);
    // 0x80802E38: sdc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0X58, ctx->r29);
    // 0x80802E3C: sdc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0X50, ctx->r29);
    // 0x80802E40: sdc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0X48, ctx->r29);
    // 0x80802E44: sdc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X40, ctx->r29);
    // 0x80802E48: sw          $ra, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r31;
    // 0x80802E4C: sw          $s2, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r18;
    // 0x80802E50: sw          $s1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r17;
    // 0x80802E54: sw          $s0, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r16;
    // 0x80802E58: jal         0x80000000
    // 0x80802E5C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_0;
    // 0x80802E5C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80802E60: jal         0x80000000
    // 0x80802E64: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    _ncba1p_entrypoint_10(rdram, ctx);
        goto after_1;
    // 0x80802E64: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x80802E68: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802E6C: bne         $v0, $at, L_80803094
    if (ctx->r2 != ctx->r1) {
        // 0x80802E70: nop
    
            goto L_80803094;
    }
    // 0x80802E70: nop

    // 0x80802E74: jal         0x80000000
    // 0x80802E78: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_2;
    // 0x80802E78: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x80802E7C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80802E80: jal         0x80000000
    // 0x80802E84: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_8(rdram, ctx);
        goto after_3;
    // 0x80802E84: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_3:
    // 0x80802E88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80802E8C: jal         0x80000000
    // 0x80802E90: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    func_80095738(rdram, ctx);
        goto after_4;
    // 0x80802E90: addiu       $a1, $zero, 0x25
    ctx->r5 = ADD32(0, 0X25);
    after_4:
    // 0x80802E94: bne         $v0, $zero, L_80803060
    if (ctx->r2 != 0) {
        // 0x80802E98: nop
    
            goto L_80803060;
    }
    // 0x80802E98: nop

    // 0x80802E9C: jal         0x80000000
    // 0x80802EA0: nop

    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x80802EA0: nop

    after_5:
    // 0x80802EA4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x80802EA8: jal         0x80000000
    // 0x80802EAC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    bafpctrl_entrypoint_3(rdram, ctx);
        goto after_6;
    // 0x80802EAC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80802EB0: mov.s       $f22, $f0
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    ctx->f22.fl = ctx->f0.fl;
    // 0x80802EB4: jal         0x8F000004
    // 0x80802EB8: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    tooie_option(rdram, ctx);
        goto after_7;
    // 0x80802EB8: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_7:
    // 0x80802EBC: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80802EC0: jal         0x80000000
    // 0x80802EC4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF34(rdram, ctx);
        goto after_8;
    // 0x80802EC4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
    // 0x80802EC8: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
    // 0x80802ECC: jal         0x80000000
    // 0x80802ED0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009EF28(rdram, ctx);
        goto after_9;
    // 0x80802ED0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
    // 0x80802ED4: mov.s       $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    ctx->f26.fl = ctx->f0.fl;
    // 0x80802ED8: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x80802EDC: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x80802EE0: jal         0x8F000004
    // 0x80802EE4: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80802EE4: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_10:
    // 0x80802EE8: beq         $v0, $zero, L_80802F50
    if (ctx->r2 == 0) {
        // 0x80802EEC: nop
    
            goto L_80802F50;
    }
    // 0x80802EEC: nop

    // 0x80802EF0: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802EF4: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802EF8: andi        $at, $at, 0xFF
    ctx->r1 = ctx->r1 & 0XFF;
    // 0x80802EFC: bne         $at, $zero, L_80802F44
    if (ctx->r1 != 0) {
        // 0x80802F00: nop
    
            goto L_80802F44;
    }
    // 0x80802F00: nop

    // 0x80802F04: addiu       $a0, $sp, 0x20
    ctx->r4 = ADD32(ctx->r29, 0X20);
    // 0x80802F08: jal         0x8F000020
    // 0x80802F0C: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    tooie_right_stick(rdram, ctx);
        goto after_11;
    // 0x80802F0C: addiu       $a1, $sp, 0x1C
    ctx->r5 = ADD32(ctx->r29, 0X1C);
    after_11:
    // 0x80802F10: lwc1        $f28, 0x20($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80802F14: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80802F18: nop

    // 0x80802F1C: c.ueq.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl == ctx->f0.fl;
    // 0x80802F20: nop

    // 0x80802F24: bc1t        L_80802F5C
    if (c1cs) {
        // 0x80802F28: lwc1        $f30, 0x1C($sp)
        ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
            goto L_80802F5C;
    }
    // 0x80802F28: lwc1        $f30, 0x1C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X1C);
L_80802F2C:
    // 0x80802F2C: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802F30: nop

    // 0x80802F34: bc1f        L_80802F74
    if (!c1cs) {
        // 0x80802F38: nop
    
            goto L_80802F74;
    }
    // 0x80802F38: nop

    // 0x80802F3C: j           L_80802F74
    // 0x80802F40: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
        goto L_80802F74;
    // 0x80802F40: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
L_80802F44:
    // 0x80802F44: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802F48: j           L_80802F74
    // 0x80802F4C: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802F74;
    // 0x80802F4C: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802F50:
    // 0x80802F50: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802F54: j           L_80802F74
    // 0x80802F58: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
        goto L_80802F74;
    // 0x80802F58: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802F5C:
    // 0x80802F5C: c.eq.s      $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f30.fl == ctx->f0.fl;
    // 0x80802F60: nop

    // 0x80802F64: bc1f        L_80802F2C
    if (!c1cs) {
        // 0x80802F68: mov.s       $f28, $f26
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
            goto L_80802F2C;
    }
    // 0x80802F68: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80802F6C: mov.s       $f30, $f24
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 24);
    ctx->f30.fl = ctx->f24.fl;
    // 0x80802F70: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
L_80802F74:
    // 0x80802F74: lui         $s2, 0x8080
    ctx->r18 = S32(0X8080 << 16);
    // 0x80802F78: jal         0x8F000004
    // 0x80802F7C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_12;
    // 0x80802F7C: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_12:
    // 0x80802F80: beq         $v0, $zero, L_80802F94
    if (ctx->r2 == 0) {
        // 0x80802F84: nop
    
            goto L_80802F94;
    }
    // 0x80802F84: nop

    // 0x80802F88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802F8C: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80802F90: sb          $v0, 0x6040($at)
    MEM_B(0X6040, ctx->r1) = ctx->r2;
L_80802F94:
    // 0x80802F94: lwc1        $f0, 0x5DC8($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X5DC8);
    // 0x80802F98: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80802F9C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802FA0: beq         $at, $zero, L_80802FAC
    if (ctx->r1 == 0) {
        // 0x80802FA4: nop
    
            goto L_80802FAC;
    }
    // 0x80802FA4: nop

    // 0x80802FA8: neg.s       $f30, $f30
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f30.fl); 
    ctx->f30.fl = -ctx->f30.fl;
L_80802FAC:
    // 0x80802FAC: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80802FB0: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80802FB4: beq         $at, $zero, L_80802FC0
    if (ctx->r1 == 0) {
        // 0x80802FB8: mul.s       $f0, $f22, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
            goto L_80802FC0;
    }
    // 0x80802FB8: mul.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f22.fl, ctx->f0.fl);
    // 0x80802FBC: neg.s       $f28, $f28
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f28.fl); 
    ctx->f28.fl = -ctx->f28.fl;
L_80802FC0:
    // 0x80802FC0: mul.s       $f2, $f0, $f30
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f30.fl);
    // 0x80802FC4: mul.s       $f2, $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f20.fl);
    // 0x80802FC8: lwc1        $f4, 0x24($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80802FCC: add.s       $f12, $f2, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f4.fl;
    // 0x80802FD0: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802FD4: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80802FD8: mul.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f28.fl);
    // 0x80802FDC: mul.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
    // 0x80802FE0: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80802FE4: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
    // 0x80802FE8: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
    // 0x80802FEC: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802FF0: bne         $at, $zero, L_80803054
    if (ctx->r1 != 0) {
        // 0x80802FF4: nop
    
            goto L_80803054;
    }
    // 0x80802FF4: nop

    // 0x80802FF8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80802FFC: lw          $v0, 0x54DC($at)
    ctx->r2 = MEM_W(ctx->r1, 0X54DC);
    // 0x80803000: sltiu       $at, $v0, 0x8
    ctx->r1 = ctx->r2 < 0X8 ? 1 : 0;
    // 0x80803004: beq         $at, $zero, L_80803054
    if (ctx->r1 == 0) {
        // 0x80803008: nop
    
            goto L_80803054;
    }
    // 0x80803008: nop

    // 0x8080300C: sll         $at, $v0, 2
    ctx->r1 = S32(ctx->r2 << 2);
    // 0x80803010: lui         $v0, 0x8013
    ctx->r2 = S32(0X8013 << 16);
    // 0x80803014: addiu       $v0, $v0, 0x5490
    ctx->r2 = ADD32(ctx->r2, 0X5490);
    // 0x80803018: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x8080301C: lw          $at, 0x0($at)
    ctx->r1 = MEM_W(ctx->r1, 0X0);
    // 0x80803020: bne         $at, $s0, L_80803054
    if (ctx->r1 != ctx->r16) {
        // 0x80803024: nop
    
            goto L_80803054;
    }
    // 0x80803024: nop

    // 0x80803028: addiu       $a0, $sp, 0x18
    ctx->r4 = ADD32(ctx->r29, 0X18);
    // 0x8080302C: jal         0x8F000028
    // 0x80803030: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    tooie_gyro(rdram, ctx);
        goto after_13;
    // 0x80803030: addiu       $a1, $sp, 0x14
    ctx->r5 = ADD32(ctx->r29, 0X14);
    after_13:
    // 0x80803034: lwc1        $f0, 0x14($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X14);
    // 0x80803038: lwc1        $f2, 0x24($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X24);
    // 0x8080303C: add.s       $f12, $f2, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803040: swc1        $f12, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f12.u32l;
    // 0x80803044: lwc1        $f0, 0x18($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X18);
    // 0x80803048: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x8080304C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80803050: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
L_80803054:
    // 0x80803054: jal         0x80000000
    // 0x80803058: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    _bsdronelook_entrypoint_2(rdram, ctx);
        goto after_14;
    // 0x80803058: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    after_14:
    // 0x8080305C: swc1        $f0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f0.u32l;
L_80803060:
    // 0x80803060: jal         0x80000000
    // 0x80803064: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4CA8(rdram, ctx);
        goto after_15;
    // 0x80803064: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_15:
    // 0x80803068: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8080306C: jal         0x80000000
    // 0x80803070: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    _ncba1p_entrypoint_7(rdram, ctx);
        goto after_16;
    // 0x80803070: addiu       $a1, $sp, 0x24
    ctx->r5 = ADD32(ctx->r29, 0X24);
    after_16:
    // 0x80803074: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803078: lwc1        $f0, 0x5E08($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E08);
    // 0x8080307C: lwc1        $f2, 0x28($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80803080: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803084: mfc1        $a1, $f0
    ctx->r5 = (int32_t)ctx->f0.u32l;
    // 0x80803088: nop

    // 0x8080308C: jal         0x80000000
    // 0x80803090: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009C914(rdram, ctx);
        goto after_17;
    // 0x80803090: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_17:
L_80803094:
    // 0x80803094: lw          $s0, 0x30($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X30);
    // 0x80803098: lw          $s1, 0x34($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X34);
    // 0x8080309C: lw          $s2, 0x38($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X38);
    // 0x808030A0: lw          $ra, 0x3C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X3C);
    // 0x808030A4: ldc1        $f20, 0x40($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X40);
    // 0x808030A8: ldc1        $f22, 0x48($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0X48);
    // 0x808030AC: ldc1        $f24, 0x50($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0X50);
    // 0x808030B0: ldc1        $f26, 0x58($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0X58);
    // 0x808030B4: ldc1        $f28, 0x60($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0X60);
    // 0x808030B8: ldc1        $f30, 0x68($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0X68);
    // 0x808030BC: jr          $ra
    // 0x808030C0: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
    return;
    // 0x808030C0: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
;}
RECOMP_FUNC void func_800CA314(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808030C4: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808030C8: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808030CC: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808030D0: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808030D4: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x808030D8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x808030DC: jal         0x80000000
    // 0x808030E0: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    aligned4_memcpy(rdram, ctx);
        goto after_0;
    // 0x808030E0: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    after_0:
    // 0x808030E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808030E8: lw          $at, 0x6050($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6050);
    // 0x808030EC: bne         $at, $s0, L_80803104
    if (ctx->r1 != ctx->r16) {
        // 0x808030F0: nop
    
            goto L_80803104;
    }
    // 0x808030F0: nop

    // 0x808030F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808030F8: lw          $at, 0x6054($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6054);
    // 0x808030FC: beq         $at, $s1, L_80803114
    if (ctx->r1 == ctx->r17) {
        // 0x80803100: nop
    
            goto L_80803114;
    }
    // 0x80803100: nop

L_80803104:
    // 0x80803104: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803108: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x8080310C: jal         0x8F000034
    // 0x80803110: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80803110: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
L_80803114:
    // 0x80803114: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80803118: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x8080311C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80803120: jr          $ra
    // 0x80803124: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80803124: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800CA334(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803128: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8080312C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80803130: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80803134: jal         0x80000000
    // 0x80803138: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    func_8001ACCC(rdram, ctx);
        goto after_0;
    // 0x80803138: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    after_0:
    // 0x8080313C: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80803140: jal         0x8080316C
    // 0x80803144: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800CA440(rdram, ctx);
        goto after_1;
    // 0x80803144: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x80803148: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x8080314C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80803150: jal         0x8F000034
    // 0x80803154: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_2;
    // 0x80803154: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80803158: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
    // 0x8080315C: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80803160: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80803164: jr          $ra
    // 0x80803168: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80803168: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_800CA440(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080316C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80803170: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80803174: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80803178: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x8080317C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80803180: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80803184: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x80803188: jal         0x80000000
    // 0x8080318C: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    func_800CA5F8(rdram, ctx);
        goto after_0;
    // 0x8080318C: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    after_0:
    // 0x80803190: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80803194: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80803198: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x8080319C: jal         0x80000000
    // 0x808031A0: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    func_800CA688(rdram, ctx);
        goto after_1;
    // 0x808031A0: addiu       $a3, $zero, 0x0
    ctx->r7 = ADD32(0, 0X0);
    after_1:
    // 0x808031A4: lui         $at, 0x461C
    ctx->r1 = S32(0X461C << 16);
    // 0x808031A8: ori         $a2, $at, 0x4000
    ctx->r6 = ctx->r1 | 0X4000;
    // 0x808031AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808031B0: jal         0x80000000
    // 0x808031B4: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    func_800CA6C0(rdram, ctx);
        goto after_2;
    // 0x808031B4: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    after_2:
    // 0x808031B8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808031BC: jal         0x80000000
    // 0x808031C0: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    func_800CA6F0(rdram, ctx);
        goto after_3;
    // 0x808031C0: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    after_3:
    // 0x808031C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031C8: lwc1        $f12, 0x5D80($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D80);
    // 0x808031CC: lui         $at, 0x4220
    ctx->r1 = S32(0X4220 << 16);
    // 0x808031D0: jal         0x80000000
    // 0x808031D4: sw          $at, 0xE4($s0)
    MEM_W(0XE4, ctx->r16) = ctx->r1;
    func_800139F8(rdram, ctx);
        goto after_4;
    // 0x808031D4: sw          $at, 0xE4($s0)
    MEM_W(0XE4, ctx->r16) = ctx->r1;
    after_4:
    // 0x808031D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808031DC: lwc1        $f2, 0x5E2C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x808031E0: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x808031E4: div.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808031E8: swc1        $f0, 0xF4($s0)
    MEM_W(0XF4, ctx->r16) = ctx->f0.u32l;
    // 0x808031EC: lwc1        $f0, 0x5970($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5970);
    // 0x808031F0: swc1        $f0, 0xE8($s0)
    MEM_W(0XE8, ctx->r16) = ctx->f0.u32l;
    // 0x808031F4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808031F8: jal         0x80000000
    // 0x808031FC: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    func_800CA218(rdram, ctx);
        goto after_5;
    // 0x808031FC: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    after_5:
    // 0x80803200: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80803204: jal         0x80000000
    // 0x80803208: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    func_800CA2A8(rdram, ctx);
        goto after_6;
    // 0x80803208: lui         $a1, 0x41A0
    ctx->r5 = S32(0X41A0 << 16);
    after_6:
    // 0x8080320C: jal         0x80000000
    // 0x80803210: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800CAF34(rdram, ctx);
        goto after_7;
    // 0x80803210: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80803214: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80803218: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x8080321C: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80803220: jal         0x8F000034
    // 0x80803224: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_8;
    // 0x80803224: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_8:
    // 0x80803228: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x8080322C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80803230: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80803234: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80803238: jr          $ra
    // 0x8080323C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x8080323C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800CA364(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803240: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80803244: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80803248: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x8080324C: jal         0x80000000
    // 0x80803250: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8001B084(rdram, ctx);
        goto after_0;
    // 0x80803250: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80803254: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80803258: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x8080325C: jal         0x8F000034
    // 0x80803260: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80803260: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
    // 0x80803264: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x80803268: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8080326C: jr          $ra
    // 0x80803270: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x80803270: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_800CA384(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803274: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80803278: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8080327C: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80803280: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80803284: jal         0x80000000
    // 0x80803288: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    defrag(rdram, ctx);
        goto after_0;
    // 0x80803288: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x8080328C: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80803290: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    // 0x80803294: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80803298: jal         0x8F000034
    // 0x8080329C: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x8080329C: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    after_1:
    // 0x808032A0: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x808032A4: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x808032A8: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x808032AC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808032B0: jr          $ra
    // 0x808032B4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x808032B4: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800E41CC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808032B8: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x808032BC: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x808032C0: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x808032C4: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x808032C8: jal         0x80000000
    // 0x808032CC: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    func_8001ACCC(rdram, ctx);
        goto after_0;
    // 0x808032CC: addiu       $a0, $zero, 0x168
    ctx->r4 = ADD32(0, 0X168);
    after_0:
    // 0x808032D0: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x808032D4: jal         0x8080316C
    // 0x808032D8: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    func_800CA440(rdram, ctx);
        goto after_1;
    // 0x808032D8: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_1:
    // 0x808032DC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x808032E0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x808032E4: jal         0x8F000034
    // 0x808032E8: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_2;
    // 0x808032E8: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x808032EC: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808032F0: sw          $s0, -0x2AFC($at)
    MEM_W(-0X2AFC, ctx->r1) = ctx->r16;
    // 0x808032F4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808032F8: lw          $s1, -0x2B00($at)
    ctx->r17 = MEM_W(ctx->r1, -0X2B00);
    // 0x808032FC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80803300: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80803304: jal         0x80000000
    // 0x80803308: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    aligned4_memcpy(rdram, ctx);
        goto after_3;
    // 0x80803308: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    after_3:
    // 0x8080330C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803310: lw          $at, 0x6050($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6050);
    // 0x80803314: bne         $at, $s0, L_8080332C
    if (ctx->r1 != ctx->r16) {
        // 0x80803318: nop
    
            goto L_8080332C;
    }
    // 0x80803318: nop

    // 0x8080331C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803320: lw          $at, 0x6054($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6054);
    // 0x80803324: beq         $at, $s1, L_8080333C
    if (ctx->r1 == ctx->r17) {
        // 0x80803328: nop
    
            goto L_8080333C;
    }
    // 0x80803328: nop

L_8080332C:
    // 0x8080332C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803330: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80803334: jal         0x8F000034
    // 0x80803338: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_4;
    // 0x80803338: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_4:
L_8080333C:
    // 0x8080333C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80803340: lw          $at, -0x2B00($at)
    ctx->r1 = MEM_W(ctx->r1, -0X2B00);
    // 0x80803344: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803348: sw          $at, 0x6050($v0)
    MEM_W(0X6050, ctx->r2) = ctx->r1;
    // 0x8080334C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80803350: lw          $at, -0x2AFC($at)
    ctx->r1 = MEM_W(ctx->r1, -0X2AFC);
    // 0x80803354: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803358: sw          $at, 0x6054($v0)
    MEM_W(0X6054, ctx->r2) = ctx->r1;
    // 0x8080335C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80803360: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80803364: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80803368: jr          $ra
    // 0x8080336C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x8080336C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_800E4208(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803370: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80803374: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80803378: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8080337C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80803380: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80803384: lw          $s1, -0x2AFC($at)
    ctx->r17 = MEM_W(ctx->r1, -0X2AFC);
    // 0x80803388: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080338C: lw          $s0, -0x2B00($at)
    ctx->r16 = MEM_W(ctx->r1, -0X2B00);
    // 0x80803390: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80803394: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80803398: jal         0x80000000
    // 0x8080339C: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    aligned4_memcpy(rdram, ctx);
        goto after_0;
    // 0x8080339C: addiu       $a2, $zero, 0x168
    ctx->r6 = ADD32(0, 0X168);
    after_0:
    // 0x808033A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033A4: lw          $at, 0x6050($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6050);
    // 0x808033A8: bne         $at, $s0, L_808033C0
    if (ctx->r1 != ctx->r16) {
        // 0x808033AC: nop
    
            goto L_808033C0;
    }
    // 0x808033AC: nop

    // 0x808033B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033B4: lw          $at, 0x6054($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6054);
    // 0x808033B8: beq         $at, $s1, L_808033D0
    if (ctx->r1 == ctx->r17) {
        // 0x808033BC: nop
    
            goto L_808033D0;
    }
    // 0x808033BC: nop

L_808033C0:
    // 0x808033C0: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x808033C4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x808033C8: jal         0x8F000034
    // 0x808033CC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x808033CC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
L_808033D0:
    // 0x808033D0: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x808033D4: lw          $s0, -0x2AFC($s1)
    ctx->r16 = MEM_W(ctx->r17, -0X2AFC);
    // 0x808033D8: jal         0x80000000
    // 0x808033DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8001B084(rdram, ctx);
        goto after_2;
    // 0x808033DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x808033E0: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x808033E4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x808033E8: jal         0x8F000034
    // 0x808033EC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_3;
    // 0x808033EC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_3:
    // 0x808033F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808033F4: sw          $zero, 0x6050($at)
    MEM_W(0X6050, ctx->r1) = 0;
    // 0x808033F8: sw          $zero, -0x2AFC($s1)
    MEM_W(-0X2AFC, ctx->r17) = 0;
    // 0x808033FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803400: sw          $zero, 0x6054($at)
    MEM_W(0X6054, ctx->r1) = 0;
    // 0x80803404: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80803408: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x8080340C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80803410: jr          $ra
    // 0x80803414: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80803414: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_8010FD08(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803418: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x8080341C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80803420: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80803424: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80803428: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8080342C: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80803430: jal         0x808034B8
    // 0x80803434: sb          $at, 0x19($a0)
    MEM_B(0X19, ctx->r4) = ctx->r1;
    func_8010FC38(rdram, ctx);
        goto after_0;
    // 0x80803434: sb          $at, 0x19($a0)
    MEM_B(0X19, ctx->r4) = ctx->r1;
    after_0:
    // 0x80803438: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x8080343C: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x80803440: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803444: jal         0x8F000034
    // 0x80803448: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80803448: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
    // 0x8080344C: sb          $zero, 0x19($s0)
    MEM_B(0X19, ctx->r16) = 0;
    // 0x80803450: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x80803454: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80803458: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x8080345C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80803460: jr          $ra
    // 0x80803464: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80803464: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_8010FC38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x808034B8: addiu       $sp, $sp, -0xC8
    ctx->r29 = ADD32(ctx->r29, -0XC8);
    // 0x808034BC: sdc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    SD(ctx->f30.u64, 0XC0, ctx->r29);
    // 0x808034C0: sdc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    SD(ctx->f28.u64, 0XB8, ctx->r29);
    // 0x808034C4: sdc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    SD(ctx->f26.u64, 0XB0, ctx->r29);
    // 0x808034C8: sdc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    SD(ctx->f24.u64, 0XA8, ctx->r29);
    // 0x808034CC: sdc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    SD(ctx->f22.u64, 0XA0, ctx->r29);
    // 0x808034D0: sdc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X98, ctx->r29);
    // 0x808034D4: sw          $ra, 0x94($sp)
    MEM_W(0X94, ctx->r29) = ctx->r31;
    // 0x808034D8: sw          $s6, 0x90($sp)
    MEM_W(0X90, ctx->r29) = ctx->r22;
    // 0x808034DC: sw          $s5, 0x8C($sp)
    MEM_W(0X8C, ctx->r29) = ctx->r21;
    // 0x808034E0: sw          $s4, 0x88($sp)
    MEM_W(0X88, ctx->r29) = ctx->r20;
    // 0x808034E4: sw          $s3, 0x84($sp)
    MEM_W(0X84, ctx->r29) = ctx->r19;
    // 0x808034E8: sw          $s2, 0x80($sp)
    MEM_W(0X80, ctx->r29) = ctx->r18;
    // 0x808034EC: sw          $s1, 0x7C($sp)
    MEM_W(0X7C, ctx->r29) = ctx->r17;
    // 0x808034F0: sw          $s0, 0x78($sp)
    MEM_W(0X78, ctx->r29) = ctx->r16;
    // 0x808034F4: lhu         $v0, 0x16($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X16);
    // 0x808034F8: lbu         $at, 0x18($a0)
    ctx->r1 = MEM_BU(ctx->r4, 0X18);
    // 0x808034FC: bne         $at, $zero, L_80803510
    if (ctx->r1 != 0) {
        // 0x80803500: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80803510;
    }
    // 0x80803500: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80803504: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80803508: beq         $at, $zero, L_80803568
    if (ctx->r1 == 0) {
        // 0x8080350C: nop
    
            goto L_80803568;
    }
    // 0x8080350C: nop

L_80803510:
    // 0x80803510: addiu       $at, $zero, 0x8
    ctx->r1 = ADD32(0, 0X8);
    // 0x80803514: beq         $v0, $at, L_8080355C
    if (ctx->r2 == ctx->r1) {
        // 0x80803518: nop
    
            goto L_8080355C;
    }
    // 0x80803518: nop

    // 0x8080351C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80803520: beq         $v0, $at, L_80803548
    if (ctx->r2 == ctx->r1) {
        // 0x80803524: nop
    
            goto L_80803548;
    }
    // 0x80803524: nop

    // 0x80803528: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8080352C: bne         $v0, $at, L_80803568
    if (ctx->r2 != ctx->r1) {
        // 0x80803530: nop
    
            goto L_80803568;
    }
    // 0x80803530: nop

    // 0x80803534: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80803538: jal         0x80000000
    // 0x8080353C: nop

    func_80110588(rdram, ctx);
        goto after_0;
    // 0x8080353C: nop

    after_0:
    // 0x80803540: j           L_80803568
    // 0x80803544: nop

        goto L_80803568;
    // 0x80803544: nop

L_80803548:
    // 0x80803548: lw          $a0, 0x8($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X8);
    // 0x8080354C: jal         0x80000000
    // 0x80803550: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncfixposrot_entrypoint_6(rdram, ctx);
        goto after_1;
    // 0x80803550: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
    // 0x80803554: j           L_80803568
    // 0x80803558: nop

        goto L_80803568;
    // 0x80803558: nop

L_8080355C:
    // 0x8080355C: lh          $a0, 0x14($s0)
    ctx->r4 = MEM_H(ctx->r16, 0X14);
    // 0x80803560: jal         0x80000000
    // 0x80803564: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    _ncpod_entrypoint_14(rdram, ctx);
        goto after_2;
    // 0x80803564: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
L_80803568:
    // 0x80803568: lbu         $at, 0x18($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X18);
    // 0x8080356C: bne         $at, $zero, L_8080357C
    if (ctx->r1 != 0) {
        // 0x80803570: addiu       $s4, $zero, 0x1
        ctx->r20 = ADD32(0, 0X1);
            goto L_8080357C;
    }
    // 0x80803570: addiu       $s4, $zero, 0x1
    ctx->r20 = ADD32(0, 0X1);
    // 0x80803574: lbu         $at, 0x19($s0)
    ctx->r1 = MEM_BU(ctx->r16, 0X19);
    // 0x80803578: sltu        $s4, $zero, $at
    ctx->r20 = 0 < ctx->r1 ? 1 : 0;
L_8080357C:
    // 0x8080357C: lhu         $s5, 0x16($s0)
    ctx->r21 = MEM_HU(ctx->r16, 0X16);
    // 0x80803580: lw          $s3, 0x4($s0)
    ctx->r19 = MEM_W(ctx->r16, 0X4);
    // 0x80803584: lw          $s2, 0x0($s0)
    ctx->r18 = MEM_W(ctx->r16, 0X0);
    // 0x80803588: lw          $s6, 0x1C($s0)
    ctx->r22 = MEM_W(ctx->r16, 0X1C);
    // 0x8080358C: jal         0x8F000004
    // 0x80803590: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80803590: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_3:
    // 0x80803594: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80803598: jal         0x8F000004
    // 0x8080359C: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    tooie_option(rdram, ctx);
        goto after_4;
    // 0x8080359C: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_4:
    // 0x808035A0: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x808035A4: sw          $zero, 0x50($sp)
    MEM_W(0X50, ctx->r29) = 0;
    // 0x808035A8: lw          $a0, 0x54DC($at)
    ctx->r4 = MEM_W(ctx->r1, 0X54DC);
    // 0x808035AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035B0: lw          $v1, 0x600C($at)
    ctx->r3 = MEM_W(ctx->r1, 0X600C);
    // 0x808035B4: sltiu       $at, $s6, 0x8
    ctx->r1 = ctx->r22 < 0X8 ? 1 : 0;
    // 0x808035B8: beq         $at, $zero, L_80803734
    if (ctx->r1 == 0) {
        // 0x808035BC: sw          $zero, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = 0;
            goto L_80803734;
    }
    // 0x808035BC: sw          $zero, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = 0;
    // 0x808035C0: bne         $s6, $a0, L_80803734
    if (ctx->r22 != ctx->r4) {
        // 0x808035C4: nop
    
            goto L_80803734;
    }
    // 0x808035C4: nop

    // 0x808035C8: beq         $s6, $v1, L_808035F4
    if (ctx->r22 == ctx->r3) {
        // 0x808035CC: nop
    
            goto L_808035F4;
    }
    // 0x808035CC: nop

    // 0x808035D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035D4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808035D8: sb          $zero, 0x6144($v1)
    MEM_B(0X6144, ctx->r3) = 0;
    // 0x808035DC: sb          $zero, 0x6134($at)
    MEM_B(0X6134, ctx->r1) = 0;
    // 0x808035E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035E4: sw          $s6, 0x600C($at)
    MEM_W(0X600C, ctx->r1) = ctx->r22;
    // 0x808035E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808035EC: lui         $v1, 0x3F80
    ctx->r3 = S32(0X3F80 << 16);
    // 0x808035F0: sw          $v1, 0x6010($at)
    MEM_W(0X6010, ctx->r1) = ctx->r3;
L_808035F4:
    // 0x808035F4: sll         $at, $s6, 2
    ctx->r1 = S32(ctx->r22 << 2);
    // 0x808035F8: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x808035FC: addiu       $v1, $v1, 0x5490
    ctx->r3 = ADD32(ctx->r3, 0X5490);
    // 0x80803600: addu        $at, $v1, $at
    ctx->r1 = ADD32(ctx->r3, ctx->r1);
    // 0x80803604: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80803608: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x8080360C: bgez        $a2, L_8080362C
    if (SIGNED(ctx->r6) >= 0) {
        // 0x80803610: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080362C;
    }
    // 0x80803610: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803614: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80803618: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8080361C: sltu        $at, $at, $a2
    ctx->r1 = ctx->r1 < ctx->r6 ? 1 : 0;
    // 0x80803620: bne         $at, $zero, L_8080362C
    if (ctx->r1 != 0) {
        // 0x80803624: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080362C;
    }
    // 0x80803624: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803628: lw          $v1, 0xE4($a2)
    ctx->r3 = MEM_W(ctx->r6, 0XE4);
L_8080362C:
    // 0x8080362C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    // 0x80803630: xor         $at, $s1, $a1
    ctx->r1 = ctx->r17 ^ ctx->r5;
    // 0x80803634: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80803638: and         $at, $at, $s4
    ctx->r1 = ctx->r1 & ctx->r20;
    // 0x8080363C: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x80803640: bne         $at, $a3, L_80803754
    if (ctx->r1 != ctx->r7) {
        // 0x80803644: nop
    
            goto L_80803754;
    }
    // 0x80803644: nop

    // 0x80803648: andi        $at, $s5, 0xFFFF
    ctx->r1 = ctx->r21 & 0XFFFF;
    // 0x8080364C: bne         $at, $a1, L_8080374C
    if (ctx->r1 != ctx->r5) {
        // 0x80803650: nop
    
            goto L_8080374C;
    }
    // 0x80803650: nop

    // 0x80803654: bgez        $s2, L_80803764
    if (SIGNED(ctx->r18) >= 0) {
        // 0x80803658: nop
    
            goto L_80803764;
    }
    // 0x80803658: nop

    // 0x8080365C: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80803660: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80803664: sltu        $at, $at, $s2
    ctx->r1 = ctx->r1 < ctx->r18 ? 1 : 0;
    // 0x80803668: bne         $at, $zero, L_8080375C
    if (ctx->r1 != 0) {
        // 0x8080366C: nop
    
            goto L_8080375C;
    }
    // 0x8080366C: nop

    // 0x80803670: bgez        $s3, L_80803774
    if (SIGNED(ctx->r19) >= 0) {
        // 0x80803674: nop
    
            goto L_80803774;
    }
    // 0x80803674: nop

    // 0x80803678: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x8080367C: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80803680: sltu        $at, $at, $s3
    ctx->r1 = ctx->r1 < ctx->r19 ? 1 : 0;
    // 0x80803684: bne         $at, $zero, L_8080376C
    if (ctx->r1 != 0) {
        // 0x80803688: nop
    
            goto L_8080376C;
    }
    // 0x80803688: nop

    // 0x8080368C: bgez        $v1, L_8080377C
    if (SIGNED(ctx->r3) >= 0) {
        // 0x80803690: nop
    
            goto L_8080377C;
    }
    // 0x80803690: nop

    // 0x80803694: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x80803698: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8080369C: sltu        $at, $at, $v1
    ctx->r1 = ctx->r1 < ctx->r3 ? 1 : 0;
    // 0x808036A0: bne         $at, $zero, L_80803780
    if (ctx->r1 != 0) {
        // 0x808036A4: addiu       $a1, $zero, 0x0
        ctx->r5 = ADD32(0, 0X0);
            goto L_80803780;
    }
    // 0x808036A4: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x808036A8: lw          $a0, 0x120($a2)
    ctx->r4 = MEM_W(ctx->r6, 0X120);
    // 0x808036AC: bgez        $a0, L_808036CC
    if (SIGNED(ctx->r4) >= 0) {
        // 0x808036B0: addiu       $a2, $zero, 0x0
        ctx->r6 = ADD32(0, 0X0);
            goto L_808036CC;
    }
    // 0x808036B0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x808036B4: lui         $at, 0x80FF
    ctx->r1 = S32(0X80FF << 16);
    // 0x808036B8: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x808036BC: sltu        $at, $at, $a0
    ctx->r1 = ctx->r1 < ctx->r4 ? 1 : 0;
    // 0x808036C0: bne         $at, $zero, L_808036CC
    if (ctx->r1 != 0) {
        // 0x808036C4: nop
    
            goto L_808036CC;
    }
    // 0x808036C4: nop

    // 0x808036C8: lw          $a2, 0x4($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X4);
L_808036CC:
    // 0x808036CC: lbu         $at, 0x71($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X71);
    // 0x808036D0: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x808036D4: bne         $at, $zero, L_80803780
    if (ctx->r1 != 0) {
        // 0x808036D8: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80803780;
    }
    // 0x808036D8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808036DC: lbu         $at, 0x72($s3)
    ctx->r1 = MEM_BU(ctx->r19, 0X72);
    // 0x808036E0: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808036E4: bne         $at, $zero, L_80803714
    if (ctx->r1 != 0) {
        // 0x808036E8: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80803714;
    }
    // 0x808036E8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x808036EC: addiu       $a0, $a2, -0x41
    ctx->r4 = ADD32(ctx->r6, -0X41);
    // 0x808036F0: sltiu       $at, $a0, 0x5A
    ctx->r1 = ctx->r4 < 0X5A ? 1 : 0;
    // 0x808036F4: beq         $at, $zero, L_808054E8
    if (ctx->r1 == 0) {
        // 0x808036F8: nop
    
            goto L_808054E8;
    }
    // 0x808036F8: nop

    // 0x808036FC: sll         $at, $a0, 2
    ctx->r1 = S32(ctx->r4 << 2);
    // 0x80803700: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803704: addu        $at, $at, $a0
    gpr jr_addend_8080370C = ctx->r1;
    ctx->r1 = ADD32(ctx->r1, ctx->r4);
    // 0x80803708: lw          $at, 0x5E5C($at)
    ctx->r1 = ADD32(ctx->r1, 0X5E5C);
    // 0x8080370C: jr          $at
    // 0x80803710: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    switch (jr_addend_8080370C >> 2) {
        case 0: goto L_80803714; break;
        case 1: goto L_808054FC; break;
        case 2: goto L_808054FC; break;
        case 3: goto L_808054FC; break;
        case 4: goto L_808054FC; break;
        case 5: goto L_808054FC; break;
        case 6: goto L_808054FC; break;
        case 7: goto L_808054FC; break;
        case 8: goto L_808054FC; break;
        case 9: goto L_808054FC; break;
        case 10: goto L_808054FC; break;
        case 11: goto L_808054FC; break;
        case 12: goto L_808054FC; break;
        case 13: goto L_808054FC; break;
        case 14: goto L_808054FC; break;
        case 15: goto L_808054FC; break;
        case 16: goto L_808054FC; break;
        case 17: goto L_808054FC; break;
        case 18: goto L_808054FC; break;
        case 19: goto L_808054FC; break;
        case 20: goto L_808054FC; break;
        case 21: goto L_808054FC; break;
        case 22: goto L_808054FC; break;
        case 23: goto L_808054FC; break;
        case 24: goto L_808054FC; break;
        case 25: goto L_808054FC; break;
        case 26: goto L_808054FC; break;
        case 27: goto L_808054FC; break;
        case 28: goto L_80803714; break;
        case 29: goto L_808054FC; break;
        case 30: goto L_808054FC; break;
        case 31: goto L_808054FC; break;
        case 32: goto L_808054FC; break;
        case 33: goto L_808054FC; break;
        case 34: goto L_808054FC; break;
        case 35: goto L_808054FC; break;
        case 36: goto L_808054FC; break;
        case 37: goto L_808054FC; break;
        case 38: goto L_808054FC; break;
        case 39: goto L_808054FC; break;
        case 40: goto L_808054FC; break;
        case 41: goto L_808054FC; break;
        case 42: goto L_808054FC; break;
        case 43: goto L_808054FC; break;
        case 44: goto L_808054FC; break;
        case 45: goto L_808054FC; break;
        case 46: goto L_808054FC; break;
        case 47: goto L_808054FC; break;
        case 48: goto L_808054FC; break;
        case 49: goto L_808054FC; break;
        case 50: goto L_808054FC; break;
        case 51: goto L_808054FC; break;
        case 52: goto L_80803714; break;
        case 53: goto L_808054FC; break;
        case 54: goto L_808054FC; break;
        case 55: goto L_808054FC; break;
        case 56: goto L_808054FC; break;
        case 57: goto L_808054FC; break;
        case 58: goto L_808054FC; break;
        case 59: goto L_808054FC; break;
        case 60: goto L_808054FC; break;
        case 61: goto L_808054FC; break;
        case 62: goto L_808054FC; break;
        case 63: goto L_808054FC; break;
        case 64: goto L_808054FC; break;
        case 65: goto L_808054FC; break;
        case 66: goto L_808054FC; break;
        case 67: goto L_808054FC; break;
        case 68: goto L_808054FC; break;
        case 69: goto L_808054FC; break;
        case 70: goto L_808054FC; break;
        case 71: goto L_808054FC; break;
        case 72: goto L_808054FC; break;
        case 73: goto L_808054FC; break;
        case 74: goto L_808054FC; break;
        case 75: goto L_808054FC; break;
        case 76: goto L_808054FC; break;
        case 77: goto L_808054FC; break;
        case 78: goto L_80803714; break;
        case 79: goto L_808054FC; break;
        case 80: goto L_808054FC; break;
        case 81: goto L_80803714; break;
        case 82: goto L_80803714; break;
        case 83: goto L_808054FC; break;
        case 84: goto L_808054FC; break;
        case 85: goto L_808054FC; break;
        case 86: goto L_80803714; break;
        case 87: goto L_80803714; break;
        case 88: goto L_808054FC; break;
        case 89: goto L_80803714; break;
        default: switch_error(__func__, 0x8080370C, 0x80805E5C);
    }
    // 0x80803710: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80803714:
    // 0x80803714: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803718: lhu         $at, 0x6008($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X6008);
    // 0x8080371C: lui         $a2, 0x8013
    ctx->r6 = S32(0X8013 << 16);
    // 0x80803720: lhu         $a2, 0x2DC2($a2)
    ctx->r6 = MEM_HU(ctx->r6, 0X2DC2);
    // 0x80803724: beq         $a2, $at, L_80803798
    if (ctx->r6 == ctx->r1) {
        // 0x80803728: nop
    
            goto L_80803798;
    }
    // 0x80803728: nop

    // 0x8080372C: j           L_80803780
    // 0x80803730: nop

        goto L_80803780;
    // 0x80803730: nop

L_80803734:
    // 0x80803734: bne         $s6, $v1, L_80805448
    if (ctx->r22 != ctx->r3) {
        // 0x80803738: nop
    
            goto L_80805448;
    }
    // 0x80803738: nop

    // 0x8080373C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803740: lwc1        $f22, 0x5E2C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80803744: j           L_80805440
    // 0x80803748: nop

        goto L_80805440;
    // 0x80803748: nop

L_8080374C:
    // 0x8080374C: j           L_80803780
    // 0x80803750: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80803780;
    // 0x80803750: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80803754:
    // 0x80803754: j           L_80803780
    // 0x80803758: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80803780;
    // 0x80803758: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_8080375C:
    // 0x8080375C: j           L_80803780
    // 0x80803760: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80803780;
    // 0x80803760: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80803764:
    // 0x80803764: j           L_80803780
    // 0x80803768: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80803780;
    // 0x80803768: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_8080376C:
    // 0x8080376C: j           L_80803780
    // 0x80803770: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80803780;
    // 0x80803770: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80803774:
    // 0x80803774: j           L_80803780
    // 0x80803778: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
        goto L_80803780;
    // 0x80803778: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_8080377C:
    // 0x8080377C: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_80803780:
    // 0x80803780: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803784: sb          $zero, 0x6134($at)
    MEM_B(0X6134, ctx->r1) = 0;
    // 0x80803788: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080378C: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80803790: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80803794: sh          $at, 0x6008($a2)
    MEM_H(0X6008, ctx->r6) = ctx->r1;
L_80803798:
    // 0x80803798: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080379C: lwc1        $f22, 0x5E2C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x808037A0: beq         $a1, $zero, L_80805440
    if (ctx->r5 == 0) {
        // 0x808037A4: nop
    
            goto L_80805440;
    }
    // 0x808037A4: nop

    // 0x808037A8: bne         $a0, $zero, L_80805440
    if (ctx->r4 != 0) {
        // 0x808037AC: nop
    
            goto L_80805440;
    }
    // 0x808037AC: nop

    // 0x808037B0: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x808037B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808037B8: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x808037BC: sw          $v0, 0x6130($at)
    MEM_W(0X6130, ctx->r1) = ctx->r2;
    // 0x808037C0: lwc1        $f22, 0x8($v1)
    ctx->f22.u32l = MEM_W(ctx->r3, 0X8);
    // 0x808037C4: lwc1        $f26, 0x8($s2)
    ctx->f26.u32l = MEM_W(ctx->r18, 0X8);
    // 0x808037C8: lwc1        $f30, 0x4($v1)
    ctx->f30.u32l = MEM_W(ctx->r3, 0X4);
    // 0x808037CC: lwc1        $f0, 0x1C($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X1C);
    // 0x808037D0: swc1        $f0, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f0.u32l;
    // 0x808037D4: lwc1        $f0, 0x4($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X4);
    // 0x808037D8: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x808037DC: lwc1        $f0, 0x0($v1)
    ctx->f0.u32l = MEM_W(ctx->r3, 0X0);
    // 0x808037E0: swc1        $f0, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->f0.u32l;
    // 0x808037E4: lwc1        $f28, 0x18($s2)
    ctx->f28.u32l = MEM_W(ctx->r18, 0X18);
    // 0x808037E8: lwc1        $f0, 0x0($s2)
    ctx->f0.u32l = MEM_W(ctx->r18, 0X0);
    // 0x808037EC: jal         0x80000000
    // 0x808037F0: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    func_800D8FF8(rdram, ctx);
        goto after_5;
    // 0x808037F0: swc1        $f0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f0.u32l;
    after_5:
    // 0x808037F4: mov.s       $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    ctx->f20.fl = ctx->f0.fl;
    // 0x808037F8: addiu       $a0, $sp, 0x50
    ctx->r4 = ADD32(ctx->r29, 0X50);
    // 0x808037FC: jal         0x8F000020
    // 0x80803800: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    tooie_right_stick(rdram, ctx);
        goto after_6;
    // 0x80803800: addiu       $a1, $sp, 0x4C
    ctx->r5 = ADD32(ctx->r29, 0X4C);
    after_6:
    // 0x80803804: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803808: lwc1        $f0, 0x5E04($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E04);
    // 0x8080380C: c.ule.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl <= ctx->f0.fl;
    // 0x80803810: nop

    // 0x80803814: bc1f        L_80803820
    if (!c1cs) {
        // 0x80803818: nop
    
            goto L_80803820;
    }
    // 0x80803818: nop

    // 0x8080381C: mov.s       $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.fl = ctx->f20.fl;
L_80803820:
    // 0x80803820: mtc1        $zero, $f24
    ctx->f24.u32l = 0;
    // 0x80803824: nop

    // 0x80803828: c.olt.s     $f20, $f24
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f20.fl < ctx->f24.fl;
    // 0x8080382C: nop

    // 0x80803830: bc1t        L_8080383C
    if (c1cs) {
        // 0x80803834: nop
    
            goto L_8080383C;
    }
    // 0x80803834: nop

    // 0x80803838: mov.s       $f24, $f0
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    ctx->f24.fl = ctx->f0.fl;
L_8080383C:
    // 0x8080383C: andi        $at, $s1, 0x1
    ctx->r1 = ctx->r17 & 0X1;
    // 0x80803840: beq         $at, $zero, L_80803854
    if (ctx->r1 == 0) {
        // 0x80803844: nop
    
            goto L_80803854;
    }
    // 0x80803844: nop

    // 0x80803848: lwc1        $f0, 0x50($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X50);
    // 0x8080384C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    // 0x80803850: swc1        $f0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->f0.u32l;
L_80803854:
    // 0x80803854: andi        $at, $s1, 0x2
    ctx->r1 = ctx->r17 & 0X2;
    // 0x80803858: beq         $at, $zero, L_80803868
    if (ctx->r1 == 0) {
        // 0x8080385C: lwc1        $f20, 0x4C($sp)
        ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
            goto L_80803868;
    }
    // 0x8080385C: lwc1        $f20, 0x4C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X4C);
    // 0x80803860: neg.s       $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = -ctx->f20.fl;
    // 0x80803864: swc1        $f20, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->f20.u32l;
L_80803868:
    // 0x80803868: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x8080386C: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80803870: c.ueq.s     $f20, $f6
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f20.fl == ctx->f6.fl;
    // 0x80803874: nop

    // 0x80803878: bc1t        L_80803884
    if (c1cs) {
        // 0x8080387C: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80803884;
    }
    // 0x8080387C: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803880: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803884:
    // 0x80803884: lwc1        $f16, 0x50($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X50);
    // 0x80803888: c.ueq.s     $f16, $f6
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f16.fl == ctx->f6.fl;
    // 0x8080388C: nop

    // 0x80803890: bc1t        L_8080389C
    if (c1cs) {
        // 0x80803894: nop
    
            goto L_8080389C;
    }
    // 0x80803894: nop

    // 0x80803898: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8080389C:
    // 0x8080389C: or          $at, $v0, $v1
    ctx->r1 = ctx->r2 | ctx->r3;
    // 0x808038A0: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808038A4: lbu         $v1, 0x6134($v0)
    ctx->r3 = MEM_BU(ctx->r2, 0X6134);
    // 0x808038A8: bne         $v1, $zero, L_80803C10
    if (ctx->r3 != 0) {
        // 0x808038AC: andi        $v0, $at, 0x1
        ctx->r2 = ctx->r1 & 0X1;
            goto L_80803C10;
    }
    // 0x808038AC: andi        $v0, $at, 0x1
    ctx->r2 = ctx->r1 & 0X1;
    // 0x808038B0: beq         $v0, $zero, L_80803C10
    if (ctx->r2 == 0) {
        // 0x808038B4: nop
    
            goto L_80803C10;
    }
    // 0x808038B4: nop

    // 0x808038B8: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x808038BC: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x808038C0: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x808038C4: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x808038C8: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x808038CC: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x808038D0: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x808038D4: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x808038D8: nop

    // 0x808038DC: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x808038E0: nop

    // 0x808038E4: bc1f        L_808038F4
    if (!c1cs) {
        // 0x808038E8: nop
    
            goto L_808038F4;
    }
    // 0x808038E8: nop

    // 0x808038EC: j           L_808038F8
    // 0x808038F0: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
        goto L_808038F8;
    // 0x808038F0: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_808038F4:
    // 0x808038F4: sqrt.s      $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = sqrtf(ctx->f0.fl);
L_808038F8:
    // 0x808038F8: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808038FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803900: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80803904: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80803908: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x8080390C: swc1        $f0, 0x6138($a1)
    MEM_W(0X6138, ctx->r5) = ctx->f0.u32l;
    // 0x80803910: sb          $a0, 0x6134($at)
    MEM_B(0X6134, ctx->r1) = ctx->r4;
    // 0x80803914: c.eq.s      $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f8.fl == ctx->f10.fl;
    // 0x80803918: nop

    // 0x8080391C: bc1f        L_80803928
    if (!c1cs) {
        // 0x80803920: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80803928;
    }
    // 0x80803920: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80803924: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_80803928:
    // 0x80803928: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080392C: lwc1        $f0, 0x5E1C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E1C);
    // 0x80803930: add.s       $f0, $f30, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803934: lwc1        $f2, 0x3C($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803938: sub.s       $f4, $f2, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x8080393C: c.eq.s      $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f4.fl == ctx->f10.fl;
    // 0x80803940: nop

    // 0x80803944: bc1f        L_80803950
    if (!c1cs) {
        // 0x80803948: nop
    
            goto L_80803950;
    }
    // 0x80803948: nop

    // 0x8080394C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803950:
    // 0x80803950: and         $v1, $a0, $v1
    ctx->r3 = ctx->r4 & ctx->r3;
    // 0x80803954: bne         $v1, $zero, L_80803A94
    if (ctx->r3 != 0) {
        // 0x80803958: nop
    
            goto L_80803A94;
    }
    // 0x80803958: nop

    // 0x8080395C: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80803960: nop

    // 0x80803964: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803968: nop

    // 0x8080396C: bc1t        L_808039E0
    if (c1cs) {
        // 0x80803970: nop
    
            goto L_808039E0;
    }
    // 0x80803970: nop

    // 0x80803974: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x80803978: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x8080397C: nop

    // 0x80803980: bc1t        L_808039F4
    if (c1cs) {
        // 0x80803984: nop
    
            goto L_808039F4;
    }
    // 0x80803984: nop

L_80803988:
    // 0x80803988: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x8080398C: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803990: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803994: lwc1        $f10, 0x5DA8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80803998: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x8080399C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039A0: lwc1        $f12, 0x5D50($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x808039A4: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x808039A8: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808039AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039B0: lwc1        $f12, 0x5D74($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x808039B4: add.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f12.fl;
    // 0x808039B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039BC: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808039C0: lwc1        $f12, 0x5E30($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x808039C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808039C8: lwc1        $f14, 0x5E34($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x808039CC: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x808039D0: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x808039D4: add.s       $f2, $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x808039D8: j           L_80803A94
    // 0x808039DC: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803A94;
    // 0x808039DC: mul.s       $f10, $f0, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f10.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808039E0:
    // 0x808039E0: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x808039E4: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x808039E8: nop

    // 0x808039EC: bc1f        L_80803988
    if (!c1cs) {
        // 0x808039F0: nop
    
            goto L_80803988;
    }
    // 0x808039F0: nop

L_808039F4:
    // 0x808039F4: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x808039F8: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x808039FC: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x80803A00: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803A04: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803A08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A0C: lwc1        $f10, 0x5DA8($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80803A10: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803A14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A18: lwc1        $f14, 0x5D50($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x80803A1C: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x80803A20: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803A24: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A28: lwc1        $f14, 0x5D74($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x80803A2C: add.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f14.fl;
    // 0x80803A30: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A34: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803A38: lwc1        $f14, 0x5DF0($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X5DF0);
    // 0x80803A3C: lwc1        $f16, 0x5E30($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x80803A40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A44: mul.s       $f10, $f2, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803A48: lwc1        $f18, 0x5E34($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x80803A4C: add.s       $f10, $f10, $f18
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f18.fl;
    // 0x80803A50: mul.s       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x80803A54: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803A58: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803A5C: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803A60: nop

    // 0x80803A64: bc1f        L_80803A88
    if (!c1cs) {
        // 0x80803A68: sub.s       $f10, $f14, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_80803A88;
    }
    // 0x80803A68: sub.s       $f10, $f14, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x80803A6C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A70: lwc1        $f0, 0x5D90($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80803A74: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803A78: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803A7C: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803A80: j           L_80803A94
    // 0x80803A84: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
        goto L_80803A94;
    // 0x80803A84: add.s       $f10, $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f0.fl;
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
L_80803A94:
    // 0x80803A94: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803A98: lwc1        $f0, 0x5E24($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E24);
    // 0x80803A9C: div.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = DIV_S(ctx->f10.fl, ctx->f0.fl);
    // 0x80803AA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AA4: lwc1        $f0, 0x5E40($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E40);
    // 0x80803AA8: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x80803AAC: nop

    // 0x80803AB0: bc1f        L_80803ABC
    if (!c1cs) {
        // 0x80803AB4: nop
    
            goto L_80803ABC;
    }
    // 0x80803AB4: nop

    // 0x80803AB8: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803ABC:
    // 0x80803ABC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AC0: lwc1        $f2, 0x5DCC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DCC);
    // 0x80803AC4: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803AC8: nop

    // 0x80803ACC: bc1f        L_80803AD8
    if (!c1cs) {
        // 0x80803AD0: nop
    
            goto L_80803AD8;
    }
    // 0x80803AD0: nop

    // 0x80803AD4: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803AD8:
    // 0x80803AD8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803ADC: swc1        $f0, 0x613C($at)
    MEM_W(0X613C, ctx->r1) = ctx->f0.u32l;
    // 0x80803AE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803AE4: lwc1        $f0, 0x5E08($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E08);
    // 0x80803AE8: c.ule.s     $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f28.fl <= ctx->f0.fl;
    // 0x80803AEC: nop

    // 0x80803AF0: bc1f        L_80803B88
    if (!c1cs) {
        // 0x80803AF4: nop
    
            goto L_80803B88;
    }
    // 0x80803AF4: nop

    // 0x80803AF8: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x80803AFC: bne         $at, $zero, L_80803B9C
    if (ctx->r1 != 0) {
        // 0x80803B00: mov.s       $f10, $f28
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
            goto L_80803B9C;
    }
    // 0x80803B00: mov.s       $f10, $f28
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    ctx->f10.fl = ctx->f28.fl;
L_80803B04:
    // 0x80803B04: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80803B08: nop

    // 0x80803B0C: c.olt.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803B10: nop

    // 0x80803B14: bc1t        L_80803C94
    if (c1cs) {
        // 0x80803B18: nop
    
            goto L_80803C94;
    }
    // 0x80803B18: nop

    // 0x80803B1C: mov.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = ctx->f4.fl;
    // 0x80803B20: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803B24: nop

    // 0x80803B28: bc1t        L_80803CA8
    if (c1cs) {
        // 0x80803B2C: nop
    
            goto L_80803CA8;
    }
    // 0x80803B2C: nop

L_80803B30:
    // 0x80803B30: div.s       $f0, $f4, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80803B34: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803B38: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B3C: lwc1        $f4, 0x5DA8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80803B40: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803B44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B48: lwc1        $f8, 0x5D50($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x80803B4C: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x80803B50: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803B54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B58: lwc1        $f8, 0x5D74($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x80803B5C: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x80803B60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B64: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803B68: lwc1        $f8, 0x5E30($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x80803B6C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B70: lwc1        $f12, 0x5E34($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x80803B74: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80803B78: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803B7C: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x80803B80: j           L_80803BA0
    // 0x80803B84: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803BA0;
    // 0x80803B84: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803B88:
    // 0x80803B88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803B8C: lwc1        $f0, 0x5DB0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DB0);
    // 0x80803B90: andi        $at, $v1, 0x1
    ctx->r1 = ctx->r3 & 0X1;
    // 0x80803B94: beq         $at, $zero, L_80803B04
    if (ctx->r1 == 0) {
        // 0x80803B98: add.s       $f10, $f28, $f0
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
            goto L_80803B04;
    }
    // 0x80803B98: add.s       $f10, $f28, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = ctx->f28.fl + ctx->f0.fl;
L_80803B9C:
    // 0x80803B9C: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
L_80803BA0:
    // 0x80803BA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BA4: lwc1        $f2, 0x5E24($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E24);
    // 0x80803BA8: div.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803BAC: add.s       $f2, $f10, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f10.fl + ctx->f0.fl;
    // 0x80803BB0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BB4: lwc1        $f0, 0x5D80($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D80);
    // 0x80803BB8: c.ule.s     $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f2.fl <= ctx->f0.fl;
    // 0x80803BBC: nop

    // 0x80803BC0: bc1f        L_80803BCC
    if (!c1cs) {
        // 0x80803BC4: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80803BCC;
    }
    // 0x80803BC4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803BC8: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803BCC:
    // 0x80803BCC: lwc1        $f2, 0x5D94($v1)
    ctx->f2.u32l = MEM_W(ctx->r3, 0X5D94);
    // 0x80803BD0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803BD4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803BD8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80803BDC: lui         $a1, 0x3F80
    ctx->r5 = S32(0X3F80 << 16);
    // 0x80803BE0: sw          $a1, 0x6000($a0)
    MEM_W(0X6000, ctx->r4) = ctx->r5;
    // 0x80803BE4: sb          $zero, 0x6150($v1)
    MEM_B(0X6150, ctx->r3) = 0;
    // 0x80803BE8: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80803BEC: nop

    // 0x80803BF0: bc1f        L_80803BFC
    if (!c1cs) {
        // 0x80803BF4: sw          $a1, 0x6004($at)
        MEM_W(0X6004, ctx->r1) = ctx->r5;
            goto L_80803BFC;
    }
    // 0x80803BF4: sw          $a1, 0x6004($at)
    MEM_W(0X6004, ctx->r1) = ctx->r5;
    // 0x80803BF8: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80803BFC:
    // 0x80803BFC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C00: swc1        $f0, 0x6140($at)
    MEM_W(0X6140, ctx->r1) = ctx->f0.u32l;
    // 0x80803C04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C08: sw          $zero, 0x6154($at)
    MEM_W(0X6154, ctx->r1) = 0;
    // 0x80803C0C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803C10:
    // 0x80803C10: beq         $v0, $zero, L_80803C24
    if (ctx->r2 == 0) {
        // 0x80803C14: swc1        $f22, 0x44($sp)
        MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
            goto L_80803C24;
    }
    // 0x80803C14: swc1        $f22, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f22.u32l;
    // 0x80803C18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C1C: j           L_80803C74
    // 0x80803C20: sb          $zero, 0x6144($at)
    MEM_B(0X6144, ctx->r1) = 0;
        goto L_80803C74;
    // 0x80803C20: sb          $zero, 0x6144($at)
    MEM_B(0X6144, ctx->r1) = 0;
L_80803C24:
    // 0x80803C24: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C28: lbu         $at, 0x6144($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6144);
    // 0x80803C2C: and         $at, $v1, $at
    ctx->r1 = ctx->r3 & ctx->r1;
    // 0x80803C30: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80803C34: bne         $at, $v0, L_80803C74
    if (ctx->r1 != ctx->r2) {
        // 0x80803C38: nop
    
            goto L_80803C74;
    }
    // 0x80803C38: nop

    // 0x80803C3C: add.s       $f0, $f24, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f24.fl + ctx->f24.fl;
    // 0x80803C40: c.ole.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803C44: nop

    // 0x80803C48: bc1t        L_80803DA4
    if (c1cs) {
        // 0x80803C4C: mov.s       $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
            goto L_80803DA4;
    }
    // 0x80803C4C: mov.s       $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = ctx->f6.fl;
    // 0x80803C50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C54: lwc1        $f2, 0x5DEC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DEC);
    // 0x80803C58: c.ule.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl <= ctx->f2.fl;
    // 0x80803C5C: nop

    // 0x80803C60: bc1t        L_80803D3C
    if (c1cs) {
        // 0x80803C64: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80803D3C;
    }
    // 0x80803C64: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80803C68: lwc1        $f8, 0x5E2C($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x80803C6C: j           L_80803DA4
    // 0x80803C70: nop

        goto L_80803DA4;
    // 0x80803C70: nop

L_80803C74:
    // 0x80803C74: beq         $v1, $zero, L_808044A4
    if (ctx->r3 == 0) {
        // 0x80803C78: nop
    
            goto L_808044A4;
    }
    // 0x80803C78: nop

    // 0x80803C7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C80: lwc1        $f0, 0x5E1C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E1C);
    // 0x80803C84: add.s       $f18, $f30, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f18.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803C88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803C8C: j           L_808044D0
    // 0x80803C90: lwc1        $f8, 0x6138($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X6138);
        goto L_808044D0;
    // 0x80803C90: lwc1        $f8, 0x6138($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X6138);
L_80803C94:
    // 0x80803C94: neg.s       $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = -ctx->f4.fl;
    // 0x80803C98: c.olt.s     $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.fl < ctx->f0.fl;
    // 0x80803C9C: nop

    // 0x80803CA0: bc1f        L_80803B30
    if (!c1cs) {
        // 0x80803CA4: nop
    
            goto L_80803B30;
    }
    // 0x80803CA4: nop

L_80803CA8:
    // 0x80803CA8: swc1        $f28, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->f28.u32l;
    // 0x80803CAC: mov.s       $f28, $f26
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 26);
    ctx->f28.fl = ctx->f26.fl;
    // 0x80803CB0: mov.s       $f26, $f16
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    ctx->f26.fl = ctx->f16.fl;
    // 0x80803CB4: div.s       $f0, $f8, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f4.fl);
    // 0x80803CB8: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803CBC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CC0: lwc1        $f8, 0x5DA8($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80803CC4: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803CC8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CCC: lwc1        $f14, 0x5D50($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x80803CD0: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803CD4: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803CD8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CDC: lwc1        $f14, 0x5D74($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x80803CE0: add.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80803CE4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CE8: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803CEC: lwc1        $f14, 0x5DF0($v1)
    ctx->f14.u32l = MEM_W(ctx->r3, 0X5DF0);
    // 0x80803CF0: lwc1        $f16, 0x5E30($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x80803CF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803CF8: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803CFC: lwc1        $f18, 0x5E34($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x80803D00: add.s       $f8, $f8, $f18
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f18.fl;
    // 0x80803D04: mul.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80803D08: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803D0C: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803D10: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80803D14: nop

    // 0x80803D18: bc1f        L_80803F38
    if (!c1cs) {
        // 0x80803D1C: sub.s       $f0, $f14, $f0
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
            goto L_80803F38;
    }
    // 0x80803D1C: sub.s       $f0, $f14, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x80803D20: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D24: lwc1        $f2, 0x5D90($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80803D28: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803D2C: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803D30: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803D34: j           L_80803BA0
    // 0x80803D38: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_80803BA0;
    // 0x80803D38: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_80803D3C:
    // 0x80803D3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D40: lwc1        $f2, 0x5D8C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5D8C);
    // 0x80803D44: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803D48: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D4C: lwc1        $f2, 0x5DAC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DAC);
    // 0x80803D50: div.s       $f2, $f0, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = DIV_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803D54: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D58: lwc1        $f4, 0x5D64($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D64);
    // 0x80803D5C: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803D60: lwc1        $f8, 0x5E2C($v0)
    ctx->f8.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x80803D64: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
    // 0x80803D68: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803D6C: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x80803D70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803D74: lwc1        $f4, 0x5D98($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D98);
    // 0x80803D78: mul.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80803D7C: mul.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x80803D80: add.s       $f2, $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f8.fl;
    // 0x80803D84: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803D88: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x80803D8C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803D90: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803D94: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803D98: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803D9C: div.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f8.fl, ctx->f0.fl);
    // 0x80803DA0: sub.s       $f8, $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f0.fl;
L_80803DA4:
    // 0x80803DA4: sub.s       $f0, $f26, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f26.fl - ctx->f22.fl;
    // 0x80803DA8: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803DAC: lwc1        $f2, 0x48($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80803DB0: lwc1        $f4, 0x38($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80803DB4: sub.s       $f2, $f4, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f4.fl - ctx->f2.fl;
    // 0x80803DB8: mul.s       $f2, $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80803DBC: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x80803DC0: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803DC4: nop

    // 0x80803DC8: bc1f        L_80803DD8
    if (!c1cs) {
        // 0x80803DCC: nop
    
            goto L_80803DD8;
    }
    // 0x80803DCC: nop

    // 0x80803DD0: j           L_80803DDC
    // 0x80803DD4: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
        goto L_80803DDC;
    // 0x80803DD4: mov.s       $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.fl = ctx->f6.fl;
L_80803DD8:
    // 0x80803DD8: sqrt.s      $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = sqrtf(ctx->f0.fl);
L_80803DDC:
    // 0x80803DDC: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x80803DE0: c.eq.s      $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f14.fl == ctx->f6.fl;
    // 0x80803DE4: nop

    // 0x80803DE8: bc1f        L_80803DF4
    if (!c1cs) {
        // 0x80803DEC: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80803DF4;
    }
    // 0x80803DEC: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80803DF0: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80803DF4:
    // 0x80803DF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803DF8: lwc1        $f0, 0x5E1C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E1C);
    // 0x80803DFC: add.s       $f30, $f30, $f0
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f30.fl = ctx->f30.fl + ctx->f0.fl;
    // 0x80803E00: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80803E04: sub.s       $f12, $f0, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f12.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80803E08: c.eq.s      $f12, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f12.fl == ctx->f6.fl;
    // 0x80803E0C: nop

    // 0x80803E10: bc1f        L_80803E1C
    if (!c1cs) {
        // 0x80803E14: nop
    
            goto L_80803E1C;
    }
    // 0x80803E14: nop

    // 0x80803E18: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_80803E1C:
    // 0x80803E1C: and         $v0, $v1, $v0
    ctx->r2 = ctx->r3 & ctx->r2;
    // 0x80803E20: bne         $v0, $zero, L_80803F50
    if (ctx->r2 != 0) {
        // 0x80803E24: nop
    
            goto L_80803F50;
    }
    // 0x80803E24: nop

    // 0x80803E28: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803E2C: nop

    // 0x80803E30: c.olt.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x80803E34: nop

    // 0x80803E38: bc1t        L_80803E48
    if (c1cs) {
        // 0x80803E3C: nop
    
            goto L_80803E48;
    }
    // 0x80803E3C: nop

    // 0x80803E40: j           L_80803E4C
    // 0x80803E44: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_80803E4C;
    // 0x80803E44: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80803E48:
    // 0x80803E48: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_80803E4C:
    // 0x80803E4C: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x80803E50: nop

    // 0x80803E54: bc1f        L_80803EE0
    if (!c1cs) {
        // 0x80803E58: nop
    
            goto L_80803EE0;
    }
    // 0x80803E58: nop

    // 0x80803E5C: mov.s       $f22, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 16);
    ctx->f22.fl = ctx->f16.fl;
    // 0x80803E60: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80803E64: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803E68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E6C: lwc1        $f4, 0x5DA8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80803E70: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803E74: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E78: lwc1        $f6, 0x5D50($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x80803E7C: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803E80: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803E84: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E88: lwc1        $f6, 0x5D74($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x80803E8C: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803E90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803E94: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80803E98: lwc1        $f6, 0x5DF0($v1)
    ctx->f6.u32l = MEM_W(ctx->r3, 0X5DF0);
    // 0x80803E9C: lwc1        $f16, 0x5E30($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x80803EA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803EA4: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803EA8: lwc1        $f18, 0x5E34($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x80803EAC: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x80803EB0: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803EB4: add.s       $f2, $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x80803EB8: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80803EBC: c.ult.s     $f12, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f12.fl < ctx->f10.fl;
    // 0x80803EC0: nop

    // 0x80803EC4: bc1f        L_80803F4C
    if (!c1cs) {
        // 0x80803EC8: sub.s       $f6, $f6, $f0
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_80803F4C;
    }
    // 0x80803EC8: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80803ECC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803ED0: lwc1        $f0, 0x5D90($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80803ED4: add.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f0.fl;
    // 0x80803ED8: j           L_80803F50
    // 0x80803EDC: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
        goto L_80803F50;
    // 0x80803EDC: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_80803EE0:
    // 0x80803EE0: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80803EE4: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80803EE8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803EEC: lwc1        $f4, 0x5DA8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80803EF0: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803EF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803EF8: lwc1        $f6, 0x5D50($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x80803EFC: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803F00: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803F04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F08: lwc1        $f6, 0x5D74($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x80803F0C: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x80803F10: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F14: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803F18: lwc1        $f6, 0x5E30($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x80803F1C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F20: lwc1        $f10, 0x5E34($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x80803F24: add.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f10.fl;
    // 0x80803F28: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80803F2C: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x80803F30: j           L_80803F50
    // 0x80803F34: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
        goto L_80803F50;
    // 0x80803F34: mul.s       $f6, $f0, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_80803F38:
    // 0x80803F38: mov.s       $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.fl = ctx->f26.fl;
    // 0x80803F3C: mov.s       $f26, $f28
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 28);
    ctx->f26.fl = ctx->f28.fl;
    // 0x80803F40: lwc1        $f28, 0x44($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80803F44: j           L_80803BA0
    // 0x80803F48: nop

        goto L_80803BA0;
    // 0x80803F48: nop

L_80803F4C:
    // 0x80803F4C: mov.s       $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    ctx->f16.fl = ctx->f22.fl;
L_80803F50:
    // 0x80803F50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F54: lwc1        $f0, 0x5E24($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E24);
    // 0x80803F58: div.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80803F5C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F60: lwc1        $f6, 0x5E40($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5E40);
    // 0x80803F64: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F68: lwc1        $f2, 0x5E08($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E08);
    // 0x80803F6C: c.ule.s     $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f28.fl <= ctx->f2.fl;
    // 0x80803F70: nop

    // 0x80803F74: bc1t        L_80803F8C
    if (c1cs) {
        // 0x80803F78: nop
    
            goto L_80803F8C;
    }
    // 0x80803F78: nop

    // 0x80803F7C: mov.s       $f4, $f28
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 28);
    ctx->f4.fl = ctx->f28.fl;
    // 0x80803F80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803F84: lwc1        $f2, 0x5DB0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DB0);
    // 0x80803F88: add.s       $f28, $f28, $f2
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f2.fl;
L_80803F8C:
    // 0x80803F8C: c.ule.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl <= ctx->f6.fl;
    // 0x80803F90: nop

    // 0x80803F94: bc1f        L_80803FA0
    if (!c1cs) {
        // 0x80803F98: nop
    
            goto L_80803FA0;
    }
    // 0x80803F98: nop

    // 0x80803F9C: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_80803FA0:
    // 0x80803FA0: swc1        $f26, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f26.u32l;
    // 0x80803FA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80803FA8: lwc1        $f0, 0x5DCC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DCC);
    // 0x80803FAC: c.ult.s     $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f6.fl < ctx->f0.fl;
    // 0x80803FB0: nop

    // 0x80803FB4: bc1f        L_80803FC0
    if (!c1cs) {
        // 0x80803FB8: nop
    
            goto L_80803FC0;
    }
    // 0x80803FB8: nop

    // 0x80803FBC: mov.s       $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    ctx->f6.fl = ctx->f0.fl;
L_80803FC0:
    // 0x80803FC0: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x80803FC4: swc1        $f16, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->f16.u32l;
    // 0x80803FC8: andi        $at, $v0, 0x1
    ctx->r1 = ctx->r2 & 0X1;
    // 0x80803FCC: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x80803FD0: bne         $at, $zero, L_808040DC
    if (ctx->r1 != 0) {
        // 0x80803FD4: mov.s       $f26, $f10
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
            goto L_808040DC;
    }
    // 0x80803FD4: mov.s       $f26, $f10
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 10);
    ctx->f26.fl = ctx->f10.fl;
    // 0x80803FD8: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x80803FDC: nop

    // 0x80803FE0: c.olt.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x80803FE4: nop

    // 0x80803FE8: bc1t        L_80803FF8
    if (c1cs) {
        // 0x80803FEC: nop
    
            goto L_80803FF8;
    }
    // 0x80803FEC: nop

    // 0x80803FF0: j           L_80803FFC
    // 0x80803FF4: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
        goto L_80803FFC;
    // 0x80803FF4: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80803FF8:
    // 0x80803FF8: neg.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = -ctx->f12.fl;
L_80803FFC:
    // 0x80803FFC: c.olt.s     $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f14.fl < ctx->f0.fl;
    // 0x80804000: nop

    // 0x80804004: bc1f        L_80804088
    if (!c1cs) {
        // 0x80804008: nop
    
            goto L_80804088;
    }
    // 0x80804008: nop

    // 0x8080400C: div.s       $f0, $f14, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804010: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804014: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804018: lwc1        $f4, 0x5DA8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x8080401C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80804020: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804024: lwc1        $f6, 0x5D50($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x80804028: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080402C: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80804030: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804034: lwc1        $f6, 0x5D74($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x80804038: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x8080403C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804040: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804044: lwc1        $f6, 0x5DF0($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X5DF0);
    // 0x80804048: lwc1        $f14, 0x5E30($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x8080404C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804050: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80804054: lwc1        $f18, 0x5E34($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x80804058: add.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f18.fl;
    // 0x8080405C: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x80804060: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x80804064: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80804068: c.ult.s     $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl < ctx->f16.fl;
    // 0x8080406C: nop

    // 0x80804070: bc1f        L_808040DC
    if (!c1cs) {
        // 0x80804074: sub.s       $f26, $f6, $f0
        CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
            goto L_808040DC;
    }
    // 0x80804074: sub.s       $f26, $f6, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80804078: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080407C: lwc1        $f0, 0x5D90($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80804080: j           L_808040DC
    // 0x80804084: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
        goto L_808040DC;
    // 0x80804084: add.s       $f26, $f26, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f26.fl + ctx->f0.fl;
L_80804088:
    // 0x80804088: div.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x8080408C: mul.s       $f2, $f0, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804090: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804094: lwc1        $f4, 0x5DA8($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DA8);
    // 0x80804098: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x8080409C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040A0: lwc1        $f6, 0x5D50($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D50);
    // 0x808040A4: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808040A8: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808040AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040B0: lwc1        $f6, 0x5D74($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5D74);
    // 0x808040B4: add.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x808040B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040BC: mul.s       $f4, $f2, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808040C0: lwc1        $f6, 0x5E30($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5E30);
    // 0x808040C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040C8: lwc1        $f12, 0x5E34($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E34);
    // 0x808040CC: add.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x808040D0: mul.s       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f4.fl);
    // 0x808040D4: add.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f6.fl;
    // 0x808040D8: mul.s       $f26, $f0, $f2
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f26.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
L_808040DC:
    // 0x808040DC: swc1        $f30, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f30.u32l;
    // 0x808040E0: swc1        $f20, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f20.u32l;
    // 0x808040E4: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x808040E8: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808040EC: lwc1        $f30, 0x6138($v0)
    ctx->f30.u32l = MEM_W(ctx->r2, 0X6138);
    // 0x808040F0: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808040F4: sub.s       $f14, $f0, $f30
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f14.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x808040F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808040FC: lwc1        $f22, 0x5E18($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5E18);
    // 0x80804100: div.s       $f4, $f14, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f14.fl, ctx->f22.fl);
    // 0x80804104: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80804108: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080410C: lwc1        $f24, 0x6000($v1)
    ctx->f24.u32l = MEM_W(ctx->r3, 0X6000);
    // 0x80804110: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804114: lwc1        $f16, 0x5E2C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804118: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080411C: sub.s       $f0, $f16, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f16.fl - ctx->f24.fl;
    // 0x80804120: mfc1        $a3, $f2
    ctx->r7 = (int32_t)ctx->f2.u32l;
    // 0x80804124: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80804128: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080412C: lwc1        $f6, 0x5E24($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5E24);
    // 0x80804130: lwc1        $f20, 0x613C($a0)
    ctx->f20.u32l = MEM_W(ctx->r4, 0X613C);
    // 0x80804134: lwc1        $f18, 0x6004($a1)
    ctx->f18.u32l = MEM_W(ctx->r5, 0X6004);
    // 0x80804138: mtc1        $a3, $f2
    ctx->f2.u32l = ctx->r7;
    // 0x8080413C: nop

    // 0x80804140: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80804144: div.s       $f6, $f26, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = DIV_S(ctx->f26.fl, ctx->f6.fl);
    // 0x80804148: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x8080414C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804150: lwc1        $f12, 0x5D80($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D80);
    // 0x80804154: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x80804158: nop

    // 0x8080415C: bc1f        L_80804174
    if (!c1cs) {
        // 0x80804160: add.s       $f28, $f28, $f6
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_80804174;
    }
    // 0x80804160: add.s       $f28, $f28, $f6
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f28.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x80804164: addiu       $at, $a3, -0x1
    ctx->r1 = ADD32(ctx->r7, -0X1);
    // 0x80804168: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x8080416C: nop

    // 0x80804170: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80804174:
    // 0x80804174: mul.s       $f6, $f0, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804178: sub.s       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x8080417C: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804180: lwc1        $f26, 0x5DB0($a2)
    ctx->f26.u32l = MEM_W(ctx->r6, 0X5DB0);
    // 0x80804184: c.ule.s     $f28, $f12
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f28.fl <= ctx->f12.fl;
    // 0x80804188: nop

    // 0x8080418C: bc1f        L_80804198
    if (!c1cs) {
        // 0x80804190: sub.s       $f0, $f0, $f20
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
            goto L_80804198;
    }
    // 0x80804190: sub.s       $f0, $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f20.fl;
    // 0x80804194: mov.s       $f12, $f28
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 28);
    ctx->f12.fl = ctx->f28.fl;
L_80804198:
    // 0x80804198: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x8080419C: mul.s       $f28, $f4, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x808041A0: add.s       $f4, $f6, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f6.fl + ctx->f24.fl;
    // 0x808041A4: swc1        $f4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f4.u32l;
    // 0x808041A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041AC: lwc1        $f4, 0x5D94($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D94);
    // 0x808041B0: c.ult.s     $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f12.fl < ctx->f4.fl;
    // 0x808041B4: nop

    // 0x808041B8: bc1f        L_808041C4
    if (!c1cs) {
        // 0x808041BC: mul.s       $f2, $f2, $f26
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
            goto L_808041C4;
    }
    // 0x808041BC: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x808041C0: mov.s       $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    ctx->f12.fl = ctx->f4.fl;
L_808041C4:
    // 0x808041C4: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808041C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808041CC: lwc1        $f4, 0x6140($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X6140);
    // 0x808041D0: sub.s       $f6, $f12, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f4.fl;
    // 0x808041D4: mul.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f8.fl);
    // 0x808041D8: add.s       $f2, $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f14.fl;
    // 0x808041DC: add.s       $f24, $f6, $f4
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f24.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x808041E0: add.s       $f6, $f28, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f6.fl = ctx->f28.fl + ctx->f18.fl;
    // 0x808041E4: add.s       $f28, $f0, $f20
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f28.fl = ctx->f0.fl + ctx->f20.fl;
    // 0x808041E8: lui         $a3, 0x8080
    ctx->r7 = S32(0X8080 << 16);
    // 0x808041EC: lwc1        $f0, 0x6154($a3)
    ctx->f0.u32l = MEM_W(ctx->r7, 0X6154);
    // 0x808041F0: mul.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x808041F4: sub.s       $f20, $f0, $f4
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f20.fl = ctx->f0.fl - ctx->f4.fl;
    // 0x808041F8: swc1        $f20, 0x6154($a3)
    MEM_W(0X6154, ctx->r7) = ctx->f20.u32l;
    // 0x808041FC: swc1        $f28, 0x613C($a0)
    MEM_W(0X613C, ctx->r4) = ctx->f28.u32l;
    // 0x80804200: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80804204: swc1        $f0, 0x6000($v1)
    MEM_W(0X6000, ctx->r3) = ctx->f0.u32l;
    // 0x80804208: swc1        $f6, 0x6004($a1)
    MEM_W(0X6004, ctx->r5) = ctx->f6.u32l;
    // 0x8080420C: c.olt.s     $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f2.fl < ctx->f10.fl;
    // 0x80804210: nop

    // 0x80804214: bc1t        L_80804224
    if (c1cs) {
        // 0x80804218: swc1        $f24, 0x6140($at)
        MEM_W(0X6140, ctx->r1) = ctx->f24.u32l;
            goto L_80804224;
    }
    // 0x80804218: swc1        $f24, 0x6140($at)
    MEM_W(0X6140, ctx->r1) = ctx->f24.u32l;
    // 0x8080421C: j           L_80804228
    // 0x80804220: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
        goto L_80804228;
    // 0x80804220: mov.s       $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    ctx->f0.fl = ctx->f2.fl;
L_80804224:
    // 0x80804224: add.s       $f0, $f2, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f22.fl;
L_80804228:
    // 0x80804228: lwc1        $f14, 0x5E08($a2)
    ctx->f14.u32l = MEM_W(ctx->r6, 0X5E08);
    // 0x8080422C: c.olt.s     $f2, $f22
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f2.fl < ctx->f22.fl;
    // 0x80804230: nop

    // 0x80804234: bc1t        L_80804240
    if (c1cs) {
        // 0x80804238: nop
    
            goto L_80804240;
    }
    // 0x80804238: nop

    // 0x8080423C: add.s       $f0, $f2, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f26.fl;
L_80804240:
    // 0x80804240: c.ule.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x80804244: nop

    // 0x80804248: bc1t        L_80804254
    if (c1cs) {
        // 0x8080424C: nop
    
            goto L_80804254;
    }
    // 0x8080424C: nop

    // 0x80804250: add.s       $f0, $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f26.fl;
L_80804254:
    // 0x80804254: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804258: add.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f30.fl;
    // 0x8080425C: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x80804260: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x80804264: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x80804268: nop

    // 0x8080426C: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x80804270: nop

    // 0x80804274: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80804278: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x8080427C: nop

    // 0x80804280: bc1f        L_80804298
    if (!c1cs) {
        // 0x80804284: nop
    
            goto L_80804298;
    }
    // 0x80804284: nop

    // 0x80804288: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x8080428C: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x80804290: nop

    // 0x80804294: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80804298:
    // 0x80804298: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x8080429C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x808042A0: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x808042A4: nop

    // 0x808042A8: bc1t        L_808042B8
    if (c1cs) {
        // 0x808042AC: nop
    
            goto L_808042B8;
    }
    // 0x808042AC: nop

    // 0x808042B0: j           L_808042BC
    // 0x808042B4: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_808042BC;
    // 0x808042B4: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_808042B8:
    // 0x808042B8: add.s       $f8, $f0, $f22
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f22.fl;
L_808042BC:
    // 0x808042BC: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x808042C0: nop

    // 0x808042C4: bc1t        L_808042D0
    if (c1cs) {
        // 0x808042C8: nop
    
            goto L_808042D0;
    }
    // 0x808042C8: nop

    // 0x808042CC: add.s       $f8, $f0, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f26.fl;
L_808042D0:
    // 0x808042D0: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808042D4: sub.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f8.fl;
    // 0x808042D8: div.s       $f4, $f0, $f22
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f22.fl);
    // 0x808042DC: trunc.w.s   $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    ctx->f2.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x808042E0: mfc1        $v1, $f2
    ctx->r3 = (int32_t)ctx->f2.u32l;
    // 0x808042E4: nop

    // 0x808042E8: mtc1        $v1, $f2
    ctx->f2.u32l = ctx->r3;
    // 0x808042EC: nop

    // 0x808042F0: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x808042F4: c.olt.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl < ctx->f2.fl;
    // 0x808042F8: nop

    // 0x808042FC: bc1f        L_80804314
    if (!c1cs) {
        // 0x80804300: nop
    
            goto L_80804314;
    }
    // 0x80804300: nop

    // 0x80804304: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x80804308: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x8080430C: nop

    // 0x80804310: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
L_80804314:
    // 0x80804314: mul.s       $f2, $f2, $f26
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f26.fl);
    // 0x80804318: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
    // 0x8080431C: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80804320: nop

    // 0x80804324: bc1t        L_80804334
    if (c1cs) {
        // 0x80804328: swc1        $f8, 0x6138($v0)
        MEM_W(0X6138, ctx->r2) = ctx->f8.u32l;
            goto L_80804334;
    }
    // 0x80804328: swc1        $f8, 0x6138($v0)
    MEM_W(0X6138, ctx->r2) = ctx->f8.u32l;
    // 0x8080432C: j           L_80804338
    // 0x80804330: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
        goto L_80804338;
    // 0x80804330: mov.s       $f18, $f0
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    ctx->f18.fl = ctx->f0.fl;
L_80804334:
    // 0x80804334: add.s       $f18, $f0, $f22
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f22.fl;
L_80804338:
    // 0x80804338: c.olt.s     $f0, $f22
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f0.fl < ctx->f22.fl;
    // 0x8080433C: nop

    // 0x80804340: bc1t        L_8080434C
    if (c1cs) {
        // 0x80804344: nop
    
            goto L_8080434C;
    }
    // 0x80804344: nop

    // 0x80804348: add.s       $f18, $f0, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f0.fl + ctx->f26.fl;
L_8080434C:
    // 0x8080434C: c.ule.s     $f18, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f18.fl <= ctx->f14.fl;
    // 0x80804350: nop

    // 0x80804354: bc1f        L_808043A0
    if (!c1cs) {
        // 0x80804358: nop
    
            goto L_808043A0;
    }
    // 0x80804358: nop

    // 0x8080435C: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80804360: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x80804364: nop

    // 0x80804368: bc1f        L_808043B8
    if (!c1cs) {
        // 0x8080436C: nop
    
            goto L_808043B8;
    }
    // 0x8080436C: nop

L_80804370:
    // 0x80804370: neg.s       $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = -ctx->f18.fl;
    // 0x80804374: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804378: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x8080437C: nop

    // 0x80804380: bc1t        L_808043CC
    if (c1cs) {
        // 0x80804384: nop
    
            goto L_808043CC;
    }
    // 0x80804384: nop

L_80804388:
    // 0x80804388: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x8080438C: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804390: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x80804394: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80804398: j           L_808044D0
    // 0x8080439C: nop

        goto L_808044D0;
    // 0x8080439C: nop

L_808043A0:
    // 0x808043A0: add.s       $f18, $f18, $f26
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f26.fl;
    // 0x808043A4: lwc1        $f26, 0x28($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X28);
    // 0x808043A8: c.olt.s     $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x808043AC: nop

    // 0x808043B0: bc1t        L_80804370
    if (c1cs) {
        // 0x808043B4: nop
    
            goto L_80804370;
    }
    // 0x808043B4: nop

L_808043B8:
    // 0x808043B8: lwc1        $f0, 0x30($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X30);
    // 0x808043BC: c.ult.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f18.fl < ctx->f16.fl;
    // 0x808043C0: nop

    // 0x808043C4: bc1f        L_80804388
    if (!c1cs) {
        // 0x808043C8: nop
    
            goto L_80804388;
    }
    // 0x808043C8: nop

L_808043CC:
    // 0x808043CC: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
    // 0x808043D0: sub.s       $f0, $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f28.fl;
    // 0x808043D4: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x808043D8: nop

    // 0x808043DC: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x808043E0: lwc1        $f16, 0x20($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X20);
    // 0x808043E4: bc1f        L_808043F0
    if (!c1cs) {
        // 0x808043E8: nop
    
            goto L_808043F0;
    }
    // 0x808043E8: nop

    // 0x808043EC: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_808043F0:
    // 0x808043F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808043F4: lwc1        $f2, 0x5E2C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x808043F8: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808043FC: lwc1        $f18, 0x1C($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x80804400: bc1f        L_808044BC
    if (!c1cs) {
        // 0x80804404: nop
    
            goto L_808044BC;
    }
    // 0x80804404: nop

    // 0x80804408: sub.s       $f0, $f12, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = ctx->f12.fl - ctx->f24.fl;
    // 0x8080440C: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80804410: nop

    // 0x80804414: bc1f        L_80804420
    if (!c1cs) {
        // 0x80804418: nop
    
            goto L_80804420;
    }
    // 0x80804418: nop

    // 0x8080441C: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80804420:
    // 0x80804420: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804424: lwc1        $f2, 0x5E2C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804428: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x8080442C: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804430: bc1f        L_808044CC
    if (!c1cs) {
        // 0x80804434: nop
    
            goto L_808044CC;
    }
    // 0x80804434: nop

    // 0x80804438: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x8080443C: sub.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x80804440: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80804444: nop

    // 0x80804448: bc1f        L_80804454
    if (!c1cs) {
        // 0x8080444C: nop
    
            goto L_80804454;
    }
    // 0x8080444C: nop

    // 0x80804450: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80804454:
    // 0x80804454: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804458: lwc1        $f2, 0x5D84($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5D84);
    // 0x8080445C: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80804460: nop

    // 0x80804464: bc1f        L_808054D0
    if (!c1cs) {
        // 0x80804468: nop
    
            goto L_808054D0;
    }
    // 0x80804468: nop

    // 0x8080446C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804470: lwc1        $f0, 0x5E2C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804474: c.ult.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x80804478: nop

    // 0x8080447C: bc1f        L_808054DC
    if (!c1cs) {
        // 0x80804480: nop
    
            goto L_808054DC;
    }
    // 0x80804480: nop

    // 0x80804484: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804488: lwc1        $f0, 0x5DD0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DD0);
    // 0x8080448C: c.ole.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl <= ctx->f0.fl;
    // 0x80804490: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80804494: bc1t        L_808044D0
    if (c1cs) {
        // 0x80804498: nop
    
            goto L_808044D0;
    }
    // 0x80804498: nop

    // 0x8080449C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044A0: sb          $zero, 0x6134($at)
    MEM_B(0X6134, ctx->r1) = 0;
L_808044A4:
    // 0x808044A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044A8: sb          $zero, 0x6144($at)
    MEM_B(0X6144, ctx->r1) = 0;
    // 0x808044AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044B0: lwc1        $f22, 0x5E2C($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x808044B4: j           L_80805440
    // 0x808044B8: nop

        goto L_80805440;
    // 0x808044B8: nop

L_808044BC:
    // 0x808044BC: lwc1        $f24, 0x34($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X34);
    // 0x808044C0: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x808044C4: j           L_808044D0
    // 0x808044C8: nop

        goto L_808044D0;
    // 0x808044C8: nop

L_808044CC:
    // 0x808044CC: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
L_808044D0:
    // 0x808044D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044D4: lwc1        $f0, 0x5D78($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D78);
    // 0x808044D8: swc1        $f0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f0.u32l;
    // 0x808044DC: mul.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f16.fl, ctx->f0.fl);
    // 0x808044E0: mul.s       $f0, $f0, $f24
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f24.fl);
    // 0x808044E4: add.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x808044E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044EC: lwc1        $f10, 0x5E18($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E18);
    // 0x808044F0: div.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = DIV_S(ctx->f0.fl, ctx->f10.fl);
    // 0x808044F4: trunc.w.s   $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    ctx->f4.u32l = TRUNC_W_S(ctx->f8.fl);
    // 0x808044F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808044FC: lwc1        $f12, 0x5DB0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5DB0);
    // 0x80804500: mfc1        $v0, $f4
    ctx->r2 = (int32_t)ctx->f4.u32l;
    // 0x80804504: nop

    // 0x80804508: mtc1        $v0, $f4
    ctx->f4.u32l = ctx->r2;
    // 0x8080450C: nop

    // 0x80804510: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
    // 0x80804514: c.olt.s     $f8, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f8.fl < ctx->f4.fl;
    // 0x80804518: nop

    // 0x8080451C: bc1f        L_80804534
    if (!c1cs) {
        // 0x80804520: mtc1        $zero, $f6
        ctx->f6.u32l = 0;
            goto L_80804534;
    }
    // 0x80804520: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80804524: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804528: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x8080452C: nop

    // 0x80804530: cvt.s.w     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.fl = CVT_S_W(ctx->f4.u32l);
L_80804534:
    // 0x80804534: mul.s       $f4, $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x80804538: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x8080453C: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x80804540: nop

    // 0x80804544: bc1t        L_80804554
    if (c1cs) {
        // 0x80804548: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804554;
    }
    // 0x80804548: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080454C: j           L_80804558
    // 0x80804550: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
        goto L_80804558;
    // 0x80804550: mov.s       $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.fl = ctx->f0.fl;
L_80804554:
    // 0x80804554: add.s       $f8, $f0, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f10.fl;
L_80804558:
    // 0x80804558: lbu         $v0, 0x6150($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X6150);
    // 0x8080455C: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80804560: nop

    // 0x80804564: bc1t        L_80804570
    if (c1cs) {
        // 0x80804568: lui         $v1, 0x8080
        ctx->r3 = S32(0X8080 << 16);
            goto L_80804570;
    }
    // 0x80804568: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080456C: add.s       $f8, $f0, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f0.fl + ctx->f12.fl;
L_80804570:
    // 0x80804570: swc1        $f8, 0x6138($v1)
    MEM_W(0X6138, ctx->r3) = ctx->f8.u32l;
    // 0x80804574: beq         $v0, $zero, L_808046B4
    if (ctx->r2 == 0) {
        // 0x80804578: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_808046B4;
    }
    // 0x80804578: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x8080457C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804580: lwc1        $f0, 0x614C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X614C);
    // 0x80804584: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x80804588: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x8080458C: nop

    // 0x80804590: c.olt.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl < ctx->f14.fl;
    // 0x80804594: nop

    // 0x80804598: bc1f        L_808045A4
    if (!c1cs) {
        // 0x8080459C: nop
    
            goto L_808045A4;
    }
    // 0x8080459C: nop

    // 0x808045A0: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_808045A4:
    // 0x808045A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045A8: lwc1        $f4, 0x5DB4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DB4);
    // 0x808045AC: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x808045B0: nop

    // 0x808045B4: bc1f        L_808046B4
    if (!c1cs) {
        // 0x808045B8: mov.s       $f2, $f18
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
            goto L_808046B4;
    }
    // 0x808045B8: mov.s       $f2, $f18
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    ctx->f2.fl = ctx->f18.fl;
    // 0x808045BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045C0: lwc1        $f0, 0x5D6C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D6C);
    // 0x808045C4: mul.s       $f0, $f24, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f24.fl, ctx->f0.fl);
    // 0x808045C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045CC: lwc1        $f10, 0x6148($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X6148);
    // 0x808045D0: c.ole.s     $f0, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f0.fl <= ctx->f14.fl;
    // 0x808045D4: nop

    // 0x808045D8: bc1t        L_8080466C
    if (c1cs) {
        // 0x808045DC: sub.s       $f12, $f18, $f10
        CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
            goto L_8080466C;
    }
    // 0x808045DC: sub.s       $f12, $f18, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f18.fl - ctx->f10.fl;
    // 0x808045E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808045E4: lwc1        $f4, 0x5DEC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DEC);
    // 0x808045E8: c.ule.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl <= ctx->f4.fl;
    // 0x808045EC: nop

    // 0x808045F0: bc1t        L_80804604
    if (c1cs) {
        // 0x808045F4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804604;
    }
    // 0x808045F4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808045F8: lwc1        $f14, 0x5E2C($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x808045FC: j           L_8080466C
    // 0x80804600: nop

        goto L_8080466C;
    // 0x80804600: nop

L_80804604:
    // 0x80804604: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804608: lwc1        $f4, 0x5D8C($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5D8C);
    // 0x8080460C: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804610: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804614: lwc1        $f4, 0x5DAC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DAC);
    // 0x80804618: div.s       $f4, $f0, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x8080461C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804620: lwc1        $f14, 0x5D64($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D64);
    // 0x80804624: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80804628: lwc1        $f16, 0x5E2C($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x8080462C: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804630: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80804634: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80804638: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080463C: lwc1        $f14, 0x5D98($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D98);
    // 0x80804640: mul.s       $f14, $f0, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x80804644: mul.s       $f4, $f14, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f14.fl, ctx->f4.fl);
    // 0x80804648: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x8080464C: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804650: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x80804654: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804658: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x8080465C: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804660: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804664: div.s       $f0, $f16, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f16.fl, ctx->f0.fl);
    // 0x80804668: sub.s       $f14, $f16, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = ctx->f16.fl - ctx->f0.fl;
L_8080466C:
    // 0x8080466C: mul.s       $f0, $f12, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804670: add.s       $f0, $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f10.fl;
    // 0x80804674: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804678: lwc1        $f4, 0x5DB4($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DB4);
    // 0x8080467C: add.s       $f10, $f18, $f4
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f10.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x80804680: c.ule.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl <= ctx->f10.fl;
    // 0x80804684: nop

    // 0x80804688: bc1f        L_80804694
    if (!c1cs) {
        // 0x8080468C: nop
    
            goto L_80804694;
    }
    // 0x8080468C: nop

    // 0x80804690: mov.s       $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    ctx->f10.fl = ctx->f0.fl;
L_80804694:
    // 0x80804694: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804698: lwc1        $f4, 0x5DDC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DDC);
    // 0x8080469C: add.s       $f2, $f18, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f4.fl;
    // 0x808046A0: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808046A4: nop

    // 0x808046A8: bc1t        L_808046B4
    if (c1cs) {
        // 0x808046AC: nop
    
            goto L_808046B4;
    }
    // 0x808046AC: nop

    // 0x808046B0: mov.s       $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    ctx->f2.fl = ctx->f10.fl;
L_808046B4:
    // 0x808046B4: lwc1        $f0, 0x40($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X40);
    // 0x808046B8: sub.s       $f12, $f8, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x808046BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046C0: lwc1        $f10, 0x5E18($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E18);
    // 0x808046C4: div.s       $f4, $f12, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x808046C8: trunc.w.s   $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.u32l = TRUNC_W_S(ctx->f4.fl);
    // 0x808046CC: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
    // 0x808046D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808046D4: mtc1        $v0, $f0
    ctx->f0.u32l = ctx->r2;
    // 0x808046D8: nop

    // 0x808046DC: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
    // 0x808046E0: lwc1        $f8, 0x5DB0($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5DB0);
    // 0x808046E4: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x808046E8: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808046EC: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x808046F0: c.olt.s     $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f4.fl < ctx->f0.fl;
    // 0x808046F4: nop

    // 0x808046F8: bc1f        L_80804710
    if (!c1cs) {
        // 0x808046FC: addiu       $a1, $zero, 0x1
        ctx->r5 = ADD32(0, 0X1);
            goto L_80804710;
    }
    // 0x808046FC: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80804700: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804704: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x80804708: nop

    // 0x8080470C: cvt.s.w     $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.fl = CVT_S_W(ctx->f0.u32l);
L_80804710:
    // 0x80804710: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804714: swc1        $f18, 0x614C($a2)
    MEM_W(0X614C, ctx->r6) = ctx->f18.u32l;
    // 0x80804718: swc1        $f2, 0x6148($a0)
    MEM_W(0X6148, ctx->r4) = ctx->f2.u32l;
    // 0x8080471C: sb          $a1, 0x6150($v1)
    MEM_B(0X6150, ctx->r3) = ctx->r5;
    // 0x80804720: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804724: add.s       $f0, $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f12.fl;
    // 0x80804728: c.olt.s     $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f0.fl < ctx->f6.fl;
    // 0x8080472C: nop

    // 0x80804730: bc1t        L_80804740
    if (c1cs) {
        // 0x80804734: swc1        $f2, 0x40($sp)
        MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
            goto L_80804740;
    }
    // 0x80804734: swc1        $f2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->f2.u32l;
    // 0x80804738: j           L_80804744
    // 0x8080473C: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
        goto L_80804744;
    // 0x8080473C: mov.s       $f4, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    ctx->f4.fl = ctx->f0.fl;
L_80804740:
    // 0x80804740: add.s       $f4, $f0, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f10.fl;
L_80804744:
    // 0x80804744: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80804748: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x8080474C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80804750: lwc1        $f16, 0x5E08($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5E08);
    // 0x80804754: c.olt.s     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f0.fl < ctx->f10.fl;
    // 0x80804758: nop

    // 0x8080475C: bc1t        L_80804768
    if (c1cs) {
        // 0x80804760: lui         $a2, 0x8080
        ctx->r6 = S32(0X8080 << 16);
            goto L_80804768;
    }
    // 0x80804760: lui         $a2, 0x8080
    ctx->r6 = S32(0X8080 << 16);
    // 0x80804764: add.s       $f4, $f0, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f0.fl + ctx->f8.fl;
L_80804768:
    // 0x80804768: lwc1        $f10, 0x5D70($a2)
    ctx->f10.u32l = MEM_W(ctx->r6, 0X5D70);
    // 0x8080476C: lwc1        $f14, 0x5D5C($a0)
    ctx->f14.u32l = MEM_W(ctx->r4, 0X5D5C);
    // 0x80804770: lwc1        $f12, 0x5DF0($a1)
    ctx->f12.u32l = MEM_W(ctx->r5, 0X5DF0);
    // 0x80804774: lwc1        $f18, 0x5E24($v1)
    ctx->f18.u32l = MEM_W(ctx->r3, 0X5E24);
    // 0x80804778: c.ule.s     $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f4.fl <= ctx->f16.fl;
    // 0x8080477C: nop

    // 0x80804780: bc1t        L_8080478C
    if (c1cs) {
        // 0x80804784: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_8080478C;
    }
    // 0x80804784: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804788: add.s       $f4, $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f8.fl;
L_8080478C:
    // 0x8080478C: lwc1        $f0, 0x5D54($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X5D54);
    // 0x80804790: mul.s       $f4, $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f18.fl);
    // 0x80804794: add.s       $f8, $f4, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f4.fl + ctx->f12.fl;
    // 0x80804798: add.s       $f14, $f8, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x8080479C: div.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f14.fl, ctx->f10.fl);
    // 0x808047A0: trunc.w.s   $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    ctx->f10.u32l = TRUNC_W_S(ctx->f14.fl);
    // 0x808047A4: mfc1        $v0, $f10
    ctx->r2 = (int32_t)ctx->f10.u32l;
    // 0x808047A8: nop

    // 0x808047AC: mtc1        $v0, $f10
    ctx->f10.u32l = ctx->r2;
    // 0x808047B0: nop

    // 0x808047B4: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
    // 0x808047B8: c.olt.s     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f14.fl < ctx->f10.fl;
    // 0x808047BC: nop

    // 0x808047C0: bc1f        L_808047D8
    if (!c1cs) {
        // 0x808047C4: nop
    
            goto L_808047D8;
    }
    // 0x808047C4: nop

    // 0x808047C8: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x808047CC: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x808047D0: nop

    // 0x808047D4: cvt.s.w     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.fl = CVT_S_W(ctx->f10.u32l);
L_808047D8:
    // 0x808047D8: mul.s       $f0, $f10, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f10.fl, ctx->f0.fl);
    // 0x808047DC: add.s       $f10, $f0, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = ctx->f0.fl + ctx->f8.fl;
    // 0x808047E0: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x808047E4: swc1        $f24, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->f24.u32l;
    // 0x808047E8: bc1t        L_80804808
    if (c1cs) {
        // 0x808047EC: swc1        $f6, 0x30($sp)
        MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
            goto L_80804808;
    }
    // 0x808047EC: swc1        $f6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f6.u32l;
    // 0x808047F0: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x808047F4: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x808047F8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808047FC: lwc1        $f0, 0x5D5C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x80804800: j           L_80804840
    // 0x80804804: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80804840;
    // 0x80804804: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80804808:
    // 0x80804808: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080480C: lwc1        $f0, 0x5E38($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E38);
    // 0x80804810: c.ult.s     $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f10.fl < ctx->f0.fl;
    // 0x80804814: nop

    // 0x80804818: bc1f        L_80804838
    if (!c1cs) {
        // 0x8080481C: nop
    
            goto L_80804838;
    }
    // 0x8080481C: nop

    // 0x80804820: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x80804824: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
    // 0x80804828: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080482C: lwc1        $f0, 0x5D90($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80804830: j           L_80804840
    // 0x80804834: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
        goto L_80804840;
    // 0x80804834: sub.s       $f10, $f0, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f10.fl;
L_80804838:
    // 0x80804838: mov.s       $f2, $f20
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 20);
    ctx->f2.fl = ctx->f20.fl;
    // 0x8080483C: mov.s       $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    ctx->f6.fl = ctx->f26.fl;
L_80804840:
    // 0x80804840: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804844: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804848: lwc1        $f0, 0x5D5C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x8080484C: add.s       $f0, $f4, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f0.fl;
    // 0x80804850: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804854: lwc1        $f8, 0x5D70($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5D70);
    // 0x80804858: div.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f8.fl);
    // 0x8080485C: trunc.w.s   $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    ctx->f8.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80804860: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804864: lwc1        $f12, 0x5D58($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D58);
    // 0x80804868: mul.s       $f14, $f10, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x8080486C: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x80804870: div.s       $f8, $f14, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = DIV_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804874: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804878: lwc1        $f12, 0x5E2C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x8080487C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804880: lwc1        $f16, 0x5DCC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5DCC);
    // 0x80804884: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804888: add.s       $f18, $f8, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f8.fl + ctx->f12.fl;
    // 0x8080488C: mtc1        $v1, $f26
    ctx->f26.u32l = ctx->r3;
    // 0x80804890: nop

    // 0x80804894: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x80804898: lwc1        $f8, 0x5E28($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5E28);
    // 0x8080489C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048A0: lwc1        $f20, 0x5DFC($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X5DFC);
    // 0x808048A4: div.s       $f20, $f14, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = DIV_S(ctx->f14.fl, ctx->f20.fl);
    // 0x808048A8: div.s       $f22, $f14, $f16
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f22.fl = DIV_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808048AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048B0: lwc1        $f30, 0x5D54($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5D54);
    // 0x808048B4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808048B8: lwc1        $f24, 0x5DF0($at)
    ctx->f24.u32l = MEM_W(ctx->r1, 0X5DF0);
    // 0x808048BC: c.olt.s     $f0, $f26
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f0.fl < ctx->f26.fl;
    // 0x808048C0: nop

    // 0x808048C4: bc1t        L_808048D8
    if (c1cs) {
        // 0x808048C8: div.s       $f28, $f14, $f8
        CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
            goto L_808048D8;
    }
    // 0x808048C8: div.s       $f28, $f14, $f8
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f28.fl = DIV_S(ctx->f14.fl, ctx->f8.fl);
    // 0x808048CC: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x808048D0: j           L_808048EC
    // 0x808048D4: nop

        goto L_808048EC;
    // 0x808048D4: nop

L_808048D8:
    // 0x808048D8: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x808048DC: mtc1        $at, $f26
    ctx->f26.u32l = ctx->r1;
    // 0x808048E0: nop

    // 0x808048E4: cvt.s.w     $f26, $f26
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    ctx->f26.fl = CVT_S_W(ctx->f26.u32l);
    // 0x808048E8: lwc1        $f0, 0x2C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X2C);
L_808048EC:
    // 0x808048EC: mul.s       $f14, $f2, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x808048F0: lwc1        $f16, 0x5D98($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5D98);
    // 0x808048F4: lwc1        $f0, 0x44($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X44);
    // 0x808048F8: sub.s       $f6, $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x808048FC: lwc1        $f0, 0x3C($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804900: lwc1        $f2, 0x40($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804904: sub.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f2.fl;
    // 0x80804908: swc1        $f0, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f0.u32l;
    // 0x8080490C: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804910: lwc1        $f8, 0x38($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80804914: sub.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl - ctx->f0.fl;
    // 0x80804918: mul.s       $f26, $f26, $f30
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f26.fl = MUL_S(ctx->f26.fl, ctx->f30.fl);
    // 0x8080491C: add.s       $f4, $f26, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f26.fl + ctx->f4.fl;
    // 0x80804920: mul.s       $f18, $f28, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f28.fl, ctx->f18.fl);
    // 0x80804924: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804928: mul.s       $f18, $f22, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f22.fl, ctx->f18.fl);
    // 0x8080492C: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804930: mul.s       $f18, $f20, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f20.fl, ctx->f18.fl);
    // 0x80804934: add.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x80804938: c.ole.s     $f4, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f4.fl <= ctx->f24.fl;
    // 0x8080493C: nop

    // 0x80804940: bc1t        L_80804964
    if (c1cs) {
        // 0x80804944: mul.s       $f10, $f10, $f12
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
            goto L_80804964;
    }
    // 0x80804944: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80804948: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080494C: lwc1        $f12, 0x5D5C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x80804950: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804954: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804958: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x8080495C: j           L_8080499C
    // 0x80804960: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_8080499C;
    // 0x80804960: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804964:
    // 0x80804964: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804968: lwc1        $f12, 0x5E38($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E38);
    // 0x8080496C: c.ult.s     $f4, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f4.fl < ctx->f12.fl;
    // 0x80804970: lwc1        $f2, 0x30($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80804974: bc1f        L_80804994
    if (!c1cs) {
        // 0x80804978: nop
    
            goto L_80804994;
    }
    // 0x80804978: nop

    // 0x8080497C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804980: lwc1        $f12, 0x5D90($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80804984: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804988: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080498C: j           L_8080499C
    // 0x80804990: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
        goto L_8080499C;
    // 0x80804990: sub.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f12.fl - ctx->f4.fl;
L_80804994:
    // 0x80804994: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804998: lwc1        $f28, 0x48($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X48);
L_8080499C:
    // 0x8080499C: mul.s       $f12, $f14, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x808049A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049A4: lwc1        $f14, 0x5E28($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5E28);
    // 0x808049A8: mul.s       $f16, $f4, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x808049AC: div.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f16.fl, ctx->f14.fl);
    // 0x808049B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049B4: lwc1        $f18, 0x5D58($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5D58);
    // 0x808049B8: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808049BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049C0: lwc1        $f20, 0x5E2C($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x808049C4: add.s       $f18, $f18, $f20
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f20.fl;
    // 0x808049C8: mul.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f18.fl);
    // 0x808049CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049D0: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x808049D4: lwc1        $f18, 0x5DCC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5DCC);
    // 0x808049D8: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x808049DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808049E0: lwc1        $f22, 0x5DFC($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5DFC);
    // 0x808049E4: mul.s       $f14, $f18, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f18.fl, ctx->f14.fl);
    // 0x808049E8: mul.s       $f18, $f6, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f18.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x808049EC: div.s       $f16, $f16, $f22
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f16.fl = DIV_S(ctx->f16.fl, ctx->f22.fl);
    // 0x808049F0: mul.s       $f22, $f0, $f10
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f22.fl = MUL_S(ctx->f0.fl, ctx->f10.fl);
    // 0x808049F4: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x808049F8: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x808049FC: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804A00: add.s       $f14, $f14, $f20
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f20.fl;
    // 0x80804A04: mul.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x80804A08: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804A0C: sub.s       $f0, $f18, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f18.fl - ctx->f0.fl;
    // 0x80804A10: mul.s       $f14, $f0, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804A14: mul.s       $f4, $f6, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804A18: add.s       $f6, $f22, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f22.fl + ctx->f4.fl;
    // 0x80804A1C: mul.s       $f4, $f6, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804A20: add.s       $f4, $f4, $f14
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f14.fl;
    // 0x80804A24: c.ule.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x80804A28: nop

    // 0x80804A2C: bc1f        L_80804A3C
    if (!c1cs) {
        // 0x80804A30: mul.s       $f10, $f8, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
            goto L_80804A3C;
    }
    // 0x80804A30: mul.s       $f10, $f8, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80804A34: j           L_80804A40
    // 0x80804A38: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
        goto L_80804A40;
    // 0x80804A38: mov.s       $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    ctx->f4.fl = ctx->f2.fl;
L_80804A3C:
    // 0x80804A3C: sqrt.s      $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = sqrtf(ctx->f4.fl);
L_80804A40:
    // 0x80804A40: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80804A44: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80804A48: mul.s       $f14, $f4, $f4
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f14.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804A4C: add.s       $f10, $f14, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x80804A50: c.ule.s     $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f10.fl <= ctx->f2.fl;
    // 0x80804A54: nop

    // 0x80804A58: bc1f        L_80804A68
    if (!c1cs) {
        // 0x80804A5C: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80804A68;
    }
    // 0x80804A5C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804A60: j           L_80804A6C
    // 0x80804A64: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
        goto L_80804A6C;
    // 0x80804A64: mov.s       $f10, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    ctx->f10.fl = ctx->f2.fl;
L_80804A68:
    // 0x80804A68: sqrt.s      $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = sqrtf(ctx->f10.fl);
L_80804A6C:
    // 0x80804A6C: c.ole.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x80804A70: nop

    // 0x80804A74: bc1t        L_80804AB8
    if (c1cs) {
        // 0x80804A78: lwc1        $f14, 0x6154($v0)
        ctx->f14.u32l = MEM_W(ctx->r2, 0X6154);
            goto L_80804AB8;
    }
    // 0x80804A78: lwc1        $f14, 0x6154($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X6154);
    // 0x80804A7C: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x80804A80: nop

    // 0x80804A84: c.ole.s     $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f14.fl <= ctx->f2.fl;
    // 0x80804A88: nop

    // 0x80804A8C: bc1t        L_80804AB8
    if (c1cs) {
        // 0x80804A90: nop
    
            goto L_80804AB8;
    }
    // 0x80804A90: nop

    // 0x80804A94: c.olt.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x80804A98: nop

    // 0x80804A9C: bc1t        L_80804AA8
    if (c1cs) {
        // 0x80804AA0: mov.s       $f2, $f12
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
            goto L_80804AA8;
    }
    // 0x80804AA0: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
    // 0x80804AA4: mov.s       $f2, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 14);
    ctx->f2.fl = ctx->f14.fl;
L_80804AA8:
    // 0x80804AA8: sub.s       $f14, $f14, $f2
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f14.fl = ctx->f14.fl - ctx->f2.fl;
    // 0x80804AAC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AB0: swc1        $f14, 0x6154($at)
    MEM_W(0X6154, ctx->r1) = ctx->f14.u32l;
    // 0x80804AB4: sub.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f2.fl;
L_80804AB8:
    // 0x80804AB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804ABC: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x80804AC0: nop

    // 0x80804AC4: c.ult.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl < ctx->f8.fl;
    // 0x80804AC8: nop

    // 0x80804ACC: bc1f        L_80804B14
    if (!c1cs) {
        // 0x80804AD0: lwc1        $f2, 0x6000($at)
        ctx->f2.u32l = MEM_W(ctx->r1, 0X6000);
            goto L_80804B14;
    }
    // 0x80804AD0: lwc1        $f2, 0x6000($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X6000);
    // 0x80804AD4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AD8: lwc1        $f16, 0x5E2C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804ADC: c.ole.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl <= ctx->f16.fl;
    // 0x80804AE0: nop

    // 0x80804AE4: bc1t        L_80804B14
    if (c1cs) {
        // 0x80804AE8: nop
    
            goto L_80804B14;
    }
    // 0x80804AE8: nop

    // 0x80804AEC: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x80804AF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804AF4: lwc1        $f18, 0x5DBC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5DBC);
    // 0x80804AF8: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804AFC: c.ule.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl <= ctx->f18.fl;
    // 0x80804B00: nop

    // 0x80804B04: bc1f        L_80804B60
    if (!c1cs) {
        // 0x80804B08: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_80804B60;
    }
    // 0x80804B08: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x80804B0C: j           L_80804B60
    // 0x80804B10: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
        goto L_80804B60;
    // 0x80804B10: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_80804B14:
    // 0x80804B14: c.ole.s     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f12.fl <= ctx->f8.fl;
    // 0x80804B18: nop

    // 0x80804B1C: bc1t        L_80804B7C
    if (c1cs) {
        // 0x80804B20: nop
    
            goto L_80804B7C;
    }
    // 0x80804B20: nop

    // 0x80804B24: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B28: lwc1        $f16, 0x5E2C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804B2C: c.ult.s     $f2, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f2.fl < ctx->f16.fl;
    // 0x80804B30: nop

    // 0x80804B34: bc1f        L_80804B7C
    if (!c1cs) {
        // 0x80804B38: nop
    
            goto L_80804B7C;
    }
    // 0x80804B38: nop

    // 0x80804B3C: sub.s       $f16, $f16, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f2.fl;
    // 0x80804B40: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B44: lwc1        $f18, 0x5DBC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5DBC);
    // 0x80804B48: div.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804B4C: c.olt.s     $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f12.fl < ctx->f18.fl;
    // 0x80804B50: nop

    // 0x80804B54: bc1t        L_80804B60
    if (c1cs) {
        // 0x80804B58: mov.s       $f16, $f12
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
            goto L_80804B60;
    }
    // 0x80804B58: mov.s       $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    ctx->f16.fl = ctx->f12.fl;
    // 0x80804B5C: mov.s       $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    ctx->f16.fl = ctx->f18.fl;
L_80804B60:
    // 0x80804B60: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B64: lwc1        $f18, 0x5DBC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5DBC);
    // 0x80804B68: mul.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = MUL_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804B6C: add.s       $f2, $f18, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = ctx->f18.fl + ctx->f2.fl;
    // 0x80804B70: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B74: swc1        $f2, 0x6000($at)
    MEM_W(0X6000, ctx->r1) = ctx->f2.u32l;
    // 0x80804B78: sub.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl - ctx->f16.fl;
L_80804B7C:
    // 0x80804B7C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B80: lwc1        $f16, 0x613C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X613C);
    // 0x80804B84: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804B88: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804B8C: lwc1        $f30, 0x5E10($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5E10);
    // 0x80804B90: c.ult.s     $f12, $f30
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    c1cs = ctx->f12.fl < ctx->f30.fl;
    // 0x80804B94: nop

    // 0x80804B98: bc1f        L_80804BBC
    if (!c1cs) {
        // 0x80804B9C: swc1        $f8, 0x38($sp)
        MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
            goto L_80804BBC;
    }
    // 0x80804B9C: swc1        $f8, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->f8.u32l;
    // 0x80804BA0: sub.s       $f12, $f30, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f30.fl - ctx->f12.fl;
    // 0x80804BA4: add.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x80804BA8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BAC: swc1        $f12, 0x6154($at)
    MEM_W(0X6154, ctx->r1) = ctx->f12.u32l;
    // 0x80804BB0: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804BB4: j           L_80804C44
    // 0x80804BB8: nop

        goto L_80804C44;
    // 0x80804BB8: nop

L_80804BBC:
    // 0x80804BBC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BC0: lwc1        $f14, 0x5E40($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5E40);
    // 0x80804BC4: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804BC8: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804BCC: bc1t        L_80804C40
    if (c1cs) {
        // 0x80804BD0: nop
    
            goto L_80804C40;
    }
    // 0x80804BD0: nop

    // 0x80804BD4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BD8: lwc1        $f14, 0x5E20($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5E20);
    // 0x80804BDC: add.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f14.fl;
    // 0x80804BE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BE4: lwc1        $f14, 0x5DBC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5DBC);
    // 0x80804BE8: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804BEC: add.s       $f12, $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f2.fl;
    // 0x80804BF0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804BF4: lwc1        $f2, 0x5D7C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5D7C);
    // 0x80804BF8: c.ule.s     $f12, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f12.fl <= ctx->f2.fl;
    // 0x80804BFC: nop

    // 0x80804C00: bc1f        L_80804C0C
    if (!c1cs) {
        // 0x80804C04: nop
    
            goto L_80804C0C;
    }
    // 0x80804C04: nop

    // 0x80804C08: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804C0C:
    // 0x80804C0C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C10: lwc1        $f12, 0x5D64($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D64);
    // 0x80804C14: c.ult.s     $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f2.fl < ctx->f12.fl;
    // 0x80804C18: nop

    // 0x80804C1C: bc1f        L_80804C28
    if (!c1cs) {
        // 0x80804C20: nop
    
            goto L_80804C28;
    }
    // 0x80804C20: nop

    // 0x80804C24: mov.s       $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    ctx->f2.fl = ctx->f12.fl;
L_80804C28:
    // 0x80804C28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C2C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804C30: swc1        $f2, 0x6000($v0)
    MEM_W(0X6000, ctx->r2) = ctx->f2.u32l;
    // 0x80804C34: lwc1        $f30, 0x5E40($at)
    ctx->f30.u32l = MEM_W(ctx->r1, 0X5E40);
    // 0x80804C38: j           L_80804C44
    // 0x80804C3C: nop

        goto L_80804C44;
    // 0x80804C3C: nop

L_80804C40:
    // 0x80804C40: mov.s       $f30, $f12
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 12);
    ctx->f30.fl = ctx->f12.fl;
L_80804C44:
    // 0x80804C44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C48: swc1        $f30, 0x613C($at)
    MEM_W(0X613C, ctx->r1) = ctx->f30.u32l;
    // 0x80804C4C: add.s       $f26, $f24, $f0
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f26.fl = ctx->f24.fl + ctx->f0.fl;
    // 0x80804C50: lwc1        $f8, 0x3C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804C54: add.s       $f24, $f16, $f8
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f24.fl = ctx->f16.fl + ctx->f8.fl;
    // 0x80804C58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C5C: lwc1        $f8, 0x5E2C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804C60: c.ole.s     $f4, $f8
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f4.fl <= ctx->f8.fl;
    // 0x80804C64: nop

    // 0x80804C68: bc1t        L_80804EC0
    if (c1cs) {
        // 0x80804C6C: add.s       $f22, $f28, $f6
        CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
            goto L_80804EC0;
    }
    // 0x80804C6C: add.s       $f22, $f28, $f6
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f22.fl = ctx->f28.fl + ctx->f6.fl;
    // 0x80804C70: c.ole.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80804C74: nop

    // 0x80804C78: bc1t        L_80804EC0
    if (c1cs) {
        // 0x80804C7C: nop
    
            goto L_80804EC0;
    }
    // 0x80804C7C: nop

    // 0x80804C80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C84: lwc1        $f8, 0x5E24($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5E24);
    // 0x80804C88: mul.s       $f8, $f30, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f30.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f30.fl, ctx->f8.fl);
    // 0x80804C8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C90: lwc1        $f14, 0x5DF0($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5DF0);
    // 0x80804C94: add.s       $f12, $f8, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = ctx->f8.fl + ctx->f14.fl;
    // 0x80804C98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804C9C: lwc1        $f16, 0x5D5C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x80804CA0: add.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80804CA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804CA8: lwc1        $f18, 0x5D70($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5D70);
    // 0x80804CAC: div.s       $f20, $f16, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f20.fl = DIV_S(ctx->f16.fl, ctx->f18.fl);
    // 0x80804CB0: trunc.w.s   $f16, $f20
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    ctx->f16.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x80804CB4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804CB8: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x80804CBC: lwc1        $f16, 0x5D54($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5D54);
    // 0x80804CC0: mtc1        $v0, $f18
    ctx->f18.u32l = ctx->r2;
    // 0x80804CC4: nop

    // 0x80804CC8: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
    // 0x80804CCC: c.olt.s     $f20, $f18
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f20.fl < ctx->f18.fl;
    // 0x80804CD0: nop

    // 0x80804CD4: bc1f        L_80804CEC
    if (!c1cs) {
        // 0x80804CD8: nop
    
            goto L_80804CEC;
    }
    // 0x80804CD8: nop

    // 0x80804CDC: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804CE0: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80804CE4: nop

    // 0x80804CE8: cvt.s.w     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.fl = CVT_S_W(ctx->f18.u32l);
L_80804CEC:
    // 0x80804CEC: mul.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f18.fl, ctx->f16.fl);
    // 0x80804CF0: add.s       $f12, $f16, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f12.fl;
    // 0x80804CF4: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x80804CF8: nop

    // 0x80804CFC: bc1t        L_80804D14
    if (c1cs) {
        // 0x80804D00: nop
    
            goto L_80804D14;
    }
    // 0x80804D00: nop

    // 0x80804D04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D08: lwc1        $f14, 0x5D5C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x80804D0C: j           L_80804D38
    // 0x80804D10: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
        goto L_80804D38;
    // 0x80804D10: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804D14:
    // 0x80804D14: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D18: lwc1        $f14, 0x5E38($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5E38);
    // 0x80804D1C: c.ult.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl < ctx->f14.fl;
    // 0x80804D20: nop

    // 0x80804D24: bc1f        L_80804D38
    if (!c1cs) {
        // 0x80804D28: nop
    
            goto L_80804D38;
    }
    // 0x80804D28: nop

    // 0x80804D2C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D30: lwc1        $f14, 0x5D90($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80804D34: sub.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = ctx->f14.fl - ctx->f12.fl;
L_80804D38:
    // 0x80804D38: mul.s       $f2, $f10, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f2.fl = MUL_S(ctx->f10.fl, ctx->f2.fl);
    // 0x80804D3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D40: lwc1        $f10, 0x5E28($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E28);
    // 0x80804D44: mul.s       $f18, $f12, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x80804D48: div.s       $f14, $f18, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x80804D4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D50: lwc1        $f10, 0x5D58($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5D58);
    // 0x80804D54: div.s       $f16, $f18, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f10.fl);
    // 0x80804D58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D5C: lwc1        $f10, 0x5E2C($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804D60: add.s       $f16, $f16, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f10.fl;
    // 0x80804D64: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80804D68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D6C: lwc1        $f16, 0x5D5C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x80804D70: add.s       $f16, $f8, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = ctx->f8.fl + ctx->f16.fl;
    // 0x80804D74: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D78: lwc1        $f20, 0x5D70($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X5D70);
    // 0x80804D7C: div.s       $f26, $f16, $f20
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f26.fl = DIV_S(ctx->f16.fl, ctx->f20.fl);
    // 0x80804D80: add.s       $f14, $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x80804D84: trunc.w.s   $f16, $f26
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 26);
    ctx->f16.u32l = TRUNC_W_S(ctx->f26.fl);
    // 0x80804D88: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x80804D8C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D90: lwc1        $f16, 0x5DCC($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5DCC);
    // 0x80804D94: div.s       $f16, $f18, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = DIV_S(ctx->f18.fl, ctx->f16.fl);
    // 0x80804D98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804D9C: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80804DA0: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x80804DA4: mtc1        $v0, $f24
    ctx->f24.u32l = ctx->r2;
    // 0x80804DA8: nop

    // 0x80804DAC: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
    // 0x80804DB0: lwc1        $f20, 0x5D54($v1)
    ctx->f20.u32l = MEM_W(ctx->r3, 0X5D54);
    // 0x80804DB4: lwc1        $f22, 0x5DFC($at)
    ctx->f22.u32l = MEM_W(ctx->r1, 0X5DFC);
    // 0x80804DB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804DBC: div.s       $f22, $f18, $f22
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 22);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f22.fl); 
    ctx->f22.fl = DIV_S(ctx->f18.fl, ctx->f22.fl);
    // 0x80804DC0: lwc1        $f18, 0x5DF0($at)
    ctx->f18.u32l = MEM_W(ctx->r1, 0X5DF0);
    // 0x80804DC4: c.olt.s     $f26, $f24
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    c1cs = ctx->f26.fl < ctx->f24.fl;
    // 0x80804DC8: nop

    // 0x80804DCC: bc1f        L_80804DE4
    if (!c1cs) {
        // 0x80804DD0: div.s       $f16, $f6, $f4
        CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
            goto L_80804DE4;
    }
    // 0x80804DD0: div.s       $f16, $f6, $f4
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f16.fl = DIV_S(ctx->f6.fl, ctx->f4.fl);
    // 0x80804DD4: addiu       $at, $v0, -0x1
    ctx->r1 = ADD32(ctx->r2, -0X1);
    // 0x80804DD8: mtc1        $at, $f24
    ctx->f24.u32l = ctx->r1;
    // 0x80804DDC: nop

    // 0x80804DE0: cvt.s.w     $f24, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    ctx->f24.fl = CVT_S_W(ctx->f24.u32l);
L_80804DE4:
    // 0x80804DE4: mul.s       $f6, $f24, $f20
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f6.fl = MUL_S(ctx->f24.fl, ctx->f20.fl);
    // 0x80804DE8: add.s       $f6, $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f8.fl;
    // 0x80804DEC: add.s       $f8, $f14, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f14.fl + ctx->f10.fl;
    // 0x80804DF0: mul.s       $f8, $f22, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f22.fl, ctx->f8.fl);
    // 0x80804DF4: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80804DF8: mul.s       $f8, $f12, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f12.fl, ctx->f8.fl);
    // 0x80804DFC: mul.s       $f8, $f2, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f2.fl, ctx->f8.fl);
    // 0x80804E00: c.ole.s     $f6, $f18
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    c1cs = ctx->f6.fl <= ctx->f18.fl;
    // 0x80804E04: nop

    // 0x80804E08: bc1t        L_80804E24
    if (c1cs) {
        // 0x80804E0C: mul.s       $f10, $f16, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
            goto L_80804E24;
    }
    // 0x80804E0C: mul.s       $f10, $f16, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = MUL_S(ctx->f16.fl, ctx->f8.fl);
    // 0x80804E10: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E14: lwc1        $f12, 0x5D5C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D5C);
    // 0x80804E18: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804E1C: j           L_80804E48
    // 0x80804E20: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
        goto L_80804E48;
    // 0x80804E20: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804E24:
    // 0x80804E24: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E28: lwc1        $f12, 0x5E38($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E38);
    // 0x80804E2C: c.ult.s     $f6, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f6.fl < ctx->f12.fl;
    // 0x80804E30: lwc1        $f18, 0x44($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804E34: bc1f        L_80804E48
    if (!c1cs) {
        // 0x80804E38: nop
    
            goto L_80804E48;
    }
    // 0x80804E38: nop

    // 0x80804E3C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E40: lwc1        $f12, 0x5D90($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D90);
    // 0x80804E44: sub.s       $f6, $f12, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f12.fl - ctx->f6.fl;
L_80804E48:
    // 0x80804E48: add.s       $f22, $f10, $f28
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 28);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f28.fl); 
    ctx->f22.fl = ctx->f10.fl + ctx->f28.fl;
    // 0x80804E4C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E50: lwc1        $f10, 0x5E28($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E28);
    // 0x80804E54: mul.s       $f12, $f6, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f12.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80804E58: div.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f12.fl, ctx->f10.fl);
    // 0x80804E5C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E60: lwc1        $f14, 0x5D58($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D58);
    // 0x80804E64: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80804E68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E6C: lwc1        $f16, 0x5E2C($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80804E70: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80804E74: mul.s       $f10, $f10, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80804E78: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x80804E7C: div.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804E80: mul.s       $f0, $f0, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x80804E84: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E88: lwc1        $f4, 0x5DCC($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5DCC);
    // 0x80804E8C: div.s       $f4, $f12, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = DIV_S(ctx->f12.fl, ctx->f4.fl);
    // 0x80804E90: mul.s       $f4, $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f10.fl);
    // 0x80804E94: add.s       $f26, $f0, $f18
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f26.fl = ctx->f0.fl + ctx->f18.fl;
    // 0x80804E98: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80804E9C: lwc1        $f0, 0x5DFC($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DFC);
    // 0x80804EA0: div.s       $f0, $f12, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = DIV_S(ctx->f12.fl, ctx->f0.fl);
    // 0x80804EA4: add.s       $f4, $f4, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f4.fl + ctx->f16.fl;
    // 0x80804EA8: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x80804EAC: add.s       $f0, $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f16.fl;
    // 0x80804EB0: mul.s       $f0, $f6, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f6.fl, ctx->f0.fl);
    // 0x80804EB4: mul.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x80804EB8: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804EBC: add.s       $f24, $f0, $f16
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f24.fl = ctx->f0.fl + ctx->f16.fl;
L_80804EC0:
    // 0x80804EC0: swc1        $f30, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->f30.u32l;
    // 0x80804EC4: swc1        $f28, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f28.u32l;
    // 0x80804EC8: swc1        $f16, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f16.u32l;
    // 0x80804ECC: lwc1        $f20, 0x44($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804ED0: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x80804ED4: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804ED8: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804EDC: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x80804EE0: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804EE4: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804EE8: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804EEC: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80804EF0: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804EF4: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x80804EF8: ori         $s1, $at, 0x20
    ctx->r17 = ctx->r1 | 0X20;
    // 0x80804EFC: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804F00: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804F04: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804F08: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    // 0x80804F0C: jal         0x80000000
    // 0x80804F10: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    func_800FAB50(rdram, ctx);
        goto after_7;
    // 0x80804F10: mov.s       $f30, $f16
    CHECK_FR(ctx, 30);
    CHECK_FR(ctx, 16);
    ctx->f30.fl = ctx->f16.fl;
    after_7:
    // 0x80804F14: beq         $v0, $zero, L_80804F90
    if (ctx->r2 == 0) {
        // 0x80804F18: nop
    
            goto L_80804F90;
    }
    // 0x80804F18: nop

    // 0x80804F1C: mov.s       $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    ctx->f0.fl = ctx->f28.fl;
    // 0x80804F20: lwc1        $f2, 0x68($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X68);
    // 0x80804F24: swc1        $f2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f2.u32l;
    // 0x80804F28: lwc1        $f28, 0x64($sp)
    ctx->f28.u32l = MEM_W(ctx->r29, 0X64);
    // 0x80804F2C: lwc1        $f2, 0x60($sp)
    ctx->f2.u32l = MEM_W(ctx->r29, 0X60);
    // 0x80804F30: swc1        $f2, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f2.u32l;
    // 0x80804F34: swc1        $f0, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f0.u32l;
    // 0x80804F38: swc1        $f30, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f30.u32l;
    // 0x80804F3C: swc1        $f20, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f20.u32l;
    // 0x80804F40: swc1        $f22, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f22.u32l;
    // 0x80804F44: swc1        $f24, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f24.u32l;
    // 0x80804F48: swc1        $f26, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f26.u32l;
    // 0x80804F4C: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80804F50: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80804F54: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    // 0x80804F58: lui         $at, 0x4140
    ctx->r1 = S32(0X4140 << 16);
    // 0x80804F5C: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x80804F60: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x80804F64: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80804F68: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80804F6C: jal         0x80000000
    // 0x80804F70: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    func_800FAB50(rdram, ctx);
        goto after_8;
    // 0x80804F70: or          $a3, $s1, $zero
    ctx->r7 = ctx->r17 | 0;
    after_8:
    // 0x80804F74: bne         $v0, $zero, L_80804FA0
    if (ctx->r2 != 0) {
        // 0x80804F78: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_80804FA0;
    }
    // 0x80804F78: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80804F7C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804F80: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804F84: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804F88: j           L_80804FA0
    // 0x80804F8C: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
        goto L_80804FA0;
    // 0x80804F8C: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_80804F90:
    // 0x80804F90: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x80804F94: swc1        $f26, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->f26.u32l;
    // 0x80804F98: mov.s       $f28, $f24
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 24);
    ctx->f28.fl = ctx->f24.fl;
    // 0x80804F9C: swc1        $f22, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->f22.u32l;
L_80804FA0:
    // 0x80804FA0: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80804FA4: sub.s       $f2, $f24, $f16
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f24.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f2.fl = ctx->f24.fl - ctx->f16.fl;
    // 0x80804FA8: mul.s       $f4, $f2, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80804FAC: lwc1        $f0, 0x48($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80804FB0: sub.s       $f0, $f22, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f22.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f22.fl - ctx->f0.fl;
    // 0x80804FB4: mul.s       $f6, $f0, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80804FB8: add.s       $f6, $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = ctx->f6.fl + ctx->f4.fl;
    // 0x80804FBC: lwc1        $f24, 0x44($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X44);
    // 0x80804FC0: sub.s       $f4, $f26, $f24
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f4.fl = ctx->f26.fl - ctx->f24.fl;
    // 0x80804FC4: mul.s       $f8, $f4, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f8.fl = MUL_S(ctx->f4.fl, ctx->f4.fl);
    // 0x80804FC8: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x80804FCC: lwc1        $f26, 0x38($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0X38);
    // 0x80804FD0: c.ule.s     $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    c1cs = ctx->f6.fl <= ctx->f26.fl;
    // 0x80804FD4: lwc1        $f30, 0x3C($sp)
    ctx->f30.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80804FD8: bc1t        L_80804FE4
    if (c1cs) {
        // 0x80804FDC: nop
    
            goto L_80804FE4;
    }
    // 0x80804FDC: nop

    // 0x80804FE0: sqrt.s      $f26, $f6
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); 
    ctx->f26.fl = sqrtf(ctx->f6.fl);
L_80804FE4:
    // 0x80804FE4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80804FE8: lwc1        $f22, 0x5E2C($v0)
    ctx->f22.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x80804FEC: c.ule.s     $f26, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f26.fl <= ctx->f22.fl;
    // 0x80804FF0: nop

    // 0x80804FF4: bc1t        L_80805014
    if (c1cs) {
        // 0x80804FF8: nop
    
            goto L_80805014;
    }
    // 0x80804FF8: nop

    // 0x80804FFC: beq         $v1, $zero, L_80805030
    if (ctx->r3 == 0) {
        // 0x80805000: nop
    
            goto L_80805030;
    }
    // 0x80805000: nop

    // 0x80805004: lwc1        $f10, 0x5E2C($v0)
    ctx->f10.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x80805008: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080500C: j           L_80805098
    // 0x80805010: nop

        goto L_80805098;
    // 0x80805010: nop

L_80805014:
    // 0x80805014: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805018: lui         $v0, 0x3F80
    ctx->r2 = S32(0X3F80 << 16);
    // 0x8080501C: sw          $v0, 0x6004($at)
    MEM_W(0X6004, ctx->r1) = ctx->r2;
    // 0x80805020: lwc1        $f24, 0x30($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80805024: lwc1        $f20, 0x2C($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80805028: j           L_808052C4
    // 0x8080502C: nop

        goto L_808052C4;
    // 0x8080502C: nop

L_80805030:
    // 0x80805030: sub.s       $f6, $f28, $f16
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f6.fl = ctx->f28.fl - ctx->f16.fl;
    // 0x80805034: mul.s       $f6, $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = MUL_S(ctx->f6.fl, ctx->f6.fl);
    // 0x80805038: lwc1        $f20, 0x48($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X48);
    // 0x8080503C: lwc1        $f8, 0x2C($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X2C);
    // 0x80805040: sub.s       $f8, $f8, $f20
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f20.fl;
    // 0x80805044: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80805048: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x8080504C: lwc1        $f8, 0x30($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X30);
    // 0x80805050: sub.s       $f8, $f8, $f24
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f8.fl = ctx->f8.fl - ctx->f24.fl;
    // 0x80805054: mul.s       $f8, $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f8.fl);
    // 0x80805058: add.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x8080505C: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80805060: nop

    // 0x80805064: c.ule.s     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f8.fl <= ctx->f6.fl;
    // 0x80805068: nop

    // 0x8080506C: bc1t        L_80805078
    if (c1cs) {
        // 0x80805070: nop
    
            goto L_80805078;
    }
    // 0x80805070: nop

    // 0x80805074: sqrt.s      $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.fl); 
    ctx->f6.fl = sqrtf(ctx->f8.fl);
L_80805078:
    // 0x80805078: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080507C: div.s       $f6, $f6, $f26
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f6.fl = DIV_S(ctx->f6.fl, ctx->f26.fl);
    // 0x80805080: lwc1        $f10, 0x5E2C($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x80805084: c.ule.s     $f6, $f10
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f6.fl <= ctx->f10.fl;
    // 0x80805088: nop

    // 0x8080508C: bc1f        L_80805098
    if (!c1cs) {
        // 0x80805090: nop
    
            goto L_80805098;
    }
    // 0x80805090: nop

    // 0x80805094: mov.s       $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    ctx->f10.fl = ctx->f6.fl;
L_80805098:
    // 0x80805098: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080509C: lwc1        $f6, 0x6004($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X6004);
    // 0x808050A0: c.ult.s     $f10, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f10.fl < ctx->f6.fl;
    // 0x808050A4: nop

    // 0x808050A8: bc1f        L_808050FC
    if (!c1cs) {
        // 0x808050AC: sub.s       $f8, $f10, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
            goto L_808050FC;
    }
    // 0x808050AC: sub.s       $f8, $f10, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f10.fl - ctx->f6.fl;
    // 0x808050B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050B4: lwc1        $f12, 0x5E14($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5E14);
    // 0x808050B8: lwc1        $f14, 0x34($sp)
    ctx->f14.u32l = MEM_W(ctx->r29, 0X34);
    // 0x808050BC: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x808050C0: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    // 0x808050C4: nop

    // 0x808050C8: c.ole.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808050CC: nop

    // 0x808050D0: bc1t        L_808051B4
    if (c1cs) {
        // 0x808050D4: nop
    
            goto L_808051B4;
    }
    // 0x808050D4: nop

    // 0x808050D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808050DC: lwc1        $f14, 0x5DEC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5DEC);
    // 0x808050E0: c.ule.s     $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    c1cs = ctx->f12.fl <= ctx->f14.fl;
    // 0x808050E4: nop

    // 0x808050E8: bc1t        L_80805148
    if (c1cs) {
        // 0x808050EC: nop
    
            goto L_80805148;
    }
    // 0x808050EC: nop

    // 0x808050F0: lwc1        $f14, 0x5E2C($v0)
    ctx->f14.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x808050F4: j           L_808051B4
    // 0x808050F8: nop

        goto L_808051B4;
    // 0x808050F8: nop

L_808050FC:
    // 0x808050FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805100: lwc1        $f10, 0x5DAC($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5DAC);
    // 0x80805104: lwc1        $f12, 0x34($sp)
    ctx->f12.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80805108: mul.s       $f10, $f12, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f12.fl, ctx->f10.fl);
    // 0x8080510C: mtc1        $zero, $f12
    ctx->f12.u32l = 0;
    // 0x80805110: nop

    // 0x80805114: c.ole.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80805118: nop

    // 0x8080511C: bc1t        L_80805250
    if (c1cs) {
        // 0x80805120: nop
    
            goto L_80805250;
    }
    // 0x80805120: nop

    // 0x80805124: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805128: lwc1        $f12, 0x5DEC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5DEC);
    // 0x8080512C: c.ule.s     $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    c1cs = ctx->f10.fl <= ctx->f12.fl;
    // 0x80805130: nop

    // 0x80805134: bc1t        L_808051E4
    if (c1cs) {
        // 0x80805138: nop
    
            goto L_808051E4;
    }
    // 0x80805138: nop

    // 0x8080513C: lwc1        $f12, 0x5E2C($v0)
    ctx->f12.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x80805140: j           L_80805250
    // 0x80805144: nop

        goto L_80805250;
    // 0x80805144: nop

L_80805148:
    // 0x80805148: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080514C: lwc1        $f14, 0x5D8C($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D8C);
    // 0x80805150: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80805154: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805158: lwc1        $f14, 0x5DAC($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5DAC);
    // 0x8080515C: div.s       $f14, $f12, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = DIV_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80805160: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805164: lwc1        $f16, 0x5D64($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5D64);
    // 0x80805168: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x8080516C: lwc1        $f18, 0x5E2C($v0)
    ctx->f18.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x80805170: add.s       $f16, $f16, $f18
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f18.fl;
    // 0x80805174: mul.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = MUL_S(ctx->f14.fl, ctx->f16.fl);
    // 0x80805178: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x8080517C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805180: lwc1        $f16, 0x5D98($at)
    ctx->f16.u32l = MEM_W(ctx->r1, 0X5D98);
    // 0x80805184: mul.s       $f16, $f12, $f16
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f16.fl);
    // 0x80805188: mul.s       $f14, $f16, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f16.fl, ctx->f14.fl);
    // 0x8080518C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80805190: add.s       $f14, $f14, $f18
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f18.fl;
    // 0x80805194: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80805198: add.s       $f12, $f12, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f18.fl;
    // 0x8080519C: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808051A0: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808051A4: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808051A8: mul.s       $f12, $f12, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f12.fl);
    // 0x808051AC: div.s       $f12, $f18, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f18.fl, ctx->f12.fl);
    // 0x808051B0: sub.s       $f14, $f18, $f12
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f14.fl = ctx->f18.fl - ctx->f12.fl;
L_808051B4:
    // 0x808051B4: mul.s       $f8, $f8, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f14.fl);
    // 0x808051B8: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
    // 0x808051BC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051C0: lwc1        $f8, 0x5D88($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5D88);
    // 0x808051C4: div.s       $f8, $f8, $f26
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f26.fl); 
    ctx->f8.fl = DIV_S(ctx->f8.fl, ctx->f26.fl);
    // 0x808051C8: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x808051CC: c.ule.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl <= ctx->f8.fl;
    // 0x808051D0: nop

    // 0x808051D4: bc1t        L_80805258
    if (c1cs) {
        // 0x808051D8: nop
    
            goto L_80805258;
    }
    // 0x808051D8: nop

    // 0x808051DC: j           L_80805258
    // 0x808051E0: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
        goto L_80805258;
    // 0x808051E0: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_808051E4:
    // 0x808051E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051E8: lwc1        $f12, 0x5D8C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5D8C);
    // 0x808051EC: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808051F0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808051F4: lwc1        $f12, 0x5DAC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X5DAC);
    // 0x808051F8: div.s       $f12, $f10, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = DIV_S(ctx->f10.fl, ctx->f12.fl);
    // 0x808051FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805200: lwc1        $f14, 0x5D64($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D64);
    // 0x80805204: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80805208: lwc1        $f16, 0x5E2C($v0)
    ctx->f16.u32l = MEM_W(ctx->r2, 0X5E2C);
    // 0x8080520C: add.s       $f14, $f14, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f16.fl;
    // 0x80805210: mul.s       $f12, $f12, $f14
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f12.fl = MUL_S(ctx->f12.fl, ctx->f14.fl);
    // 0x80805214: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x80805218: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080521C: lwc1        $f14, 0x5D98($at)
    ctx->f14.u32l = MEM_W(ctx->r1, 0X5D98);
    // 0x80805220: mul.s       $f14, $f10, $f14
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f14.fl = MUL_S(ctx->f10.fl, ctx->f14.fl);
    // 0x80805224: mul.s       $f12, $f14, $f12
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f12.fl = MUL_S(ctx->f14.fl, ctx->f12.fl);
    // 0x80805228: add.s       $f12, $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f12.fl = ctx->f12.fl + ctx->f16.fl;
    // 0x8080522C: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x80805230: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
    // 0x80805234: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80805238: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x8080523C: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80805240: mul.s       $f10, $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f10.fl);
    // 0x80805244: div.s       $f10, $f16, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f16.fl, ctx->f10.fl);
    // 0x80805248: sub.s       $f12, $f16, $f10
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f12.fl = ctx->f16.fl - ctx->f10.fl;
    // 0x8080524C: lwc1        $f16, 0x40($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X40);
L_80805250:
    // 0x80805250: mul.s       $f8, $f8, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f12.fl);
    // 0x80805254: add.s       $f6, $f8, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f8.fl + ctx->f6.fl;
L_80805258:
    // 0x80805258: mul.s       $f8, $f26, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f26.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f26.fl, ctx->f6.fl);
    // 0x8080525C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805260: lwc1        $f10, 0x5D9C($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5D9C);
    // 0x80805264: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
    // 0x80805268: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080526C: lwc1        $f10, 0x5DF4($at)
    ctx->f10.u32l = MEM_W(ctx->r1, 0X5DF4);
    // 0x80805270: div.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f10.fl);
    // 0x80805274: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805278: lwc1        $f8, 0x5E2C($at)
    ctx->f8.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x8080527C: c.ule.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f10.fl <= ctx->f8.fl;
    // 0x80805280: nop

    // 0x80805284: bc1f        L_80805290
    if (!c1cs) {
        // 0x80805288: nop
    
            goto L_80805290;
    }
    // 0x80805288: nop

    // 0x8080528C: mov.s       $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.fl = ctx->f10.fl;
L_80805290:
    // 0x80805290: mul.s       $f4, $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f4.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
    // 0x80805294: mtc1        $zero, $f22
    ctx->f22.u32l = 0;
    // 0x80805298: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080529C: c.olt.s     $f10, $f22
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 22);
    c1cs = ctx->f10.fl < ctx->f22.fl;
    // 0x808052A0: nop

    // 0x808052A4: bc1t        L_808052B0
    if (c1cs) {
        // 0x808052A8: swc1        $f6, 0x6004($at)
        MEM_W(0X6004, ctx->r1) = ctx->f6.u32l;
            goto L_808052B0;
    }
    // 0x808052A8: swc1        $f6, 0x6004($at)
    MEM_W(0X6004, ctx->r1) = ctx->f6.u32l;
    // 0x808052AC: mov.s       $f22, $f8
    CHECK_FR(ctx, 22);
    CHECK_FR(ctx, 8);
    ctx->f22.fl = ctx->f8.fl;
L_808052B0:
    // 0x808052B0: add.s       $f24, $f4, $f24
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 24);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f24.fl); 
    ctx->f24.fl = ctx->f4.fl + ctx->f24.fl;
    // 0x808052B4: mul.s       $f2, $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f6.fl);
    // 0x808052B8: add.s       $f28, $f2, $f16
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f28.fl = ctx->f2.fl + ctx->f16.fl;
    // 0x808052BC: mul.s       $f0, $f0, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f6.fl);
    // 0x808052C0: add.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = ctx->f0.fl + ctx->f20.fl;
L_808052C4:
    // 0x808052C4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052C8: lwc1        $f0, 0x5DC0($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DC0);
    // 0x808052CC: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x808052D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808052D4: swc1        $f20, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->f20.u32l;
    // 0x808052D8: swc1        $f24, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->f24.u32l;
    // 0x808052DC: swc1        $f20, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->f20.u32l;
    // 0x808052E0: swc1        $f24, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->f24.u32l;
    // 0x808052E4: swc1        $f0, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->f0.u32l;
    // 0x808052E8: lwc1        $f0, 0x5E3C($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5E3C);
    // 0x808052EC: add.s       $f0, $f28, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f28.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f28.fl + ctx->f0.fl;
    // 0x808052F0: swc1        $f0, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->f0.u32l;
    // 0x808052F4: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x808052F8: sw          $zero, 0x58($sp)
    MEM_W(0X58, ctx->r29) = 0;
    // 0x808052FC: sw          $zero, 0x54($sp)
    MEM_W(0X54, ctx->r29) = 0;
    // 0x80805300: lui         $at, 0x4234
    ctx->r1 = S32(0X4234 << 16);
    // 0x80805304: sw          $at, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r1;
    // 0x80805308: lui         $at, 0x82
    ctx->r1 = S32(0X82 << 16);
    // 0x8080530C: ori         $a3, $at, 0x20
    ctx->r7 = ctx->r1 | 0X20;
    // 0x80805310: addiu       $a0, $sp, 0x6C
    ctx->r4 = ADD32(ctx->r29, 0X6C);
    // 0x80805314: addiu       $a1, $sp, 0x60
    ctx->r5 = ADD32(ctx->r29, 0X60);
    // 0x80805318: jal         0x80000000
    // 0x8080531C: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    func_800FAB50(rdram, ctx);
        goto after_9;
    // 0x8080531C: addiu       $a2, $sp, 0x54
    ctx->r6 = ADD32(ctx->r29, 0X54);
    after_9:
    // 0x80805320: beq         $v0, $zero, L_80805340
    if (ctx->r2 == 0) {
        // 0x80805324: nop
    
            goto L_80805340;
    }
    // 0x80805324: nop

    // 0x80805328: lwc1        $f0, 0x64($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X64);
    // 0x8080532C: c.ole.s     $f0, $f28
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 28);
    c1cs = ctx->f0.fl <= ctx->f28.fl;
    // 0x80805330: nop

    // 0x80805334: bc1t        L_80805340
    if (c1cs) {
        // 0x80805338: nop
    
            goto L_80805340;
    }
    // 0x80805338: nop

    // 0x8080533C: mov.s       $f28, $f0
    CHECK_FR(ctx, 28);
    CHECK_FR(ctx, 0);
    ctx->f28.fl = ctx->f0.fl;
L_80805340:
    // 0x80805340: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805344: lwc1        $f0, 0x6140($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X6140);
    // 0x80805348: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080534C: lwc1        $f4, 0x6154($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X6154);
    // 0x80805350: mtc1        $zero, $f2
    ctx->f2.u32l = 0;
    // 0x80805354: nop

    // 0x80805358: c.ole.s     $f4, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f4.fl <= ctx->f2.fl;
    // 0x8080535C: nop

    // 0x80805360: bc1t        L_808053A8
    if (c1cs) {
        // 0x80805364: sub.s       $f0, $f0, $f30
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
            goto L_808053A8;
    }
    // 0x80805364: sub.s       $f0, $f0, $f30
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 30);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f30.fl); 
    ctx->f0.fl = ctx->f0.fl - ctx->f30.fl;
    // 0x80805368: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080536C: lwc1        $f6, 0x5DE4($at)
    ctx->f6.u32l = MEM_W(ctx->r1, 0X5DE4);
    // 0x80805370: sub.s       $f8, $f6, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = ctx->f6.fl - ctx->f0.fl;
    // 0x80805374: c.olt.s     $f8, $f2
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f8.fl < ctx->f2.fl;
    // 0x80805378: nop

    // 0x8080537C: bc1t        L_80805388
    if (c1cs) {
        // 0x80805380: mov.s       $f6, $f2
        CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
            goto L_80805388;
    }
    // 0x80805380: mov.s       $f6, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    ctx->f6.fl = ctx->f2.fl;
    // 0x80805384: mov.s       $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    ctx->f6.fl = ctx->f8.fl;
L_80805388:
    // 0x80805388: c.ole.s     $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f4.fl <= ctx->f6.fl;
    // 0x8080538C: nop

    // 0x80805390: bc1t        L_808053A4
    if (c1cs) {
        // 0x80805394: nop
    
            goto L_808053A4;
    }
    // 0x80805394: nop

    // 0x80805398: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080539C: swc1        $f6, 0x6154($at)
    MEM_W(0X6154, ctx->r1) = ctx->f6.u32l;
    // 0x808053A0: mov.s       $f4, $f6
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    ctx->f4.fl = ctx->f6.fl;
L_808053A4:
    // 0x808053A4: add.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f4.fl;
L_808053A8:
    // 0x808053A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808053AC: lwc1        $f4, 0x5E18($at)
    ctx->f4.u32l = MEM_W(ctx->r1, 0X5E18);
    // 0x808053B0: div.s       $f6, $f0, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f6.fl = DIV_S(ctx->f0.fl, ctx->f4.fl);
    // 0x808053B4: trunc.w.s   $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.u32l = TRUNC_W_S(ctx->f6.fl);
    // 0x808053B8: mfc1        $v1, $f8
    ctx->r3 = (int32_t)ctx->f8.u32l;
    // 0x808053BC: nop

    // 0x808053C0: mtc1        $v1, $f8
    ctx->f8.u32l = ctx->r3;
    // 0x808053C4: nop

    // 0x808053C8: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
    // 0x808053CC: swc1        $f24, 0x8($s2)
    MEM_W(0X8, ctx->r18) = ctx->f24.u32l;
    // 0x808053D0: swc1        $f28, 0x4($s2)
    MEM_W(0X4, ctx->r18) = ctx->f28.u32l;
    // 0x808053D4: swc1        $f20, 0x0($s2)
    MEM_W(0X0, ctx->r18) = ctx->f20.u32l;
    // 0x808053D8: c.olt.s     $f6, $f8
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    c1cs = ctx->f6.fl < ctx->f8.fl;
    // 0x808053DC: nop

    // 0x808053E0: bc1f        L_808053F8
    if (!c1cs) {
        // 0x808053E4: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_808053F8;
    }
    // 0x808053E4: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808053E8: addiu       $at, $v1, -0x1
    ctx->r1 = ADD32(ctx->r3, -0X1);
    // 0x808053EC: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x808053F0: nop

    // 0x808053F4: cvt.s.w     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.fl = CVT_S_W(ctx->f8.u32l);
L_808053F8:
    // 0x808053F8: lwc1        $f6, 0x5DB0($v0)
    ctx->f6.u32l = MEM_W(ctx->r2, 0X5DB0);
    // 0x808053FC: mul.s       $f8, $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f8.fl, ctx->f6.fl);
    // 0x80805400: add.s       $f0, $f8, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f0.fl;
    // 0x80805404: c.olt.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x80805408: nop

    // 0x8080540C: bc1t        L_8080541C
    if (c1cs) {
        // 0x80805410: nop
    
            goto L_8080541C;
    }
    // 0x80805410: nop

    // 0x80805414: j           L_80805420
    // 0x80805418: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
        goto L_80805420;
    // 0x80805418: mov.s       $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    ctx->f2.fl = ctx->f0.fl;
L_8080541C:
    // 0x8080541C: add.s       $f2, $f0, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f4.fl;
L_80805420:
    // 0x80805420: c.olt.s     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f0.fl < ctx->f4.fl;
    // 0x80805424: nop

    // 0x80805428: bc1t        L_80805434
    if (c1cs) {
        // 0x8080542C: lui         $v0, 0x8080
        ctx->r2 = S32(0X8080 << 16);
            goto L_80805434;
    }
    // 0x8080542C: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80805430: add.s       $f2, $f0, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f2.fl = ctx->f0.fl + ctx->f6.fl;
L_80805434:
    // 0x80805434: swc1        $f2, 0x18($s2)
    MEM_W(0X18, ctx->r18) = ctx->f2.u32l;
    // 0x80805438: lwc1        $f0, 0x6138($v0)
    ctx->f0.u32l = MEM_W(ctx->r2, 0X6138);
    // 0x8080543C: swc1        $f0, 0x1C($s2)
    MEM_W(0X1C, ctx->r18) = ctx->f0.u32l;
L_80805440:
    // 0x80805440: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805444: swc1        $f22, 0x6010($at)
    MEM_W(0X6010, ctx->r1) = ctx->f22.u32l;
L_80805448:
    // 0x80805448: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x8080544C: addiu       $s1, $sp, 0x6C
    ctx->r17 = ADD32(ctx->r29, 0X6C);
    // 0x80805450: addiu       $s2, $sp, 0x60
    ctx->r18 = ADD32(ctx->r29, 0X60);
    // 0x80805454: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80805458: jal         0x80000000
    // 0x8080545C: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA8B4(rdram, ctx);
        goto after_10;
    // 0x8080545C: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_10:
    // 0x80805460: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80805464: jal         0x80000000
    // 0x80805468: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    func_800E1A58(rdram, ctx);
        goto after_11;
    // 0x80805468: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    after_11:
    // 0x8080546C: lw          $a0, 0x0($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X0);
    // 0x80805470: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80805474: jal         0x80000000
    // 0x80805478: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    func_800CA628(rdram, ctx);
        goto after_12;
    // 0x80805478: or          $a2, $s2, $zero
    ctx->r6 = ctx->r18 | 0;
    after_12:
    // 0x8080547C: lw          $a0, 0xC($s0)
    ctx->r4 = MEM_W(ctx->r16, 0XC);
    // 0x80805480: beq         $a0, $zero, L_80805490
    if (ctx->r4 == 0) {
        // 0x80805484: nop
    
            goto L_80805490;
    }
    // 0x80805484: nop

    // 0x80805488: jal         0x80000000
    // 0x8080548C: nop

    func_801151C4(rdram, ctx);
        goto after_13;
    // 0x8080548C: nop

    after_13:
L_80805490:
    // 0x80805490: lw          $s0, 0x78($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X78);
    // 0x80805494: lw          $s1, 0x7C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X7C);
    // 0x80805498: lw          $s2, 0x80($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X80);
    // 0x8080549C: lw          $s3, 0x84($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X84);
    // 0x808054A0: lw          $s4, 0x88($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X88);
    // 0x808054A4: lw          $s5, 0x8C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X8C);
    // 0x808054A8: lw          $s6, 0x90($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X90);
    // 0x808054AC: lw          $ra, 0x94($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X94);
    // 0x808054B0: ldc1        $f20, 0x98($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X98);
    // 0x808054B4: ldc1        $f22, 0xA0($sp)
    CHECK_FR(ctx, 22);
    ctx->f22.u64 = LD(ctx->r29, 0XA0);
    // 0x808054B8: ldc1        $f24, 0xA8($sp)
    CHECK_FR(ctx, 24);
    ctx->f24.u64 = LD(ctx->r29, 0XA8);
    // 0x808054BC: ldc1        $f26, 0xB0($sp)
    CHECK_FR(ctx, 26);
    ctx->f26.u64 = LD(ctx->r29, 0XB0);
    // 0x808054C0: ldc1        $f28, 0xB8($sp)
    CHECK_FR(ctx, 28);
    ctx->f28.u64 = LD(ctx->r29, 0XB8);
    // 0x808054C4: ldc1        $f30, 0xC0($sp)
    CHECK_FR(ctx, 30);
    ctx->f30.u64 = LD(ctx->r29, 0XC0);
    // 0x808054C8: jr          $ra
    // 0x808054CC: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
    return;
    // 0x808054CC: addiu       $sp, $sp, 0xC8
    ctx->r29 = ADD32(ctx->r29, 0XC8);
L_808054D0:
    // 0x808054D0: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x808054D4: j           L_808044D0
    // 0x808054D8: nop

        goto L_808044D0;
    // 0x808054D8: nop

L_808054DC:
    // 0x808054DC: lwc1        $f20, 0x24($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X24);
    // 0x808054E0: j           L_808044D0
    // 0x808054E4: nop

        goto L_808044D0;
    // 0x808054E4: nop

L_808054E8:
    // 0x808054E8: beq         $a2, $zero, L_80803714
    if (ctx->r6 == 0) {
        // 0x808054EC: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80803714;
    }
    // 0x808054EC: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x808054F0: addiu       $at, $zero, 0x101
    ctx->r1 = ADD32(0, 0X101);
    // 0x808054F4: beq         $a2, $at, L_80803714
    if (ctx->r6 == ctx->r1) {
        // 0x808054F8: addiu       $a0, $zero, 0x1
        ctx->r4 = ADD32(0, 0X1);
            goto L_80803714;
    }
    // 0x808054F8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
L_808054FC:
    // 0x808054FC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80805500: lbu         $at, 0x7760($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X7760);
    // 0x80805504: j           L_80803714
    // 0x80805508: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
        goto L_80803714;
    // 0x80805508: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
;}
RECOMP_FUNC void tooie_pod_mode(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801250: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801254: lw          $v0, 0x6058($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X6058);
    // 0x80801258: bne         $v0, $a0, L_80801268
    if (ctx->r2 != ctx->r4) {
        // 0x8080125C: nop
    
            goto L_80801268;
    }
    // 0x8080125C: nop

    // 0x80801260: sw          $zero, 0x6058($v1)
    MEM_W(0X6058, ctx->r3) = 0;
    // 0x80801264: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
L_80801268:
    // 0x80801268: addiu       $at, $v1, 0x6058
    ctx->r1 = ADD32(ctx->r3, 0X6058);
    // 0x8080126C: lw          $v1, 0x4($at)
    ctx->r3 = MEM_W(ctx->r1, 0X4);
    // 0x80801270: bne         $v1, $a0, L_80801288
    if (ctx->r3 != ctx->r4) {
        // 0x80801274: nop
    
            goto L_80801288;
    }
    // 0x80801274: nop

    // 0x80801278: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080127C: addiu       $at, $at, 0x6058
    ctx->r1 = ADD32(ctx->r1, 0X6058);
    // 0x80801280: sw          $zero, 0x4($at)
    MEM_W(0X4, ctx->r1) = 0;
    // 0x80801284: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
L_80801288:
    // 0x80801288: sltu        $a2, $zero, $v0
    ctx->r6 = 0 < ctx->r2 ? 1 : 0;
    // 0x8080128C: sltiu       $at, $v1, 0x1
    ctx->r1 = ctx->r3 < 0X1 ? 1 : 0;
    // 0x80801290: and         $a3, $at, $a2
    ctx->r7 = ctx->r1 & ctx->r6;
    // 0x80801294: bne         $a3, $zero, L_808012A4
    if (ctx->r7 != 0) {
        // 0x80801298: addiu       $v1, $zero, 0x1
        ctx->r3 = ADD32(0, 0X1);
            goto L_808012A4;
    }
    // 0x80801298: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
    // 0x8080129C: sltiu       $at, $v0, 0x1
    ctx->r1 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x808012A0: addiu       $v1, $at, -0x1
    ctx->r3 = ADD32(ctx->r1, -0X1);
L_808012A4:
    // 0x808012A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808012A8: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x808012AC: lw          $t0, 0x8($v0)
    ctx->r8 = MEM_W(ctx->r2, 0X8);
    // 0x808012B0: bne         $t0, $a0, L_808012C0
    if (ctx->r8 != ctx->r4) {
        // 0x808012B4: nop
    
            goto L_808012C0;
    }
    // 0x808012B4: nop

    // 0x808012B8: sw          $zero, 0x8($v0)
    MEM_W(0X8, ctx->r2) = 0;
    // 0x808012BC: addiu       $t0, $zero, 0x0
    ctx->r8 = ADD32(0, 0X0);
L_808012C0:
    // 0x808012C0: xor         $at, $a3, $a2
    ctx->r1 = ctx->r7 ^ ctx->r6;
    // 0x808012C4: bne         $at, $zero, L_808012D0
    if (ctx->r1 != 0) {
        // 0x808012C8: addiu       $v0, $zero, 0x2
        ctx->r2 = ADD32(0, 0X2);
            goto L_808012D0;
    }
    // 0x808012C8: addiu       $v0, $zero, 0x2
    ctx->r2 = ADD32(0, 0X2);
    // 0x808012CC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_808012D0:
    // 0x808012D0: sltiu       $at, $t0, 0x1
    ctx->r1 = ctx->r8 < 0X1 ? 1 : 0;
    // 0x808012D4: bne         $at, $zero, L_808012E0
    if (ctx->r1 != 0) {
        // 0x808012D8: nop
    
            goto L_808012E0;
    }
    // 0x808012D8: nop

    // 0x808012DC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_808012E0:
    // 0x808012E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808012E4: addiu       $v1, $at, 0x6058
    ctx->r3 = ADD32(ctx->r1, 0X6058);
    // 0x808012E8: lw          $a2, 0xC($v1)
    ctx->r6 = MEM_W(ctx->r3, 0XC);
    // 0x808012EC: bne         $a2, $a0, L_808012FC
    if (ctx->r6 != ctx->r4) {
        // 0x808012F0: nop
    
            goto L_808012FC;
    }
    // 0x808012F0: nop

    // 0x808012F4: sw          $zero, 0xC($v1)
    MEM_W(0XC, ctx->r3) = 0;
    // 0x808012F8: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
L_808012FC:
    // 0x808012FC: slti        $at, $v0, 0x0
    ctx->r1 = SIGNED(ctx->r2) < 0X0 ? 1 : 0;
    // 0x80801300: bne         $at, $zero, L_8080130C
    if (ctx->r1 != 0) {
        // 0x80801304: addiu       $v1, $zero, 0x3
        ctx->r3 = ADD32(0, 0X3);
            goto L_8080130C;
    }
    // 0x80801304: addiu       $v1, $zero, 0x3
    ctx->r3 = ADD32(0, 0X3);
    // 0x80801308: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_8080130C:
    // 0x8080130C: sltiu       $at, $a2, 0x1
    ctx->r1 = ctx->r6 < 0X1 ? 1 : 0;
    // 0x80801310: bne         $at, $zero, L_8080131C
    if (ctx->r1 != 0) {
        // 0x80801314: nop
    
            goto L_8080131C;
    }
    // 0x80801314: nop

    // 0x80801318: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_8080131C:
    // 0x8080131C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801320: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x80801324: lw          $a2, 0x10($v0)
    ctx->r6 = MEM_W(ctx->r2, 0X10);
    // 0x80801328: bne         $a2, $a0, L_80801338
    if (ctx->r6 != ctx->r4) {
        // 0x8080132C: nop
    
            goto L_80801338;
    }
    // 0x8080132C: nop

    // 0x80801330: sw          $zero, 0x10($v0)
    MEM_W(0X10, ctx->r2) = 0;
    // 0x80801334: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
L_80801338:
    // 0x80801338: slti        $at, $v1, 0x0
    ctx->r1 = SIGNED(ctx->r3) < 0X0 ? 1 : 0;
    // 0x8080133C: bne         $at, $zero, L_80801348
    if (ctx->r1 != 0) {
        // 0x80801340: addiu       $v0, $zero, 0x4
        ctx->r2 = ADD32(0, 0X4);
            goto L_80801348;
    }
    // 0x80801340: addiu       $v0, $zero, 0x4
    ctx->r2 = ADD32(0, 0X4);
    // 0x80801344: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_80801348:
    // 0x80801348: sltiu       $at, $a2, 0x1
    ctx->r1 = ctx->r6 < 0X1 ? 1 : 0;
    // 0x8080134C: bne         $at, $zero, L_80801358
    if (ctx->r1 != 0) {
        // 0x80801350: nop
    
            goto L_80801358;
    }
    // 0x80801350: nop

    // 0x80801354: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_80801358:
    // 0x80801358: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080135C: addiu       $v1, $at, 0x6058
    ctx->r3 = ADD32(ctx->r1, 0X6058);
    // 0x80801360: lw          $a2, 0x14($v1)
    ctx->r6 = MEM_W(ctx->r3, 0X14);
    // 0x80801364: bne         $a2, $a0, L_80801374
    if (ctx->r6 != ctx->r4) {
        // 0x80801368: nop
    
            goto L_80801374;
    }
    // 0x80801368: nop

    // 0x8080136C: sw          $zero, 0x14($v1)
    MEM_W(0X14, ctx->r3) = 0;
    // 0x80801370: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
L_80801374:
    // 0x80801374: slti        $at, $v0, 0x0
    ctx->r1 = SIGNED(ctx->r2) < 0X0 ? 1 : 0;
    // 0x80801378: bne         $at, $zero, L_80801384
    if (ctx->r1 != 0) {
        // 0x8080137C: addiu       $v1, $zero, 0x5
        ctx->r3 = ADD32(0, 0X5);
            goto L_80801384;
    }
    // 0x8080137C: addiu       $v1, $zero, 0x5
    ctx->r3 = ADD32(0, 0X5);
    // 0x80801380: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_80801384:
    // 0x80801384: sltiu       $at, $a2, 0x1
    ctx->r1 = ctx->r6 < 0X1 ? 1 : 0;
    // 0x80801388: bne         $at, $zero, L_80801394
    if (ctx->r1 != 0) {
        // 0x8080138C: nop
    
            goto L_80801394;
    }
    // 0x8080138C: nop

    // 0x80801390: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_80801394:
    // 0x80801394: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801398: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x8080139C: lw          $a2, 0x18($v0)
    ctx->r6 = MEM_W(ctx->r2, 0X18);
    // 0x808013A0: bne         $a2, $a0, L_808013B0
    if (ctx->r6 != ctx->r4) {
        // 0x808013A4: nop
    
            goto L_808013B0;
    }
    // 0x808013A4: nop

    // 0x808013A8: sw          $zero, 0x18($v0)
    MEM_W(0X18, ctx->r2) = 0;
    // 0x808013AC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
L_808013B0:
    // 0x808013B0: slti        $at, $v1, 0x0
    ctx->r1 = SIGNED(ctx->r3) < 0X0 ? 1 : 0;
    // 0x808013B4: bne         $at, $zero, L_808013C0
    if (ctx->r1 != 0) {
        // 0x808013B8: addiu       $v0, $zero, 0x6
        ctx->r2 = ADD32(0, 0X6);
            goto L_808013C0;
    }
    // 0x808013B8: addiu       $v0, $zero, 0x6
    ctx->r2 = ADD32(0, 0X6);
    // 0x808013BC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_808013C0:
    // 0x808013C0: sltiu       $at, $a2, 0x1
    ctx->r1 = ctx->r6 < 0X1 ? 1 : 0;
    // 0x808013C4: bne         $at, $zero, L_808013D0
    if (ctx->r1 != 0) {
        // 0x808013C8: nop
    
            goto L_808013D0;
    }
    // 0x808013C8: nop

    // 0x808013CC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_808013D0:
    // 0x808013D0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808013D4: addiu       $v1, $at, 0x6058
    ctx->r3 = ADD32(ctx->r1, 0X6058);
    // 0x808013D8: lw          $a2, 0x1C($v1)
    ctx->r6 = MEM_W(ctx->r3, 0X1C);
    // 0x808013DC: bne         $a2, $a0, L_808013EC
    if (ctx->r6 != ctx->r4) {
        // 0x808013E0: nop
    
            goto L_808013EC;
    }
    // 0x808013E0: nop

    // 0x808013E4: sw          $zero, 0x1C($v1)
    MEM_W(0X1C, ctx->r3) = 0;
    // 0x808013E8: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
L_808013EC:
    // 0x808013EC: slti        $at, $v0, 0x0
    ctx->r1 = SIGNED(ctx->r2) < 0X0 ? 1 : 0;
    // 0x808013F0: beq         $at, $zero, L_80801414
    if (ctx->r1 == 0) {
        // 0x808013F4: addiu       $v1, $zero, 0x7
        ctx->r3 = ADD32(0, 0X7);
            goto L_80801414;
    }
    // 0x808013F4: addiu       $v1, $zero, 0x7
    ctx->r3 = ADD32(0, 0X7);
    // 0x808013F8: sltiu       $at, $a2, 0x1
    ctx->r1 = ctx->r6 < 0X1 ? 1 : 0;
    // 0x808013FC: beq         $at, $zero, L_80801420
    if (ctx->r1 == 0) {
        // 0x80801400: nop
    
            goto L_80801420;
    }
    // 0x80801400: nop

L_80801404:
    // 0x80801404: bne         $a0, $zero, L_80801428
    if (ctx->r4 != 0) {
        // 0x80801408: nop
    
            goto L_80801428;
    }
    // 0x80801408: nop

L_8080140C:
    // 0x8080140C: jr          $ra
    // 0x80801410: nop

    return;
    // 0x80801410: nop

L_80801414:
    // 0x80801414: sltiu       $at, $a2, 0x1
    ctx->r1 = ctx->r6 < 0X1 ? 1 : 0;
    // 0x80801418: bne         $at, $zero, L_80801404
    if (ctx->r1 != 0) {
        // 0x8080141C: or          $v1, $v0, $zero
        ctx->r3 = ctx->r2 | 0;
            goto L_80801404;
    }
    // 0x8080141C: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_80801420:
    // 0x80801420: beq         $a0, $zero, L_8080140C
    if (ctx->r4 == 0) {
        // 0x80801424: or          $v1, $v0, $zero
        ctx->r3 = ctx->r2 | 0;
            goto L_8080140C;
    }
    // 0x80801424: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_80801428:
    // 0x80801428: andi        $at, $a1, 0xFF
    ctx->r1 = ctx->r5 & 0XFF;
    // 0x8080142C: addiu       $at, $at, -0x1
    ctx->r1 = ADD32(ctx->r1, -0X1);
    // 0x80801430: sltiu       $at, $at, 0x3
    ctx->r1 = ctx->r1 < 0X3 ? 1 : 0;
    // 0x80801434: beq         $at, $zero, L_8080140C
    if (ctx->r1 == 0) {
        // 0x80801438: nop
    
            goto L_8080140C;
    }
    // 0x80801438: nop

    // 0x8080143C: bltz        $v1, L_8080140C
    if (SIGNED(ctx->r3) < 0) {
        // 0x80801440: nop
    
            goto L_8080140C;
    }
    // 0x80801440: nop

    // 0x80801444: sll         $at, $v1, 2
    ctx->r1 = S32(ctx->r3 << 2);
    // 0x80801448: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x8080144C: addiu       $v0, $v0, 0x6058
    ctx->r2 = ADD32(ctx->r2, 0X6058);
    // 0x80801450: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80801454: jr          $ra
    // 0x80801458: sw          $a0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r4;
    return;
    // 0x80801458: sw          $a0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r4;
;}
RECOMP_FUNC void tooie_pod_applied(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080145C: beq         $a0, $zero, L_808016F4
    if (ctx->r4 == 0) {
        // 0x80801460: nop
    
            goto L_808016F4;
    }
    // 0x80801460: nop

    // 0x80801464: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80801468: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8080146C: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80801470: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80801474: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80801478: or          $s0, $a1, $zero
    ctx->r16 = ctx->r5 | 0;
    // 0x8080147C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801480: slt         $at, $a1, $at
    ctx->r1 = SIGNED(ctx->r5) < SIGNED(ctx->r1) ? 1 : 0;
    // 0x80801484: andi        $v0, $a1, 0x3
    ctx->r2 = ctx->r5 & 0X3;
    // 0x80801488: sltiu       $v0, $v0, 0x1
    ctx->r2 = ctx->r2 < 0X1 ? 1 : 0;
    // 0x8080148C: and         $s2, $at, $v0
    ctx->r18 = ctx->r1 & ctx->r2;
    // 0x80801490: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801494: lw          $at, 0x6058($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X6058);
    // 0x80801498: bne         $at, $a0, L_808014D4
    if (ctx->r1 != ctx->r4) {
        // 0x8080149C: or          $s1, $a0, $zero
        ctx->r17 = ctx->r4 | 0;
            goto L_808014D4;
    }
    // 0x8080149C: or          $s1, $a0, $zero
    ctx->r17 = ctx->r4 | 0;
    // 0x808014A0: beq         $s2, $zero, L_8080150C
    if (ctx->r18 == 0) {
        // 0x808014A4: sw          $zero, 0x6058($v0)
        MEM_W(0X6058, ctx->r2) = 0;
            goto L_8080150C;
    }
    // 0x808014A4: sw          $zero, 0x6058($v0)
    MEM_W(0X6058, ctx->r2) = 0;
    // 0x808014A8: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x808014AC: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x808014B0: jal         0x8F000034
    // 0x808014B4: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_0;
    // 0x808014B4: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_0:
    // 0x808014B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014BC: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x808014C0: lw          $at, 0x4($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X4);
    // 0x808014C4: bne         $at, $s1, L_80801524
    if (ctx->r1 != ctx->r17) {
        // 0x808014C8: nop
    
            goto L_80801524;
    }
    // 0x808014C8: nop

    // 0x808014CC: j           L_808014F4
    // 0x808014D0: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
        goto L_808014F4;
    // 0x808014D0: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
L_808014D4:
    // 0x808014D4: addiu       $at, $v0, 0x6058
    ctx->r1 = ADD32(ctx->r2, 0X6058);
    // 0x808014D8: lw          $at, 0x4($at)
    ctx->r1 = MEM_W(ctx->r1, 0X4);
    // 0x808014DC: bne         $at, $s1, L_80801524
    if (ctx->r1 != ctx->r17) {
        // 0x808014E0: nop
    
            goto L_80801524;
    }
    // 0x808014E0: nop

    // 0x808014E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808014E8: addiu       $at, $at, 0x6058
    ctx->r1 = ADD32(ctx->r1, 0X6058);
    // 0x808014EC: beq         $s2, $zero, L_80801524
    if (ctx->r18 == 0) {
        // 0x808014F0: sw          $zero, 0x4($at)
        MEM_W(0X4, ctx->r1) = 0;
            goto L_80801524;
    }
    // 0x808014F0: sw          $zero, 0x4($at)
    MEM_W(0X4, ctx->r1) = 0;
L_808014F4:
    // 0x808014F4: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x808014F8: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x808014FC: jal         0x8F000034
    // 0x80801500: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_1;
    // 0x80801500: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_1:
    // 0x80801504: j           L_80801524
    // 0x80801508: nop

        goto L_80801524;
    // 0x80801508: nop

L_8080150C:
    // 0x8080150C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801510: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x80801514: lw          $at, 0x4($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X4);
    // 0x80801518: bne         $at, $s1, L_80801524
    if (ctx->r1 != ctx->r17) {
        // 0x8080151C: nop
    
            goto L_80801524;
    }
    // 0x8080151C: nop

    // 0x80801520: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
L_80801524:
    // 0x80801524: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801528: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x8080152C: lw          $at, 0x8($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X8);
    // 0x80801530: bne         $at, $s1, L_8080156C
    if (ctx->r1 != ctx->r17) {
        // 0x80801534: nop
    
            goto L_8080156C;
    }
    // 0x80801534: nop

    // 0x80801538: beq         $s2, $zero, L_808015A0
    if (ctx->r18 == 0) {
        // 0x8080153C: sw          $zero, 0x8($v0)
        MEM_W(0X8, ctx->r2) = 0;
            goto L_808015A0;
    }
    // 0x8080153C: sw          $zero, 0x8($v0)
    MEM_W(0X8, ctx->r2) = 0;
    // 0x80801540: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x80801544: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80801548: jal         0x8F000034
    // 0x8080154C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_2;
    // 0x8080154C: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80801550: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801554: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x80801558: lw          $at, 0xC($v0)
    ctx->r1 = MEM_W(ctx->r2, 0XC);
    // 0x8080155C: bne         $at, $s1, L_808015B8
    if (ctx->r1 != ctx->r17) {
        // 0x80801560: nop
    
            goto L_808015B8;
    }
    // 0x80801560: nop

    // 0x80801564: j           L_80801588
    // 0x80801568: sw          $zero, 0xC($v0)
    MEM_W(0XC, ctx->r2) = 0;
        goto L_80801588;
    // 0x80801568: sw          $zero, 0xC($v0)
    MEM_W(0XC, ctx->r2) = 0;
L_8080156C:
    // 0x8080156C: lw          $at, 0xC($v0)
    ctx->r1 = MEM_W(ctx->r2, 0XC);
    // 0x80801570: bne         $at, $s1, L_808015B8
    if (ctx->r1 != ctx->r17) {
        // 0x80801574: nop
    
            goto L_808015B8;
    }
    // 0x80801574: nop

    // 0x80801578: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080157C: addiu       $at, $at, 0x6058
    ctx->r1 = ADD32(ctx->r1, 0X6058);
    // 0x80801580: beq         $s2, $zero, L_808015B8
    if (ctx->r18 == 0) {
        // 0x80801584: sw          $zero, 0xC($at)
        MEM_W(0XC, ctx->r1) = 0;
            goto L_808015B8;
    }
    // 0x80801584: sw          $zero, 0xC($at)
    MEM_W(0XC, ctx->r1) = 0;
L_80801588:
    // 0x80801588: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x8080158C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80801590: jal         0x8F000034
    // 0x80801594: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_3;
    // 0x80801594: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_3:
    // 0x80801598: j           L_808015B8
    // 0x8080159C: nop

        goto L_808015B8;
    // 0x8080159C: nop

L_808015A0:
    // 0x808015A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015A4: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x808015A8: lw          $at, 0xC($v0)
    ctx->r1 = MEM_W(ctx->r2, 0XC);
    // 0x808015AC: bne         $at, $s1, L_808015B8
    if (ctx->r1 != ctx->r17) {
        // 0x808015B0: nop
    
            goto L_808015B8;
    }
    // 0x808015B0: nop

    // 0x808015B4: sw          $zero, 0xC($v0)
    MEM_W(0XC, ctx->r2) = 0;
L_808015B8:
    // 0x808015B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015BC: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x808015C0: lw          $at, 0x10($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X10);
    // 0x808015C4: bne         $at, $s1, L_80801600
    if (ctx->r1 != ctx->r17) {
        // 0x808015C8: nop
    
            goto L_80801600;
    }
    // 0x808015C8: nop

    // 0x808015CC: beq         $s2, $zero, L_80801634
    if (ctx->r18 == 0) {
        // 0x808015D0: sw          $zero, 0x10($v0)
        MEM_W(0X10, ctx->r2) = 0;
            goto L_80801634;
    }
    // 0x808015D0: sw          $zero, 0x10($v0)
    MEM_W(0X10, ctx->r2) = 0;
    // 0x808015D4: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x808015D8: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x808015DC: jal         0x8F000034
    // 0x808015E0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_4;
    // 0x808015E0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_4:
    // 0x808015E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808015E8: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x808015EC: lw          $at, 0x14($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X14);
    // 0x808015F0: bne         $at, $s1, L_8080164C
    if (ctx->r1 != ctx->r17) {
        // 0x808015F4: nop
    
            goto L_8080164C;
    }
    // 0x808015F4: nop

    // 0x808015F8: j           L_8080161C
    // 0x808015FC: sw          $zero, 0x14($v0)
    MEM_W(0X14, ctx->r2) = 0;
        goto L_8080161C;
    // 0x808015FC: sw          $zero, 0x14($v0)
    MEM_W(0X14, ctx->r2) = 0;
L_80801600:
    // 0x80801600: lw          $at, 0x14($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X14);
    // 0x80801604: bne         $at, $s1, L_8080164C
    if (ctx->r1 != ctx->r17) {
        // 0x80801608: nop
    
            goto L_8080164C;
    }
    // 0x80801608: nop

    // 0x8080160C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801610: addiu       $at, $at, 0x6058
    ctx->r1 = ADD32(ctx->r1, 0X6058);
    // 0x80801614: beq         $s2, $zero, L_8080164C
    if (ctx->r18 == 0) {
        // 0x80801618: sw          $zero, 0x14($at)
        MEM_W(0X14, ctx->r1) = 0;
            goto L_8080164C;
    }
    // 0x80801618: sw          $zero, 0x14($at)
    MEM_W(0X14, ctx->r1) = 0;
L_8080161C:
    // 0x8080161C: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x80801620: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80801624: jal         0x8F000034
    // 0x80801628: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_5;
    // 0x80801628: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_5:
    // 0x8080162C: j           L_8080164C
    // 0x80801630: nop

        goto L_8080164C;
    // 0x80801630: nop

L_80801634:
    // 0x80801634: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801638: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x8080163C: lw          $at, 0x14($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X14);
    // 0x80801640: bne         $at, $s1, L_8080164C
    if (ctx->r1 != ctx->r17) {
        // 0x80801644: nop
    
            goto L_8080164C;
    }
    // 0x80801644: nop

    // 0x80801648: sw          $zero, 0x14($v0)
    MEM_W(0X14, ctx->r2) = 0;
L_8080164C:
    // 0x8080164C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801650: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x80801654: lw          $at, 0x18($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X18);
    // 0x80801658: bne         $at, $s1, L_80801694
    if (ctx->r1 != ctx->r17) {
        // 0x8080165C: nop
    
            goto L_80801694;
    }
    // 0x8080165C: nop

    // 0x80801660: beq         $s2, $zero, L_808016C8
    if (ctx->r18 == 0) {
        // 0x80801664: sw          $zero, 0x18($v0)
        MEM_W(0X18, ctx->r2) = 0;
            goto L_808016C8;
    }
    // 0x80801664: sw          $zero, 0x18($v0)
    MEM_W(0X18, ctx->r2) = 0;
    // 0x80801668: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x8080166C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x80801670: jal         0x8F000034
    // 0x80801674: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_6;
    // 0x80801674: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_6:
    // 0x80801678: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080167C: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x80801680: lw          $at, 0x1C($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X1C);
    // 0x80801684: bne         $at, $s1, L_808016E0
    if (ctx->r1 != ctx->r17) {
        // 0x80801688: nop
    
            goto L_808016E0;
    }
    // 0x80801688: nop

    // 0x8080168C: j           L_808016B0
    // 0x80801690: sw          $zero, 0x1C($v0)
    MEM_W(0X1C, ctx->r2) = 0;
        goto L_808016B0;
    // 0x80801690: sw          $zero, 0x1C($v0)
    MEM_W(0X1C, ctx->r2) = 0;
L_80801694:
    // 0x80801694: lw          $at, 0x1C($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X1C);
    // 0x80801698: bne         $at, $s1, L_808016E0
    if (ctx->r1 != ctx->r17) {
        // 0x8080169C: nop
    
            goto L_808016E0;
    }
    // 0x8080169C: nop

    // 0x808016A0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016A4: addiu       $at, $at, 0x6058
    ctx->r1 = ADD32(ctx->r1, 0X6058);
    // 0x808016A8: beq         $s2, $zero, L_808016E0
    if (ctx->r18 == 0) {
        // 0x808016AC: sw          $zero, 0x1C($at)
        MEM_W(0X1C, ctx->r1) = 0;
            goto L_808016E0;
    }
    // 0x808016AC: sw          $zero, 0x1C($at)
    MEM_W(0X1C, ctx->r1) = 0;
L_808016B0:
    // 0x808016B0: lw          $a1, 0x0($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X0);
    // 0x808016B4: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    // 0x808016B8: jal         0x8F000034
    // 0x808016BC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    tooie_camera_event(rdram, ctx);
        goto after_7;
    // 0x808016BC: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_7:
    // 0x808016C0: j           L_808016E0
    // 0x808016C4: nop

        goto L_808016E0;
    // 0x808016C4: nop

L_808016C8:
    // 0x808016C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808016CC: addiu       $v0, $at, 0x6058
    ctx->r2 = ADD32(ctx->r1, 0X6058);
    // 0x808016D0: lw          $at, 0x1C($v0)
    ctx->r1 = MEM_W(ctx->r2, 0X1C);
    // 0x808016D4: bne         $at, $s1, L_808016E0
    if (ctx->r1 != ctx->r17) {
        // 0x808016D8: nop
    
            goto L_808016E0;
    }
    // 0x808016D8: nop

    // 0x808016DC: sw          $zero, 0x1C($v0)
    MEM_W(0X1C, ctx->r2) = 0;
L_808016E0:
    // 0x808016E0: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808016E4: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x808016E8: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x808016EC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808016F0: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
L_808016F4:
    // 0x808016F4: jr          $ra
    // 0x808016F8: nop

    return;
    // 0x808016F8: nop

;}
RECOMP_FUNC void tooie_cheats_tick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801700: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x80801704: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x80801708: sw          $s7, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r23;
    // 0x8080170C: sw          $s6, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r22;
    // 0x80801710: sw          $s5, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r21;
    // 0x80801714: sw          $s4, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r20;
    // 0x80801718: sw          $s3, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r19;
    // 0x8080171C: sw          $s2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r18;
    // 0x80801720: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80801724: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80801728: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x8080172C: ori         $at, $at, 0xAF50
    ctx->r1 = ctx->r1 | 0XAF50;
    // 0x80801730: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x80801734: addiu       $v0, $zero, 0xD1
    ctx->r2 = ADD32(0, 0XD1);
    // 0x80801738: bne         $at, $v0, L_80801B64
    if (ctx->r1 != ctx->r2) {
        // 0x8080173C: nop
    
            goto L_80801B64;
    }
    // 0x8080173C: nop

    // 0x80801740: jal         0x8F000004
    // 0x80801744: addiu       $a0, $zero, 0xA
    ctx->r4 = ADD32(0, 0XA);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80801744: addiu       $a0, $zero, 0xA
    ctx->r4 = ADD32(0, 0XA);
    after_0:
    // 0x80801748: beq         $v0, $zero, L_80801884
    if (ctx->r2 == 0) {
        // 0x8080174C: nop
    
            goto L_80801884;
    }
    // 0x8080174C: nop

    // 0x80801750: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x80801754: ori         $a0, $v1, 0xAF52
    ctx->r4 = ctx->r3 | 0XAF52;
    // 0x80801758: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x8080175C: ori         $v0, $zero, 0xFFFE
    ctx->r2 = 0 | 0XFFFE;
    // 0x80801760: beq         $at, $v0, L_80801784
    if (ctx->r1 == ctx->r2) {
        // 0x80801764: nop
    
            goto L_80801784;
    }
    // 0x80801764: nop

    // 0x80801768: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x8080176C: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801770: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x80801774: sb          $a2, 0x610C($a1)
    MEM_B(0X610C, ctx->r5) = ctx->r6;
    // 0x80801778: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x8080177C: sh          $at, 0x60E8($a1)
    MEM_H(0X60E8, ctx->r5) = ctx->r1;
    // 0x80801780: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_80801784:
    // 0x80801784: ori         $at, $v1, 0xAF56
    ctx->r1 = ctx->r3 | 0XAF56;
    // 0x80801788: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x8080178C: beq         $at, $v0, L_808017B8
    if (ctx->r1 == ctx->r2) {
        // 0x80801790: nop
    
            goto L_808017B8;
    }
    // 0x80801790: nop

    // 0x80801794: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801798: ori         $at, $at, 0xAF56
    ctx->r1 = ctx->r1 | 0XAF56;
    // 0x8080179C: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x808017A0: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808017A4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x808017A8: sb          $a1, 0x6110($a0)
    MEM_B(0X6110, ctx->r4) = ctx->r5;
    // 0x808017AC: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x808017B0: sh          $v1, 0x60EC($a0)
    MEM_H(0X60EC, ctx->r4) = ctx->r3;
    // 0x808017B4: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_808017B8:
    // 0x808017B8: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x808017BC: ori         $a0, $v1, 0xAF5A
    ctx->r4 = ctx->r3 | 0XAF5A;
    // 0x808017C0: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x808017C4: beq         $at, $v0, L_808017E8
    if (ctx->r1 == ctx->r2) {
        // 0x808017C8: nop
    
            goto L_808017E8;
    }
    // 0x808017C8: nop

    // 0x808017CC: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x808017D0: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808017D4: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x808017D8: sb          $a2, 0x6114($a1)
    MEM_B(0X6114, ctx->r5) = ctx->r6;
    // 0x808017DC: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x808017E0: sh          $at, 0x60F0($a1)
    MEM_H(0X60F0, ctx->r5) = ctx->r1;
    // 0x808017E4: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_808017E8:
    // 0x808017E8: ori         $at, $v1, 0xAF5E
    ctx->r1 = ctx->r3 | 0XAF5E;
    // 0x808017EC: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x808017F0: beq         $at, $v0, L_8080181C
    if (ctx->r1 == ctx->r2) {
        // 0x808017F4: nop
    
            goto L_8080181C;
    }
    // 0x808017F4: nop

    // 0x808017F8: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808017FC: ori         $at, $at, 0xAF5E
    ctx->r1 = ctx->r1 | 0XAF5E;
    // 0x80801800: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x80801804: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801808: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x8080180C: sb          $a1, 0x6118($a0)
    MEM_B(0X6118, ctx->r4) = ctx->r5;
    // 0x80801810: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801814: sh          $v1, 0x60F4($a0)
    MEM_H(0X60F4, ctx->r4) = ctx->r3;
    // 0x80801818: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_8080181C:
    // 0x8080181C: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x80801820: ori         $a0, $v1, 0xAF62
    ctx->r4 = ctx->r3 | 0XAF62;
    // 0x80801824: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801828: beq         $at, $v0, L_8080184C
    if (ctx->r1 == ctx->r2) {
        // 0x8080182C: nop
    
            goto L_8080184C;
    }
    // 0x8080182C: nop

    // 0x80801830: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801834: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801838: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x8080183C: sb          $a2, 0x611C($a1)
    MEM_B(0X611C, ctx->r5) = ctx->r6;
    // 0x80801840: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801844: sh          $at, 0x60F8($a1)
    MEM_H(0X60F8, ctx->r5) = ctx->r1;
    // 0x80801848: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_8080184C:
    // 0x8080184C: ori         $at, $v1, 0xAF66
    ctx->r1 = ctx->r3 | 0XAF66;
    // 0x80801850: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x80801854: beq         $at, $v0, L_808019EC
    if (ctx->r1 == ctx->r2) {
        // 0x80801858: nop
    
            goto L_808019EC;
    }
    // 0x80801858: nop

    // 0x8080185C: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801860: ori         $at, $at, 0xAF66
    ctx->r1 = ctx->r1 | 0XAF66;
    // 0x80801864: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x80801868: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x8080186C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80801870: sb          $a1, 0x6120($a0)
    MEM_B(0X6120, ctx->r4) = ctx->r5;
    // 0x80801874: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801878: sh          $v1, 0x60FC($a0)
    MEM_H(0X60FC, ctx->r4) = ctx->r3;
    // 0x8080187C: j           L_808019EC
    // 0x80801880: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_808019EC;
    // 0x80801880: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_80801884:
    // 0x80801884: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801888: lbu         $at, 0x610C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X610C);
    // 0x8080188C: beq         $at, $zero, L_808018C0
    if (ctx->r1 == 0) {
        // 0x80801890: nop
    
            goto L_808018C0;
    }
    // 0x80801890: nop

    // 0x80801894: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801898: ori         $v0, $at, 0xAF52
    ctx->r2 = ctx->r1 | 0XAF52;
    // 0x8080189C: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808018A0: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808018A4: bne         $at, $v1, L_808018B8
    if (ctx->r1 != ctx->r3) {
        // 0x808018A8: nop
    
            goto L_808018B8;
    }
    // 0x808018A8: nop

    // 0x808018AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808018B0: lhu         $at, 0x60E8($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X60E8);
    // 0x808018B4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808018B8:
    // 0x808018B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808018BC: sb          $zero, 0x610C($at)
    MEM_B(0X610C, ctx->r1) = 0;
L_808018C0:
    // 0x808018C0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808018C4: lbu         $at, 0x6110($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6110);
    // 0x808018C8: beq         $at, $zero, L_808018FC
    if (ctx->r1 == 0) {
        // 0x808018CC: nop
    
            goto L_808018FC;
    }
    // 0x808018CC: nop

    // 0x808018D0: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808018D4: ori         $v0, $at, 0xAF56
    ctx->r2 = ctx->r1 | 0XAF56;
    // 0x808018D8: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808018DC: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808018E0: bne         $at, $v1, L_808018F4
    if (ctx->r1 != ctx->r3) {
        // 0x808018E4: nop
    
            goto L_808018F4;
    }
    // 0x808018E4: nop

    // 0x808018E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808018EC: lhu         $at, 0x60EC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X60EC);
    // 0x808018F0: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808018F4:
    // 0x808018F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808018F8: sb          $zero, 0x6110($at)
    MEM_B(0X6110, ctx->r1) = 0;
L_808018FC:
    // 0x808018FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801900: lbu         $at, 0x6114($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6114);
    // 0x80801904: beq         $at, $zero, L_80801938
    if (ctx->r1 == 0) {
        // 0x80801908: nop
    
            goto L_80801938;
    }
    // 0x80801908: nop

    // 0x8080190C: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801910: ori         $v0, $at, 0xAF5A
    ctx->r2 = ctx->r1 | 0XAF5A;
    // 0x80801914: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801918: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x8080191C: bne         $at, $v1, L_80801930
    if (ctx->r1 != ctx->r3) {
        // 0x80801920: nop
    
            goto L_80801930;
    }
    // 0x80801920: nop

    // 0x80801924: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801928: lhu         $at, 0x60F0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X60F0);
    // 0x8080192C: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801930:
    // 0x80801930: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801934: sb          $zero, 0x6114($at)
    MEM_B(0X6114, ctx->r1) = 0;
L_80801938:
    // 0x80801938: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080193C: lbu         $at, 0x6118($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6118);
    // 0x80801940: beq         $at, $zero, L_80801974
    if (ctx->r1 == 0) {
        // 0x80801944: nop
    
            goto L_80801974;
    }
    // 0x80801944: nop

    // 0x80801948: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x8080194C: ori         $v0, $at, 0xAF5E
    ctx->r2 = ctx->r1 | 0XAF5E;
    // 0x80801950: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801954: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801958: bne         $at, $v1, L_8080196C
    if (ctx->r1 != ctx->r3) {
        // 0x8080195C: nop
    
            goto L_8080196C;
    }
    // 0x8080195C: nop

    // 0x80801960: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801964: lhu         $at, 0x60F4($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X60F4);
    // 0x80801968: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_8080196C:
    // 0x8080196C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801970: sb          $zero, 0x6118($at)
    MEM_B(0X6118, ctx->r1) = 0;
L_80801974:
    // 0x80801974: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801978: lbu         $at, 0x611C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X611C);
    // 0x8080197C: beq         $at, $zero, L_808019B0
    if (ctx->r1 == 0) {
        // 0x80801980: nop
    
            goto L_808019B0;
    }
    // 0x80801980: nop

    // 0x80801984: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801988: ori         $v0, $at, 0xAF62
    ctx->r2 = ctx->r1 | 0XAF62;
    // 0x8080198C: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801990: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801994: bne         $at, $v1, L_808019A8
    if (ctx->r1 != ctx->r3) {
        // 0x80801998: nop
    
            goto L_808019A8;
    }
    // 0x80801998: nop

    // 0x8080199C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019A0: lhu         $at, 0x60F8($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X60F8);
    // 0x808019A4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808019A8:
    // 0x808019A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019AC: sb          $zero, 0x611C($at)
    MEM_B(0X611C, ctx->r1) = 0;
L_808019B0:
    // 0x808019B0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019B4: lbu         $at, 0x6120($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6120);
    // 0x808019B8: beq         $at, $zero, L_808019EC
    if (ctx->r1 == 0) {
        // 0x808019BC: nop
    
            goto L_808019EC;
    }
    // 0x808019BC: nop

    // 0x808019C0: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x808019C4: ori         $v0, $at, 0xAF66
    ctx->r2 = ctx->r1 | 0XAF66;
    // 0x808019C8: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x808019CC: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x808019D0: bne         $at, $v1, L_808019E4
    if (ctx->r1 != ctx->r3) {
        // 0x808019D4: nop
    
            goto L_808019E4;
    }
    // 0x808019D4: nop

    // 0x808019D8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019DC: lhu         $at, 0x60FC($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X60FC);
    // 0x808019E0: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_808019E4:
    // 0x808019E4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808019E8: sb          $zero, 0x6120($at)
    MEM_B(0X6120, ctx->r1) = 0;
L_808019EC:
    // 0x808019EC: jal         0x8F000004
    // 0x808019F0: addiu       $a0, $zero, 0xB
    ctx->r4 = ADD32(0, 0XB);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x808019F0: addiu       $a0, $zero, 0xB
    ctx->r4 = ADD32(0, 0XB);
    after_1:
    // 0x808019F4: beq         $v0, $zero, L_80801A68
    if (ctx->r2 == 0) {
        // 0x808019F8: nop
    
            goto L_80801A68;
    }
    // 0x808019F8: nop

    // 0x808019FC: lui         $v1, 0x8011
    ctx->r3 = S32(0X8011 << 16);
    // 0x80801A00: ori         $a0, $v1, 0xAF6A
    ctx->r4 = ctx->r3 | 0XAF6A;
    // 0x80801A04: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801A08: ori         $v0, $zero, 0xFFFE
    ctx->r2 = 0 | 0XFFFE;
    // 0x80801A0C: beq         $at, $v0, L_80801A30
    if (ctx->r1 == ctx->r2) {
        // 0x80801A10: nop
    
            goto L_80801A30;
    }
    // 0x80801A10: nop

    // 0x80801A14: lhu         $at, 0x0($a0)
    ctx->r1 = MEM_HU(ctx->r4, 0X0);
    // 0x80801A18: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801A1C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x80801A20: sb          $a2, 0x6124($a1)
    MEM_B(0X6124, ctx->r5) = ctx->r6;
    // 0x80801A24: lui         $a1, 0x8080
    ctx->r5 = S32(0X8080 << 16);
    // 0x80801A28: sh          $at, 0x6100($a1)
    MEM_H(0X6100, ctx->r5) = ctx->r1;
    // 0x80801A2C: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
L_80801A30:
    // 0x80801A30: ori         $at, $v1, 0xAF6E
    ctx->r1 = ctx->r3 | 0XAF6E;
    // 0x80801A34: lhu         $at, 0x0($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X0);
    // 0x80801A38: beq         $at, $v0, L_80801AE0
    if (ctx->r1 == ctx->r2) {
        // 0x80801A3C: nop
    
            goto L_80801AE0;
    }
    // 0x80801A3C: nop

    // 0x80801A40: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801A44: ori         $at, $at, 0xAF6E
    ctx->r1 = ctx->r1 | 0XAF6E;
    // 0x80801A48: lhu         $v1, 0x0($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X0);
    // 0x80801A4C: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801A50: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80801A54: sb          $a1, 0x6128($a0)
    MEM_B(0X6128, ctx->r4) = ctx->r5;
    // 0x80801A58: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801A5C: sh          $v1, 0x6104($a0)
    MEM_H(0X6104, ctx->r4) = ctx->r3;
    // 0x80801A60: j           L_80801AE0
    // 0x80801A64: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
        goto L_80801AE0;
    // 0x80801A64: sh          $v0, 0x0($at)
    MEM_H(0X0, ctx->r1) = ctx->r2;
L_80801A68:
    // 0x80801A68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A6C: lbu         $at, 0x6124($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6124);
    // 0x80801A70: beq         $at, $zero, L_80801AA4
    if (ctx->r1 == 0) {
        // 0x80801A74: nop
    
            goto L_80801AA4;
    }
    // 0x80801A74: nop

    // 0x80801A78: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801A7C: ori         $v0, $at, 0xAF6A
    ctx->r2 = ctx->r1 | 0XAF6A;
    // 0x80801A80: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801A84: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801A88: bne         $at, $v1, L_80801A9C
    if (ctx->r1 != ctx->r3) {
        // 0x80801A8C: nop
    
            goto L_80801A9C;
    }
    // 0x80801A8C: nop

    // 0x80801A90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801A94: lhu         $at, 0x6100($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X6100);
    // 0x80801A98: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801A9C:
    // 0x80801A9C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801AA0: sb          $zero, 0x6124($at)
    MEM_B(0X6124, ctx->r1) = 0;
L_80801AA4:
    // 0x80801AA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801AA8: lbu         $at, 0x6128($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6128);
    // 0x80801AAC: beq         $at, $zero, L_80801AE0
    if (ctx->r1 == 0) {
        // 0x80801AB0: nop
    
            goto L_80801AE0;
    }
    // 0x80801AB0: nop

    // 0x80801AB4: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801AB8: ori         $v0, $at, 0xAF6E
    ctx->r2 = ctx->r1 | 0XAF6E;
    // 0x80801ABC: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801AC0: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801AC4: bne         $at, $v1, L_80801AD8
    if (ctx->r1 != ctx->r3) {
        // 0x80801AC8: nop
    
            goto L_80801AD8;
    }
    // 0x80801AC8: nop

    // 0x80801ACC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801AD0: lhu         $at, 0x6104($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X6104);
    // 0x80801AD4: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801AD8:
    // 0x80801AD8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801ADC: sb          $zero, 0x6128($at)
    MEM_B(0X6128, ctx->r1) = 0;
L_80801AE0:
    // 0x80801AE0: jal         0x8F000004
    // 0x80801AE4: addiu       $a0, $zero, 0xC
    ctx->r4 = ADD32(0, 0XC);
    tooie_option(rdram, ctx);
        goto after_2;
    // 0x80801AE4: addiu       $a0, $zero, 0xC
    ctx->r4 = ADD32(0, 0XC);
    after_2:
    // 0x80801AE8: beq         $v0, $zero, L_80801B28
    if (ctx->r2 == 0) {
        // 0x80801AEC: nop
    
            goto L_80801B28;
    }
    // 0x80801AEC: nop

    // 0x80801AF0: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801AF4: ori         $v0, $at, 0xAF72
    ctx->r2 = ctx->r1 | 0XAF72;
    // 0x80801AF8: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801AFC: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801B00: beq         $at, $v1, L_80801B64
    if (ctx->r1 == ctx->r3) {
        // 0x80801B04: nop
    
            goto L_80801B64;
    }
    // 0x80801B04: nop

    // 0x80801B08: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801B0C: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801B10: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80801B14: sb          $a1, 0x612C($a0)
    MEM_B(0X612C, ctx->r4) = ctx->r5;
    // 0x80801B18: lui         $a0, 0x8080
    ctx->r4 = S32(0X8080 << 16);
    // 0x80801B1C: sh          $at, 0x6108($a0)
    MEM_H(0X6108, ctx->r4) = ctx->r1;
    // 0x80801B20: j           L_80801B64
    // 0x80801B24: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
        goto L_80801B64;
    // 0x80801B24: sh          $v1, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r3;
L_80801B28:
    // 0x80801B28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801B2C: lbu         $at, 0x612C($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X612C);
    // 0x80801B30: beq         $at, $zero, L_80801B64
    if (ctx->r1 == 0) {
        // 0x80801B34: nop
    
            goto L_80801B64;
    }
    // 0x80801B34: nop

    // 0x80801B38: lui         $at, 0x8011
    ctx->r1 = S32(0X8011 << 16);
    // 0x80801B3C: ori         $v0, $at, 0xAF72
    ctx->r2 = ctx->r1 | 0XAF72;
    // 0x80801B40: lhu         $at, 0x0($v0)
    ctx->r1 = MEM_HU(ctx->r2, 0X0);
    // 0x80801B44: ori         $v1, $zero, 0xFFFE
    ctx->r3 = 0 | 0XFFFE;
    // 0x80801B48: bne         $at, $v1, L_80801B5C
    if (ctx->r1 != ctx->r3) {
        // 0x80801B4C: nop
    
            goto L_80801B5C;
    }
    // 0x80801B4C: nop

    // 0x80801B50: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801B54: lhu         $at, 0x6108($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X6108);
    // 0x80801B58: sh          $at, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r1;
L_80801B5C:
    // 0x80801B5C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801B60: sb          $zero, 0x612C($at)
    MEM_B(0X612C, ctx->r1) = 0;
L_80801B64:
    // 0x80801B64: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801B68: lhu         $v1, 0x2DC2($at)
    ctx->r3 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80801B6C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801B70: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801B74: lb          $v0, 0x0($at)
    ctx->r2 = MEM_B(ctx->r1, 0X0);
    // 0x80801B78: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x80801B7C: beq         $v1, $at, L_80801D48
    if (ctx->r3 == ctx->r1) {
        // 0x80801B80: nop
    
            goto L_80801D48;
    }
    // 0x80801B80: nop

    // 0x80801B84: beq         $v1, $zero, L_80801D48
    if (ctx->r3 == 0) {
        // 0x80801B88: nop
    
            goto L_80801D48;
    }
    // 0x80801B88: nop

    // 0x80801B8C: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x80801B90: beq         $v1, $at, L_80801D48
    if (ctx->r3 == ctx->r1) {
        // 0x80801B94: nop
    
            goto L_80801D48;
    }
    // 0x80801B94: nop

    // 0x80801B98: bltz        $v0, L_80801D48
    if (SIGNED(ctx->r2) < 0) {
        // 0x80801B9C: nop
    
            goto L_80801D48;
    }
    // 0x80801B9C: nop

    // 0x80801BA0: slti        $at, $v0, 0x8
    ctx->r1 = SIGNED(ctx->r2) < 0X8 ? 1 : 0;
    // 0x80801BA4: beq         $at, $zero, L_80801D48
    if (ctx->r1 == 0) {
        // 0x80801BA8: nop
    
            goto L_80801D48;
    }
    // 0x80801BA8: nop

    // 0x80801BAC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801BB0: ori         $at, $at, 0xB3F2
    ctx->r1 = ctx->r1 | 0XB3F2;
    // 0x80801BB4: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801BB8: addiu       $v0, $zero, 0x2
    ctx->r2 = ADD32(0, 0X2);
    // 0x80801BBC: beq         $at, $v0, L_80801D48
    if (ctx->r1 == ctx->r2) {
        // 0x80801BC0: nop
    
            goto L_80801D48;
    }
    // 0x80801BC0: nop

    // 0x80801BC4: jal         0x8F000004
    // 0x80801BC8: addiu       $a0, $zero, 0xD
    ctx->r4 = ADD32(0, 0XD);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801BC8: addiu       $a0, $zero, 0xD
    ctx->r4 = ADD32(0, 0XD);
    after_3:
    // 0x80801BCC: beq         $v0, $zero, L_80801BF4
    if (ctx->r2 == 0) {
        // 0x80801BD0: nop
    
            goto L_80801BF4;
    }
    // 0x80801BD0: nop

    // 0x80801BD4: jal         0x80000000
    // 0x80801BD8: addiu       $a0, $zero, 0x53
    ctx->r4 = ADD32(0, 0X53);
    func_800D1A04(rdram, ctx);
        goto after_4;
    // 0x80801BD8: addiu       $a0, $zero, 0x53
    ctx->r4 = ADD32(0, 0X53);
    after_4:
    // 0x80801BDC: bgtz        $v0, L_80801BF4
    if (SIGNED(ctx->r2) > 0) {
        // 0x80801BE0: nop
    
            goto L_80801BF4;
    }
    // 0x80801BE0: nop

    // 0x80801BE4: addiu       $a0, $zero, 0x53
    ctx->r4 = ADD32(0, 0X53);
    // 0x80801BE8: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80801BEC: jal         0x80000000
    // 0x80801BF0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_800D1864(rdram, ctx);
        goto after_5;
    // 0x80801BF0: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_5:
L_80801BF4:
    // 0x80801BF4: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801BF8: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801BFC: lb          $at, 0x0($at)
    ctx->r1 = MEM_B(ctx->r1, 0X0);
    // 0x80801C00: sll         $s1, $at, 1
    ctx->r17 = S32(ctx->r1 << 1);
    // 0x80801C04: addu        $v0, $s1, $at
    ctx->r2 = ADD32(ctx->r17, ctx->r1);
    // 0x80801C08: sll         $at, $at, 3
    ctx->r1 = S32(ctx->r1 << 3);
    // 0x80801C0C: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80801C10: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x80801C14: addiu       $v0, $v0, 0x6080
    ctx->r2 = ADD32(ctx->r2, 0X6080);
    // 0x80801C18: addu        $s2, $v0, $at
    ctx->r18 = ADD32(ctx->r2, ctx->r1);
    // 0x80801C1C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801C20: addiu       $s3, $at, 0x5E44
    ctx->r19 = ADD32(ctx->r1, 0X5E44);
    // 0x80801C24: addiu       $s4, $zero, 0x0
    ctx->r20 = ADD32(0, 0X0);
    // 0x80801C28: j           L_80801C40
    // 0x80801C2C: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
        goto L_80801C40;
    // 0x80801C2C: addiu       $s5, $zero, 0xB
    ctx->r21 = ADD32(0, 0XB);
L_80801C30:
    // 0x80801C30: sb          $s7, 0x0($s6)
    MEM_B(0X0, ctx->r22) = ctx->r23;
L_80801C34:
    // 0x80801C34: addiu       $s4, $s4, 0x1
    ctx->r20 = ADD32(ctx->r20, 0X1);
    // 0x80801C38: beq         $s4, $s5, L_80801CA4
    if (ctx->r20 == ctx->r21) {
        // 0x80801C3C: addiu       $s3, $s3, 0x2
        ctx->r19 = ADD32(ctx->r19, 0X2);
            goto L_80801CA4;
    }
    // 0x80801C3C: addiu       $s3, $s3, 0x2
    ctx->r19 = ADD32(ctx->r19, 0X2);
L_80801C40:
    // 0x80801C40: addu        $s6, $s2, $s4
    ctx->r22 = ADD32(ctx->r18, ctx->r20);
    // 0x80801C44: lh          $s0, 0x0($s3)
    ctx->r16 = MEM_H(ctx->r19, 0X0);
    // 0x80801C48: jal         0x8F000004
    // 0x80801C4C: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    tooie_option(rdram, ctx);
        goto after_6;
    // 0x80801C4C: addiu       $a0, $s4, 0x12
    ctx->r4 = ADD32(ctx->r20, 0X12);
    after_6:
    // 0x80801C50: beq         $v0, $zero, L_80801C80
    if (ctx->r2 == 0) {
        // 0x80801C54: nop
    
            goto L_80801C80;
    }
    // 0x80801C54: nop

    // 0x80801C58: jal         0x80801D74
    // 0x80801C5C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    flag_get_raw_00000D74(rdram, ctx);
        goto after_7;
    // 0x80801C5C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80801C60: bne         $v0, $zero, L_80801C34
    if (ctx->r2 != 0) {
        // 0x80801C64: nop
    
            goto L_80801C34;
    }
    // 0x80801C64: nop

    // 0x80801C68: addiu       $s7, $zero, 0x1
    ctx->r23 = ADD32(0, 0X1);
    // 0x80801C6C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801C70: jal         0x80000000
    // 0x80801C74: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_800DA3B8(rdram, ctx);
        goto after_8;
    // 0x80801C74: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_8:
    // 0x80801C78: j           L_80801C30
    // 0x80801C7C: nop

        goto L_80801C30;
    // 0x80801C7C: nop

L_80801C80:
    // 0x80801C80: lbu         $at, 0x0($s6)
    ctx->r1 = MEM_BU(ctx->r22, 0X0);
    // 0x80801C84: beq         $at, $zero, L_80801C34
    if (ctx->r1 == 0) {
        // 0x80801C88: nop
    
            goto L_80801C34;
    }
    // 0x80801C88: nop

    // 0x80801C8C: addiu       $s7, $zero, 0x0
    ctx->r23 = ADD32(0, 0X0);
    // 0x80801C90: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80801C94: jal         0x80000000
    // 0x80801C98: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    func_800DA3B8(rdram, ctx);
        goto after_9;
    // 0x80801C98: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    after_9:
    // 0x80801C9C: j           L_80801C30
    // 0x80801CA0: nop

        goto L_80801C30;
    // 0x80801CA0: nop

L_80801CA4:
    // 0x80801CA4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801CA8: addiu       $at, $at, 0x60D8
    ctx->r1 = ADD32(ctx->r1, 0X60D8);
    // 0x80801CAC: addu        $s2, $at, $s1
    ctx->r18 = ADD32(ctx->r1, ctx->r17);
    // 0x80801CB0: jal         0x8F000004
    // 0x80801CB4: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_10;
    // 0x80801CB4: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_10:
    // 0x80801CB8: beq         $v0, $zero, L_80801CD8
    if (ctx->r2 == 0) {
        // 0x80801CBC: nop
    
            goto L_80801CD8;
    }
    // 0x80801CBC: nop

    // 0x80801CC0: jal         0x80801D74
    // 0x80801CC4: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    flag_get_raw_00000D74(rdram, ctx);
        goto after_11;
    // 0x80801CC4: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    after_11:
    // 0x80801CC8: bne         $v0, $zero, L_80801CF4
    if (ctx->r2 != 0) {
        // 0x80801CCC: nop
    
            goto L_80801CF4;
    }
    // 0x80801CCC: nop

    // 0x80801CD0: j           L_80801CE4
    // 0x80801CD4: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801CE4;
    // 0x80801CD4: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_80801CD8:
    // 0x80801CD8: lbu         $at, 0x0($s2)
    ctx->r1 = MEM_BU(ctx->r18, 0X0);
    // 0x80801CDC: beq         $at, $zero, L_80801CF4
    if (ctx->r1 == 0) {
        // 0x80801CE0: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801CF4;
    }
    // 0x80801CE0: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801CE4:
    // 0x80801CE4: addiu       $a0, $zero, 0x3E3
    ctx->r4 = ADD32(0, 0X3E3);
    // 0x80801CE8: jal         0x80000000
    // 0x80801CEC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_12;
    // 0x80801CEC: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_12:
    // 0x80801CF0: sb          $s0, 0x0($s2)
    MEM_B(0X0, ctx->r18) = ctx->r16;
L_80801CF4:
    // 0x80801CF4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801CF8: addiu       $at, $at, 0x60D8
    ctx->r1 = ADD32(ctx->r1, 0X60D8);
    // 0x80801CFC: addu        $at, $at, $s1
    ctx->r1 = ADD32(ctx->r1, ctx->r17);
    // 0x80801D00: addiu       $s1, $at, 0x1
    ctx->r17 = ADD32(ctx->r1, 0X1);
    // 0x80801D04: jal         0x8F000004
    // 0x80801D08: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    tooie_option(rdram, ctx);
        goto after_13;
    // 0x80801D08: addiu       $a0, $zero, 0xF
    ctx->r4 = ADD32(0, 0XF);
    after_13:
    // 0x80801D0C: beq         $v0, $zero, L_80801D2C
    if (ctx->r2 == 0) {
        // 0x80801D10: nop
    
            goto L_80801D2C;
    }
    // 0x80801D10: nop

    // 0x80801D14: jal         0x80801D74
    // 0x80801D18: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    flag_get_raw_00000D74(rdram, ctx);
        goto after_14;
    // 0x80801D18: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    after_14:
    // 0x80801D1C: bne         $v0, $zero, L_80801D48
    if (ctx->r2 != 0) {
        // 0x80801D20: nop
    
            goto L_80801D48;
    }
    // 0x80801D20: nop

    // 0x80801D24: j           L_80801D38
    // 0x80801D28: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
        goto L_80801D38;
    // 0x80801D28: addiu       $s0, $zero, 0x1
    ctx->r16 = ADD32(0, 0X1);
L_80801D2C:
    // 0x80801D2C: lbu         $at, 0x0($s1)
    ctx->r1 = MEM_BU(ctx->r17, 0X0);
    // 0x80801D30: beq         $at, $zero, L_80801D48
    if (ctx->r1 == 0) {
        // 0x80801D34: addiu       $s0, $zero, 0x0
        ctx->r16 = ADD32(0, 0X0);
            goto L_80801D48;
    }
    // 0x80801D34: addiu       $s0, $zero, 0x0
    ctx->r16 = ADD32(0, 0X0);
L_80801D38:
    // 0x80801D38: addiu       $a0, $zero, 0x3E5
    ctx->r4 = ADD32(0, 0X3E5);
    // 0x80801D3C: jal         0x80000000
    // 0x80801D40: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    func_800DA3B8(rdram, ctx);
        goto after_15;
    // 0x80801D40: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_15:
    // 0x80801D44: sb          $s0, 0x0($s1)
    MEM_B(0X0, ctx->r17) = ctx->r16;
L_80801D48:
    // 0x80801D48: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80801D4C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80801D50: lw          $s2, 0x1C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X1C);
    // 0x80801D54: lw          $s3, 0x20($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X20);
    // 0x80801D58: lw          $s4, 0x24($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X24);
    // 0x80801D5C: lw          $s5, 0x28($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X28);
    // 0x80801D60: lw          $s6, 0x2C($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X2C);
    // 0x80801D64: lw          $s7, 0x30($sp)
    ctx->r23 = MEM_W(ctx->r29, 0X30);
    // 0x80801D68: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x80801D6C: jr          $ra
    // 0x80801D70: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    return;
    // 0x80801D70: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_800DA298(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80803468: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8080346C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80803470: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80803474: addiu       $at, $a0, -0xED
    ctx->r1 = ADD32(ctx->r4, -0XED);
    // 0x80803478: sltiu       $at, $at, 0x3C
    ctx->r1 = ctx->r1 < 0X3C ? 1 : 0;
    // 0x8080347C: beq         $at, $zero, L_808034A0
    if (ctx->r1 == 0) {
        // 0x80803480: nop
    
            goto L_808034A0;
    }
    // 0x80803480: nop

    // 0x80803484: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80803488: jal         0x8F000004
    // 0x8080348C: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x8080348C: addiu       $a0, $zero, 0xE
    ctx->r4 = ADD32(0, 0XE);
    after_0:
    // 0x80803490: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80803494: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x80803498: bne         $at, $zero, L_808034A8
    if (ctx->r1 != 0) {
        // 0x8080349C: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_808034A8;
    }
    // 0x8080349C: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_808034A0:
    // 0x808034A0: jal         0x80801D74
    // 0x808034A4: nop

    flag_get_raw_00000D74(rdram, ctx);
        goto after_1;
    // 0x808034A4: nop

    after_1:
L_808034A8:
    // 0x808034A8: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808034AC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x808034B0: jr          $ra
    // 0x808034B4: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x808034B4: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_80092258(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080550C: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80805510: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80805514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805518: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8080551C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80805520: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805524: lw          $v0, 0x50($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X50);
    // 0x80805528: lbu         $at, 0x88($v0)
    ctx->r1 = MEM_BU(ctx->r2, 0X88);
    // 0x8080552C: sltiu       $at, $at, 0x1
    ctx->r1 = ctx->r1 < 0X1 ? 1 : 0;
    // 0x80805530: bne         $at, $zero, L_8080553C
    if (ctx->r1 != 0) {
        // 0x80805534: addiu       $v1, $zero, 0x14
        ctx->r3 = ADD32(0, 0X14);
            goto L_8080553C;
    }
    // 0x80805534: addiu       $v1, $zero, 0x14
    ctx->r3 = ADD32(0, 0X14);
    // 0x80805538: addiu       $v1, $zero, 0x8C
    ctx->r3 = ADD32(0, 0X8C);
L_8080553C:
    // 0x8080553C: addu        $at, $v0, $v1
    ctx->r1 = ADD32(ctx->r2, ctx->r3);
    // 0x80805540: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80805544: mtc1        $at, $f20
    ctx->f20.u32l = ctx->r1;
    // 0x80805548: nop

    // 0x8080554C: cvt.s.w     $f20, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 20);
    ctx->f20.fl = CVT_S_W(ctx->f20.u32l);
    // 0x80805550: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805554: jal         0x80000000
    // 0x80805558: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    func_8009AD78(rdram, ctx);
        goto after_0;
    // 0x80805558: addiu       $a1, $zero, 0xC
    ctx->r5 = ADD32(0, 0XC);
    after_0:
    // 0x8080555C: beq         $v0, $zero, L_808055A8
    if (ctx->r2 == 0) {
        // 0x80805560: nop
    
            goto L_808055A8;
    }
    // 0x80805560: nop

    // 0x80805564: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805568: jal         0x80000000
    // 0x8080556C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80093DF4(rdram, ctx);
        goto after_1;
    // 0x8080556C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_1:
    // 0x80805570: beq         $v0, $zero, L_80805598
    if (ctx->r2 == 0) {
        // 0x80805574: nop
    
            goto L_80805598;
    }
    // 0x80805574: nop

    // 0x80805578: jal         0x80000000
    // 0x8080557C: nop

    func_800A89F8(rdram, ctx);
        goto after_2;
    // 0x8080557C: nop

    after_2:
    // 0x80805580: or          $s1, $v0, $zero
    ctx->r17 = ctx->r2 | 0;
    // 0x80805584: jal         0x80000000
    // 0x80805588: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800A4C68(rdram, ctx);
        goto after_3;
    // 0x80805588: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x8080558C: xor         $at, $v0, $s1
    ctx->r1 = ctx->r2 ^ ctx->r17;
    // 0x80805590: j           L_8080559C
    // 0x80805594: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_8080559C;
    // 0x80805594: sltiu       $a1, $at, 0x1
    ctx->r5 = ctx->r1 < 0X1 ? 1 : 0;
L_80805598:
    // 0x80805598: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
L_8080559C:
    // 0x8080559C: jal         0x80000000
    // 0x808055A0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    _bainvisible_entrypoint_2(rdram, ctx);
        goto after_4;
    // 0x808055A0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x808055A4: mul.s       $f20, $f0, $f20
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f20.fl = MUL_S(ctx->f0.fl, ctx->f20.fl);
L_808055A8:
    // 0x808055A8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808055AC: lwc1        $f0, 0x5DC4($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DC4);
    // 0x808055B0: c.olt.s     $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl < ctx->f0.fl;
    // 0x808055B4: nop

    // 0x808055B8: bc1t        L_808055D8
    if (c1cs) {
        // 0x808055BC: nop
    
            goto L_808055D8;
    }
    // 0x808055BC: nop

    // 0x808055C0: sub.s       $f0, $f20, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x808055C4: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x808055C8: mfc1        $at, $f0
    ctx->r1 = (int32_t)ctx->f0.u32l;
    // 0x808055CC: lui         $v0, 0x8000
    ctx->r2 = S32(0X8000 << 16);
    // 0x808055D0: j           L_808055E0
    // 0x808055D4: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
        goto L_808055E0;
    // 0x808055D4: xor         $v0, $at, $v0
    ctx->r2 = ctx->r1 ^ ctx->r2;
L_808055D8:
    // 0x808055D8: trunc.w.s   $f0, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 20);
    ctx->f0.u32l = TRUNC_W_S(ctx->f20.fl);
    // 0x808055DC: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_808055E0:
    // 0x808055E0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808055E4: lwc1        $f0, 0x6010($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X6010);
    // 0x808055E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808055EC: lwc1        $f2, 0x5E2C($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5E2C);
    // 0x808055F0: c.ult.s     $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    c1cs = ctx->f0.fl < ctx->f2.fl;
    // 0x808055F4: nop

    // 0x808055F8: bc1f        L_8080562C
    if (!c1cs) {
        // 0x808055FC: andi        $v0, $v0, 0xFF
        ctx->r2 = ctx->r2 & 0XFF;
            goto L_8080562C;
    }
    // 0x808055FC: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80805600: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805604: lw          $at, 0x600C($at)
    ctx->r1 = MEM_W(ctx->r1, 0X600C);
    // 0x80805608: lw          $v1, 0x184($s0)
    ctx->r3 = MEM_W(ctx->r16, 0X184);
    // 0x8080560C: bne         $v1, $at, L_8080562C
    if (ctx->r3 != ctx->r1) {
        // 0x80805610: nop
    
            goto L_8080562C;
    }
    // 0x80805610: nop

    // 0x80805614: mtc1        $v0, $f2
    ctx->f2.u32l = ctx->r2;
    // 0x80805618: nop

    // 0x8080561C: cvt.s.w     $f2, $f2
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    ctx->f2.fl = CVT_S_W(ctx->f2.u32l);
    // 0x80805620: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x80805624: trunc.w.s   $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    ctx->f0.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x80805628: mfc1        $v0, $f0
    ctx->r2 = (int32_t)ctx->f0.u32l;
L_8080562C:
    // 0x8080562C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805630: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805634: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805638: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x8080563C: jr          $ra
    // 0x80805640: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x80805640: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_80015178(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805644: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80805648: sw          $a0, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r4;
    // 0x8080564C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805650: jr          $ra
    // 0x80805654: sw          $a0, 0x6020($at)
    MEM_W(0X6020, ctx->r1) = ctx->r4;
    return;
    // 0x80805654: sw          $a0, 0x6020($at)
    MEM_W(0X6020, ctx->r1) = ctx->r4;
;}
RECOMP_FUNC void tooie_game_tick(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80801EC0: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80801EC4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80801EC8: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80801ECC: jal         0x808011B8
    // 0x80801ED0: nop

    tooie_analog_camera_frame(rdram, ctx);
        goto after_0;
    // 0x80801ED0: nop

    after_0:
    // 0x80801ED4: jal         0x80801000
    // 0x80801ED8: nop

    tooie_aim_controls_frame(rdram, ctx);
        goto after_1;
    // 0x80801ED8: nop

    after_1:
    // 0x80801EDC: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x80801EE0: lhu         $v0, -0x64C0($at)
    ctx->r2 = MEM_HU(ctx->r1, -0X64C0);
    // 0x80801EE4: andi        $at, $v0, 0x1000
    ctx->r1 = ctx->r2 & 0X1000;
    // 0x80801EE8: beq         $at, $zero, L_80801F18
    if (ctx->r1 == 0) {
        // 0x80801EEC: nop
    
            goto L_80801F18;
    }
    // 0x80801EEC: nop

    // 0x80801EF0: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801EF4: lbu         $at, 0x6160($v1)
    ctx->r1 = MEM_BU(ctx->r3, 0X6160);
    // 0x80801EF8: andi        $at, $at, 0x10
    ctx->r1 = ctx->r1 & 0X10;
    // 0x80801EFC: bne         $at, $zero, L_80801F18
    if (ctx->r1 != 0) {
        // 0x80801F00: nop
    
            goto L_80801F18;
    }
    // 0x80801F00: nop

    // 0x80801F04: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F08: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    // 0x80801F0C: sw          $a0, 0x6164($at)
    MEM_W(0X6164, ctx->r1) = ctx->r4;
    // 0x80801F10: j           L_80801F84
    // 0x80801F14: sh          $v0, 0x6160($v1)
    MEM_H(0X6160, ctx->r3) = ctx->r2;
        goto L_80801F84;
    // 0x80801F14: sh          $v0, 0x6160($v1)
    MEM_H(0X6160, ctx->r3) = ctx->r2;
L_80801F18:
    // 0x80801F18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F1C: sh          $v0, 0x6160($at)
    MEM_H(0X6160, ctx->r1) = ctx->r2;
    // 0x80801F20: lui         $v1, 0x8080
    ctx->r3 = S32(0X8080 << 16);
    // 0x80801F24: lw          $v0, 0x6164($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X6164);
    // 0x80801F28: beq         $v0, $zero, L_80801F84
    if (ctx->r2 == 0) {
        // 0x80801F2C: nop
    
            goto L_80801F84;
    }
    // 0x80801F2C: nop

    // 0x80801F30: addiu       $at, $v0, 0x1
    ctx->r1 = ADD32(ctx->r2, 0X1);
    // 0x80801F34: sw          $at, 0x6164($v1)
    MEM_W(0X6164, ctx->r3) = ctx->r1;
    // 0x80801F38: slti        $at, $v0, 0x2
    ctx->r1 = SIGNED(ctx->r2) < 0X2 ? 1 : 0;
    // 0x80801F3C: bne         $at, $zero, L_80801F84
    if (ctx->r1 != 0) {
        // 0x80801F40: nop
    
            goto L_80801F84;
    }
    // 0x80801F40: nop

    // 0x80801F44: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80801F48: sw          $zero, 0x6164($at)
    MEM_W(0X6164, ctx->r1) = 0;
    // 0x80801F4C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80801F50: lhu         $at, 0x2DC2($at)
    ctx->r1 = MEM_HU(ctx->r1, 0X2DC2);
    // 0x80801F54: addiu       $v0, $zero, 0x18B
    ctx->r2 = ADD32(0, 0X18B);
    // 0x80801F58: bne         $at, $v0, L_80801F84
    if (ctx->r1 != ctx->r2) {
        // 0x80801F5C: nop
    
            goto L_80801F84;
    }
    // 0x80801F5C: nop

    // 0x80801F60: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801F64: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80801F68: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80801F6C: bne         $at, $zero, L_80801F84
    if (ctx->r1 != 0) {
        // 0x80801F70: nop
    
            goto L_80801F84;
    }
    // 0x80801F70: nop

    // 0x80801F74: addiu       $a0, $zero, 0x158
    ctx->r4 = ADD32(0, 0X158);
    // 0x80801F78: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80801F7C: jal         0x80000000
    // 0x80801F80: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_2;
    // 0x80801F80: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_2:
L_80801F84:
    // 0x80801F84: jal         0x8F000004
    // 0x80801F88: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80801F88: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_3:
    // 0x80801F8C: blez        $v0, L_80802070
    if (SIGNED(ctx->r2) <= 0) {
        // 0x80801F90: nop
    
            goto L_80802070;
    }
    // 0x80801F90: nop

    // 0x80801F94: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80801F98: jal         0x8F000008
    // 0x80801F9C: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    tooie_option_clear(rdram, ctx);
        goto after_4;
    // 0x80801F9C: addiu       $a0, $zero, 0x8
    ctx->r4 = ADD32(0, 0X8);
    after_4:
    // 0x80801FA0: sltiu       $at, $s0, 0x12
    ctx->r1 = ctx->r16 < 0X12 ? 1 : 0;
    // 0x80801FA4: beq         $at, $zero, L_80802070
    if (ctx->r1 == 0) {
        // 0x80801FA8: nop
    
            goto L_80802070;
    }
    // 0x80801FA8: nop

    // 0x80801FAC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80801FB0: ori         $v0, $at, 0x762C
    ctx->r2 = ctx->r1 | 0X762C;
    // 0x80801FB4: lbu         $v0, 0x0($v0)
    ctx->r2 = MEM_BU(ctx->r2, 0X0);
    // 0x80801FB8: lui         $v1, 0x8013
    ctx->r3 = S32(0X8013 << 16);
    // 0x80801FBC: lhu         $a0, 0x2DC2($v1)
    ctx->r4 = MEM_HU(ctx->r3, 0X2DC2);
    // 0x80801FC0: ori         $at, $at, 0xB3F1
    ctx->r1 = ctx->r1 | 0XB3F1;
    // 0x80801FC4: lb          $v1, 0x0($at)
    ctx->r3 = MEM_B(ctx->r1, 0X0);
    // 0x80801FC8: addiu       $at, $zero, 0x158
    ctx->r1 = ADD32(0, 0X158);
    // 0x80801FCC: beq         $a0, $at, L_80802070
    if (ctx->r4 == ctx->r1) {
        // 0x80801FD0: nop
    
            goto L_80802070;
    }
    // 0x80801FD0: nop

    // 0x80801FD4: beq         $a0, $zero, L_80802070
    if (ctx->r4 == 0) {
        // 0x80801FD8: nop
    
            goto L_80802070;
    }
    // 0x80801FD8: nop

    // 0x80801FDC: addiu       $at, $zero, 0x18B
    ctx->r1 = ADD32(0, 0X18B);
    // 0x80801FE0: beq         $a0, $at, L_80802070
    if (ctx->r4 == ctx->r1) {
        // 0x80801FE4: nop
    
            goto L_80802070;
    }
    // 0x80801FE4: nop

    // 0x80801FE8: bltz        $v1, L_80802070
    if (SIGNED(ctx->r3) < 0) {
        // 0x80801FEC: nop
    
            goto L_80802070;
    }
    // 0x80801FEC: nop

    // 0x80801FF0: slti        $at, $v1, 0x8
    ctx->r1 = SIGNED(ctx->r3) < 0X8 ? 1 : 0;
    // 0x80801FF4: beq         $at, $zero, L_80802070
    if (ctx->r1 == 0) {
        // 0x80801FF8: nop
    
            goto L_80802070;
    }
    // 0x80801FF8: nop

    // 0x80801FFC: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802000: ori         $at, $at, 0xB3F2
    ctx->r1 = ctx->r1 | 0XB3F2;
    // 0x80802004: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80802008: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x8080200C: beq         $at, $v1, L_80802070
    if (ctx->r1 == ctx->r3) {
        // 0x80802010: nop
    
            goto L_80802070;
    }
    // 0x80802010: nop

    // 0x80802014: andi        $v0, $v0, 0xFF
    ctx->r2 = ctx->r2 & 0XFF;
    // 0x80802018: sltiu       $at, $v0, 0xF
    ctx->r1 = ctx->r2 < 0XF ? 1 : 0;
    // 0x8080201C: bne         $at, $zero, L_80802070
    if (ctx->r1 != 0) {
        // 0x80802020: nop
    
            goto L_80802070;
    }
    // 0x80802020: nop

    // 0x80802024: sltiu       $at, $v0, 0x1C
    ctx->r1 = ctx->r2 < 0X1C ? 1 : 0;
    // 0x80802028: beq         $at, $zero, L_80802070
    if (ctx->r1 == 0) {
        // 0x8080202C: nop
    
            goto L_80802070;
    }
    // 0x8080202C: nop

    // 0x80802030: addiu       $at, $zero, 0x11
    ctx->r1 = ADD32(0, 0X11);
    // 0x80802034: beq         $v0, $at, L_80802070
    if (ctx->r2 == ctx->r1) {
        // 0x80802038: nop
    
            goto L_80802070;
    }
    // 0x80802038: nop

    // 0x8080203C: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x80802040: ori         $at, $at, 0x7642
    ctx->r1 = ctx->r1 | 0X7642;
    // 0x80802044: lbu         $at, 0x0($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X0);
    // 0x80802048: bne         $at, $zero, L_80802070
    if (ctx->r1 != 0) {
        // 0x8080204C: nop
    
            goto L_80802070;
    }
    // 0x8080204C: nop

    // 0x80802050: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802054: addiu       $at, $at, 0x5FC4
    ctx->r1 = ADD32(ctx->r1, 0X5FC4);
    // 0x80802058: sll         $v0, $s0, 1
    ctx->r2 = S32(ctx->r16 << 1);
    // 0x8080205C: addu        $at, $v0, $at
    ctx->r1 = ADD32(ctx->r2, ctx->r1);
    // 0x80802060: lhu         $a0, -0x2($at)
    ctx->r4 = MEM_HU(ctx->r1, -0X2);
    // 0x80802064: addiu       $a1, $zero, 0x0
    ctx->r5 = ADD32(0, 0X0);
    // 0x80802068: jal         0x80000000
    // 0x8080206C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    func_800A7990(rdram, ctx);
        goto after_5;
    // 0x8080206C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_5:
L_80802070:
    // 0x80802070: jal         0x80801700
    // 0x80802074: nop

    tooie_cheats_tick(rdram, ctx);
        goto after_6;
    // 0x80802074: nop

    after_6:
    // 0x80802078: lui         $at, 0x8012
    ctx->r1 = S32(0X8012 << 16);
    // 0x8080207C: lbu         $v0, 0x7760($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X7760);
    // 0x80802080: beq         $v0, $zero, L_808020B8
    if (ctx->r2 == 0) {
        // 0x80802084: nop
    
            goto L_808020B8;
    }
    // 0x80802084: nop

    // 0x80802088: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x8080208C: lw          $v1, -0x389C($at)
    ctx->r3 = MEM_W(ctx->r1, -0X389C);
    // 0x80802090: slti        $at, $v1, 0xF
    ctx->r1 = SIGNED(ctx->r3) < 0XF ? 1 : 0;
    // 0x80802094: bne         $at, $zero, L_808020A0
    if (ctx->r1 != 0) {
        // 0x80802098: nop
    
            goto L_808020A0;
    }
    // 0x80802098: nop

    // 0x8080209C: addiu       $v1, $zero, 0xF
    ctx->r3 = ADD32(0, 0XF);
L_808020A0:
    // 0x808020A0: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x808020A4: slt         $at, $at, $v1
    ctx->r1 = SIGNED(ctx->r1) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x808020A8: bne         $at, $zero, L_808020D0
    if (ctx->r1 != 0) {
        // 0x808020AC: nop
    
            goto L_808020D0;
    }
    // 0x808020AC: nop

    // 0x808020B0: j           L_808020D0
    // 0x808020B4: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
        goto L_808020D0;
    // 0x808020B4: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_808020B8:
    // 0x808020B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020BC: lbu         $at, 0x6168($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6168);
    // 0x808020C0: beq         $at, $zero, L_808020E4
    if (ctx->r1 == 0) {
        // 0x808020C4: nop
    
            goto L_808020E4;
    }
    // 0x808020C4: nop

    // 0x808020C8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808020CC: lw          $v1, 0x6020($at)
    ctx->r3 = MEM_W(ctx->r1, 0X6020);
L_808020D0:
    // 0x808020D0: lui         $at, 0x8008
    ctx->r1 = S32(0X8008 << 16);
    // 0x808020D4: sw          $v1, -0x6EC4($at)
    MEM_W(-0X6EC4, ctx->r1) = ctx->r3;
    // 0x808020D8: sltu        $at, $zero, $v0
    ctx->r1 = 0 < ctx->r2 ? 1 : 0;
    // 0x808020DC: lui         $v0, 0x8080
    ctx->r2 = S32(0X8080 << 16);
    // 0x808020E0: sb          $at, 0x6168($v0)
    MEM_B(0X6168, ctx->r2) = ctx->r1;
L_808020E4:
    // 0x808020E4: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808020E8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x808020EC: jr          $ra
    // 0x808020F0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x808020F0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8009E5C8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805658: beq         $a1, $zero, L_808057FC
    if (ctx->r5 == 0) {
        // 0x8080565C: nop
    
            goto L_808057FC;
    }
    // 0x8080565C: nop

    // 0x80805660: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805664: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805668: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x8080566C: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80805670: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805674: lw          $at, 0x120($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X120);
    // 0x80805678: sw          $a1, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r5;
    // 0x8080567C: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80805680: jal         0x80000000
    // 0x80805684: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_0;
    // 0x80805684: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x80805688: beq         $v0, $zero, L_808056AC
    if (ctx->r2 == 0) {
        // 0x8080568C: nop
    
            goto L_808056AC;
    }
    // 0x8080568C: nop

    // 0x80805690: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80805694: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x80805698: jal         0x80000000
    // 0x8080569C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAAC(rdram, ctx);
        goto after_1;
    // 0x8080569C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x808056A0: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x808056A4: jalr        $t9
    // 0x808056A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_2;
    // 0x808056A8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
L_808056AC:
    // 0x808056AC: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x808056B0: lw          $v0, 0x4($at)
    ctx->r2 = MEM_W(ctx->r1, 0X4);
    // 0x808056B4: sw          $v0, 0x0($at)
    MEM_W(0X0, ctx->r1) = ctx->r2;
    // 0x808056B8: lw          $v0, 0x8($at)
    ctx->r2 = MEM_W(ctx->r1, 0X8);
    // 0x808056BC: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
    // 0x808056C0: sw          $zero, 0x8($at)
    MEM_W(0X8, ctx->r1) = 0;
    // 0x808056C4: jal         0x8F000004
    // 0x808056C8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x808056C8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x808056CC: bne         $v0, $zero, L_80805708
    if (ctx->r2 != 0) {
        // 0x808056D0: nop
    
            goto L_80805708;
    }
    // 0x808056D0: nop

    // 0x808056D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808056D8: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x808056DC: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x808056E0: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
    // 0x808056E4: beq         $at, $zero, L_80805708
    if (ctx->r1 == 0) {
        // 0x808056E8: addiu       $a0, $zero, 0x0
        ctx->r4 = ADD32(0, 0X0);
            goto L_80805708;
    }
    // 0x808056E8: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
L_808056EC:
    // 0x808056EC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808056F0: sw          $s1, 0x6174($at)
    MEM_W(0X6174, ctx->r1) = ctx->r17;
    // 0x808056F4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808056F8: sw          $v1, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r3;
    // 0x808056FC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805700: j           L_808057B4
    // 0x80805704: sb          $a0, 0x6178($at)
    MEM_B(0X6178, ctx->r1) = ctx->r4;
        goto L_808057B4;
    // 0x80805704: sb          $a0, 0x6178($at)
    MEM_B(0X6178, ctx->r1) = ctx->r4;
L_80805708:
    // 0x80805708: beq         $v0, $zero, L_808057B4
    if (ctx->r2 == 0) {
        // 0x8080570C: nop
    
            goto L_808057B4;
    }
    // 0x8080570C: nop

    // 0x80805710: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x80805714: lw          $s2, 0x0($at)
    ctx->r18 = MEM_W(ctx->r1, 0X0);
    // 0x80805718: lw          $s1, 0x4($at)
    ctx->r17 = MEM_W(ctx->r1, 0X4);
    // 0x8080571C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805720: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80805724: jal         0x80000000
    // 0x80805728: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_4;
    // 0x80805728: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_4:
    // 0x8080572C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805730: lw          $a0, 0x6170($at)
    ctx->r4 = MEM_W(ctx->r1, 0X6170);
    // 0x80805734: bne         $a0, $s0, L_80805764
    if (ctx->r4 != ctx->r16) {
        // 0x80805738: nop
    
            goto L_80805764;
    }
    // 0x80805738: nop

    // 0x8080573C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805740: lw          $at, 0x6174($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6174);
    // 0x80805744: bne         $at, $s2, L_8080576C
    if (ctx->r1 != ctx->r18) {
        // 0x80805748: nop
    
            goto L_8080576C;
    }
    // 0x80805748: nop

    // 0x8080574C: beq         $v0, $zero, L_8080576C
    if (ctx->r2 == 0) {
        // 0x80805750: nop
    
            goto L_8080576C;
    }
    // 0x80805750: nop

    // 0x80805754: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805758: sw          $s1, 0x6174($at)
    MEM_W(0X6174, ctx->r1) = ctx->r17;
    // 0x8080575C: j           L_8080578C
    // 0x80805760: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_8080578C;
    // 0x80805760: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_80805764:
    // 0x80805764: j           L_8080578C
    // 0x80805768: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
        goto L_8080578C;
    // 0x80805768: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_8080576C:
    // 0x8080576C: beq         $a0, $zero, L_8080578C
    if (ctx->r4 == 0) {
        // 0x80805770: addiu       $v1, $zero, 0x0
        ctx->r3 = ADD32(0, 0X0);
            goto L_8080578C;
    }
    // 0x80805770: addiu       $v1, $zero, 0x0
    ctx->r3 = ADD32(0, 0X0);
    // 0x80805774: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805778: sb          $zero, 0x6178($at)
    MEM_B(0X6178, ctx->r1) = 0;
    // 0x8080577C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805780: sw          $zero, 0x6174($at)
    MEM_W(0X6174, ctx->r1) = 0;
    // 0x80805784: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805788: sw          $zero, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = 0;
L_8080578C:
    // 0x8080578C: bne         $v1, $zero, L_808057B4
    if (ctx->r3 != 0) {
        // 0x80805790: nop
    
            goto L_808057B4;
    }
    // 0x80805790: nop

    // 0x80805794: beq         $v0, $zero, L_808057B4
    if (ctx->r2 == 0) {
        // 0x80805798: nop
    
            goto L_808057B4;
    }
    // 0x80805798: nop

    // 0x8080579C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808057A0: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x808057A4: jal         0x80000000
    // 0x808057A8: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    func_8009CA70(rdram, ctx);
        goto after_5;
    // 0x808057A8: addiu       $a2, $zero, 0x40
    ctx->r6 = ADD32(0, 0X40);
    after_5:
    // 0x808057AC: beq         $v0, $zero, L_80805804
    if (ctx->r2 == 0) {
        // 0x808057B0: nop
    
            goto L_80805804;
    }
    // 0x808057B0: nop

L_808057B4:
    // 0x808057B4: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x808057B8: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x808057BC: jal         0x80000000
    // 0x808057C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_6;
    // 0x808057C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x808057C4: beq         $v0, $zero, L_808057E8
    if (ctx->r2 == 0) {
        // 0x808057C8: nop
    
            goto L_808057E8;
    }
    // 0x808057C8: nop

    // 0x808057CC: lw          $at, 0x120($s0)
    ctx->r1 = MEM_W(ctx->r16, 0X120);
    // 0x808057D0: lw          $a1, 0x4($at)
    ctx->r5 = MEM_W(ctx->r1, 0X4);
    // 0x808057D4: jal         0x80000000
    // 0x808057D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_8009CAF8(rdram, ctx);
        goto after_7;
    // 0x808057D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x808057DC: or          $t9, $v0, $zero
    ctx->r25 = ctx->r2 | 0;
    // 0x808057E0: jalr        $t9
    // 0x808057E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
        goto after_8;
    // 0x808057E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
L_808057E8:
    // 0x808057E8: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808057EC: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x808057F0: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x808057F4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808057F8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
L_808057FC:
    // 0x808057FC: jr          $ra
    // 0x80805800: nop

    return;
    // 0x80805800: nop

L_80805804:
    // 0x80805804: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x80805808: j           L_808056EC
    // 0x8080580C: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
        goto L_808056EC;
    // 0x8080580C: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
;}
RECOMP_FUNC void func_8009819C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805810: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80805814: sdc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X20, ctx->r29);
    // 0x80805818: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8080581C: sw          $s2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r18;
    // 0x80805820: sw          $s1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r17;
    // 0x80805824: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x80805828: lw          $at, 0xA4($a0)
    ctx->r1 = MEM_W(ctx->r4, 0XA4);
    // 0x8080582C: lwc1        $f20, 0x8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, 0X8);
    // 0x80805830: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x80805834: nop

    // 0x80805838: c.eq.s      $f20, $f0
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f20.fl == ctx->f0.fl;
    // 0x8080583C: nop

    // 0x80805840: bc1t        L_80805864
    if (c1cs) {
        // 0x80805844: or          $s0, $a0, $zero
        ctx->r16 = ctx->r4 | 0;
            goto L_80805864;
    }
    // 0x80805844: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805848: jal         0x80000000
    // 0x8080584C: nop

    func_800D8FF8(rdram, ctx);
        goto after_0;
    // 0x8080584C: nop

    after_0:
    // 0x80805850: sub.s       $f12, $f20, $f0
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 20);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f20.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f12.fl = ctx->f20.fl - ctx->f0.fl;
    // 0x80805854: jal         0x80000000
    // 0x80805858: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    func_800F0E00(rdram, ctx);
        goto after_1;
    // 0x80805858: mtc1        $zero, $f14
    ctx->f14.u32l = 0;
    after_1:
    // 0x8080585C: lw          $at, 0xA4($s0)
    ctx->r1 = MEM_W(ctx->r16, 0XA4);
    // 0x80805860: swc1        $f0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->f0.u32l;
L_80805864:
    // 0x80805864: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805868: addiu       $a1, $zero, 0x6
    ctx->r5 = ADD32(0, 0X6);
    // 0x8080586C: jal         0x80000000
    // 0x80805870: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    func_80098140(rdram, ctx);
        goto after_2;
    // 0x80805870: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    after_2:
    // 0x80805874: jal         0x8F000004
    // 0x80805878: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_3;
    // 0x80805878: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_3:
    // 0x8080587C: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805880: bne         $v0, $zero, L_808058D8
    if (ctx->r2 != 0) {
        // 0x80805884: lw          $v1, 0x6170($at)
        ctx->r3 = MEM_W(ctx->r1, 0X6170);
            goto L_808058D8;
    }
    // 0x80805884: lw          $v1, 0x6170($at)
    ctx->r3 = MEM_W(ctx->r1, 0X6170);
    // 0x80805888: beq         $v1, $zero, L_808058D8
    if (ctx->r3 == 0) {
        // 0x8080588C: nop
    
            goto L_808058D8;
    }
    // 0x8080588C: nop

L_80805890:
    // 0x80805890: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805894: sw          $zero, 0x6174($at)
    MEM_W(0X6174, ctx->r1) = 0;
    // 0x80805898: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080589C: sw          $zero, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = 0;
    // 0x808058A0: addiu       $s1, $zero, 0x0
    ctx->r17 = ADD32(0, 0X0);
L_808058A4:
    // 0x808058A4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808058A8: sb          $s1, 0x6178($at)
    MEM_B(0X6178, ctx->r1) = ctx->r17;
L_808058AC:
    // 0x808058AC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808058B0: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x808058B4: jal         0x8F000030
    // 0x808058B8: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    tooie_trot_active(rdram, ctx);
        goto after_4;
    // 0x808058B8: sltu        $a0, $zero, $at
    ctx->r4 = 0 < ctx->r1 ? 1 : 0;
    after_4:
    // 0x808058BC: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808058C0: lw          $s1, 0x14($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X14);
    // 0x808058C4: lw          $s2, 0x18($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X18);
    // 0x808058C8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x808058CC: ldc1        $f20, 0x20($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X20);
    // 0x808058D0: jr          $ra
    // 0x808058D4: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    return;
    // 0x808058D4: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
L_808058D8:
    // 0x808058D8: beq         $v0, $zero, L_808058AC
    if (ctx->r2 == 0) {
        // 0x808058DC: nop
    
            goto L_808058AC;
    }
    // 0x808058DC: nop

    // 0x808058E0: bne         $v1, $s0, L_808058AC
    if (ctx->r3 != ctx->r16) {
        // 0x808058E4: nop
    
            goto L_808058AC;
    }
    // 0x808058E4: nop

    // 0x808058E8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808058EC: lw          $at, 0x6174($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6174);
    // 0x808058F0: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x808058F4: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x808058F8: bne         $v0, $at, L_80805950
    if (ctx->r2 != ctx->r1) {
        // 0x808058FC: nop
    
            goto L_80805950;
    }
    // 0x808058FC: nop

    // 0x80805900: addiu       $s2, $zero, 0x2
    ctx->r18 = ADD32(0, 0X2);
    // 0x80805904: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805908: jal         0x80000000
    // 0x8080590C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    func_80091A58(rdram, ctx);
        goto after_5;
    // 0x8080590C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_5:
    // 0x80805910: bne         $v0, $zero, L_808058A4
    if (ctx->r2 != 0) {
        // 0x80805914: addiu       $s1, $zero, 0x3
        ctx->r17 = ADD32(0, 0X3);
            goto L_808058A4;
    }
    // 0x80805914: addiu       $s1, $zero, 0x3
    ctx->r17 = ADD32(0, 0X3);
    // 0x80805918: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080591C: lbu         $v0, 0x6178($at)
    ctx->r2 = MEM_BU(ctx->r1, 0X6178);
    // 0x80805920: beq         $v0, $s2, L_80805960
    if (ctx->r2 == ctx->r18) {
        // 0x80805924: nop
    
            goto L_80805960;
    }
    // 0x80805924: nop

    // 0x80805928: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8080592C: bne         $v0, $at, L_808058AC
    if (ctx->r2 != ctx->r1) {
        // 0x80805930: nop
    
            goto L_808058AC;
    }
    // 0x80805930: nop

    // 0x80805934: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805938: jal         0x80000000
    // 0x8080593C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_6;
    // 0x8080593C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_6:
    // 0x80805940: bne         $v0, $zero, L_808058A4
    if (ctx->r2 != 0) {
        // 0x80805944: addiu       $s1, $zero, 0x2
        ctx->r17 = ADD32(0, 0X2);
            goto L_808058A4;
    }
    // 0x80805944: addiu       $s1, $zero, 0x2
    ctx->r17 = ADD32(0, 0X2);
    // 0x80805948: j           L_808058AC
    // 0x8080594C: nop

        goto L_808058AC;
    // 0x8080594C: nop

L_80805950:
    // 0x80805950: bne         $v1, $zero, L_80805890
    if (ctx->r3 != 0) {
        // 0x80805954: nop
    
            goto L_80805890;
    }
    // 0x80805954: nop

    // 0x80805958: j           L_808058AC
    // 0x8080595C: nop

        goto L_808058AC;
    // 0x8080595C: nop

L_80805960:
    // 0x80805960: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805964: jal         0x80000000
    // 0x80805968: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A58(rdram, ctx);
        goto after_7;
    // 0x80805968: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_7:
    // 0x8080596C: bne         $v0, $zero, L_808058A4
    if (ctx->r2 != 0) {
        // 0x80805970: nop
    
            goto L_808058A4;
    }
    // 0x80805970: nop

    // 0x80805974: j           L_808058AC
    // 0x80805978: nop

        goto L_808058AC;
    // 0x80805978: nop

;}
RECOMP_FUNC void func_80800710_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x8080597C: lw          $at, 0x164($a0)
    ctx->r1 = MEM_W(ctx->r4, 0X164);
    // 0x80805980: beq         $at, $zero, L_80805990
    if (ctx->r1 == 0) {
        // 0x80805984: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_80805990;
    }
    // 0x80805984: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80805988: jr          $ra
    // 0x8080598C: nop

    return;
    // 0x8080598C: nop

L_80805990:
    // 0x80805990: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80805994: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80805998: sw          $s0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r16;
    // 0x8080599C: jal         0x80000000
    // 0x808059A0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    func_8008E39C(rdram, ctx);
        goto after_0;
    // 0x808059A0: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
    // 0x808059A4: or          $at, $v0, $zero
    ctx->r1 = ctx->r2 | 0;
    // 0x808059A8: bne         $at, $zero, L_808059F0
    if (ctx->r1 != 0) {
        // 0x808059AC: addiu       $v0, $zero, 0x0
        ctx->r2 = ADD32(0, 0X0);
            goto L_808059F0;
    }
    // 0x808059AC: addiu       $v0, $zero, 0x0
    ctx->r2 = ADD32(0, 0X0);
    // 0x808059B0: jal         0x8F000004
    // 0x808059B4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    tooie_option(rdram, ctx);
        goto after_1;
    // 0x808059B4: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_1:
    // 0x808059B8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808059BC: bne         $v0, $zero, L_80805A00
    if (ctx->r2 != 0) {
        // 0x808059C0: lw          $v1, 0x6170($at)
        ctx->r3 = MEM_W(ctx->r1, 0X6170);
            goto L_80805A00;
    }
    // 0x808059C0: lw          $v1, 0x6170($at)
    ctx->r3 = MEM_W(ctx->r1, 0X6170);
    // 0x808059C4: beq         $v1, $zero, L_80805A00
    if (ctx->r3 == 0) {
        // 0x808059C8: nop
    
            goto L_80805A00;
    }
    // 0x808059C8: nop

L_808059CC:
    // 0x808059CC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808059D0: sb          $zero, 0x6178($at)
    MEM_B(0X6178, ctx->r1) = 0;
    // 0x808059D4: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808059D8: sw          $zero, 0x6174($at)
    MEM_W(0X6174, ctx->r1) = 0;
    // 0x808059DC: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x808059E0: sw          $zero, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = 0;
L_808059E4:
    // 0x808059E4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x808059E8: jal         0x80000000
    // 0x808059EC: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    func_80091A30(rdram, ctx);
        goto after_2;
    // 0x808059EC: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_2:
L_808059F0:
    // 0x808059F0: lw          $s0, 0x10($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X10);
    // 0x808059F4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x808059F8: jr          $ra
    // 0x808059FC: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    return;
    // 0x808059FC: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
L_80805A00:
    // 0x80805A00: beq         $v0, $zero, L_808059E4
    if (ctx->r2 == 0) {
        // 0x80805A04: nop
    
            goto L_808059E4;
    }
    // 0x80805A04: nop

    // 0x80805A08: bne         $v1, $s0, L_808059E4
    if (ctx->r3 != ctx->r16) {
        // 0x80805A0C: nop
    
            goto L_808059E4;
    }
    // 0x80805A0C: nop

    // 0x80805A10: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805A14: lw          $at, 0x6174($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6174);
    // 0x80805A18: lw          $v0, 0x120($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X120);
    // 0x80805A1C: lw          $v0, 0x4($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X4);
    // 0x80805A20: bne         $v0, $at, L_80805A40
    if (ctx->r2 != ctx->r1) {
        // 0x80805A24: nop
    
            goto L_80805A40;
    }
    // 0x80805A24: nop

    // 0x80805A28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805A2C: lbu         $at, 0x6178($at)
    ctx->r1 = MEM_BU(ctx->r1, 0X6178);
    // 0x80805A30: addiu       $v0, $zero, 0x3
    ctx->r2 = ADD32(0, 0X3);
    // 0x80805A34: xor         $at, $at, $v0
    ctx->r1 = ctx->r1 ^ ctx->r2;
    // 0x80805A38: j           L_808059F0
    // 0x80805A3C: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
        goto L_808059F0;
    // 0x80805A3C: sltiu       $v0, $at, 0x1
    ctx->r2 = ctx->r1 < 0X1 ? 1 : 0;
L_80805A40:
    // 0x80805A40: bne         $v1, $zero, L_808059CC
    if (ctx->r3 != 0) {
        // 0x80805A44: nop
    
            goto L_808059CC;
    }
    // 0x80805A44: nop

    // 0x80805A48: j           L_808059E4
    // 0x80805A4C: nop

        goto L_808059E4;
    // 0x80805A4C: nop

;}
RECOMP_FUNC void func_800F86D8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805A50: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805A54: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805A58: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805A5C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80805A60: lui         $s1, 0x8013
    ctx->r17 = S32(0X8013 << 16);
    // 0x80805A64: lw          $s0, 0x5490($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X5490);
    // 0x80805A68: beq         $s0, $zero, L_80805AA0
    if (ctx->r16 == 0) {
        // 0x80805A6C: nop
    
            goto L_80805AA0;
    }
    // 0x80805A6C: nop

    // 0x80805A70: jal         0x80000000
    // 0x80805A74: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_0;
    // 0x80805A74: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
    // 0x80805A78: beq         $s0, $v0, L_80805A98
    if (ctx->r16 == ctx->r2) {
        // 0x80805A7C: nop
    
            goto L_80805A98;
    }
    // 0x80805A7C: nop

    // 0x80805A80: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805A84: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805A88: bne         $at, $s0, L_80805A98
    if (ctx->r1 != ctx->r16) {
        // 0x80805A8C: nop
    
            goto L_80805A98;
    }
    // 0x80805A8C: nop

    // 0x80805A90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805A94: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805A98:
    // 0x80805A98: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805A9C: sw          $v0, 0x5490($at)
    MEM_W(0X5490, ctx->r1) = ctx->r2;
L_80805AA0:
    // 0x80805AA0: addiu       $at, $s1, 0x5490
    ctx->r1 = ADD32(ctx->r17, 0X5490);
    // 0x80805AA4: lw          $s0, 0x4($at)
    ctx->r16 = MEM_W(ctx->r1, 0X4);
    // 0x80805AA8: beq         $s0, $zero, L_80805AE4
    if (ctx->r16 == 0) {
        // 0x80805AAC: nop
    
            goto L_80805AE4;
    }
    // 0x80805AAC: nop

    // 0x80805AB0: jal         0x80000000
    // 0x80805AB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_1;
    // 0x80805AB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
    // 0x80805AB8: beq         $s0, $v0, L_80805AD8
    if (ctx->r16 == ctx->r2) {
        // 0x80805ABC: nop
    
            goto L_80805AD8;
    }
    // 0x80805ABC: nop

    // 0x80805AC0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805AC4: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805AC8: bne         $at, $s0, L_80805AD8
    if (ctx->r1 != ctx->r16) {
        // 0x80805ACC: nop
    
            goto L_80805AD8;
    }
    // 0x80805ACC: nop

    // 0x80805AD0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805AD4: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805AD8:
    // 0x80805AD8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805ADC: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805AE0: sw          $v0, 0x4($at)
    MEM_W(0X4, ctx->r1) = ctx->r2;
L_80805AE4:
    // 0x80805AE4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805AE8: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805AEC: lw          $s0, 0x8($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X8);
    // 0x80805AF0: beq         $s0, $zero, L_80805B2C
    if (ctx->r16 == 0) {
        // 0x80805AF4: nop
    
            goto L_80805B2C;
    }
    // 0x80805AF4: nop

    // 0x80805AF8: jal         0x80000000
    // 0x80805AFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_2;
    // 0x80805AFC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
    // 0x80805B00: beq         $s0, $v0, L_80805B20
    if (ctx->r16 == ctx->r2) {
        // 0x80805B04: nop
    
            goto L_80805B20;
    }
    // 0x80805B04: nop

    // 0x80805B08: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805B0C: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805B10: bne         $at, $s0, L_80805B20
    if (ctx->r1 != ctx->r16) {
        // 0x80805B14: nop
    
            goto L_80805B20;
    }
    // 0x80805B14: nop

    // 0x80805B18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805B1C: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805B20:
    // 0x80805B20: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805B24: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805B28: sw          $v0, 0x8($at)
    MEM_W(0X8, ctx->r1) = ctx->r2;
L_80805B2C:
    // 0x80805B2C: lw          $s0, 0xC($s1)
    ctx->r16 = MEM_W(ctx->r17, 0XC);
    // 0x80805B30: beq         $s0, $zero, L_80805B6C
    if (ctx->r16 == 0) {
        // 0x80805B34: nop
    
            goto L_80805B6C;
    }
    // 0x80805B34: nop

    // 0x80805B38: jal         0x80000000
    // 0x80805B3C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_3;
    // 0x80805B3C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
    // 0x80805B40: beq         $s0, $v0, L_80805B60
    if (ctx->r16 == ctx->r2) {
        // 0x80805B44: nop
    
            goto L_80805B60;
    }
    // 0x80805B44: nop

    // 0x80805B48: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805B4C: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805B50: bne         $at, $s0, L_80805B60
    if (ctx->r1 != ctx->r16) {
        // 0x80805B54: nop
    
            goto L_80805B60;
    }
    // 0x80805B54: nop

    // 0x80805B58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805B5C: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805B60:
    // 0x80805B60: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805B64: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805B68: sw          $v0, 0xC($at)
    MEM_W(0XC, ctx->r1) = ctx->r2;
L_80805B6C:
    // 0x80805B6C: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805B70: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805B74: lw          $s0, 0x10($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X10);
    // 0x80805B78: beq         $s0, $zero, L_80805BB4
    if (ctx->r16 == 0) {
        // 0x80805B7C: nop
    
            goto L_80805BB4;
    }
    // 0x80805B7C: nop

    // 0x80805B80: jal         0x80000000
    // 0x80805B84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_4;
    // 0x80805B84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
    // 0x80805B88: beq         $s0, $v0, L_80805BA8
    if (ctx->r16 == ctx->r2) {
        // 0x80805B8C: nop
    
            goto L_80805BA8;
    }
    // 0x80805B8C: nop

    // 0x80805B90: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805B94: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805B98: bne         $at, $s0, L_80805BA8
    if (ctx->r1 != ctx->r16) {
        // 0x80805B9C: nop
    
            goto L_80805BA8;
    }
    // 0x80805B9C: nop

    // 0x80805BA0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805BA4: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805BA8:
    // 0x80805BA8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805BAC: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805BB0: sw          $v0, 0x10($at)
    MEM_W(0X10, ctx->r1) = ctx->r2;
L_80805BB4:
    // 0x80805BB4: lw          $s0, 0x14($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X14);
    // 0x80805BB8: beq         $s0, $zero, L_80805BF4
    if (ctx->r16 == 0) {
        // 0x80805BBC: nop
    
            goto L_80805BF4;
    }
    // 0x80805BBC: nop

    // 0x80805BC0: jal         0x80000000
    // 0x80805BC4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_5;
    // 0x80805BC4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
    // 0x80805BC8: beq         $s0, $v0, L_80805BE8
    if (ctx->r16 == ctx->r2) {
        // 0x80805BCC: nop
    
            goto L_80805BE8;
    }
    // 0x80805BCC: nop

    // 0x80805BD0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805BD4: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805BD8: bne         $at, $s0, L_80805BE8
    if (ctx->r1 != ctx->r16) {
        // 0x80805BDC: nop
    
            goto L_80805BE8;
    }
    // 0x80805BDC: nop

    // 0x80805BE0: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805BE4: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805BE8:
    // 0x80805BE8: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805BEC: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805BF0: sw          $v0, 0x14($at)
    MEM_W(0X14, ctx->r1) = ctx->r2;
L_80805BF4:
    // 0x80805BF4: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805BF8: addiu       $s1, $at, 0x5490
    ctx->r17 = ADD32(ctx->r1, 0X5490);
    // 0x80805BFC: lw          $s0, 0x18($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X18);
    // 0x80805C00: beq         $s0, $zero, L_80805C3C
    if (ctx->r16 == 0) {
        // 0x80805C04: nop
    
            goto L_80805C3C;
    }
    // 0x80805C04: nop

    // 0x80805C08: jal         0x80000000
    // 0x80805C0C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_6;
    // 0x80805C0C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
    // 0x80805C10: beq         $s0, $v0, L_80805C30
    if (ctx->r16 == ctx->r2) {
        // 0x80805C14: nop
    
            goto L_80805C30;
    }
    // 0x80805C14: nop

    // 0x80805C18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805C1C: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805C20: bne         $at, $s0, L_80805C30
    if (ctx->r1 != ctx->r16) {
        // 0x80805C24: nop
    
            goto L_80805C30;
    }
    // 0x80805C24: nop

    // 0x80805C28: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805C2C: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805C30:
    // 0x80805C30: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805C34: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805C38: sw          $v0, 0x18($at)
    MEM_W(0X18, ctx->r1) = ctx->r2;
L_80805C3C:
    // 0x80805C3C: lw          $s0, 0x1C($s1)
    ctx->r16 = MEM_W(ctx->r17, 0X1C);
    // 0x80805C40: beq         $s0, $zero, L_80805C7C
    if (ctx->r16 == 0) {
        // 0x80805C44: nop
    
            goto L_80805C7C;
    }
    // 0x80805C44: nop

    // 0x80805C48: jal         0x80000000
    // 0x80805C4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    func_800F46D8(rdram, ctx);
        goto after_7;
    // 0x80805C4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_7:
    // 0x80805C50: beq         $s0, $v0, L_80805C70
    if (ctx->r16 == ctx->r2) {
        // 0x80805C54: nop
    
            goto L_80805C70;
    }
    // 0x80805C54: nop

    // 0x80805C58: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805C5C: lw          $at, 0x6170($at)
    ctx->r1 = MEM_W(ctx->r1, 0X6170);
    // 0x80805C60: bne         $at, $s0, L_80805C70
    if (ctx->r1 != ctx->r16) {
        // 0x80805C64: nop
    
            goto L_80805C70;
    }
    // 0x80805C64: nop

    // 0x80805C68: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805C6C: sw          $v0, 0x6170($at)
    MEM_W(0X6170, ctx->r1) = ctx->r2;
L_80805C70:
    // 0x80805C70: lui         $at, 0x8013
    ctx->r1 = S32(0X8013 << 16);
    // 0x80805C74: addiu       $at, $at, 0x5490
    ctx->r1 = ADD32(ctx->r1, 0X5490);
    // 0x80805C78: sw          $v0, 0x1C($at)
    MEM_W(0X1C, ctx->r1) = ctx->r2;
L_80805C7C:
    // 0x80805C7C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805C80: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805C84: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805C88: jr          $ra
    // 0x80805C8C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805C8C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_808000DC_bsbtrot(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805C90: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805C94: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805C98: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805C9C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80805CA0: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805CA4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805CA8: jal         0x8F000004
    // 0x80805CAC: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80805CAC: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x80805CB0: bne         $v0, $zero, L_80805CDC
    if (ctx->r2 != 0) {
        // 0x80805CB4: nop
    
            goto L_80805CDC;
    }
    // 0x80805CB4: nop

    // 0x80805CB8: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805CBC: addiu       $at, $at, 0x5FF0
    ctx->r1 = ADD32(ctx->r1, 0X5FF0);
    // 0x80805CC0: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805CC4: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805CC8: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80805CCC: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80805CD0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805CD4: jal         0x80000000
    // 0x80805CD8: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805CD8: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_80805CDC:
    // 0x80805CDC: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805CE0: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805CE4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805CE8: jr          $ra
    // 0x80805CEC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805CEC: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_80800020_bsblongleg(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80805CF0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80805CF4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80805CF8: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80805CFC: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80805D00: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80805D04: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80805D08: jal         0x8F000004
    // 0x80805D0C: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x80805D0C: addiu       $a0, $zero, 0x2
    ctx->r4 = ADD32(0, 0X2);
    after_0:
    // 0x80805D10: bne         $v0, $zero, L_80805D3C
    if (ctx->r2 != 0) {
        // 0x80805D14: nop
    
            goto L_80805D3C;
    }
    // 0x80805D14: nop

    // 0x80805D18: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80805D1C: addiu       $at, $at, 0x5FE8
    ctx->r1 = ADD32(ctx->r1, 0X5FE8);
    // 0x80805D20: sltiu       $v0, $s1, 0x1
    ctx->r2 = ctx->r17 < 0X1 ? 1 : 0;
    // 0x80805D24: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80805D28: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80805D2C: lw          $a2, 0x0($at)
    ctx->r6 = MEM_W(ctx->r1, 0X0);
    // 0x80805D30: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80805D34: jal         0x80000000
    // 0x80805D38: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    func_8009DE38(rdram, ctx);
        goto after_1;
    // 0x80805D38: addiu       $a1, $zero, 0x4433
    ctx->r5 = ADD32(0, 0X4433);
    after_1:
L_80805D3C:
    // 0x80805D3C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80805D40: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80805D44: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80805D48: jr          $ra
    // 0x80805D4C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x80805D4C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void tooie_text_timer_advanced(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x80802100: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80802104: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80802108: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8080210C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80802110: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x80802114: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80802118: jal         0x8F000004
    // 0x8080211C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    tooie_option(rdram, ctx);
        goto after_0;
    // 0x8080211C: addiu       $a0, $zero, 0x0
    ctx->r4 = ADD32(0, 0X0);
    after_0:
    // 0x80802120: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x80802124: beq         $v0, $at, L_80802168
    if (ctx->r2 == ctx->r1) {
        // 0x80802128: nop
    
            goto L_80802168;
    }
    // 0x80802128: nop

    // 0x8080212C: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80802130: beq         $v0, $at, L_80802150
    if (ctx->r2 == ctx->r1) {
        // 0x80802134: mtc1        $s1, $f0
        ctx->f0.u32l = ctx->r17;
            goto L_80802150;
    }
    // 0x80802134: mtc1        $s1, $f0
    ctx->f0.u32l = ctx->r17;
    // 0x80802138: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8080213C: bne         $v0, $at, L_8080217C
    if (ctx->r2 != ctx->r1) {
        // 0x80802140: nop
    
            goto L_8080217C;
    }
    // 0x80802140: nop

    // 0x80802144: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80802148: j           L_80802178
    // 0x8080214C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
        goto L_80802178;
    // 0x8080214C: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80802150:
    // 0x80802150: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x80802154: lwc1        $f2, 0x5DAC($at)
    ctx->f2.u32l = MEM_W(ctx->r1, 0X5DAC);
    // 0x80802158: mul.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f2.fl);
    // 0x8080215C: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80802160: j           L_80802178
    // 0x80802164: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
        goto L_80802178;
    // 0x80802164: add.s       $f0, $f0, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f2.fl;
L_80802168:
    // 0x80802168: lui         $at, 0x8080
    ctx->r1 = S32(0X8080 << 16);
    // 0x8080216C: lwc1        $f0, 0x5DF8($at)
    ctx->f0.u32l = MEM_W(ctx->r1, 0X5DF8);
    // 0x80802170: lwc1        $f2, 0x1D4($s0)
    ctx->f2.u32l = MEM_W(ctx->r16, 0X1D4);
    // 0x80802174: add.s       $f0, $f2, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = ctx->f2.fl + ctx->f0.fl;
L_80802178:
    // 0x80802178: swc1        $f0, 0x1D4($s0)
    MEM_W(0X1D4, ctx->r16) = ctx->f0.u32l;
L_8080217C:
    // 0x8080217C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80802180: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80802184: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80802188: jr          $ra
    // 0x8080218C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    return;
    // 0x8080218C: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
