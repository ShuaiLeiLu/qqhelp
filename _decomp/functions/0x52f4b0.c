// rea decompile_all
// name: FUN_0052f4b0
// address: 0x52f4b0
// body: available
// range: 0x52f4b0-0x52f62a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_0052f4b0(undefined4 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  bool bVar7;
  undefined1 *puVar8;
  undefined1 auStack_1e [2];
  undefined1 auStack_1c [8];
  int *piStack_14;
  
  bVar7 = false;
  if (*(int *)PTR_DAT_00786a64 < 6) {
    return false;
  }
  if (((DAT_0078cc78 == (FARPROC)0x0) && (FUN_0052f218(), DAT_0077aecc != (HMODULE)0x0)) &&
     (DAT_0078cc78 = GetProcAddress(DAT_0077aecc,s_DwmSetIconicLivePreviewBitmap_0052f62c),
     DAT_0078cc78 == (FARPROC)0x0)) {
    return false;
  }
  iVar2 = *(int *)(param_2 + 0x230);
  if (((iVar2 == 0) || (cVar1 = FUN_00404544(iVar2,PTR_PTR_0052f0ec), cVar1 == '\0')) ||
     (*(char *)(iVar2 + 0xf4) == '\0')) {
    piVar6 = *(int **)(*(int *)(param_2 + 0xc0) + 0x4c);
  }
  else {
    piVar6 = *(int **)(iVar2 + 0xec);
  }
  if ((piVar6 != (int *)0x0) && (cVar1 = (**(code **)(*piVar6 + 0x1c))(), cVar1 == '\0')) {
    iVar2 = (**(code **)(*piVar6 + 0x2c))();
    iVar3 = (**(code **)(*piVar6 + 0x20))();
    if ((iVar2 != 0) && (iVar3 != 0)) {
      *(uint *)(param_2 + 0x244) = *(uint *)(param_2 + 0x244) | 0x800;
      FUN_00407b80(0,0,auStack_1c);
      if (piVar6 == *(int **)(*(int *)(param_2 + 0xc0) + 0x4c)) {
        uVar4 = (**(code **)(*piVar6 + 0x20))();
        uVar5 = (**(code **)(*piVar6 + 0x2c))();
        piStack_14 = (int *)FUN_00515d88(uVar5,uVar4);
        piStack_14 = (int *)FUN_00530580(param_2,0);
        puVar8 = auStack_1c;
        uVar4 = (**(code **)(*piStack_14 + 100))();
        iVar2 = (*DAT_0078cc78)();
        bVar7 = iVar2 == 0;
        FUN_00414340(auStack_1e + -6);
        if (*(int *)(param_2 + 0x280) != 0) {
          FUN_0054afdc(*(int *)(param_2 + 0x280),0,0xff,param_1,uVar4,puVar8);
        }
      }
      else {
        (**(code **)(*piVar6 + 100))();
        iVar2 = (*DAT_0078cc78)();
        bVar7 = iVar2 == 0;
      }
      *(uint *)(param_2 + 0x244) = *(uint *)(param_2 + 0x244) & 0xfffff7ff;
    }
  }
  return bVar7;
}

