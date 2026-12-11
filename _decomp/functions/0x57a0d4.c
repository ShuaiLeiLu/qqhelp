// rea decompile_all
// name: FUN_0057a0d4
// address: 0x57a0d4
// body: available
// range: 0x57a0d4-0x57a19d inclusive
// range: 0x57a1c4-0x57a1e8 inclusive
// range: 0x57a1f0-0x57a1f6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x57a0fe (push 0x57a1e9 followed by fs-segment stack chaining); handler 0x57a1e9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x57a172 (push 0x57a19e followed by fs-segment stack chaining); handler 0x57a19e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0057a0d4(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int local_c;
  undefined1 local_8 [4];
  
  puStack_20 = (undefined1 *)0x57a0eb;
  cVar2 = FUN_004ae1f4(*(undefined4 *)(param_1 + 8));
  if (cVar2 == '\0') {
    return;
  }
  puStack_24 = &LAB_0057a1e9;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_10 = *(int *)(*(int *)(param_1 + 0x40) + 8);
  puStack_20 = local_8 + 4;
  if (-1 < local_10 + -1) {
    local_c = 0;
    puStack_20 = local_8 + 4;
    do {
      puStack_2c = (undefined1 *)0x57a12c;
      FUN_00428d5c(*(undefined4 *)(param_1 + 0x40),local_c);
      puStack_2c = (undefined1 *)0x57a131;
      cVar2 = FUN_0057a8c8();
      if (cVar2 != '\0') {
        puStack_2c = (undefined1 *)0x57a147;
        FUN_00428d5c(*(undefined4 *)(param_1 + 0x40),local_c);
        puStack_2c = (undefined1 *)0x57a14c;
        FUN_0057a990();
        puStack_2c = (undefined1 *)0x57a15a;
        uVar3 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x40),local_c);
        puStack_2c = (undefined1 *)0x57a167;
        FUN_00428b94(*(undefined4 *)(param_1 + 0x44),uVar3);
        puStack_30 = &LAB_0057a19e;
        uStack_34 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_34;
        puStack_2c = local_8 + 4;
        uVar3 = FUN_0057a1fc(PTR_PTR_00579528,1,param_1);
        FUN_00428ec0(*(undefined4 *)(param_1 + 0x40),local_c,uVar3);
        *in_FS_OFFSET = uStack_34;
      }
      local_c = local_c + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = local_28;
  puStack_20 = (undefined1 *)0x57a1f0;
  puStack_24 = (undefined1 *)0x57a1e8;
  FUN_004ae1e8(*(undefined4 *)(param_1 + 8),local_28,puVar1);
  return;
}

