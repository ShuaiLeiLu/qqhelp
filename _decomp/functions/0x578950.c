// rea decompile_all
// name: FUN_00578950
// address: 0x578950
// body: available
// range: 0x578950-0x578b3b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x57896d (push 0x578b3c followed by fs-segment stack chaining); handler 0x578b3c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00578950(int *param_1,LPRECT param_2)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 auStackY_17f9 [1516];
  undefined4 uVar9;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  LONG local_1d;
  undefined4 auStack_19 [3];
  byte local_d;
  int local_c;
  undefined4 local_8;
  
  bVar8 = 0;
  puStack_34 = (undefined1 *)((int)auStack_19 + 0x15);
  local_24 = 0;
  puStack_38 = &LAB_00578b3c;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  FUN_005770bc(param_1,param_2);
  if ((char)param_1[0x91] != '\0') {
    cVar2 = (**(code **)(*param_1 + 0xdc))();
    if (cVar2 == '\0') {
      OffsetRect(param_2,-1,-1);
    }
    else {
      OffsetRect(param_2,-1,0);
    }
  }
  (**(code **)(*param_1 + 0x13c))(param_1,&local_c);
  cVar2 = FUN_004045b4(param_1);
  if ((cVar2 == '\0') || (*(char *)((int)param_1 + 0x26d) != '\0')) {
    local_d = *(byte *)((int)param_1 + 0x26d);
  }
  else {
    local_d = 1;
  }
  iVar4 = param_1[0x9c];
  if (iVar4 < 0) {
    FUN_00436dcc(param_1[0x82],param_1[0x1a]);
    puVar6 = (undefined4 *)((int)param_2 + (uint)bVar8 * -8 + 4);
    local_1d = param_2->left;
    puVar7 = puVar6 + (uint)bVar8 * -2 + 1;
    auStack_19[(uint)bVar8 * -2] = *puVar6;
    auStack_19[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] = *puVar7;
    (auStack_19 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
         puVar7[(uint)bVar8 * -2 + 1];
    uVar9 = 0x455;
    FUN_0045a1b0(param_1,&local_24);
    iVar4 = FUN_00574480(param_1[0x82],local_24,&local_1d,uVar9);
    if (local_d == 1) {
      param_2->left = param_2->right - local_c;
    }
    else if (local_d == 2) {
      uVar3 = param_1[0x13] - (local_8 + iVar4 + param_1[0x9e]);
      iVar4 = (int)uVar3 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
      }
      param_2->top = iVar4;
    }
    else if (local_d == 3) {
      uVar3 = param_1[0x13] - (local_8 + iVar4 + param_1[0x9e]);
      iVar5 = (int)uVar3 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar3 & 1) != 0);
      }
      param_2->top = param_2->top + iVar4 + iVar5;
    }
  }
  else if (local_d == 0) {
    param_2->left = param_2->left + iVar4;
  }
  else if (local_d == 1) {
    param_2->left = (param_2->right - iVar4) - local_c;
  }
  else if (local_d == 2) {
    param_2->top = param_2->top + iVar4;
  }
  else if (local_d == 3) {
    param_2->top = (param_2->bottom - iVar4) - local_8;
  }
  if (local_d < 2) {
    uVar3 = ((param_2->bottom - param_2->top) - local_8) + 1;
    iVar4 = (int)uVar3 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
    }
    param_2->top = param_2->top + iVar4;
  }
  else {
    uVar3 = ((param_2->right - param_2->left) - local_c) + 1;
    iVar4 = (int)uVar3 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar3 & 1) != 0);
    }
    param_2->left = param_2->left + iVar4;
  }
  param_2->right = param_2->left + local_c;
  param_2->bottom = param_2->top + local_8;
  if ((char)param_1[0x91] != '\0') {
    cVar2 = (**(code **)(*param_1 + 0xdc))();
    if (cVar2 == '\0') {
      OffsetRect(param_2,1,1);
    }
    else {
      OffsetRect(param_2,2,0);
    }
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00578b43;
  puStack_38 = (undefined1 *)0x578b3b;
  FUN_004052dc(&local_24,uStack_3c,puVar1);
  return;
}

