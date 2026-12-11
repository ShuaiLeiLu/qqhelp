// rea decompile_all
// name: FUN_0041fd64
// address: 0x41fd64
// body: available
// range: 0x41fd64-0x41fecf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041fd64(ushort *param_1,ushort *param_2,int *param_3)

{
  ushort uVar1;
  uint uVar2;
  char cVar3;
  int *local_10;
  
  local_10 = param_3;
  if (*param_2 == 0x400c) {
    FUN_0041fd64(param_1,*(undefined4 *)(param_2 + 4));
    return;
  }
  if ((*param_1 & 0xbfe8) != 0) {
    FUN_0041b3b8(param_1);
  }
  uVar1 = *param_2;
  uVar2 = (uint)uVar1;
  if (0x14 < uVar2) {
    if (uVar2 == 0x100) {
      FUN_0041fca8(param_1,*(undefined4 *)(param_2 + 4));
      return;
    }
    if (uVar2 == 0x101) {
      FUN_0041fcf8(param_1,param_2);
      return;
    }
LAB_0041fe7d:
    if ((uVar1 & 0x2000) == 0) {
      if ((uVar1 & 0xfff) < 0x10f) {
        FUN_0041b874(param_1,param_2);
      }
      else {
        cVar3 = FUN_0042368c(uVar1,&local_10);
        if (cVar3 == '\0') {
          FUN_0041aba8();
        }
        else {
          (**(code **)(*local_10 + 0x20))(local_10,param_1,param_2);
        }
      }
    }
    else {
      FUN_0041b5e0(param_1,param_2,&LAB_0041fd5c);
    }
    return;
  }
  if (uVar2 != 0x14) {
    if (uVar2 - 0x10 < 3) {
      FUN_0041bdc0(param_1,param_2,3);
      return;
    }
    if (uVar2 - 0x10 == 3) {
      if ((*(byte *)((int)param_2 + 0xb) & 0x80) == 0) {
        FUN_0041bdc0(param_1,param_2,3);
        return;
      }
      FUN_0041bdc0(param_1,param_2,5);
      return;
    }
    goto LAB_0041fe7d;
  }
  if (*(int *)(param_2 + 6) == 0) {
    if (0x7fffffff < *(uint *)(param_2 + 4)) goto LAB_0041fe3d;
  }
  else if (0 < *(int *)(param_2 + 6)) goto LAB_0041fe3d;
  if (*(int *)(param_2 + 6) == -1) {
    if (0x7fffffff < *(uint *)(param_2 + 4)) {
LAB_0041fe2a:
      FUN_0041bdc0(param_1,param_2,3);
      return;
    }
  }
  else if (-2 < *(int *)(param_2 + 6)) goto LAB_0041fe2a;
LAB_0041fe3d:
  if ((char)PTR_LAB_00408cff_1_00776118 == '\0') {
    FUN_0041bdc0(param_1,param_2,0x14);
    return;
  }
  FUN_0041bdc0(param_1,param_2,5);
  return;
}

