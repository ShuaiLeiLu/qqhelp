// rea decompile_all
// name: FUN_00433794
// address: 0x433794
// body: available
// range: 0x433794-0x433860 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00433794(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puStack_61c;
  int local_618;
  undefined4 uStack_614;
  byte local_610 [510];
  undefined1 auStack_412 [1026];
  
  local_618 = 0;
  do {
    iVar1 = (**(code **)(*param_1 + 0xc))(param_1,local_610,0x1fe);
    iVar2 = 0;
    puStack_61c = auStack_412;
    if (0 < iVar1) {
      do {
        iVar3 = iVar1 - iVar2;
        if (2 < iVar3) {
          iVar3 = 3;
        }
        uStack_614 = (uint)local_610[iVar2];
        if (1 < iVar3) {
          uStack_614._0_2_ = CONCAT11(local_610[iVar2 + 1],local_610[iVar2]);
          uStack_614 = (uint)(ushort)uStack_614;
        }
        if (2 < iVar3) {
          uStack_614 = (uint)CONCAT12(local_610[iVar2 + 2],(ushort)uStack_614);
        }
        FUN_00433688(uStack_614,iVar3,puStack_61c);
        iVar2 = iVar2 + 3;
        puStack_61c = puStack_61c + 4;
        local_618 = local_618 + 4;
        if (0x4b < local_618) {
          local_618 = 0;
        }
      } while (iVar2 < iVar1);
    }
    (**(code **)(*param_2 + 0x10))(param_2,auStack_412,(int)puStack_61c - (int)auStack_412);
  } while (iVar1 != 0);
  return;
}

