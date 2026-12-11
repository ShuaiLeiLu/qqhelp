// rea decompile_all
// name: FUN_00765aac
// address: 0x765aac
// body: available
// range: 0x765aac-0x765b0d inclusive
// range: 0x765b18-0x765b1e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765ac1 (push 0x765b0e followed by fs-segment stack chaining); handler 0x765b0e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00765aac(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  float10 fVar2;
  undefined2 extraout_var;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = &LAB_00765b0e;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if ((*(int *)(param_3 + 0xc) != 0) &&
     (iVar1 = *(int *)(*(int *)(param_3 + 0xc) + 0xa8), iVar1 != 0)) {
    FUN_006cee98(PTR_DAT_006cc754);
    fVar2 = (float10)*(double *)(iVar1 + 0x50);
    if (in_ST0 < fVar2 || (in_ST0 == fVar2) != 0) {
      uVar3 = FUN_00408b74(CONCAT31((int3)(CONCAT22(extraout_var,
                                                    (ushort)(in_ST0 < fVar2) << 8 |
                                                    (ushort)(NAN(in_ST0) || NAN(fVar2)) << 10 |
                                                    (ushort)(in_ST0 == fVar2) << 0xe) >> 8),0xa0),
                           0xaa,0xff);
      FUN_0043652c(*(undefined4 *)(*(int *)(param_2 + 0x210) + 0x14),uVar3);
    }
  }
  *in_FS_OFFSET = uStack_1c;
  return;
}

