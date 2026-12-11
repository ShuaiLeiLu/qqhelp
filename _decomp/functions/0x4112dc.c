// rea decompile_all
// name: FUN_004112dc
// address: 0x4112dc
// body: available
// range: 0x4112dc-0x41153f inclusive
// range: 0x411542-0x4115ea inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x411308 (push 0x4115eb followed by fs-segment stack chaining); handler 0x4115eb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004112dc(int param_1,int *param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 uVar6;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  undefined2 extraout_var_09;
  undefined2 extraout_var_10;
  undefined2 uVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar8;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  byte local_1e;
  byte local_1d;
  undefined1 local_1c;
  byte local_1b;
  ushort local_1a;
  ushort local_18;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  ushort local_10;
  char local_e;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  puStack_44 = &LAB_004115eb;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  local_16 = 0;
  local_18 = 0;
  local_1a = 0;
  local_1e = 0;
  local_d = 0;
  local_c = param_3;
  local_e = FUN_00410df8(*(undefined4 *)(param_4 + 0xc));
  local_8 = 0;
  if (**(char **)(param_4 + 0xc) == 'g') {
    FUN_00410e44(param_1,param_2);
    FUN_004057fc(param_1,1,*param_2 + -1,&local_28);
    FUN_0040ca88(local_28,&local_24);
    local_8 = FUN_00410e8c(local_24);
  }
  else {
    iVar4 = FUN_004132b0(&DAT_00411608,*(undefined4 *)(param_4 + 0xc));
    if (0 < iVar4) {
      local_8 = DAT_0078a994;
    }
  }
  cVar2 = FUN_00410ca0(param_1,param_2,&local_10,&local_1b);
  if (((cVar2 != '\0') &&
      (cVar2 = FUN_00410dc0(param_1,param_2,*(undefined1 *)(param_4 + 5)), cVar2 != '\0')) &&
     (cVar2 = FUN_00410ca0(param_1,param_2,&local_12,&local_1c), cVar2 != '\0')) {
    cVar2 = FUN_00410dc0(param_1,param_2,*(undefined1 *)(param_4 + 5));
    if (cVar2 == '\0') {
      local_16 = FUN_00410010();
      if (local_e == '\x01') {
        local_1a = local_10;
        local_18 = local_12;
      }
      else {
        local_18 = local_10;
        local_1a = local_12;
      }
    }
    else {
      cVar2 = FUN_00410ca0(param_1,param_2,&local_14,&local_1d);
      if (cVar2 == '\0') goto LAB_004115d0;
      if (local_e == '\0') {
        local_16 = local_14;
        local_1e = local_1d;
        local_18 = local_10;
        local_1a = local_12;
      }
      else if (local_e == '\x01') {
        local_16 = local_14;
        local_1e = local_1d;
        local_18 = local_12;
        local_1a = local_10;
      }
      else if (local_e == '\x02') {
        local_16 = local_10;
        local_1e = local_1b;
        local_18 = local_12;
        local_1a = local_14;
      }
      if (local_8 < 1) {
        if (local_1e < 3) {
          uVar3 = FUN_00410010();
          iVar4 = (uVar3 & 0xffff) - (uint)*(ushort *)(param_4 + 0xbc);
          local_16 = local_16 + (short)(iVar4 / 100) * 100;
          if ((*(short *)(param_4 + 0xbc) != 0) && ((int)(uint)local_16 < iVar4)) {
            local_16 = local_16 + 100;
          }
        }
      }
      else {
        local_16 = FUN_00411280(local_16);
      }
    }
    FUN_00410dc0(param_1,param_2,*(undefined1 *)(param_4 + 5));
    FUN_00410c7c(param_1,param_2);
    uVar6 = extraout_var;
    uVar7 = extraout_var_05;
    if ((DAT_0078a974 != '\0') &&
       (iVar4 = FUN_004058e0(&PTR_DAT_00411614,*(undefined4 *)(param_4 + 0xc)),
       uVar6 = extraout_var_00, uVar7 = extraout_var_06, iVar4 != 0)) {
      if ((byte)(**(char **)(param_4 + 0x1c) - 0x30U) < 10) {
        FUN_00410e44(param_1,param_2);
        uVar6 = extraout_var_01;
        uVar7 = extraout_var_07;
      }
      else {
        do {
          while ((iVar4 = FUN_0040559c(param_1), *param_2 <= iVar4 &&
                 (*(char *)(param_1 + -1 + *param_2) != ' '))) {
            *param_2 = *param_2 + 1;
          }
          FUN_00410c7c(param_1,param_2);
          iVar4 = FUN_0040559c(param_1);
          uVar6 = extraout_var_02;
          uVar7 = extraout_var_08;
          if (iVar4 < *param_2) break;
          puVar8 = &local_2c;
          uVar5 = FUN_0040559c(*(undefined4 *)(param_4 + 0x14));
          FUN_004057fc(param_1,*param_2,uVar5,puVar8);
          iVar4 = FUN_0040ca18(*(undefined4 *)(param_4 + 0x14),local_2c);
          uVar6 = extraout_var_03;
          uVar7 = extraout_var_09;
          if (iVar4 == 0) break;
          puVar8 = &local_30;
          uVar5 = FUN_0040559c(*(undefined4 *)(param_4 + 0x18));
          FUN_004057fc(param_1,*param_2,uVar5,puVar8);
          iVar4 = FUN_0040ca18(*(undefined4 *)(param_4 + 0x18),local_30);
          uVar6 = extraout_var_04;
          uVar7 = extraout_var_10;
        } while (iVar4 != 0);
      }
    }
    local_d = FUN_0040fcc8(local_16,CONCAT22(uVar7,local_18),CONCAT22(uVar6,local_1a),local_c);
  }
LAB_004115d0:
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_004115f2;
  puStack_44 = (undefined1 *)0x4115ea;
  FUN_00405300(&local_30,4,puVar1);
  return;
}

