// rea decompile_all
// name: FUN_0040258c
// address: 0x40258c
// body: available
// range: 0x40258c-0x402727 inclusive
// range: 0x40272f-0x402736 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4025c4 (push 0x402728 followed by fs-segment stack chaining); handler 0x402728 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_0040258c(int param_1)

{
  uint *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  
  if (((DAT_007885c4 == '\0') && (cVar2 = FUN_00401d30(), cVar2 == '\0')) || (0x7ffffff8 < param_1))
  {
    return (uint *)0x0;
  }
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (DAT_0078804d != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_007885cc);
  }
  puVar5 = DAT_00788620;
  uVar6 = param_1 + 7U & 0xfffffffc;
  if ((int)uVar6 < 0xc) {
    uVar6 = 0xc;
  }
  if ((int)uVar6 < 0x1001) {
    uVar3 = uVar6;
    if ((int)uVar6 < 0) {
      uVar3 = uVar6 + 3;
    }
    iVar4 = (int)uVar3 >> 2;
    puVar1 = *(uint **)(DAT_00788624 + -0xc + iVar4 * 4);
    if (puVar1 != (uint *)0x0) {
      *(uint *)((int)puVar1 + uVar6) = *(uint *)((int)puVar1 + uVar6) & 0xfffffffe;
      puVar5 = (uint *)puVar1[1];
      if (puVar5 == puVar1) {
        *(undefined4 *)(DAT_00788624 + -0xc + iVar4 * 4) = 0;
      }
      else {
        *(uint **)(DAT_00788624 + -0xc + iVar4 * 4) = puVar5;
        uVar3 = *puVar1;
        *(uint **)(uVar3 + 4) = puVar5;
        *puVar5 = uVar3;
      }
      *puVar1 = puVar1[2] | 2;
      _DAT_007885b4 = _DAT_007885b4 + 1;
      _DAT_007885b8 = _DAT_007885b8 + (uVar6 - 4);
      FUN_00404cfc();
      return puVar1 + 1;
    }
  }
  if (DAT_0078861c < (int)uVar6) {
    FUN_00402444(uVar6);
    puVar5 = (uint *)0x0;
    *in_FS_OFFSET = uStack_28;
    if (DAT_0078804d != '\0') {
      uStack_28 = 0x402727;
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_007885cc);
    }
    return puVar5;
  }
  DAT_0078861c = DAT_0078861c - uVar6;
  if (DAT_0078861c < 0xc) {
    uVar6 = uVar6 + DAT_0078861c;
    DAT_0078861c = 0;
  }
  DAT_00788620 = (uint *)((int)DAT_00788620 + uVar6);
  *puVar5 = uVar6 | 2;
  _DAT_007885b4 = _DAT_007885b4 + 1;
  _DAT_007885b8 = _DAT_007885b8 + (uVar6 - 4);
  FUN_00404cfc();
  return puVar5 + 1;
}

