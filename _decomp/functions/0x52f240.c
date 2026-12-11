// rea decompile_all
// name: FUN_0052f240
// address: 0x52f240
// body: available
// range: 0x52f240-0x52f497 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_0052f240(undefined4 param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  int local_18;
  undefined4 local_14;
  int *local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_9 = 0;
  if (*(int *)PTR_DAT_00786a64 < 6) {
    return 0;
  }
  if (param_3 == 0) {
    return 0;
  }
  if (param_4 == 0) {
    return 0;
  }
  local_8 = param_1;
  if (((DAT_0078cc7c == (FARPROC)0x0) && (FUN_0052f218(), DAT_0077aecc != (HMODULE)0x0)) &&
     (DAT_0078cc7c = GetProcAddress(DAT_0077aecc,s_DwmSetIconicThumbnail_0052f498),
     DAT_0078cc7c == (FARPROC)0x0)) {
    return local_9;
  }
  if (((*(int *)(param_2 + 0x230) == 0) ||
      (cVar1 = FUN_00404544(*(undefined4 *)(param_2 + 0x230),PTR_PTR_0052f0ec), cVar1 == '\0')) ||
     (*(char *)(*(int *)(param_2 + 0x230) + 0xf4) == '\0')) {
    piVar6 = *(int **)(*(int *)(param_2 + 0xc0) + 0x4c);
  }
  else {
    piVar6 = *(int **)(*(int *)(param_2 + 0x230) + 0xec);
  }
  if ((piVar6 != (int *)0x0) && (cVar1 = (**(code **)(*piVar6 + 0x1c))(), cVar1 == '\0')) {
    iVar2 = (**(code **)(*piVar6 + 0x2c))();
    iVar3 = (**(code **)(*piVar6 + 0x20))();
    if ((float10)iVar2 / (float10)iVar3 < (float10)param_3 / (float10)param_4) {
      local_18 = param_4;
      (**(code **)(*piVar6 + 0x2c))();
      (**(code **)(*piVar6 + 0x20))();
      param_3 = FUN_004034f4();
    }
    else {
      (**(code **)(*piVar6 + 0x20))();
      (**(code **)(*piVar6 + 0x2c))();
      local_18 = FUN_004034f4();
    }
    if ((param_3 != 0) && (local_18 != 0)) {
      *(uint *)(param_2 + 0x244) = *(uint *)(param_2 + 0x244) | 0x800;
      local_10 = (int *)FUN_00515d88(param_3,local_18);
      FUN_00517834(piVar6,local_10,param_3,0,1,local_18);
      (**(code **)(*local_10 + 100))();
      iVar2 = (*DAT_0078cc7c)();
      if (iVar2 == 0) {
        local_9 = 1;
        if (piVar6 == *(int **)(*(int *)(param_2 + 0xc0) + 0x4c)) {
          uVar4 = (**(code **)(*piVar6 + 0x20))();
          uVar5 = (**(code **)(*piVar6 + 0x2c))();
          local_14 = FUN_00515d88(uVar5,uVar4);
          local_14 = FUN_00530580(param_2,0);
          FUN_00517834(local_14,local_10,param_3,0,1,local_18);
          (**(code **)(*local_10 + 100))();
          (*DAT_0078cc7c)();
          FUN_00414340(&local_14);
          if (*(int *)(param_2 + 0x280) != 0) {
            FUN_0054afdc(*(int *)(param_2 + 0x280),0,0xff);
          }
        }
        FUN_00414340(&local_10);
        *(uint *)(param_2 + 0x244) = *(uint *)(param_2 + 0x244) & 0xfffff7ff;
      }
      else {
        FUN_004043ac(local_10);
      }
    }
  }
  return local_9;
}

