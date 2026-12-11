// rea decompile_all
// name: FUN_005011f4
// address: 0x5011f4
// body: available
// range: 0x5011f4-0x5014db inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x501215 (push 0x5014dc followed by fs-segment stack chaining); handler 0x5014dc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005011f4(int *param_1,char param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined1 local_40 [8];
  int local_38;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_50 = local_40 + 0x3c;
  local_30 = 0;
  puStack_54 = &LAB_005014dc;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_10 = 0;
  iVar7 = 0;
  local_c = param_3;
  local_5 = param_2;
  FUN_00407b64(0,0,0,param_3,0);
  local_24 = (**(code **)(*param_1 + 0x9c))();
  iVar3 = (**(code **)(*param_1 + 0x98))();
  FUN_005021ac(param_1,&local_2c);
  local_20 = FUN_00500fbc(param_1);
  if (*(char *)((int)param_1 + 0x1ca) == '\x02') {
    if (*(short *)((int)param_1 + 0x122) == 0) {
      local_14 = 0;
      local_18 = 0x10;
    }
    else {
      local_14 = 0x10;
      local_18 = 0;
    }
  }
  else {
    local_14 = 0;
    local_18 = 0;
  }
  if ((((char)param_1[0x72] == '\0') || (iVar3 < 1)) ||
     (FUN_0045a1b0(param_1,&local_30), local_30 == 0)) {
    local_1c = 0;
  }
  else {
    local_1c = 1;
  }
  local_1c = local_1c * param_1[0x5d];
  uVar5 = ((((param_1[0x12] - local_14) - local_18) - iVar3) - local_1c) - local_2c;
  iVar6 = (int)uVar5 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
  }
  iVar6 = iVar6 - local_20;
  uVar5 = ((param_1[0x13] - local_24) - local_1c) - local_28;
  iVar4 = (int)uVar5 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
  }
  cVar2 = *(char *)((int)param_1 + 0x173);
  if (cVar2 == '\0') {
    cVar2 = *(char *)((int)param_1 + 0x1c9);
    if (cVar2 == '\0') {
      local_10 = local_20;
    }
    else if (cVar2 == '\x01') {
      local_10 = iVar6 * 2 + local_20;
    }
    else if (cVar2 == '\x02') {
      local_10 = iVar6 + local_20;
    }
    iVar7 = param_1[0x13] - local_24 >> 1;
    if (iVar7 < 0) {
      iVar7 = iVar7 + (uint)((param_1[0x13] - local_24 & 1U) != 0);
    }
  }
  else if (cVar2 == '\x01') {
    cVar2 = *(char *)((int)param_1 + 0x1c9);
    if (cVar2 == '\0') {
      FUN_0050061c(param_1,CONCAT31((int3)((uint)iVar6 >> 8),1),local_40);
      local_10 = local_38 + local_1c;
      iVar7 = param_1[0x13] - local_24 >> 1;
      if (iVar7 < 0) {
        iVar7 = iVar7 + (uint)((param_1[0x13] - local_24 & 1U) != 0);
      }
      iVar6 = (**(code **)(*param_1 + 0xa4))();
      if (iVar6 == 2) {
        local_10 = local_10 + -1;
      }
    }
    else if (cVar2 == '\x01') {
      local_10 = (((param_1[0x12] - local_14) - local_18) - iVar3) - local_20;
      iVar7 = param_1[0x13] - local_24 >> 1;
      if (iVar7 < 0) {
        iVar7 = iVar7 + (uint)((param_1[0x13] - local_24 & 1U) != 0);
      }
    }
    else if (cVar2 == '\x02') {
      uVar5 = (((param_1[0x12] - local_14) - local_18) - iVar3) + local_1c + local_2c;
      local_10 = (int)uVar5 >> 1;
      if (local_10 < 0) {
        local_10 = local_10 + (uint)((uVar5 & 1) != 0);
      }
      iVar7 = param_1[0x13] - local_24 >> 1;
      if (iVar7 < 0) {
        iVar7 = iVar7 + (uint)((param_1[0x13] - local_24 & 1U) != 0);
      }
    }
  }
  else if (cVar2 == '\x02') {
    uVar5 = ((param_1[0x12] - local_14) - local_18) - iVar3;
    local_10 = (int)uVar5 >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((uVar5 & 1) != 0);
    }
    local_10 = local_10 + 1;
    iVar7 = local_20 + (iVar4 - local_20);
  }
  else if (cVar2 == '\x03') {
    uVar5 = ((param_1[0x12] - local_14) - local_18) - iVar3;
    local_10 = (int)uVar5 >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((uVar5 & 1) != 0);
    }
    local_10 = local_10 + 1;
    iVar7 = ((param_1[0x13] - local_20) - (iVar4 - local_20)) - local_24;
  }
  if (((local_5 != '\0') && (iVar6 = (**(code **)(*param_1 + 0xa4))(), iVar6 == 2)) &&
     ((cVar2 = FUN_0056e41c(param_1[0x66],0), cVar2 == '\0' ||
      ((iVar6 = FUN_0056d940(param_1[0x66]), iVar6 != 0 &&
       (iVar6 = FUN_0056d940(param_1[0x66]), *(char *)(*(int *)(iVar6 + 0xbc) + 5) != '\0')))))) {
    local_10 = local_10 + 1;
    iVar7 = iVar7 + 1;
  }
  FUN_00407b64(local_10,iVar7,local_10 + iVar3,local_c,local_24 + iVar7);
  if (*(char *)((int)param_1 + 0x1e2) != '\0') {
    iVar3 = FUN_0055aa68(local_c,0);
    FUN_00407c24(local_c,0,-iVar3 / 6);
  }
  puVar1 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_005014e3;
  puStack_54 = (undefined1 *)0x5014db;
  FUN_004052dc(&local_30,uStack_58,puVar1);
  return;
}

