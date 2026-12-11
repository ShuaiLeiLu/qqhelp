// rea decompile_all
// name: FUN_00751cec
// address: 0x751cec
// body: available
// range: 0x751cec-0x75242f inclusive
// range: 0x75243a-0x752617 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x751d23 (push 0x752618 followed by fs-segment stack chaining); handler 0x752618 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x751d31 (push 0x752430 followed by fs-segment stack chaining); handler 0x752430 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0075215e) */
/* WARNING: Removing unreachable block (ram,0x00752179) */
/* WARNING: Removing unreachable block (ram,0x00752245) */
/* WARNING: Removing unreachable block (ram,0x007522b3) */
/* WARNING: Removing unreachable block (ram,0x007522bb) */
/* WARNING: Removing unreachable block (ram,0x007522a3) */
/* WARNING: Removing unreachable block (ram,0x007522ae) */
/* WARNING: Removing unreachable block (ram,0x0075217e) */
/* WARNING: Removing unreachable block (ram,0x00752199) */
/* WARNING: Removing unreachable block (ram,0x00751efc) */
/* WARNING: Removing unreachable block (ram,0x00751f17) */

void FUN_00751cec(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  undefined4 unaff_EBX;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_d8;
  undefined4 local_d4;
  int *local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  int *local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int *local_b8;
  undefined1 local_b4 [4];
  undefined1 local_b0 [4];
  undefined1 local_ac [4];
  undefined1 local_a8 [4];
  undefined1 local_a4 [4];
  undefined1 local_a0 [4];
  undefined1 local_9c [4];
  undefined1 local_98 [4];
  undefined1 local_94 [4];
  undefined4 local_90;
  undefined4 local_8c;
  int *local_88;
  undefined4 local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int *local_64;
  undefined4 local_60;
  undefined4 local_5c;
  int *local_58;
  undefined4 local_54;
  undefined4 local_50;
  int *local_4c;
  undefined4 local_48;
  undefined4 local_44;
  int *local_40;
  uint local_3c;
  int local_38;
  int *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  int *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 auStack_e [10];
  
  iVar7 = 0x1a;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  LOCK();
  UNLOCK();
  local_20 = (undefined1 *)0x751d18;
  FUN_00405e38(&local_20,PTR_DAT_005e580c);
  local_24 = &LAB_00752618;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_00752430;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x751d48;
  local_2c = auStack_e + 10;
  local_20 = auStack_e + 10;
  (**(code **)(**(int **)PTR_DAT_00786944 + 0x24))
            (*(int **)PTR_DAT_00786944,u_product_00752630,&local_24);
  local_38 = 0x751d53;
  cVar3 = FUN_005e5b6c(local_24,&local_20);
  puVar2 = local_2c;
  do {
    if (cVar3 == '\0') {
      *in_FS_OFFSET = local_34;
      local_2c = (undefined1 *)0x752442;
      FUN_005e5c8c(&local_20,local_34,puVar2);
      puVar2 = local_20;
      *in_FS_OFFSET = local_28;
      local_20 = &LAB_00752622;
      local_24 = (undefined1 *)0x75245a;
      FUN_004052dc(&local_d8,local_28,puVar2);
      local_24 = (undefined1 *)0x752465;
      FUN_004059e8(&local_d4);
      local_24 = (undefined1 *)0x752470;
      FUN_00407300(&local_d0);
      local_24 = (undefined1 *)0x75247b;
      FUN_004052dc(&local_cc);
      local_24 = (undefined1 *)0x752486;
      FUN_004059e8(&local_c8);
      local_24 = (undefined1 *)0x752491;
      FUN_00407300(&local_c4);
      local_24 = (undefined1 *)0x75249c;
      FUN_004052dc(&local_c0);
      local_24 = (undefined1 *)0x7524a7;
      FUN_004059e8(&local_bc);
      local_24 = (undefined1 *)0x7524b2;
      FUN_00407300(&local_b8);
      local_24 = (undefined1 *)0x7524bd;
      FUN_004052dc(local_b4);
      local_24 = (undefined1 *)0x7524c8;
      FUN_004059e8(local_b0);
      local_24 = (undefined1 *)0x7524d3;
      FUN_00407300(local_ac);
      local_24 = (undefined1 *)0x7524de;
      FUN_004052dc(local_a8);
      local_24 = (undefined1 *)0x7524e9;
      FUN_004059e8(local_a4);
      local_24 = (undefined1 *)0x7524f4;
      FUN_00407300(local_a0);
      local_24 = (undefined1 *)0x7524ff;
      FUN_004052dc(local_9c);
      local_24 = (undefined1 *)0x75250a;
      FUN_004059e8(local_98);
      local_24 = (undefined1 *)0x752515;
      FUN_00407300(local_94);
      local_24 = (undefined1 *)0x752520;
      FUN_004052dc(&local_90);
      local_24 = (undefined1 *)0x75252b;
      FUN_004059e8(&local_8c);
      local_24 = (undefined1 *)0x752536;
      FUN_00407300(&local_88);
      local_24 = (undefined1 *)0x75253e;
      FUN_004052dc(&local_84);
      local_24 = (undefined1 *)0x752546;
      FUN_004059e8(&local_80);
      local_24 = (undefined1 *)0x75254e;
      FUN_00407300(&local_7c);
      local_24 = (undefined1 *)0x752556;
      FUN_004052dc(&local_78);
      local_24 = (undefined1 *)0x75255e;
      FUN_004059e8(&local_74);
      local_24 = (undefined1 *)0x752566;
      FUN_00407300(&local_70);
      local_24 = (undefined1 *)0x75256e;
      FUN_004052dc(&local_6c);
      local_24 = (undefined1 *)0x752576;
      FUN_004059e8(&local_68);
      local_24 = (undefined1 *)0x75257e;
      FUN_00407300(&local_64);
      local_24 = (undefined1 *)0x752586;
      FUN_004052dc(&local_60);
      local_24 = (undefined1 *)0x75258e;
      FUN_004059e8(&local_5c);
      local_24 = (undefined1 *)0x752596;
      FUN_00407300(&local_58);
      local_24 = (undefined1 *)0x75259e;
      FUN_004052dc(&local_54);
      local_24 = (undefined1 *)0x7525a6;
      FUN_004059e8(&local_50);
      local_24 = (undefined1 *)0x7525ae;
      FUN_00407300(&local_4c);
      local_24 = (undefined1 *)0x7525b6;
      FUN_004052dc(&local_48);
      local_24 = (undefined1 *)0x7525be;
      FUN_004059e8(&local_44);
      local_24 = (undefined1 *)0x7525c6;
      FUN_00407300(&local_40);
      local_24 = (undefined1 *)0x7525ce;
      FUN_004052dc(&local_3c);
      local_24 = (undefined1 *)0x7525d6;
      FUN_004059e8(&local_38);
      local_24 = (undefined1 *)0x7525de;
      FUN_00407300(&local_34);
      local_24 = (undefined1 *)0x7525e6;
      FUN_004052dc(&local_30);
      local_24 = (undefined1 *)0x7525ee;
      FUN_004059e8(&local_2c);
      local_24 = (undefined1 *)0x752601;
      FUN_00405f54(&local_28,PTR_DAT_005e53f8,2);
      local_24 = (undefined1 *)0x75260f;
      FUN_00405f08(&local_20,PTR_DAT_005e580c);
      local_24 = (undefined1 *)0x752617;
      FUN_004052dc(auStack_e + -6);
      return;
    }
    local_38 = 0x751d66;
    local_2c = puVar2;
    FUN_00405564(auStack_e + -6,local_20);
    local_38 = 0x751d70;
    uVar4 = FUN_0040d250(unaff_EBX,0);
    local_38 = 0x751d7f;
    iVar7 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_type_00752644);
    local_38 = 0x751d8f;
    iVar5 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_qulity_00752654);
    if (iVar5 == param_1) {
      if (param_2 == 0) {
        if (param_1 - 3U < 2) {
          local_38 = 0x7522cd;
          iVar7 = FUN_00753374(*(undefined4 *)(param_4 + -4),param_1);
          if (0 < iVar7) {
            do {
              local_38 = 0x7523b4;
              FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_d8);
              local_38 = 0x7523c5;
              FUN_00405b74(&local_d4,local_d8);
              piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
              local_38 = 0x7523e2;
              (**(code **)(*piVar1 + 0x24))(piVar1,local_d4,&local_d0);
              local_38 = 0x7523f2;
              local_3c = (**(code **)(*local_d0 + 0x34))(local_d0,u_npc_power_00752680);
              iVar5 = (int)*(uint *)(param_4 + -0xc) >> 0x1f;
              if (iVar5 == extraout_EDX_06) {
                if (local_3c <= *(uint *)(param_4 + -0xc)) break;
              }
              else if (extraout_EDX_06 <= iVar5) break;
              local_38 = 0x7522ef;
              cVar3 = FUN_00751518(*(undefined4 *)(param_4 + -4),*(undefined4 *)(param_4 + -8),iVar7
                                  );
              if (cVar3 == '\0') break;
              *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + 1;
              local_38 = 0x75230e;
              FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_c0);
              local_38 = 0x75231f;
              FUN_00405b74(&local_bc,local_c0);
              piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
              local_38 = 0x75233c;
              (**(code **)(*piVar1 + 0x24))(piVar1,local_bc,&local_b8);
              local_38 = 0x75234c;
              uVar6 = (**(code **)(*local_b8 + 0x34))(local_b8,&PTR_DAT_00752668);
              local_3c = uVar6 + 1;
              local_38 = extraout_EDX_05 + (uint)(0xfffffffe < uVar6);
              local_40 = (int *)0x752365;
              FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_cc);
              local_40 = (int *)0x752376;
              FUN_00405b74(&local_c8,local_cc);
              piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
              local_40 = (int *)0x752393;
              (**(code **)(*piVar1 + 0x24))(piVar1,local_c8,&local_c4);
              local_40 = (int *)0x7523a3;
              (**(code **)(*local_c4 + 0x38))(local_c4,&PTR_DAT_00752668);
            } while( true );
          }
        }
      }
      else if (param_2 == iVar7) {
        if (param_1 == 3) {
          do {
            local_38 = 0x7520dc;
            FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_90);
            local_38 = 0x7520ed;
            FUN_00405b74(&local_8c,local_90);
            piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
            local_38 = 0x75210a;
            (**(code **)(*piVar1 + 0x24))(piVar1,local_8c,&local_88);
            local_38 = 0x75211a;
            local_3c = (**(code **)(*local_88 + 0x34))(local_88,u_npc_power_00752680);
            iVar7 = (int)*(uint *)(param_4 + -0xc) >> 0x1f;
            if (iVar7 == extraout_EDX_04) {
              if (local_3c <= *(uint *)(param_4 + -0xc)) goto LAB_00752416;
            }
            else if (extraout_EDX_04 <= iVar7) goto LAB_00752416;
            local_38 = 0x75203b;
            cVar3 = FUN_00751518(*(undefined4 *)(param_4 + -4),*(undefined4 *)(param_4 + -8),uVar4);
            if (cVar3 == '\0') goto LAB_00752416;
            *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + 1;
            local_38 = 0x752057;
            FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_78);
            local_38 = 0x752062;
            FUN_00405b74(&local_74,local_78);
            piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
            local_38 = 0x752079;
            (**(code **)(*piVar1 + 0x24))(piVar1,local_74,&local_70);
            local_38 = 0x752086;
            uVar6 = (**(code **)(*local_70 + 0x34))(local_70,&PTR_DAT_00752668);
            local_3c = uVar6 + 1;
            local_38 = extraout_EDX_03 + (uint)(0xfffffffe < uVar6);
            local_40 = (int *)0x75209c;
            FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_84);
            local_40 = (int *)0x7520a7;
            FUN_00405b74(&local_80,local_84);
            piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
            local_40 = (int *)0x7520be;
            (**(code **)(*piVar1 + 0x24))(piVar1,local_80,&local_7c);
            local_40 = (int *)0x7520cb;
            (**(code **)(*local_7c + 0x38))(local_7c,&PTR_DAT_00752668);
          } while( true );
        }
        if (param_1 == 4) {
          do {
            local_38 = 0x751fcd;
            FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_6c);
            local_38 = 0x751fd8;
            FUN_00405b74(&local_68,local_6c);
            piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
            local_38 = 0x751fef;
            (**(code **)(*piVar1 + 0x24))(piVar1,local_68,&local_64);
            local_38 = 0x751ffc;
            local_3c = (**(code **)(*local_64 + 0x34))(local_64,u_npc_power_00752680);
            iVar7 = (int)*(uint *)(param_4 + -0xc) >> 0x1f;
            if (iVar7 == extraout_EDX_02) {
              if (local_3c <= *(uint *)(param_4 + -0xc)) goto LAB_00752416;
            }
            else if (extraout_EDX_02 <= iVar7) goto LAB_00752416;
            local_38 = 0x751f2f;
            cVar3 = FUN_00751518(*(undefined4 *)(param_4 + -4),*(undefined4 *)(param_4 + -8),uVar4);
            if (cVar3 == '\0') goto LAB_00752416;
            *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + 1;
            local_38 = 0x751f4b;
            FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_54);
            local_38 = 0x751f56;
            FUN_00405b74(&local_50,local_54);
            piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
            local_38 = 0x751f6d;
            (**(code **)(*piVar1 + 0x24))(piVar1,local_50,&local_4c);
            local_38 = 0x751f7a;
            uVar6 = (**(code **)(*local_4c + 0x34))(local_4c,&PTR_DAT_00752668);
            local_3c = uVar6 + 1;
            local_38 = extraout_EDX_01 + (uint)(0xfffffffe < uVar6);
            local_40 = (int *)0x751f90;
            FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_60);
            local_40 = (int *)0x751f9b;
            FUN_00405b74(&local_5c,local_60);
            piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
            local_40 = (int *)0x751fb2;
            (**(code **)(*piVar1 + 0x24))(piVar1,local_5c,&local_58);
            local_40 = (int *)0x751fbf;
            (**(code **)(*local_58 + 0x38))(local_58,&PTR_DAT_00752668);
          } while( true );
        }
        if (param_1 == 5) {
          local_38 = 0x751dd9;
          cVar3 = FUN_007531f4(*(undefined4 *)(param_4 + -4),*(undefined4 *)(param_4 + -8),uVar4);
          if (cVar3 != '\0') {
            do {
              local_38 = 0x751e97;
              FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_48);
              local_38 = 0x751ea2;
              FUN_00405b74(&local_44,local_48);
              piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
              local_38 = 0x751eb9;
              (**(code **)(*piVar1 + 0x24))(piVar1,local_44,&local_40);
              local_38 = 0x751ec6;
              local_3c = (**(code **)(*local_40 + 0x34))(local_40,u_npc_power_00752680);
              iVar7 = (int)*(uint *)(param_4 + -0xc) >> 0x1f;
              if (iVar7 == extraout_EDX_00) {
                if (local_3c <= *(uint *)(param_4 + -0xc)) break;
              }
              else if (extraout_EDX_00 <= iVar7) break;
              local_38 = 0x751df9;
              cVar3 = FUN_00751518(*(undefined4 *)(param_4 + -4),*(undefined4 *)(param_4 + -8),uVar4
                                  );
              if (cVar3 == '\0') break;
              *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + 1;
              local_38 = 0x751e15;
              FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_30);
              local_38 = 0x751e20;
              FUN_00405b74(&local_2c,local_30);
              piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
              local_38 = 0x751e37;
              (**(code **)(*piVar1 + 0x24))(piVar1,local_2c,&local_28);
              local_38 = 0x751e44;
              uVar6 = (**(code **)(*local_28 + 0x34))(local_28,&PTR_DAT_00752668);
              local_3c = uVar6 + 1;
              local_38 = extraout_EDX + (uint)(0xfffffffe < uVar6);
              local_40 = (int *)0x751e5a;
              FUN_0040d0a8(*(undefined4 *)(param_4 + -8),&local_3c);
              local_40 = (int *)0x751e65;
              FUN_00405b74(&local_38,local_3c);
              piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x69c);
              local_40 = (int *)0x751e7c;
              (**(code **)(*piVar1 + 0x24))(piVar1,local_38,&local_34);
              local_40 = (int *)0x751e89;
              (**(code **)(*local_34 + 0x38))(local_34,&PTR_DAT_00752668);
            } while( true );
          }
        }
      }
    }
LAB_00752416:
    local_38 = 0x75241e;
    cVar3 = FUN_005e5c14(&local_20);
    puVar2 = local_2c;
  } while( true );
}

