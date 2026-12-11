// rea decompile_all
// name: FUN_004f2414
// address: 0x4f2414
// body: available
// range: 0x4f2414-0x4f254d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f2414(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  char *local_44;
  int local_40;
  char *local_3c;
  int local_38;
  undefined1 local_34 [40];
  
  local_44 = "hX%O";
  FUN_004f2b28(param_1,&local_40);
  local_44 = s_SLIDERCHANNEL_004f2558;
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar3 = FUN_00566f04(uVar2,*(undefined4 *)(param_1 + 0x7c),s_TRACKBAR_004f2570);
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  cVar1 = FUN_005606c0(uVar2,iVar3);
  if (cVar1 != '\0') {
    cVar1 = FUN_004f2298(param_1);
    if (cVar1 == '\0') {
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar4 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + iVar3 * 0x38);
      iVar5 = FUN_0055aa68(&local_44,0);
      uVar6 = iVar5 - (iVar4 + -1);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      local_40 = local_40 + iVar5;
      local_38 = iVar4 + -1 + local_40;
    }
    else {
      iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar4 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + iVar3 * 0x38);
      iVar5 = FUN_0055aa54(&local_44,0);
      uVar6 = iVar5 - (iVar4 + -1);
      iVar5 = (int)uVar6 >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((uVar6 & 1) != 0);
      }
      local_44 = local_44 + iVar5;
      local_3c = local_44 + iVar4 + -1;
    }
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,local_34);
    iVar4 = *(int *)(param_1 + 0x6c);
    iVar5 = FUN_0056d940(iVar4);
    iVar3 = *(int *)(iVar5 + 0x788c) + iVar3 * 0x38;
    uVar6 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x6c));
    FUN_00523da0(*(undefined4 *)(iVar4 + 0x4c),&local_44,local_34,1,uVar6 & 0x7f,iVar3);
  }
  cVar1 = FUN_004f2298(param_1);
  if (cVar1 == '\0') {
    FUN_004f2b74(param_1);
  }
  else {
    FUN_004f2ca8(param_1);
  }
  return;
}

