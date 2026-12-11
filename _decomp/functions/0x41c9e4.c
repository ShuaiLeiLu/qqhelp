// rea decompile_all
// name: FUN_0041c9e4
// address: 0x41c9e4
// body: available
// range: 0x41c9e4-0x41ca8e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041c9e4(undefined2 *param_1)

{
  int iVar1;
  undefined2 extraout_var;
  VARIANTARG *pVVar2;
  undefined2 *puVar3;
  uint uVar4;
  VARIANTARG local_14;
  
  VariantInit(&local_14);
  uVar4 = 3;
  pVVar2 = &local_14;
  puVar3 = param_1;
  iVar1 = (**(code **)PTR_DAT_007873c0)();
  if (iVar1 != 0) {
    iVar1 = (**(code **)PTR_DAT_007873c0)();
    if (iVar1 == 0) {
      uVar4 = FUN_004034f4();
    }
    else if (iVar1 == -0x7ffdfffb) {
      uVar4 = FUN_0041d244(param_1);
      uVar4 = uVar4 & 0x7f;
    }
    else {
      FUN_0041b090(iVar1,CONCAT22(extraout_var,*param_1),0x14,pVVar2,puVar3);
      uVar4 = 0;
    }
  }
  return uVar4;
}

