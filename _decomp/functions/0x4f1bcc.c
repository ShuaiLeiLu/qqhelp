// rea decompile_all
// name: FUN_004f1bcc
// address: 0x4f1bcc
// body: available
// range: 0x4f1bcc-0x4f1dff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f1bed (push 0x4f1e00 followed by fs-segment stack chaining); handler 0x4f1e00 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f1bcc(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_1c = 0;
  puStack_3c = &LAB_004f1e00;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_c = 0;
  local_10 = 0;
  iVar5 = *(int *)(param_1 + 4);
  local_8 = param_2;
  FUN_00407b64(0,0,0,param_2,0);
  iVar3 = FUN_004f1b90(param_1);
  local_18 = FUN_004f1b68(param_1);
  if ((iVar3 < 1) || (FUN_0045a1b0(*(undefined4 *)(param_1 + 4),&local_1c), local_1c == 0)) {
    iVar4 = 0;
  }
  else {
    iVar4 = 1;
  }
  iVar4 = (*(int *)(*(int *)(param_1 + 4) + 0x48) - iVar3) -
          iVar4 * *(int *)(*(int *)(param_1 + 4) + 0x174);
  FUN_004f1f78(param_1,&local_24);
  local_14 = iVar4 - local_24 >> 1;
  if (local_14 < 0) {
    local_14 = local_14 + (uint)((iVar4 - local_24 & 1U) != 0);
  }
  if ((local_18 < 1) || (FUN_0045a1b0(iVar5,&local_28), local_28 == 0)) {
    iVar4 = 0;
  }
  else {
    iVar4 = 1;
  }
  iVar6 = (*(int *)(iVar5 + 0x4c) - local_18) - iVar4 * *(int *)(iVar5 + 0x174);
  FUN_004f1f78(param_1,&local_24);
  iVar4 = iVar6 - local_20 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((iVar6 - local_20 & 1U) != 0);
  }
  cVar2 = *(char *)(iVar5 + 0x173);
  if (cVar2 == '\0') {
    local_c = *(int *)(iVar5 + 0x17c);
    if (local_c == -1) {
      local_c = local_14;
    }
    uVar7 = *(int *)(iVar5 + 0x4c) - local_18;
    local_10 = (int)uVar7 >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((uVar7 & 1) != 0);
    }
  }
  else if (cVar2 == '\x01') {
    if (*(int *)(iVar5 + 0x17c) == -1) {
      local_c = (*(int *)(iVar5 + 0x48) - local_14) - iVar3;
    }
    else {
      local_c = (*(int *)(iVar5 + 0x48) - iVar3) - *(int *)(iVar5 + 0x17c);
    }
    iVar4 = FUN_004f1b68(param_1);
    uVar7 = *(int *)(iVar5 + 0x4c) - iVar4;
    local_10 = (int)uVar7 >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((uVar7 & 1) != 0);
    }
  }
  else if (cVar2 == '\x02') {
    uVar7 = *(int *)(iVar5 + 0x48) - iVar3;
    local_c = (int)uVar7 >> 1;
    if (local_c < 0) {
      local_c = local_c + (uint)((uVar7 & 1) != 0);
    }
    if (*(int *)(iVar5 + 0x17c) == -1) {
      local_10 = iVar4;
    }
    else {
      local_10 = *(int *)(iVar5 + 0x17c);
    }
  }
  else if (cVar2 == '\x03') {
    uVar7 = *(int *)(iVar5 + 0x48) - iVar3;
    local_c = (int)uVar7 >> 1;
    if (local_c < 0) {
      local_c = local_c + (uint)((uVar7 & 1) != 0);
    }
    if (*(int *)(iVar5 + 0x17c) == -1) {
      local_10 = (*(int *)(iVar5 + 0x4c) - iVar4) - local_18;
    }
    else {
      local_10 = (*(int *)(iVar5 + 0x4c) - local_18) - *(int *)(iVar5 + 0x17c);
    }
  }
  iVar5 = FUN_004f1848(param_1);
  if ((iVar5 == 2) &&
     ((cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x1c),0), cVar2 == '\0' ||
      ((iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x1c)), iVar5 != 0 &&
       (iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x1c)),
       *(char *)(*(int *)(iVar5 + 0xbc) + 5) != '\0')))))) {
    local_c = local_c + 1;
    local_10 = local_10 + 1;
  }
  FUN_00407b64(local_c,local_10,local_c + iVar3,local_8,local_10 + local_18);
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_004f1e07;
  puStack_3c = (undefined1 *)0x4f1df7;
  FUN_004052dc(&local_28,uStack_40,puVar1);
  puStack_3c = (undefined1 *)0x4f1dff;
  FUN_004052dc(&local_1c);
  return;
}

