// rea decompile_all
// name: FUN_005ccfa8
// address: 0x5ccfa8
// body: available
// range: 0x5ccfa8-0x5cd0eb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ccfa8(int *param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5)

{
  int *piVar1;
  uint uVar2;
  uint extraout_EDX;
  int iVar3;
  bool bVar4;
  uint local_1c;
  uint local_18;
  uint local_14;
  int local_10;
  
  FUN_00406b60(param_3,PTR_DAT_005952f4);
  local_14 = param_4;
  local_10 = param_5;
  iVar3 = 0;
  piVar1 = &DAT_00781c8c;
  do {
    param_1[iVar3 + 2] = *piVar1;
    iVar3 = iVar3 + 1;
    piVar1 = piVar1 + 1;
  } while (iVar3 != 4);
  do {
    if (local_10 == 0) {
      if (local_14 < 0x40) goto LAB_005cd01d;
    }
    else if (local_10 < 0) {
LAB_005cd01d:
      iVar3 = FUN_00599d70(param_2,param_1 + 1,0,local_14,local_10);
      *(undefined1 *)(param_1[1] + iVar3) = 0x80;
      iVar3 = iVar3 + 1;
      if (0x38 < iVar3) {
        if (iVar3 < 0x40) {
          do {
            *(undefined1 *)(param_1[1] + iVar3) = 0;
            iVar3 = iVar3 + 1;
          } while (iVar3 != 0x40);
        }
        (**(code **)(*param_1 + 0x1c))();
        iVar3 = 0;
      }
      if (iVar3 < 0x38) {
        do {
          *(undefined1 *)(param_1[1] + iVar3) = 0;
          iVar3 = iVar3 + 1;
        } while (iVar3 != 0x38);
      }
      local_1c = FUN_004063fc(param_4,param_5);
      iVar3 = 0x38;
      local_18 = extraout_EDX;
      do {
        *(undefined1 *)(param_1[1] + iVar3) = (undefined1)local_1c;
        local_1c = local_1c >> 8 | local_18 << 0x18;
        local_18 = local_18 >> 8;
        iVar3 = iVar3 + 1;
      } while (iVar3 != 0x40);
      (**(code **)(*param_1 + 0x1c))();
      FUN_00406a34(param_3,PTR_DAT_005952f4,1,0x10);
      iVar3 = 0;
      do {
        FUN_0059787c(param_1[iVar3 + 2],param_3,iVar3 << 2);
        iVar3 = iVar3 + 1;
      } while (iVar3 != 4);
      return;
    }
    uVar2 = FUN_00599d70(param_2,param_1 + 1,0,0x40,0);
    (**(code **)(*param_1 + 0x1c))();
    bVar4 = local_14 < uVar2;
    local_14 = local_14 - uVar2;
    local_10 = (local_10 - ((int)uVar2 >> 0x1f)) - (uint)bVar4;
  } while( true );
}

