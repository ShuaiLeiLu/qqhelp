// rea decompile_all
// name: FUN_0057ab68
// address: 0x57ab68
// body: available
// range: 0x57ab68-0x57ada9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_0057ab68(int param_1,int param_2,int param_3,int param_4,char *param_5,int param_6,int param_7,
            int param_8)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int local_10;
  int local_8;
  
  local_10 = 1;
  if (((param_5 == (char *)0x0) || (*param_5 != s_1_2_5_0077b58c[0])) || (param_4 != 0x38)) {
    uVar1 = 0xfffffffa;
  }
  else if (param_1 == 0) {
    uVar1 = 0xfffffffe;
  }
  else {
    *(undefined4 *)(param_1 + 0x18) = 0;
    if (*(int *)(param_1 + 0x20) == 0) {
      *(code **)(param_1 + 0x20) = FUN_0057ab0c;
      *(undefined4 *)(param_1 + 0x28) = 0;
    }
    if (*(int *)(param_1 + 0x24) == 0) {
      *(code **)(param_1 + 0x24) = FUN_0057ab18;
    }
    local_8 = param_2;
    if (param_2 == -1) {
      local_8 = 6;
    }
    if (param_8 < 0) {
      local_10 = 0;
      param_8 = -param_8;
    }
    else if (0xf < param_8) {
      local_10 = 2;
      param_8 = param_8 + -0x10;
    }
    if (((((param_7 < 1) || (9 < param_7)) || ((param_3 != 8 || ((param_8 < 8 || (0xf < param_8)))))
         ) || (local_8 < 0)) || (((9 < local_8 || (param_6 < 0)) || (4 < param_6)))) {
      uVar1 = 0xfffffffe;
    }
    else {
      if (param_8 == 8) {
        param_8 = 9;
      }
      piVar2 = (int *)(**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,0x16c4);
      if (piVar2 == (int *)0x0) {
        uVar1 = 0xfffffffc;
      }
      else {
        *(int **)(param_1 + 0x1c) = piVar2;
        *piVar2 = param_1;
        piVar2[6] = local_10;
        piVar2[7] = 0;
        piVar2[0xc] = param_8;
        iVar3 = 1 << ((byte)param_8 & 0x1f);
        piVar2[0xb] = iVar3;
        piVar2[0xd] = iVar3 + -1;
        piVar2[0x14] = param_7 + 7;
        iVar3 = 1 << ((byte)(param_7 + 7) & 0x1f);
        piVar2[0x13] = iVar3;
        piVar2[0x15] = iVar3 + -1;
        piVar2[0x16] = (piVar2[0x14] + 2U) / 3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),piVar2[0xb],2);
        piVar2[0xe] = iVar3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),piVar2[0xb],2);
        piVar2[0x10] = iVar3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),piVar2[0x13],2);
        piVar2[0x11] = iVar3;
        piVar2[0x5b0] = 0;
        iVar3 = 1 << ((char)param_7 + 6U & 0x1f);
        piVar2[0x5a7] = iVar3;
        iVar3 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),iVar3,4);
        piVar2[2] = iVar3;
        piVar2[3] = piVar2[0x5a7] << 2;
        if (((piVar2[0xe] == 0) || (piVar2[0x10] == 0)) || ((piVar2[0x11] == 0 || (piVar2[2] == 0)))
           ) {
          piVar2[1] = 0x29a;
          *(undefined **)(param_1 + 0x18) = PTR_s_Insufficient_memory_0077b504;
          FUN_0057bac0(param_1);
          uVar1 = 0xfffffffc;
        }
        else {
          piVar2[0x5a9] = iVar3 + (piVar2[0x5a7] & 0xfffffffeU);
          piVar2[0x5a6] = piVar2[0x5a7] * 3 + piVar2[2];
          piVar2[0x21] = local_8;
          piVar2[0x22] = param_6;
          *(undefined1 *)(piVar2 + 9) = 8;
          uVar1 = FUN_0057aeb4(param_1);
        }
      }
    }
  }
  return uVar1;
}

