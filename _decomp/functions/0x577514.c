// rea decompile_all
// name: FUN_00577514
// address: 0x577514
// body: available
// range: 0x577514-0x57761a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00577514(int *param_1,char param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  
  iVar1 = *param_1;
  iVar2 = param_1[1];
  iVar3 = param_1[2];
  iVar4 = param_1[3];
  piVar6 = (int *)(param_4 + -4);
  if (param_2 == '\0') {
    if (*(int *)(*piVar6 + 0x70) == -0xfffff1) {
      uVar5 = FUN_00573160(0xff000010,0x1e);
    }
    else {
      uVar5 = FUN_00573124(*(int *)(*piVar6 + 0x70),0x50);
    }
  }
  else {
    uVar5 = *(undefined4 *)(*piVar6 + 0x260);
  }
  FUN_0043624c(*(undefined4 *)(*(int *)(*piVar6 + 0x208) + 0x10),uVar5);
  FUN_004369e4(*(undefined4 *)(*piVar6 + 0x208),iVar1,iVar2 + 1);
  FUN_00436984(*(undefined4 *)(*piVar6 + 0x208),iVar1,iVar4 + -1);
  FUN_004369e4(*(undefined4 *)(*piVar6 + 0x208),iVar1 + 1,iVar2);
  FUN_00436984(*(undefined4 *)(*piVar6 + 0x208),iVar3 + -1,iVar2);
  FUN_004369e4(*(undefined4 *)(*piVar6 + 0x208),iVar3 + -1,iVar2 + 1);
  FUN_00436984(*(undefined4 *)(*piVar6 + 0x208),iVar3 + -1,iVar4 + -1);
  FUN_004369e4(*(undefined4 *)(*piVar6 + 0x208),iVar1 + 1,iVar4 + -1);
  FUN_00436984(*(undefined4 *)(*piVar6 + 0x208),iVar3 + -1,iVar4 + -1);
  return;
}

