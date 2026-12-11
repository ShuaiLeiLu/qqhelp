// rea decompile_all
// name: FUN_005a5e48
// address: 0x5a5e48
// body: available
// range: 0x5a5e48-0x5a5f1f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a5e48(int param_1,undefined4 *param_2,int param_3,int param_4,char param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int local_c;
  undefined4 *local_8;
  
  local_c = param_3;
  if (param_3 < 0) {
    local_c = *(int *)(param_1 + 0x20);
  }
  local_8 = param_2;
  uVar1 = FUN_0059861c(param_4,0);
  if (0 < local_c) {
    FUN_005a5c08(param_1,&local_c,uVar1);
    if (param_5 == '\0') {
      iVar2 = 0;
      iVar3 = FUN_00406858(*local_8);
      if (iVar3 < local_c) {
        FUN_00406a34(local_8,PTR_DAT_005952f4,1,local_c);
      }
    }
    else {
      iVar2 = FUN_00406858(*local_8);
      FUN_00406a34(local_8,PTR_DAT_005952f4,1,local_c + iVar2);
    }
    if (param_4 < 0) {
      FUN_00597850(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0x14),local_8,local_c,
                   iVar2);
      FUN_005a6014(param_1,local_c);
    }
    else {
      FUN_00597850(*(undefined4 *)(param_1 + 4),param_4,local_8,local_c,iVar2);
    }
  }
  return;
}

