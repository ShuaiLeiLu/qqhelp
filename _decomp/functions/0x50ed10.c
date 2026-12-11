// rea decompile_all
// name: FUN_0050ed10
// address: 0x50ed10
// body: available
// range: 0x50ed10-0x50ee25 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050ed10(int param_1,int param_2,undefined4 param_3,int param_4,int *param_5,int *param_6,
                 int *param_7,int param_8,undefined4 param_9,undefined4 *param_10,
                 undefined4 param_11,undefined4 param_12)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  byte bVar4;
  undefined4 local_48;
  int local_44;
  int local_40;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  int local_8;
  
  bVar4 = 0;
  local_14 = *param_6;
  local_10 = param_6[1];
  local_24 = *param_7;
  local_20 = param_7[1];
  local_1c = param_7[2];
  local_18 = param_7[3];
  if (param_4 == 0) {
    param_4 = *(int *)PTR_DAT_00786e3c;
  }
  if (param_4 != 0) {
    local_c = param_3;
    local_8 = param_2;
    cVar1 = FUN_005606e4(param_4,param_1);
    if (cVar1 != '\0') {
      iVar2 = (**(code **)(*param_5 + 0x20))();
      if (local_18 <= iVar2) {
        iVar2 = (**(code **)(*param_5 + 0x2c))();
        if (((local_1c <= iVar2) && (-1 < local_24)) && (-1 < local_20)) {
          iVar2 = *(int *)(*(int *)(param_4 + 0x7894) + 8 + param_1 * 300);
          if (iVar2 <= param_8) {
            param_8 = iVar2 + -1;
          }
          FUN_0050e4f8(param_1,local_c,param_12,param_4,param_5,&local_14,&local_24,param_8,param_10
                       ,param_11);
          puVar3 = &local_48;
          for (iVar2 = 9; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar3 = *param_10;
            param_10 = param_10 + (uint)bVar4 * -2 + 1;
            puVar3 = puVar3 + (uint)bVar4 * -2 + 1;
          }
          local_44 = local_44 + local_14;
          local_40 = local_40 + local_10;
          cVar1 = FUN_005606c0(param_4,local_8);
          if (cVar1 != '\0') {
            FUN_00523da0(param_5,&local_24,&local_48,1,param_8,
                         *(int *)(param_4 + 0x788c) + local_8 * 0x38);
          }
        }
      }
    }
  }
  return;
}

