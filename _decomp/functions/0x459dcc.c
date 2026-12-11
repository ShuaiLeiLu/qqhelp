// rea decompile_all
// name: FUN_00459dcc
// address: 0x459dcc
// body: available
// range: 0x459dcc-0x459f6c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00459eaa) */

void FUN_00459dcc(int *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  int local_1c;
  int local_18;
  int local_14;
  
  if (param_2 != param_3) {
    if ((*(byte *)(param_1 + 7) & 1) == 0) {
      bVar3 = DAT_00459f70;
    }
    else {
      bVar3 = *(byte *)(param_1 + 0x26);
    }
    if ((bVar3 & 1) == 0) {
      iVar1 = param_1[0x10];
    }
    else {
      iVar1 = MulDiv(param_1[0x10],param_2,param_3);
    }
    if ((bVar3 & 2) == 0) {
      local_1c = param_1[0x11];
    }
    else {
      local_1c = MulDiv(param_1[0x11],param_2,param_3);
    }
    if (((bVar3 & 4) == 0) || ((*(byte *)((int)param_1 + 0x51) & 1) != 0)) {
      local_18 = param_1[0x12];
    }
    else if ((bVar3 & 1) == 0) {
      local_18 = MulDiv(param_1[0x12],param_2,param_3);
    }
    else {
      local_18 = MulDiv(param_1[0x10] + param_1[0x12],param_2,param_3);
      local_18 = local_18 - iVar1;
    }
    if (((bVar3 & 8) == 0) || ((*(byte *)((int)param_1 + 0x51) & 2) != 0)) {
      local_14 = param_1[0x13];
    }
    else {
      local_14 = MulDiv(param_1[0x11] + param_1[0x13],param_2,param_3);
      local_14 = local_14 - local_1c;
    }
    (**(code **)(*param_1 + 0x84))(param_1,iVar1,local_1c,local_14,local_18);
    if (DAT_00459f78 != (bVar3 & DAT_00459f74)) {
      iVar1 = MulDiv(param_1[0x24],param_2,local_14);
      param_1[0x24] = iVar1;
    }
    if (DAT_00459f78 != (bVar3 & DAT_00459f7c)) {
      iVar1 = MulDiv(param_1[0x25],param_2,local_14);
      param_1[0x25] = iVar1;
    }
    if ((*(char *)((int)param_1 + 0x59) == '\0') && ((bVar3 & 0x10) != 0)) {
      iVar1 = param_1[0x1a];
      iVar2 = FUN_00435fe4(iVar1);
      iVar2 = MulDiv(iVar2,param_2,local_14);
      FUN_00436000(iVar1,iVar2);
    }
  }
  *(byte *)(param_1 + 0x26) = DAT_00459f78;
  return;
}

