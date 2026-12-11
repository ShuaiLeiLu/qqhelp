// rea decompile_all
// name: FUN_0049d034
// address: 0x49d034
// body: available
// range: 0x49d034-0x49d2db inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_0049d034(int param_1,int param_2,int param_3,int param_4,char *param_5,int param_6,int param_7,
            int param_8)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  uint local_18;
  int local_c;
  
  if (((param_5 == (char *)0x0) || (*param_5 != s_1_0_4_007773f9[0])) || (param_4 != 0x38)) {
    uVar1 = 0xfffffffa;
  }
  else if (param_1 == 0) {
    uVar1 = 0xfffffffe;
  }
  else {
    *(undefined4 *)(param_1 + 0x18) = 0;
    if ((*(int *)(param_1 + 0x20) == 0) || (*(int *)(param_1 + 0x24) == 0)) {
      uVar1 = 0xfffffffc;
    }
    else {
      local_c = param_2;
      if (param_2 == -1) {
        local_c = 6;
      }
      bVar4 = param_8 < 0;
      if (bVar4) {
        param_8 = -param_8;
      }
      local_18 = (uint)bVar4;
      if ((((param_7 < 1) || (9 < param_7)) ||
          ((param_3 != 8 ||
           ((((param_8 < 8 || (0xf < param_8)) || (local_c < 0)) || ((9 < local_c || (param_6 < 0)))
            ))))) || (2 < param_6)) {
        uVar1 = 0xfffffffe;
      }
      else {
        piVar2 = (int *)(**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,0x16b1);
        if (piVar2 == (int *)0x0) {
          uVar1 = 0xfffffffc;
        }
        else {
          *(int **)(param_1 + 0x1c) = piVar2;
          *piVar2 = param_1;
          piVar2[5] = local_18;
          *(int *)((int)piVar2 + 0x22) = param_8;
          *(int *)((int)piVar2 + 0x1e) = 1 << ((byte)*(undefined4 *)((int)piVar2 + 0x22) & 0x1f);
          *(int *)((int)piVar2 + 0x26) = *(int *)((int)piVar2 + 0x1e) + -1;
          *(int *)((int)piVar2 + 0x42) = param_7 + 7;
          *(int *)((int)piVar2 + 0x3e) = 1 << ((byte)*(undefined4 *)((int)piVar2 + 0x42) & 0x1f);
          *(int *)((int)piVar2 + 0x46) = *(int *)((int)piVar2 + 0x3e) + -1;
          *(uint *)((int)piVar2 + 0x4a) = (*(int *)((int)piVar2 + 0x42) + 2U) / 3;
          uVar1 = (**(code **)(param_1 + 0x20))
                            (*(undefined4 *)(param_1 + 0x28),*(undefined4 *)((int)piVar2 + 0x1e),2);
          *(undefined4 *)((int)piVar2 + 0x2a) = uVar1;
          uVar1 = (**(code **)(param_1 + 0x20))
                            (*(undefined4 *)(param_1 + 0x28),*(undefined4 *)((int)piVar2 + 0x1e),2);
          *(undefined4 *)((int)piVar2 + 0x32) = uVar1;
          uVar1 = (**(code **)(param_1 + 0x20))
                            (*(undefined4 *)(param_1 + 0x28),*(undefined4 *)((int)piVar2 + 0x3e),2);
          *(undefined4 *)((int)piVar2 + 0x36) = uVar1;
          *(int *)((int)piVar2 + 0x168b) = 1 << ((char)param_7 + 6U & 0x1f);
          iVar3 = (**(code **)(param_1 + 0x20))
                            (*(undefined4 *)(param_1 + 0x28),*(undefined4 *)((int)piVar2 + 0x168b),4
                            );
          piVar2[2] = iVar3;
          if (((*(int *)((int)piVar2 + 0x2a) == 0) || (*(int *)((int)piVar2 + 0x32) == 0)) ||
             ((*(int *)((int)piVar2 + 0x36) == 0 || (piVar2[2] == 0)))) {
            *(undefined **)(param_1 + 0x18) = &DAT_007773ff;
            FUN_0049db04(param_1);
            uVar1 = 0xfffffffc;
          }
          else {
            *(uint *)((int)piVar2 + 0x1693) = (*(uint *)((int)piVar2 + 0x168b) & 0xfffffffe) + iVar3
            ;
            *(int *)((int)piVar2 + 0x1687) = *(int *)((int)piVar2 + 0x168b) * 3 + piVar2[2];
            *(int *)((int)piVar2 + 0x76) = local_c;
            *(int *)((int)piVar2 + 0x7a) = param_6;
            *(undefined1 *)((int)piVar2 + 0x19) = 8;
            uVar1 = FUN_0049d490(param_1);
          }
        }
      }
    }
  }
  return uVar1;
}

