// rea decompile_all
// name: FUN_005901b4
// address: 0x5901b4
// body: available
// range: 0x5901b4-0x59026a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x590208 (push 0x59026b followed by fs-segment stack chaining); handler 0x59026b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005901b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,
                 undefined4 param_5,int param_6,undefined4 param_7,byte param_8)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  for (iVar3 = param_4; -1 < iVar3; iVar3 = iVar3 + -1) {
  }
  for (iVar3 = param_6; -1 < iVar3; iVar3 = iVar3 + -1) {
  }
  uStack_1c = (undefined1 *)0x5901f5;
  local_c = param_3;
  local_8 = param_2;
  FUN_0040578c(param_2);
  uStack_1c = (undefined1 *)0x5901fd;
  FUN_0040578c(local_c);
  puStack_20 = &LAB_0059026b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = (int *)(**(code **)((&PTR_LAB_0077f1a0)[param_8] + 0x60))
                            ((&PTR_LAB_0077f1a0)[param_8],1,param_1);
  (**(code **)(*piVar2 + 0x1c))(piVar2,local_8);
  (**(code **)(*piVar2 + 0x20))(piVar2,local_c);
  FUN_0058918c(piVar2,(int)register0x00000010 + -0x18,param_6);
  FUN_0058ac04(piVar2,(int)register0x00000010 + -0x18,param_4);
  puVar1 = uStack_1c;
  *in_FS_OFFSET = uStack_24;
  uStack_1c = &LAB_00590272;
  puStack_20 = (undefined1 *)0x59026a;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

