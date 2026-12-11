// rea decompile_all
// name: FUN_00601408
// address: 0x601408
// body: available
// range: 0x601408-0x601613 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_00601408(int param_1,int param_2,int param_3,int param_4,char *param_5,int param_6,int param_7,
            int param_8)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  uint local_10;
  int local_8;
  
  if (((param_5 == (char *)0x0) || (*param_5 != *PTR_s_1_1_4_00783338)) || (param_4 != 0x38)) {
    uVar1 = 0xfffffffa;
  }
  else if (param_1 == 0) {
    uVar1 = 0xfffffffe;
  }
  else {
    *(undefined4 *)(param_1 + 0x18) = 0;
    if (*(int *)(param_1 + 0x20) == 0) {
      *(code **)(param_1 + 0x20) = FUN_006013d8;
      *(undefined4 *)(param_1 + 0x28) = 0;
    }
    if (*(int *)(param_1 + 0x24) == 0) {
      *(undefined1 **)(param_1 + 0x24) = &LAB_006013e4;
    }
    local_8 = param_2;
    if (param_2 == -1) {
      local_8 = 6;
    }
    bVar4 = param_8 < 0;
    if (bVar4) {
      param_8 = -param_8;
    }
    local_10 = (uint)bVar4;
    if (((((param_7 < 1) || (9 < param_7)) || ((param_3 != 8 || ((param_8 < 9 || (0xf < param_8)))))
         ) || (local_8 < 0)) || (((9 < local_8 || (param_6 < 0)) || (2 < param_6)))) {
      uVar1 = 0xfffffffe;
    }
    else {
      piVar2 = (int *)(**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,0x16b8);
      if (piVar2 == (int *)0x0) {
        uVar1 = 0xfffffffc;
      }
      else {
        *(int **)(param_1 + 0x1c) = piVar2;
        *piVar2 = param_1;
        piVar2[6] = local_10;
        piVar2[10] = param_8;
        iVar3 = 1 << ((byte)param_8 & 0x1f);
        piVar2[9] = iVar3;
        piVar2[0xb] = iVar3 + -1;
        piVar2[0x12] = param_7 + 7;
        iVar3 = 1 << ((byte)(param_7 + 7) & 0x1f);
        piVar2[0x11] = iVar3;
        piVar2[0x13] = iVar3 + -1;
        piVar2[0x14] = (piVar2[0x12] + 2U) / 3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),piVar2[9],2);
        piVar2[0xc] = iVar3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),piVar2[9],2);
        piVar2[0xe] = iVar3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),piVar2[0x11],2);
        piVar2[0xf] = iVar3;
        iVar3 = 1 << ((char)param_7 + 6U & 0x1f);
        piVar2[0x5a5] = iVar3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),iVar3,4);
        piVar2[2] = iVar3;
        piVar2[3] = piVar2[0x5a5] << 2;
        if (((piVar2[0xc] == 0) || (piVar2[0xe] == 0)) || ((piVar2[0xf] == 0 || (piVar2[2] == 0))))
        {
          *(undefined **)(param_1 + 0x18) = PTR_s_insufficient_memory_007832b0;
          FUN_00601b30(param_1);
          uVar1 = 0xfffffffc;
        }
        else {
          piVar2[0x5a7] = iVar3 + (piVar2[0x5a5] & 0xfffffffeU);
          piVar2[0x5a4] = piVar2[0x5a5] * 3 + piVar2[2];
          piVar2[0x1f] = local_8;
          piVar2[0x20] = param_6;
          *(undefined1 *)((int)piVar2 + 0x1d) = 8;
          uVar1 = FUN_00601708(param_1);
        }
      }
    }
  }
  return uVar1;
}

