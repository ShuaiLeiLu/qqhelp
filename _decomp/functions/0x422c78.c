// rea decompile_all
// name: FUN_00422c78
// address: 0x422c78
// body: available
// range: 0x422c78-0x422ea7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x422cb6 (push 0x422ed5 followed by fs-segment stack chaining); handler 0x422ed5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x422cd8 (push 0x422ea8 followed by fs-segment stack chaining); handler 0x422ea8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00422c78(int param_1,char param_2,ushort param_3)

{
  int iVar1;
  int iVar2;
  ushort extraout_CX;
  undefined1 extraout_DL;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uStack_178;
  undefined4 uStack_16c;
  undefined1 *puStack_168;
  undefined1 *puStack_164;
  undefined4 local_144;
  undefined1 local_140 [256];
  undefined4 local_40;
  undefined1 local_3c;
  uint local_38;
  undefined1 local_34;
  undefined1 *local_30;
  undefined1 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  uint local_14;
  undefined1 local_10;
  ushort local_c;
  undefined1 local_9;
  undefined4 local_8;
  
  local_144 = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_9 = 0;
  local_c = param_3;
  if (param_2 != '\0') {
    puStack_164 = (undefined1 *)0x422ca1;
    param_1 = FUN_00404724();
    local_c = extraout_CX;
    local_9 = extraout_DL;
  }
  puStack_168 = &LAB_00422ed5;
  uStack_16c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_16c;
  puStack_164 = local_140 + 0x13c;
  local_8 = param_1;
  FUN_0040437c(param_1,0);
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078abd8);
  uStack_178 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_178;
  iVar3 = local_c - 0x100;
  if ((iVar3 < 0) || (local_c < 0x10f)) {
    local_1c = *(undefined4 *)PTR_PTR_0078756c;
    local_18 = 0xb;
    local_14 = (uint)local_c;
    local_10 = 0;
    FUN_004077e0(PTR_PTR_00786b3c,&local_20,0,1,&local_1c);
    FUN_0041251c(PTR_DAT_0040c27c,1,local_20);
    FUN_00404c50();
  }
  iVar1 = FUN_00406858(DAT_0078abd4);
  if (iVar1 <= iVar3) {
    iVar2 = (iVar3 / 0xf + 1) * 0xf;
    if (0x7ff < iVar2) {
      FUN_004077e0(PTR_PTR_007868d0,&local_24);
      FUN_004124e0(PTR_DAT_0040c27c,1,local_24);
      FUN_00404c50();
    }
    FUN_00406a34(&DAT_0078abd4,PTR_DAT_00422a98,1,iVar2);
    iVar2 = FUN_00406858(DAT_0078abd4);
    if (iVar1 <= iVar2 + -1) {
      iVar2 = ((iVar2 + -1) - iVar1) + 1;
      do {
        *(undefined4 *)(DAT_0078abd4 + iVar1 * 4) = 0;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  iVar1 = *(int *)(DAT_0078abd4 + iVar3 * 4);
  if (iVar1 != 0) {
    if (iVar1 == DAT_00776134) {
      local_1c = *(undefined4 *)PTR_PTR_0078756c;
      local_18 = 0xb;
      local_14 = (uint)local_c;
      local_10 = 0;
      puVar5 = &local_1c;
      uVar4 = 1;
      FUN_004077e0(PTR_PTR_00786d6c,&local_28);
      FUN_0041251c(PTR_DAT_0040c27c,1,local_28,uVar4,puVar5);
      FUN_00404c50();
    }
    else {
      local_40 = *(undefined4 *)PTR_PTR_0078756c;
      local_3c = 0xb;
      local_38 = (uint)local_c;
      local_34 = 0;
      FUN_004042fc(**(undefined4 **)(DAT_0078abd4 + iVar3 * 4),local_140);
      local_30 = local_140;
      local_2c = 4;
      puVar5 = &local_40;
      uVar4 = 2;
      FUN_004077e0(PTR_PTR_00786634,&local_144);
      FUN_0041251c(PTR_DAT_0040c27c,1,local_144,uVar4,puVar5);
      FUN_00404c50();
    }
  }
  *(int *)(DAT_0078abd4 + iVar3 * 4) = local_8;
  *(ushort *)(local_8 + 4) = local_c;
  *in_FS_OFFSET = uStack_178;
  uStack_178 = 0x422ea7;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0078abd8);
  return;
}

