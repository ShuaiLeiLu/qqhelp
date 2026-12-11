// rea decompile_all
// name: FUN_004ac0fc
// address: 0x4ac0fc
// body: available
// range: 0x4ac0fc-0x4ac544 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ac121 (push 0x4ac545 followed by fs-segment stack chaining); handler 0x4ac545 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004ac30c) */
/* WARNING: Removing unreachable block (ram,0x004ac280) */
/* WARNING: Removing unreachable block (ram,0x004ac2b2) */
/* WARNING: Removing unreachable block (ram,0x004ac3c2) */
/* WARNING: Removing unreachable block (ram,0x004ac3d1) */
/* WARNING: Removing unreachable block (ram,0x004ac3cb) */
/* WARNING: Removing unreachable block (ram,0x004ac3dc) */
/* WARNING: Removing unreachable block (ram,0x004ac3cf) */

void FUN_004ac0fc(int param_1,int *param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  int unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  unkbyte10 in_ST0;
  unkbyte10 in_ST1;
  unkbyte10 in_ST2;
  unkbyte10 in_ST3;
  unkbyte10 in_ST4;
  unkbyte10 in_ST5;
  unkbyte10 in_ST6;
  unkbyte10 in_ST7;
  unkbyte10 Var7;
  undefined4 local_68;
  undefined4 local_64;
  int local_60;
  undefined4 local_5c;
  undefined4 local_58 [3];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined2 local_30;
  undefined2 uStack_2e;
  undefined *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 uStack_1c;
  int local_10;
  int local_c [2];
  
  uStack_1c = local_58 + 0x15;
  local_10 = 0xc;
  do {
    local_c[1] = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_004ac545;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x4ac12a;
  local_c[0] = param_1;
  uVar5 = (**(code **)*param_2)();
  local_28 = (undefined1 *)0x4ac134;
  FUN_00405928(&local_10,uVar5);
  local_28 = (undefined1 *)0x4ac13a;
  local_28 = (undefined1 *)(**(code **)*param_2)();
  local_2c = (undefined *)0x4ac143;
  uVar5 = thunk_FUN_004057a8(&local_10);
  puVar3 = local_28;
  local_28 = (undefined1 *)0x4ac14d;
  (**(code **)(*param_2 + 0xc))(param_2,uVar5,puVar3);
  local_28 = (undefined1 *)0x4ac158;
  FUN_004abfa0(local_10,local_c + 1);
  local_28 = (undefined1 *)0x4ac165;
  (**(code **)(**(int **)(local_c[0] + 0x21c) + 0x44))();
  local_2c = (undefined *)0x4ac175;
  local_28 = (undefined1 *)(local_58 + 0x15);
  FUN_004abda4(&PTR_DAT_004ac55c,0,&local_20);
  puVar3 = local_28;
  local_28 = (undefined1 *)0x4ac181;
  FUN_00405374(local_58 + 0x11,local_20,puVar3);
  if (unaff_EBX != 0) {
    local_28 = (undefined1 *)0x4ac197;
    (**(code **)(**(int **)(local_c[0] + 0x21c) + 0x38))(*(int **)(local_c[0] + 0x21c),unaff_EBX);
  }
  local_2c = (undefined *)0x4ac1a7;
  local_28 = (undefined1 *)(local_58 + 0x15);
  FUN_004abda4(&DAT_004ac568,0,&local_24);
  puVar3 = local_28;
  local_28 = (undefined1 *)0x4ac1b3;
  FUN_00405374(local_58 + 0x11,local_24,puVar3);
  if (unaff_EBX != 0) {
    local_28 = (undefined1 *)0x4ac1c9;
    (**(code **)(**(int **)(local_c[0] + 0x21c) + 0x38))(*(int **)(local_c[0] + 0x21c),unaff_EBX);
  }
  local_28 = (undefined1 *)0x4ac1d6;
  iVar6 = (**(code **)(**(int **)(local_c[0] + 0x21c) + 0x14))();
  while( true ) {
    iVar6 = iVar6 + 1;
    local_2c = (undefined *)0x4ac1e4;
    local_28 = (undefined1 *)(local_58 + 0x15);
    FUN_0040d0a8(iVar6,&local_30);
    local_2c = (undefined *)0x4ac1f4;
    FUN_004055e8(&local_2c,&PTR_DAT_004ac55c,CONCAT22(uStack_2e,local_30));
    puVar2 = local_2c;
    local_2c = (undefined *)0x4ac201;
    FUN_004abda4(puVar2,0,&local_28);
    puVar3 = local_28;
    local_28 = (undefined1 *)0x4ac20d;
    FUN_00405374(local_58 + 0x11,puVar3,puVar3);
    if (unaff_EBX == 0) break;
    local_2c = &DAT_004ac578;
    local_30 = 0xc220;
    uStack_2e = 0x4a;
    FUN_00403ae8();
    local_38 = (undefined4)in_ST0;
    local_34 = (int)((unkuint10)in_ST0 >> 0x20);
    local_30 = (undefined2)((unkuint10)in_ST0 >> 0x40);
    local_3c = 0x4ac22f;
    Var7 = in_ST7;
    FUN_0040f778(&local_38);
    local_30 = (undefined2)local_38;
    uStack_2e = (undefined2)((uint)local_38 >> 0x10);
    local_34 = 0x4ac23f;
    FUN_0040565c(&local_34,3);
    iVar1 = local_34;
    local_34 = 0x4ac24f;
    (**(code **)(**(int **)(local_c[0] + 0x21c) + 0x38))(*(int **)(local_c[0] + 0x21c),iVar1);
    in_ST0 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
    in_ST3 = in_ST4;
    in_ST4 = in_ST5;
    in_ST5 = in_ST6;
    in_ST6 = in_ST7;
    in_ST7 = Var7;
  }
  local_28 = (undefined1 *)0x4ac25e;
  (**(code **)(**(int **)(local_c[0] + 0x220) + 0x44))();
  local_2c = (undefined *)0x4ac26e;
  local_28 = (undefined1 *)(local_58 + 0x15);
  FUN_004abda4(&PTR_LAB_004ac584,0,&local_3c);
  puVar3 = local_28;
  local_28 = (undefined1 *)0x4ac27a;
  FUN_00405374(local_58 + 0x11,local_3c,puVar3);
  local_2c = (undefined *)0x4ac2a0;
  local_28 = (undefined1 *)(local_58 + 0x15);
  FUN_004abda4(&DAT_004ac590,0,&local_40);
  puVar3 = local_28;
  local_28 = (undefined1 *)0x4ac2ac;
  FUN_00405374(local_58 + 0x11,local_40,puVar3);
  local_28 = (undefined1 *)0x4ac2cf;
  iVar6 = (**(code **)(**(int **)(local_c[0] + 0x220) + 0x14))();
  local_2c = (undefined *)0x4ac2dd;
  local_28 = (undefined1 *)(local_58 + 0x15);
  FUN_0040d0a8(iVar6 + 1,&local_4c);
  local_2c = (undefined *)0x4ac2ed;
  FUN_004055e8(&local_48,&PTR_LAB_004ac584,local_4c);
  local_2c = (undefined *)0x4ac2fa;
  FUN_004abda4(local_48,0,&local_44);
  puVar3 = local_28;
  local_28 = (undefined1 *)0x4ac306;
  FUN_00405374(local_58 + 0x11,local_44,puVar3);
  local_2c = (undefined *)0x4ac350;
  local_28 = (undefined1 *)(local_58 + 0x15);
  cVar4 = FUN_004abec0();
  puVar3 = local_28;
  if (cVar4 != '\0') {
    iVar6 = **(int **)(local_c[0] + 0x21c);
    local_28 = (undefined1 *)0x4ac366;
    iVar6 = (**(code **)(iVar6 + 0x14))(*(int **)(local_c[0] + 0x21c),iVar6,puVar3);
    if (iVar6 != 0) {
      *(undefined1 *)(local_c[0] + 0x235) = 1;
      uStack_1c = (undefined4 *)CONCAT13(1,(undefined3)uStack_1c);
      local_2c = (undefined *)0x4ac38b;
      local_28 = (undefined1 *)(local_58 + 0x15);
      FUN_004abda4(s_message_004ac5a0,1,local_58);
      puVar3 = local_28;
      local_28 = (undefined1 *)0x4ac397;
      FUN_00405374(local_58 + 0x10,local_58[0],puVar3);
      *(undefined1 *)(local_c[0] + 0x218) = 0;
      local_2c = (undefined *)0x4ac3b0;
      local_28 = (undefined1 *)(local_58 + 0x15);
      FUN_004abda4(s_method_004ac5b0,0,&local_5c);
      puVar3 = local_28;
      local_28 = (undefined1 *)0x4ac3bc;
      FUN_00405374(local_58 + 0x11,local_5c,puVar3);
      if (*(short *)(local_c[0] + 0x1a2) != 0) {
        local_28 = (undefined1 *)
                   CONCAT31((int3)((uint)local_c[0] >> 8),*(undefined1 *)(local_c[0] + 0x218));
        local_2c = *(undefined **)(local_c[0] + 0x21c);
        local_30 = (undefined2)*(undefined4 *)(local_c[0] + 0x220);
        uStack_2e = (undefined2)((uint)*(undefined4 *)(local_c[0] + 0x220) >> 0x10);
        local_34 = (int)&uStack_1c + 3;
        local_38 = 0x4ac423;
        (**(code **)(local_c[0] + 0x1a0))(*(undefined4 *)(local_c[0] + 0x1a4),local_c[0],unaff_ESI);
      }
      local_28 = (undefined1 *)0x4ac433;
      (**(code **)(**(int **)(local_c[0] + 0x220) + 0x1c))(*(int **)(local_c[0] + 0x220),&local_60);
      if (local_60 != 0) {
        local_28 = (undefined1 *)0x4ac440;
        FUN_004acf0c(local_c[0]);
        if (*(char *)(local_c[0] + 0x236) != '\0') {
          local_28 = (undefined1 *)0x4ac45b;
          (**(code **)(**(int **)(local_c[0] + 0x220) + 0x1c))
                    (*(int **)(local_c[0] + 0x220),&local_64);
          local_28 = (undefined1 *)0x4ac46b;
          (**(code **)(**(int **)(local_c[0] + 0x21c) + 0x2c))
                    (*(int **)(local_c[0] + 0x21c),local_64);
        }
      }
      if (uStack_1c._3_1_ == '\0') {
LAB_004ac4be:
        if (*(short *)(local_c[0] + 0x1b2) != 0) {
          local_28 = (undefined1 *)0x4ac4da;
          (**(code **)(local_c[0] + 0x1b0))(*(undefined4 *)(local_c[0] + 0x1b4),local_c[0]);
        }
      }
      else {
        if ((*(byte *)(local_c[0] + 0x194) & 1) != 0) {
          local_28 = (undefined1 *)0x4ac486;
          cVar4 = FUN_004a9b34(unaff_ESI,0);
          if (cVar4 == '\0') goto LAB_004ac4be;
        }
        if (*(char *)(local_c[0] + 0x218) == '\x02') {
          local_28 = (undefined1 *)0x4ac4a7;
          (**(code **)(**(int **)(local_c[0] + 0x21c) + 0xc))
                    (*(int **)(local_c[0] + 0x21c),0,&local_68);
          local_28 = (undefined1 *)0x4ac4b1;
          FUN_0047f4ec(local_68,1);
        }
        else {
          local_28 = (undefined1 *)0x4ac4bc;
          FUN_004ac5b8(local_c[0],1);
        }
      }
      goto LAB_004ac515;
    }
  }
  if (*(short *)(local_c[0] + 0x1f2) != 0) {
    local_28 = (undefined1 *)0x4ac4f8;
    (**(code **)(local_c[0] + 0x1f0))(*(undefined4 *)(local_c[0] + 500),local_c[0]);
  }
  if ((*(char *)(local_c[0] + 0x216) == '\0') && ((*(byte *)(local_c[0] + 0x194) & 0x20) != 0)) {
    local_28 = (undefined1 *)0x4ac515;
    FUN_004aaf68(0x18);
  }
LAB_004ac515:
  puVar3 = (undefined1 *)uStack_1c;
  *in_FS_OFFSET = local_24;
  uStack_1c = (undefined4 *)&LAB_004ac54c;
  local_20 = (undefined1 *)0x4ac52f;
  FUN_00405300(&local_68,0x13,puVar3);
  local_20 = (undefined1 *)0x4ac53c;
  FUN_00405300(local_58 + 0x10,3);
  local_20 = (undefined1 *)0x4ac544;
  FUN_004052dc(local_c + 1);
  return;
}

