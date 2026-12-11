// rea decompile_all
// name: FUN_0065dc18
// address: 0x65dc18
// body: available
// range: 0x65dc18-0x65dcdc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065dc18(int *param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  iVar3 = FUN_0065d998(param_1);
  if (iVar3 == 0) {
    uVar6 = (**(code **)(*param_1 + 200))();
    sVar2 = FUN_0065e0d8(param_1,uVar6);
    uVar6 = FUN_0056d940(param_1[0x86]);
    cVar1 = FUN_005606c0(uVar6,(int)sVar2);
    if (cVar1 != '\0') {
      FUN_0065e028(param_1,(int)sVar2);
    }
    return;
  }
  piVar4 = (int *)FUN_0065d998(param_1);
  iVar3 = (**(code **)(*piVar4 + 0x2c))();
  piVar4 = (int *)FUN_0065d998(param_1);
  iVar5 = (**(code **)(*piVar4 + 0x20))();
  if (*(char *)((int)param_1 + 0x249) == '\0') {
    cVar1 = FUN_0056d5dc(param_1[0x86],iVar3 % iVar5);
    if (cVar1 != '\0') {
      cVar1 = FUN_0065e0a8(param_1);
      if (cVar1 == '\0') {
        uVar6 = FUN_0043da8c(1,iVar3 / iVar5 + -1);
        goto LAB_0065dc90;
      }
    }
    uVar6 = 0;
  }
  else {
    uVar6 = FUN_0043da8c(2,iVar3 / iVar5 + -1);
  }
LAB_0065dc90:
  uVar7 = FUN_0065d998(param_1);
  FUN_0065e2ac(param_1,uVar7,uVar6);
  return;
}

