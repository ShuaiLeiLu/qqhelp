// rea decompile_all
// name: FUN_0062e064
// address: 0x62e064
// body: available
// range: 0x62e064-0x62e301 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62e0a9 (push 0x62e339 followed by fs-segment stack chaining); handler 0x62e339 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62e0ce (push 0x62e302 followed by fs-segment stack chaining); handler 0x62e302 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062e064(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  undefined4 *puVar6;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 *in_stack_ffffff70;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  undefined1 *puStack_80;
  int iStack_7c;
  undefined1 *puStack_78;
  undefined1 *puStack_74;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4a [8];
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  char local_1b;
  undefined1 local_1a;
  char local_19;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_74 = (undefined1 *)((int)local_4a + 0x46);
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_18 = 0;
  local_20 = 0;
  local_24 = 0;
  puVar6 = local_4a;
  for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *param_2;
    param_2 = param_2 + 1;
    puVar6 = puVar6 + 1;
  }
  *(undefined2 *)puVar6 = *(undefined2 *)param_2;
  puStack_78 = &LAB_0062e339;
  iStack_7c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_7c;
  puStack_80 = (undefined1 *)0x62e0b4;
  FUN_004052dc(&local_20);
  puStack_80 = (undefined1 *)0x62e0c0;
  local_28 = FUN_0040437c(PTR_PTR_004260e0,1);
  puStack_84 = &LAB_0062e302;
  puStack_88 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_88;
  puStack_80 = (undefined1 *)((int)local_4a + 0x46);
  FUN_00405374(&local_24,param_1);
  local_14 = FUN_004058e0(&DAT_0062e350,param_1);
  if (0 < local_14) {
    FUN_0062da08(&local_14,&local_24,&local_18);
  }
  FUN_0062ddb4(local_28,&local_24);
  iVar4 = FUN_004058e0(&DAT_0062e35c,local_24);
  local_1b = 0 < iVar4;
  if ((bool)local_1b) {
    in_stack_ffffff70 = &local_50;
    FUN_00413aa4(local_24,&DAT_0062e35c,0,in_stack_ffffff70,DAT_0062e360);
    FUN_00405374(&local_24,local_50);
  }
  FUN_004054c4(&local_54,PTR_s_gellan_MSWHEEL_00408d2c_2_00785808._0_1_);
  local_c = FUN_004058e0(local_54,local_24);
  FUN_0062db10(local_24,&local_8,&local_c,&local_10);
  iVar4 = FUN_004058e0(&DAT_0062e36c,local_24);
  if ((iVar4 < 1) || (local_10 <= iVar4)) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  FUN_004057fc(local_24,local_10,local_c + 1,&local_58);
  iVar4 = FUN_004058e0(&DAT_0062e36c,local_58);
  local_1a = 0 < iVar4;
  if (local_1b == '\0') {
    if (!(bool)local_1a) {
      uVar3 = FUN_0062d00c(local_4a);
      if ((int)(uVar3 & 0xffff) <= local_c) {
        local_19 = '\0';
        goto LAB_0062e1e2;
      }
    }
    local_19 = '\x02';
  }
  else {
    local_19 = '\x03';
  }
LAB_0062e1e2:
  FUN_0062d1a4(local_4a,local_8,local_c,param_3);
  cVar2 = FUN_0062d018(local_4a);
  if (cVar2 != '\0') {
    FUN_00405374(&local_20,&DAT_0062e378);
    FUN_00413aa4(*param_3,local_20,0,&local_5c,DAT_0062e360);
    FUN_00405330(param_3,local_5c);
    local_14 = local_14 + 1;
  }
  cVar2 = '\0';
  if (bVar5) {
    cVar2 = FUN_0062db5c(param_3,&local_8,local_10);
  }
  uVar7 = local_19 == '\0';
  if (!(bool)uVar7) {
    FUN_0062d208(*param_3,local_19,local_8,&local_60,local_c);
    FUN_00405330(param_3,local_60);
  }
  FUN_004056e8(*param_3,&DAT_0062e36c);
  if ((bool)uVar7) {
    FUN_004052dc(param_3);
  }
  if (cVar2 == '\0') {
    iVar4 = FUN_004058e0(&DAT_0062e378,*param_3);
    if (iVar4 == -1) {
      FUN_004055e8(param_3,local_20,*param_3);
    }
  }
  else {
    puVar6 = &local_64;
    iVar4 = FUN_0040559c(*param_3);
    FUN_004057fc(*param_3,2,iVar4 + -1,puVar6);
    FUN_0040565c(param_3,3);
  }
  if (local_18 != 0) {
    FUN_0062dc20(param_3,local_14,local_18);
  }
  FUN_0062df24(local_28,param_3,local_24);
  puVar1 = puStack_88;
  *in_FS_OFFSET = (int)in_stack_ffffff70;
  puStack_88 = &LAB_0062e309;
  FUN_004043ac(local_28,in_stack_ffffff70,puVar1);
  return;
}

