// rea decompile_all
// name: FUN_0049ec4c
// address: 0x49ec4c
// body: available
// range: 0x49ec4c-0x49ed69 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0049ec4c(int param_1,int param_2,char *param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  int local_c;
  
  if (((param_3 == (char *)0x0) || (*param_3 != s_1_0_4_00777404[0])) || (param_4 != 0x38)) {
    uVar1 = 0xfffffffa;
  }
  else if (param_1 == 0) {
    uVar1 = 0xfffffffe;
  }
  else {
    *(undefined4 *)(param_1 + 0x18) = 0;
    iVar2 = (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x28),1,0x18);
    *(int *)(param_1 + 0x1c) = iVar2;
    if (iVar2 == 0) {
      uVar1 = 0xfffffffc;
    }
    else {
      *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0x14) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0xc) = 0;
      local_c = param_2;
      if (param_2 < 0) {
        local_c = -param_2;
        *(undefined4 *)(*(int *)(param_1 + 0x1c) + 0xc) = 1;
      }
      if ((local_c < 8) || (0xf < local_c)) {
        FUN_0049ebe4(param_1);
        uVar1 = 0xfffffffe;
      }
      else {
        *(int *)(*(int *)(param_1 + 0x1c) + 0x10) = local_c;
        if (*(int *)(*(int *)(param_1 + 0x1c) + 0xc) == 0) {
          pcVar3 = FUN_004a2e50;
        }
        else {
          pcVar3 = (code *)0x0;
        }
        iVar2 = FUN_004a3158(param_1,pcVar3,1 << ((byte)local_c & 0x1f));
        *(int *)(*(int *)(param_1 + 0x1c) + 0x14) = iVar2;
        if (iVar2 == 0) {
          FUN_0049ebe4(param_1);
          uVar1 = 0xfffffffc;
        }
        else {
          FUN_0049eb78(param_1);
          uVar1 = 0;
        }
      }
    }
  }
  return uVar1;
}

