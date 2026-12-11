// rea decompile_all
// name: FUN_00402738
// address: 0x402738
// body: available
// range: 0x402738-0x4028fe inclusive
// range: 0x402906-0x40290d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x40277b (push 0x4028ff followed by fs-segment stack chaining); handler 0x4028ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00402738(int param_1)

{
  uint uVar1;
  char cVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  uint *local_c;
  
  DAT_007885c8 = 0;
  if ((DAT_007885c4 == '\0') && (cVar2 = FUN_00401d30(), cVar2 == '\0')) {
    DAT_007885c8 = 8;
    return 8;
  }
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (DAT_0078804d != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_007885cc);
  }
  local_c = (uint *)(param_1 + -4);
  uVar5 = *local_c;
  if ((uVar5 & 2) == 0) {
    DAT_007885c8 = 9;
    goto LAB_004028d6;
  }
  _DAT_007885b4 = _DAT_007885b4 + -1;
  _DAT_007885b8 = _DAT_007885b8 - ((uVar5 & 0x7ffffffc) - 4);
  if ((uVar5 & 1) != 0) {
    uVar1 = *(uint *)(param_1 + -8);
    if (((int)uVar1 < 0xc) || ((uVar1 & 0x80000003) != 0)) {
      DAT_007885c8 = 10;
      goto LAB_004028d6;
    }
    local_c = (uint *)((int)local_c - uVar1);
    if (uVar1 != local_c[2]) {
      DAT_007885c8 = 10;
      goto LAB_004028d6;
    }
    uVar5 = uVar5 + uVar1;
    FUN_00401f08(local_c);
  }
  uVar5 = uVar5 & 0x7ffffffc;
  puVar3 = (uint *)((int)local_c + uVar5);
  if (puVar3 == DAT_00788620) {
    DAT_00788620 = (uint *)((int)DAT_00788620 - uVar5);
    DAT_0078861c = DAT_0078861c + uVar5;
    if (0x3c00 < DAT_0078861c) {
      FUN_004022d4();
    }
    FUN_00404cfc();
    return 0;
  }
  if ((*puVar3 & 2) == 0) {
    if (((puVar3[1] == 0) || (*puVar3 == 0)) || ((int)puVar3[2] < 0xc)) {
      DAT_007885c8 = 0xb;
      goto LAB_004028d6;
    }
    uVar5 = uVar5 + puVar3[2];
    FUN_00401f08(puVar3);
  }
  else {
    if ((*puVar3 & 0x7ffffffc) < 4) {
      DAT_007885c8 = 0xb;
      goto LAB_004028d6;
    }
    *puVar3 = *puVar3 | 1;
  }
  FUN_004021dc(local_c,uVar5);
LAB_004028d6:
  uVar4 = 0;
  *in_FS_OFFSET = uStack_24;
  if (DAT_0078804d != '\0') {
    uStack_24 = 0x4028fe;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_007885cc);
  }
  return uVar4;
}

