// rea decompile_all
// name: FUN_0062cd80
// address: 0x62cd80
// body: available
// range: 0x62cd80-0x62ce6e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62cdac (push 0x62ce6f followed by fs-segment stack chaining); handler 0x62ce6f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062cd80(int param_1,short param_2,char param_3,undefined4 param_4)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_2c = (undefined1 *)0x62cd9e;
  iVar3 = FUN_0040c77c(param_2 + 3);
  puStack_30 = &LAB_0062ce6f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  cVar1 = *PTR_DAT_0078765c;
  local_c = 0;
  iVar5 = 0;
  puStack_2c = local_8 + 4;
  while (0 < param_2) {
    uVar4 = FUN_0062cd04(*(byte *)(param_1 + iVar5) >> 4);
    if (0 < param_2) {
      FUN_0062cd04(CONCAT31((int3)((uint)uVar4 >> 8),*(undefined1 *)(param_1 + iVar5)) & 0xffffff0f)
      ;
    }
    iVar5 = iVar5 + 1;
  }
  while (((('\0' < param_3 && (param_3 < '\0')) && (1 < local_c)) &&
         (*(char *)(iVar3 + -1 + local_c) == '0'))) {
    local_c = local_c + -1;
    *(undefined1 *)(iVar3 + local_c) = 0;
  }
  if (*(char *)(iVar3 + -1 + local_c) == cVar1) {
    local_c = local_c + -1;
  }
  *(undefined1 *)(iVar3 + local_c) = 0;
  FUN_004053cc(param_4,iVar3,local_c);
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0062ce76;
  puStack_30 = (undefined1 *)0x62ce6e;
  FUN_00402f10(iVar3,param_2 + 2,puVar2);
  return;
}

