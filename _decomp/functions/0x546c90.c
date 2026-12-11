// rea decompile_all
// name: FUN_00546c90
// address: 0x546c90
// body: available
// range: 0x546c90-0x546d90 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x546cbc (push 0x546d91 followed by fs-segment stack chaining); handler 0x546d91 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00546c90(UINT param_1,undefined4 param_2,undefined4 param_3,UINT param_4,int param_5)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined4 local_110;
  undefined4 local_10c;
  CHAR local_108 [256];
  undefined4 local_8;
  
  puStack_120 = local_108 + 0x104;
  local_110 = 0;
  local_10c = 0;
  puStack_124 = &LAB_00546d91;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_128;
  local_8 = param_2;
  iVar2 = GetMenuStringA(*(HMENU *)(param_5 + -8),param_1,local_108,0xff,param_4);
  if (iVar2 != 0) {
    FUN_0040554c(&local_10c,local_108,0x100);
    iVar2 = FUN_004058e0(&DAT_00546dac,local_10c);
    if (iVar2 == 0) {
      FUN_004052dc(param_3);
    }
    else {
      FUN_0040554c(&local_110,local_108,0x100,param_3);
      FUN_004057fc(local_110,iVar2 + 1,0x100 - iVar2,param_3);
      FUN_0040de20(local_108,local_108,iVar2 + -1);
    }
    FUN_0040554c(local_8,local_108,0x100);
  }
  puVar1 = puStack_120;
  *in_FS_OFFSET = uStack_128;
  puStack_120 = &LAB_00546d98;
  puStack_124 = (undefined1 *)0x546d90;
  FUN_00405300(&local_110,2,puVar1);
  return;
}

