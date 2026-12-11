// rea decompile_all
// name: FUN_0055d570
// address: 0x55d570
// body: available
// range: 0x55d570-0x55d777 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0055d570(int param_1,int *param_2)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  bool bVar8;
  undefined1 uStack00000000;
  int *local_24;
  undefined4 local_14;
  undefined1 local_10 [12];
  
  bVar8 = &uStack00000000 == (undefined1 *)0x28;
  FUN_004056e8(param_2[1],s_BUTTON_HUGE_0055d780);
  if ((!bVar8) || (FUN_004056e8(param_2[2],s_BORDERSMASK_0055d794), !bVar8)) {
    local_14 = 0;
    iVar3 = FUN_0055aa68(param_2 + 3,0);
    if (0 < iVar3) {
      local_24 = (int *)*param_2;
      if (local_24 == (int *)0x0) {
        local_24 = *(int **)(param_1 + 0x7a80);
      }
      iVar3 = (**(code **)(*local_24 + 0x2c))();
      FUN_0043da8c(param_2[3] + (int)(short)param_2[0xb],iVar3 + -1);
      iVar3 = (**(code **)(*local_24 + 0x20))();
      FUN_0043da8c(param_2[4] + (int)*(short *)((int)param_2 + 0x2e),iVar3 + -1);
      FUN_0055d4ec();
      iVar4 = FUN_0055aa54(param_2 + 3,0,local_10 + 0xc);
      iVar6 = param_2[7];
      iVar3 = param_2[3];
      iVar7 = param_2[0xc];
      iVar5 = (**(code **)(*local_24 + 0x2c))();
      FUN_0043da8c((int)(short)param_2[0xc] +
                   ((iVar4 / (int)(short)iVar6 + iVar3) - (int)(short)iVar7),iVar5 + -1);
      iVar3 = (**(code **)(*local_24 + 0x20))();
      FUN_0043da8c(param_2[4] + (int)*(short *)((int)param_2 + 0x2e),iVar3 + -1);
      FUN_0055d4ec();
      iVar6 = FUN_0055aa68(param_2 + 3,0,local_10 + 0xc);
      sVar1 = *(short *)((int)param_2 + 0x1e);
      iVar3 = param_2[4];
      sVar2 = *(short *)((int)param_2 + 0x32);
      iVar7 = (**(code **)(*local_24 + 0x2c))();
      FUN_0043da8c(param_2[3] + (int)(short)param_2[0xb],iVar7 + -1);
      iVar7 = (**(code **)(*local_24 + 0x20))();
      FUN_0043da8c((int)*(short *)((int)param_2 + 0x32) +
                   ((iVar6 / (sVar1 + 1) + iVar3) - (int)sVar2),iVar7 + -1);
      FUN_0055d4ec();
      FUN_0055aa54(param_2 + 3,0,local_10 + 0xc);
      iVar6 = FUN_0055aa68(param_2 + 3,0);
      sVar1 = *(short *)((int)param_2 + 0x1e);
      iVar3 = param_2[4];
      sVar2 = *(short *)((int)param_2 + 0x32);
      iVar7 = (**(code **)(*local_24 + 0x2c))();
      FUN_0043da8c(param_2[3] + (int)(short)param_2[0xb],iVar7 + -1);
      iVar7 = (**(code **)(*local_24 + 0x20))();
      FUN_0043da8c((int)*(short *)((int)param_2 + 0x32) +
                   ((iVar6 / (sVar1 + 1) + iVar3) - (int)sVar2),iVar7 + -1);
      FUN_0055d4ec();
    }
  }
  else {
    local_14 = 2;
  }
  return local_14;
}

