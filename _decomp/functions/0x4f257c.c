// rea decompile_all
// name: FUN_004f257c
// address: 0x4f257c
// body: available
// range: 0x4f257c-0x4f26d0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f257c(int *param_1,char param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int local_10;
  int local_c;
  
  if (param_2 == '\0') {
    local_c = (**(code **)(*param_1 + 0x2c))();
    if (-1 < local_c + -1) {
      iVar6 = 0;
      do {
        iVar1 = (**(code **)(*param_1 + 0x20))();
        local_10 = (int)(iVar1 - 1U) >> 1;
        if (local_10 < 0) {
          local_10 = local_10 + (uint)((iVar1 - 1U & 1) != 0);
        }
        if (-1 < local_10) {
          local_10 = local_10 + 1;
          iVar1 = 0;
          do {
            uVar2 = FUN_0043b8dc(param_1);
            uVar2 = FUN_00436e38(uVar2,iVar6,iVar1);
            iVar3 = (**(code **)(*param_1 + 0x20))();
            iVar3 = (iVar3 - iVar1) + -1;
            uVar4 = FUN_0043b8dc(param_1);
            uVar4 = FUN_00436e38(uVar4,iVar6,iVar3);
            uVar5 = FUN_0043b8dc(param_1);
            FUN_00436e64(uVar5,iVar6,iVar1,uVar4);
            iVar3 = (**(code **)(*param_1 + 0x20))();
            uVar4 = FUN_0043b8dc(param_1);
            FUN_00436e64(uVar4,iVar6,(iVar3 - iVar1) + -1,uVar2);
            iVar1 = iVar1 + 1;
            local_10 = local_10 + -1;
          } while (local_10 != 0);
        }
        iVar6 = iVar6 + 1;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
  }
  else {
    local_c = (**(code **)(*param_1 + 0x20))();
    if (-1 < local_c + -1) {
      iVar6 = 0;
      do {
        iVar1 = (**(code **)(*param_1 + 0x2c))();
        local_10 = (int)(iVar1 - 1U) >> 1;
        if (local_10 < 0) {
          local_10 = local_10 + (uint)((iVar1 - 1U & 1) != 0);
        }
        if (-1 < local_10) {
          local_10 = local_10 + 1;
          iVar1 = 0;
          do {
            uVar2 = FUN_0043b8dc(param_1);
            uVar2 = FUN_00436e38(uVar2,iVar1,iVar6);
            iVar3 = (**(code **)(*param_1 + 0x2c))();
            iVar3 = (iVar3 - iVar1) + -1;
            uVar4 = FUN_0043b8dc(param_1);
            uVar4 = FUN_00436e38(uVar4,iVar3,iVar6);
            uVar5 = FUN_0043b8dc(param_1);
            FUN_00436e64(uVar5,iVar1,iVar6,uVar4);
            iVar3 = (**(code **)(*param_1 + 0x2c))();
            uVar4 = FUN_0043b8dc(param_1);
            FUN_00436e64(uVar4,(iVar3 - iVar1) + -1,iVar6,uVar2);
            iVar1 = iVar1 + 1;
            local_10 = local_10 + -1;
          } while (local_10 != 0);
        }
        iVar6 = iVar6 + 1;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
  }
  return;
}

