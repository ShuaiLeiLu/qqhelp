// rea decompile_all
// name: FUN_005f28bc
// address: 0x5f28bc
// body: available
// range: 0x5f28bc-0x5f2a05 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005f28bc(undefined4 *param_1,uint param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  int local_10;
  uint local_c;
  
  pbVar4 = (byte *)*param_1;
  iVar2 = param_1[1];
  piVar1 = (int *)param_1[4];
  local_10 = param_3;
  local_c = param_2;
  if (piVar1[0x68] == 0) {
    for (; local_10 < 0x19; local_10 = local_10 + 8) {
      if (iVar2 == 0) {
        iVar2 = (**(code **)(piVar1[6] + 0xc))();
        if (iVar2 == 0) {
          return 0;
        }
        pbVar4 = *(byte **)piVar1[6];
        iVar2 = ((undefined4 *)piVar1[6])[1];
      }
      iVar2 = iVar2 + -1;
      uVar3 = (uint)*pbVar4;
      pbVar4 = pbVar4 + 1;
      if (uVar3 == 0xff) {
        do {
          if (iVar2 == 0) {
            iVar2 = (**(code **)(piVar1[6] + 0xc))();
            if (iVar2 == 0) {
              return 0;
            }
            pbVar4 = *(byte **)piVar1[6];
            iVar2 = ((undefined4 *)piVar1[6])[1];
          }
          iVar2 = iVar2 + -1;
          uVar3 = (uint)*pbVar4;
          pbVar4 = pbVar4 + 1;
        } while (uVar3 == 0xff);
        if (uVar3 != 0) {
          piVar1[0x68] = uVar3;
          goto LAB_005f298c;
        }
        uVar3 = 0xff;
      }
      local_c = uVar3 | local_c << 8;
    }
  }
  else {
LAB_005f298c:
    if (local_10 < param_4) {
      if (*(int *)(piVar1[0x6f] + 8) == 0) {
        *(undefined4 *)(*piVar1 + 0x14) = 0x75;
        (**(code **)(*piVar1 + 4))(piVar1,0xffffffff);
        *(undefined4 *)(piVar1[0x6f] + 8) = 1;
      }
      local_c = local_c << (0x19U - (char)local_10 & 0x1f);
      local_10 = 0x19;
    }
  }
  *param_1 = pbVar4;
  param_1[1] = iVar2;
  param_1[2] = local_c;
  param_1[3] = local_10;
  return 1;
}

