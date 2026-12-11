// rea decompile_all
// name: FUN_00515364
// address: 0x515364
// body: available
// range: 0x515364-0x51547a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00515364(int *param_1,int *param_2,int param_3,undefined4 param_4,int param_5)

{
  int *piVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_48;
  int local_38;
  int local_34;
  int local_30;
  int local_1c;
  int local_18 [2];
  int local_10 [2];
  int local_8;
  
  iVar4 = (**(code **)(*param_2 + 0x2c))();
  iVar5 = (**(code **)(*param_2 + 0x20))();
  iVar6 = (**(code **)(*param_1 + 0x2c))();
  iVar7 = (**(code **)(*param_1 + 0x20))();
  local_38 = 0;
  iVar5 = FUN_0043da8c(iVar7 + -1,param_5 + iVar5 + -1);
  local_34 = FUN_0043db50(param_5,0);
  iVar4 = FUN_0043da8c(iVar6 + -1,iVar4 + -1 + param_3);
  iVar6 = FUN_0043db50(param_3,0);
  cVar3 = FUN_0050b4d0(param_2,&local_8,local_18);
  if (cVar3 != '\0') {
    cVar3 = FUN_0050b4d0(param_1,local_10,&local_1c);
    if (cVar3 != '\0') {
      iVar7 = FUN_00523998(param_4);
      if (local_34 <= iVar5) {
        local_48 = (iVar5 - local_34) + 1;
        do {
          iVar5 = 0;
          if (iVar6 <= iVar4) {
            iVar8 = (iVar4 - iVar6) + 1;
            local_30 = iVar6;
            do {
              piVar1 = (int *)(local_18[0] * local_38 + local_8 + iVar5 * 4);
              piVar2 = (int *)(local_1c * local_34 + local_10[0] + local_30 * 4);
              if (*piVar1 != iVar7) {
                *piVar2 = *piVar1;
                *(undefined1 *)((int)piVar2 + 3) = 0xff;
              }
              iVar5 = iVar5 + 1;
              local_30 = local_30 + 1;
              iVar8 = iVar8 + -1;
            } while (iVar8 != 0);
          }
          local_38 = local_38 + 1;
          local_34 = local_34 + 1;
          local_48 = local_48 + -1;
        } while (local_48 != 0);
      }
    }
  }
  return;
}

