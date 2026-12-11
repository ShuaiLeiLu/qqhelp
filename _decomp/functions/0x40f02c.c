// rea decompile_all
// name: FUN_0040f02c
// address: 0x40f02c
// body: available
// range: 0x40f02c-0x40f10d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x40f0e3 to 0x40f315 FUN_0040f315 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x40f109 to 0x40f315 FUN_0040f315 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040f02c(undefined4 param_1,uint *param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int unaff_ESI;
  bool bVar4;
  int local_38;
  short local_34;
  char local_31;
  int local_1c;
  char local_15;
  int local_14;
  undefined1 local_e;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_d = DAT_0078a8af;
  local_e = DAT_0078a8ae;
  uVar2 = 2;
  if ((char)param_3 == '\0') {
    uVar1 = (uint)(ushort)param_2[2] | *param_2 | param_2[1];
    bVar4 = uVar1 == 0;
    if (!bVar4) {
      uVar2 = (uint)(ushort)((ushort)param_2[2] >> 0xf);
      bVar4 = uVar2 == 0;
    }
  }
  else {
    uVar1 = *param_2 | param_2[1];
    bVar4 = uVar1 == 0;
    if (!bVar4) {
      uVar2 = -((int)param_2[1] >> 0x1f);
      bVar4 = uVar2 == 0;
    }
  }
  local_8 = param_1;
  FUN_0040f10e(uVar1,param_2,uVar2);
  if (!bVar4) {
    FUN_0040f149();
    iVar3 = 9999;
    if (local_15 == '\0') {
      iVar3 = local_14 - local_1c;
      local_14 = 0x12;
    }
    FUN_0040f320(&local_34,param_2,param_3,iVar3,local_14);
    if (((local_34 != -0x8000) && (local_34 != 0x7fff)) &&
       (((char)param_3 != '\0' || ((local_34 < 0x13 || (local_15 != '\0')))))) {
      bVar4 = local_31 == '\0';
      if (bVar4) {
        FUN_0040f10e();
        if (bVar4) goto LAB_0040f0d1;
        if (unaff_ESI != local_38) {
          FUN_0040f149();
        }
      }
      FUN_0040f1f4();
      FUN_0040f315();
      return;
    }
  }
LAB_0040f0d1:
  FUN_0040ea80(local_8,param_2,param_3,0,0xf,0);
  FUN_0040f315();
  return;
}

