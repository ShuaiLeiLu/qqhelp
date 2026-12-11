// rea decompile_all
// name: FUN_0055fc4c
// address: 0x55fc4c
// body: available
// range: 0x55fc4c-0x55fdc9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055fc4c(int param_1,byte param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int iVar4;
  undefined1 uVar5;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  undefined4 local_14;
  
  if (((*(byte *)(param_1 + 0x1c) & 1) == 0) && ((*(byte *)(param_1 + 0x1c) & 2) == 0)) {
    FUN_004c1ec0(0);
    if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0 & param_2) != 0) {
      FUN_00522480(param_1);
    }
    if (*(int *)(param_1 + 0x44) != 0) {
      *(undefined4 *)(*(int *)(param_1 + 0x44) + 0x1c) = 0xffffffff;
    }
    *(undefined1 *)(*(int *)(param_1 + 0x7888) + 4) = 0;
    *PTR_PTR_0078707c = 1;
    FUN_0055f120(param_1);
    local_20 = 0xa100;
    local_1c = FUN_00408bc8(0,CONCAT22(extraout_var,1));
    local_14 = 0;
    local_18 = param_1;
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      FUN_00522804(&local_20);
    }
    else {
      iVar1 = FUN_00478314(*(undefined4 *)PTR_DAT_007876e4);
      if (-1 < iVar1 + -1) {
        iVar4 = 0;
        do {
          iVar2 = FUN_00478300(*(undefined4 *)PTR_DAT_007876e4,iVar4);
          uVar5 = *(int *)(iVar2 + 8) == 0;
          if (!(bool)uVar5) {
            iVar2 = FUN_00478300(*(undefined4 *)PTR_DAT_007876e4,iVar4);
            FUN_004056e8(*(undefined4 *)(iVar2 + 8),s_AppBuilder_0055fdd4);
            if (!(bool)uVar5) {
              iVar2 = FUN_00478300(*(undefined4 *)PTR_DAT_007876e4,iVar4);
              FUN_004056e8(*(undefined4 *)(iVar2 + 8),s_PropertyInspector_0055fde8);
              if (!(bool)uVar5) {
                uVar3 = FUN_00478300(*(undefined4 *)PTR_DAT_007876e4,iVar4);
                FUN_0051cb88(uVar3,&local_20);
                FUN_00522934(&local_20);
              }
            }
          }
          iVar4 = iVar4 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
    }
    *PTR_PTR_0078707c = 0;
    *(undefined1 *)(*(int *)(param_1 + 0x7888) + 4) = 1;
    if ((param_1 == DAT_0078cd40) && (*(char *)(param_1 + 0x74) == '\0')) {
      FUN_00568238(param_1);
    }
    if (*(int *)PTR_DAT_00787634 != 0) {
      (**(code **)PTR_DAT_00787634)(1);
    }
    if (*(int *)PTR_DAT_007870ec != 0) {
      (**(code **)PTR_DAT_007870ec)();
    }
    if (param_2 != 0) {
      FUN_005604a4(param_1,0);
    }
  }
  return;
}

