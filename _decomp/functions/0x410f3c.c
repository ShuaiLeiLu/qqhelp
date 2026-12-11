// rea decompile_all
// name: FUN_00410f3c
// address: 0x410f3c
// body: available
// range: 0x410f3c-0x4111a5 inclusive
// range: 0x4111a8-0x411256 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x410f65 (push 0x411257 followed by fs-segment stack chaining); handler 0x411257 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00410f3c(int param_1,int *param_2,undefined4 param_3)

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
  ushort uVar8;
  uint uVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar10;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  byte local_1c;
  byte local_1b;
  undefined1 local_1a;
  byte local_19;
  ushort local_18;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  ushort local_10;
  char local_e;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  puStack_40 = &LAB_00411257;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  uVar9 = 0;
  local_16 = 0;
  local_18 = 0;
  local_1c = 0;
  local_d = 0;
  local_c = param_3;
  local_e = FUN_00410df8(DAT_0078a8b4);
  local_8 = 0;
  if ((DAT_0078a8b4 == (char *)0x0) || (*DAT_0078a8b4 != 'g')) {
    iVar4 = FUN_004132b0(&DAT_00411270,DAT_0078a8b4);
    if (0 < iVar4) {
      local_8 = DAT_0078a994;
    }
  }
  else {
    FUN_00410e44(param_1,param_2);
    FUN_004057fc(param_1,1,*param_2 + -1,&local_24);
    FUN_0040ca88(local_24,&local_20);
    local_8 = FUN_00410e8c(local_20);
  }
  cVar2 = FUN_00410ca0(param_1,param_2,&local_10,&local_19);
  if (((cVar2 != '\0') && (cVar2 = FUN_00410dc0(param_1,param_2,DAT_0078a8b1), cVar2 != '\0')) &&
     (cVar2 = FUN_00410ca0(param_1,param_2,&local_12,&local_1a), cVar2 != '\0')) {
    cVar2 = FUN_00410dc0(param_1,param_2,DAT_0078a8b1);
    if (cVar2 == '\0') {
      uVar9 = FUN_00410010();
      if (local_e == '\x01') {
        local_18 = local_10;
        local_16 = local_12;
      }
      else {
        local_16 = local_10;
        local_18 = local_12;
      }
    }
    else {
      cVar2 = FUN_00410ca0(param_1,param_2,&local_14,&local_1b);
      if (cVar2 == '\0') goto LAB_0041123c;
      if (local_e == '\0') {
        uVar9 = (uint)local_14;
        local_1c = local_1b;
        local_16 = local_10;
        local_18 = local_12;
      }
      else if (local_e == '\x01') {
        uVar9 = (uint)local_14;
        local_1c = local_1b;
        local_16 = local_12;
        local_18 = local_10;
      }
      else if (local_e == '\x02') {
        uVar9 = (uint)local_10;
        local_1c = local_19;
        local_16 = local_12;
        local_18 = local_14;
      }
      if (local_8 < 1) {
        if (local_1c < 3) {
          uVar3 = FUN_00410010();
          iVar4 = (uVar3 & 0xffff) - (uint)DAT_00775824;
          uVar8 = (short)uVar9 + (short)(iVar4 / 100) * 100;
          uVar9 = (uint)uVar8;
          if ((DAT_00775824 != 0) && ((int)(uint)uVar8 < iVar4)) {
            uVar9 = (uint)(ushort)(uVar8 + 100);
          }
        }
      }
      else {
        uVar9 = FUN_00410ee0(uVar9);
      }
    }
    FUN_00410dc0(param_1,param_2,DAT_0078a8b1);
    FUN_00410c7c(param_1,param_2);
    uVar6 = extraout_var;
    uVar7 = extraout_var_05;
    if ((DAT_0078a974 != '\0') &&
       (iVar4 = FUN_004058e0(&PTR_DAT_0041127c,DAT_0078a8b4), uVar6 = extraout_var_00,
       uVar7 = extraout_var_06, iVar4 != 0)) {
      if ((byte)(*DAT_0078a8c8 - 0x30U) < 10) {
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
          puVar10 = &local_28;
          uVar5 = FUN_0040559c(DAT_0078a8c0);
          FUN_004057fc(param_1,*param_2,uVar5,puVar10);
          iVar4 = FUN_0040ca18(DAT_0078a8c0,local_28);
          uVar6 = extraout_var_03;
          uVar7 = extraout_var_09;
          if (iVar4 == 0) break;
          puVar10 = &local_2c;
          uVar5 = FUN_0040559c(DAT_0078a8c4);
          FUN_004057fc(param_1,*param_2,uVar5,puVar10);
          iVar4 = FUN_0040ca18(DAT_0078a8c4,local_2c);
          uVar6 = extraout_var_04;
          uVar7 = extraout_var_10;
        } while (iVar4 != 0);
      }
    }
    local_d = FUN_0040fcc8(uVar9,CONCAT22(uVar7,local_16),CONCAT22(uVar6,local_18),local_c);
  }
LAB_0041123c:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0041125e;
  puStack_40 = (undefined1 *)0x411256;
  FUN_00405300(&local_2c,4,puVar1);
  return;
}

