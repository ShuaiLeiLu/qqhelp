// rea decompile_all
// name: FUN_00423744
// address: 0x423744
// body: available
// range: 0x423744-0x4237fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x423766 (push 0x42381a followed by fs-segment stack chaining); handler 0x42381a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x423782 (push 0x4237fd followed by fs-segment stack chaining); handler 0x4237fd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00423744(undefined4 param_1,int *param_2)

{
  undefined4 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_138;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  undefined1 local_114 [256];
  undefined4 local_14;
  undefined1 local_d;
  int *local_c;
  undefined4 local_8;
  
  puStack_124 = local_114 + 0x110;
  local_14 = 0;
  puStack_128 = &LAB_0042381a;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  local_d = 0;
  local_c = param_2;
  local_8 = param_1;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0078abd8);
  uStackY_138 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_138;
  iVar3 = FUN_00406860(DAT_0078abd4);
  if (-1 < iVar3) {
    iVar3 = iVar3 + 1;
    iVar4 = 0;
    do {
      puVar1 = *(undefined4 **)(DAT_0078abd4 + iVar4 * 4);
      if ((puVar1 != (undefined4 *)0x0) && (puVar1 != DAT_00776134)) {
        FUN_004042fc(*puVar1,local_114);
        FUN_00405540(&local_14,local_114);
        cVar2 = FUN_0040c954(local_14,local_8);
        if (cVar2 != '\0') {
          *local_c = (int)puVar1;
          local_d = 1;
          break;
        }
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStackY_138;
  uStackY_138 = 0x4237fc;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0078abd8);
  return;
}

