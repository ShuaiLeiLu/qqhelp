// rea decompile_all
// name: FUN_00430878
// address: 0x430878
// body: available
// range: 0x430878-0x43093f inclusive
// range: 0x430984-0x4309e2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_00430878(undefined4 param_1,undefined4 *param_2,undefined4 param_3,code *param_4,
            undefined4 param_5)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_d;
  undefined4 *local_c;
  undefined4 local_8;
  
  local_14 = 0;
  local_1c = 0;
  local_20 = 0;
  local_18 = 0;
  local_c = param_2;
  local_8 = param_1;
  if (param_4._2_2_ != 0) {
    (*param_4)(param_5,&local_14,&local_1c,&local_18,&local_20);
  }
  local_d = FUN_004302d4(local_14,local_1c,local_18);
  uVar4 = 1;
  if (local_c[1] == 0) {
    return 1;
  }
  if (local_c[2] == 0) {
    if (**(char **)*local_c != '\a') {
      return 1;
    }
    uVar2 = FUN_004247ec(local_8,local_c);
    cVar1 = FUN_00404544(uVar2,PTR_PTR_0042712c);
    if (cVar1 == '\0') {
      return 1;
    }
    iVar3 = FUN_004247ec(local_8,local_c);
    if ((*(byte *)(iVar3 + 0x24) & 4) == 0) {
      return 1;
    }
  }
  switch(**(undefined1 **)*local_c) {
  case 1:
  case 2:
  case 3:
  case 6:
    uVar4 = FUN_00430304();
    break;
  case 4:
    uVar4 = FUN_0043035c();
    break;
  case 5:
  case 10:
  case 0xb:
    uVar4 = FUN_00430410();
    break;
  case 7:
    uVar4 = FUN_00430538();
    break;
  case 8:
    uVar4 = FUN_00430760();
    break;
  case 0xc:
    uVar4 = FUN_004307e0();
    break;
  case 0xf:
    uVar4 = FUN_00430684();
    break;
  case 0x10:
    uVar4 = FUN_004303b8();
  }
  return uVar4;
}

