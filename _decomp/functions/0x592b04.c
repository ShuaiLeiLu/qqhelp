// rea decompile_all
// name: FUN_00592b04
// address: 0x592b04
// body: available
// range: 0x592b04-0x592d29 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x592b3a (push 0x592d2a followed by fs-segment stack chaining); handler 0x592d2a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00592b04(int param_1,char param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  int iVar5;
  int iVar6;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 uVar7;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 uVar8;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 local_4c;
  undefined4 local_48;
  double local_44;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  double local_14;
  char local_5;
  
  puStack_60 = (undefined1 *)((int)register0x00000010 + -4);
  local_4c = 0;
  local_48 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  puStack_64 = &LAB_00592d2a;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  local_5 = param_2;
  FUN_004057fc(param_1,1,4,&local_24);
  local_16 = FUN_0040d214(local_24);
  FUN_004057fc(param_1,6,2,&local_28);
  local_18 = FUN_0040d214(local_28);
  FUN_004057fc(param_1,9,2,&local_2c);
  local_1a = FUN_0040d214(local_2c);
  iVar2 = FUN_0040559c(param_1);
  if (iVar2 < 0x11) {
    uVar3 = 0;
    uVar4 = 0;
    local_1c = 0;
    local_1e = 0;
    uVar7 = extraout_var_00;
    uVar8 = extraout_var_03;
  }
  else {
    FUN_004057fc(param_1,0xc,2,&local_30);
    uVar3 = FUN_0040d214(local_30);
    FUN_004057fc(param_1,0xf,2,&local_34);
    uVar4 = FUN_0040d214(local_34);
    FUN_004057fc(param_1,0x12,2,&local_38);
    local_1c = FUN_0040d250(local_38,0);
    FUN_004057fc(param_1,0x15,3,&local_3c);
    local_1e = FUN_0040d250(local_3c,0);
    uVar7 = extraout_var_01;
    uVar8 = extraout_var_04;
  }
  FUN_0040fd98(local_16,CONCAT22(uVar8,local_18),CONCAT22(uVar7,local_1a));
  local_44 = (double)in_ST0;
  FUN_0040fbf0(uVar3,uVar4,CONCAT22(extraout_var_02,local_1c),CONCAT22(extraout_var,local_1e));
  local_14 = (double)(in_ST1 + (float10)local_44);
  if (local_5 != '\0') {
    iVar2 = FUN_00592450();
    iVar5 = FUN_0040559c(param_1);
    if (0x18 < iVar5) {
      FUN_004057fc(param_1,0x19,2,&local_48);
      iVar5 = FUN_0040d214(local_48);
      FUN_004057fc(param_1,0x1c,2,&local_4c);
      iVar6 = FUN_0040d214(local_4c);
      iVar6 = iVar5 * 0x3c + iVar6;
      if (*(char *)(param_1 + 0x17) == '+') {
        iVar6 = -iVar6;
      }
      local_14 = (double)((float)iVar6 / _DAT_00592d3c + (float)local_14);
    }
    local_14 = (double)((float)local_14 - (float)iVar2 / _DAT_00592d3c);
  }
  puVar1 = puStack_60;
  *in_FS_OFFSET = uStack_68;
  puStack_60 = &LAB_00592d31;
  puStack_64 = (undefined1 *)0x592d1c;
  FUN_00405300(&local_4c,2,puVar1);
  puStack_64 = (undefined1 *)0x592d29;
  FUN_00405300(&local_3c,7);
  return;
}

