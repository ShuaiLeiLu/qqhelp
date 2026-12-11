// rea decompile_all
// name: FUN_0051584c
// address: 0x51584c
// body: available
// range: 0x51584c-0x5159b1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0051584c(int *param_1,int *param_2,int param_3,undefined4 *param_4,undefined4 param_5,
                 int *param_6,int param_7)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 local_78 [9];
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_40;
  undefined4 local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [2];
  int local_14 [2];
  int local_c;
  int local_8;
  
  puVar5 = local_78;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *param_4;
    param_4 = param_4 + 1;
    puVar5 = puVar5 + 1;
  }
  local_54 = *param_6;
  local_50 = param_6[1];
  local_4c = param_6[2];
  local_48 = param_6[3];
  local_3c = (uint)CONCAT12((undefined1)param_5,CONCAT11(param_5._1_1_,param_5._2_1_));
  if (local_50 < 0) {
    local_50 = 0;
  }
  local_8 = param_3;
  iVar3 = (**(code **)(*param_2 + 0x20))();
  if (iVar3 + -1 < local_48) {
    local_48 = (**(code **)(*param_2 + 0x20))();
    local_48 = local_48 + -1;
  }
  if (local_54 < 0) {
    local_54 = 0;
  }
  iVar3 = (**(code **)(*param_2 + 0x2c))();
  if (iVar3 + -1 < local_4c) {
    local_4c = (**(code **)(*param_2 + 0x2c))();
    local_4c = local_4c + -1;
  }
  local_2c = FUN_0055aa68(&local_54,0);
  local_30 = FUN_0055aa54(&local_54,0);
  local_34 = (**(code **)(*param_1 + 0x20))();
  local_34 = local_34 + -1;
  local_38 = (**(code **)(*param_1 + 0x2c))();
  local_38 = local_38 + -1;
  cVar2 = FUN_0050b4d0(param_2,&local_c,local_1c);
  if (cVar2 != '\0') {
    cVar2 = FUN_0050b4d0(param_1,local_14,&local_20);
    if ((cVar2 != '\0') && (-1 < local_2c)) {
      local_40 = local_2c + 1;
      local_24 = 0;
      do {
        if ((param_7 <= local_34) && (-1 < param_7)) {
          local_28 = local_54;
          if (-1 < local_30) {
            iVar4 = local_30 + 1;
            iVar3 = local_8;
            do {
              if ((iVar3 <= local_38) && (-1 < iVar3)) {
                puVar1 = (uint *)((local_24 + local_50) * local_1c[0] + local_c + local_28 * 4);
                if (*puVar1 != local_3c) {
                  *(uint *)(local_20 * param_7 + local_14[0] + iVar3 * 4) = *puVar1;
                }
                local_28 = local_28 + 1;
                iVar3 = iVar3 + 1;
              }
              iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
          }
        }
        param_7 = param_7 + 1;
        local_24 = local_24 + 1;
        local_40 = local_40 + -1;
      } while (local_40 != 0);
    }
  }
  return;
}

