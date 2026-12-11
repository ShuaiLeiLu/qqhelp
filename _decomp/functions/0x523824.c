// rea decompile_all
// name: FUN_00523824
// address: 0x523824
// body: available
// range: 0x523824-0x52398d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00523824(int *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_1c;
  int local_18;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  undefined4 local_10;
  int local_c;
  int local_8;
  
  local_40 = *param_2;
  local_3c = param_2[1];
  local_38 = param_2[2];
  local_34 = param_2[3];
  if (local_40 < 0) {
    local_40 = 0;
  }
  if (local_3c < 0) {
    local_3c = 0;
  }
  iVar4 = (**(code **)(*param_1 + 0x2c))();
  if (iVar4 + -1 < local_38) {
    local_38 = (**(code **)(*param_1 + 0x2c))();
    local_38 = local_38 + -1;
  }
  iVar4 = (**(code **)(*param_1 + 0x20))();
  if (iVar4 + -1 < local_34) {
    local_34 = (**(code **)(*param_1 + 0x20))();
    local_34 = local_34 + -1;
  }
  uVar5 = FUN_004358a0(param_4);
  local_10._0_1_ = (undefined1)uVar5;
  local_11 = (undefined1)local_10;
  local_10._1_1_ = (undefined1)((uint)uVar5 >> 8);
  local_12 = local_10._1_1_;
  local_10._2_1_ = (undefined1)((uint)uVar5 >> 0x10);
  local_13 = local_10._2_1_;
  local_10 = uVar5;
  cVar2 = FUN_0050b4d0(param_1,&local_8,&local_18);
  if (cVar2 != '\0') {
    if (local_3c <= local_34) {
      local_30 = (local_34 - local_3c) + 1;
      local_1c = local_3c;
      do {
        local_c = local_18 * local_1c + local_8;
        if (local_40 <= local_38) {
          iVar6 = (local_38 - local_40) + 1;
          iVar4 = local_40;
          do {
            puVar1 = (undefined1 *)(local_c + iVar4 * 4);
            uVar3 = FUN_004034f4();
            puVar1[2] = uVar3;
            uVar3 = FUN_004034f4();
            puVar1[1] = uVar3;
            uVar3 = FUN_004034f4();
            *puVar1 = uVar3;
            iVar4 = iVar4 + 1;
            iVar6 = iVar6 + -1;
          } while (iVar6 != 0);
        }
        local_1c = local_1c + 1;
        local_30 = local_30 + -1;
      } while (local_30 != 0);
    }
  }
  return;
}

