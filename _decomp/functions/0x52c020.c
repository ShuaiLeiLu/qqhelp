// rea decompile_all
// name: FUN_0052c020
// address: 0x52c020
// body: available
// range: 0x52c020-0x52c132 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0052c020(int *param_1,int *param_2,int param_3,int *param_4,int param_5)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [3];
  int local_10;
  int local_c;
  int local_8;
  
  local_44 = *param_4;
  local_40 = param_4[1];
  local_3c = param_4[2];
  local_38 = param_4[3];
  if (local_40 < 0) {
    local_40 = 0;
  }
  local_8 = param_3;
  iVar3 = (**(code **)(*param_2 + 0x20))();
  if (iVar3 + -1 < local_38) {
    local_38 = (**(code **)(*param_2 + 0x20))();
    local_38 = local_38 + -1;
  }
  if (local_44 < 0) {
    local_44 = 0;
  }
  iVar3 = (**(code **)(*param_2 + 0x2c))();
  if (iVar3 + -1 < local_3c) {
    local_3c = (**(code **)(*param_2 + 0x2c))();
    local_3c = local_3c + -1;
  }
  iVar3 = (**(code **)(*param_1 + 0x20))();
  local_24 = param_5;
  local_28 = local_40;
  cVar2 = FUN_0050b4d0(param_2,&local_10,local_1c);
  if (cVar2 != '\0') {
    cVar2 = FUN_0050b4d0(param_1,&local_c,&local_20);
    if ((cVar2 != '\0') && (-1 < local_38 - local_40)) {
      local_34 = (local_38 - local_40) + 1;
      do {
        if ((local_24 <= iVar3 + -1) && (-1 < local_24)) {
          if (-1 < local_3c - local_44) {
            iVar5 = (local_3c - local_44) + 1;
            iVar4 = local_44;
            iVar6 = local_8;
            do {
              piVar1 = (int *)(local_1c[0] * local_28 + local_10 + iVar4 * 4);
              if (*piVar1 != 0xff00ff) {
                *(int *)(local_20 * local_24 + local_c + iVar6 * 4) = *piVar1;
              }
              iVar6 = iVar6 + 1;
              iVar4 = iVar4 + 1;
              iVar5 = iVar5 + -1;
            } while (iVar5 != 0);
          }
        }
        local_24 = local_24 + 1;
        local_28 = local_28 + 1;
        local_34 = local_34 + -1;
      } while (local_34 != 0);
    }
  }
  return;
}

