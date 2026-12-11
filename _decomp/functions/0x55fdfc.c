// rea decompile_all
// name: FUN_0055fdfc
// address: 0x55fdfc
// body: available
// range: 0x55fdfc-0x55ff67 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055fdfc(int param_1)

{
  undefined *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined2 extraout_var;
  int iVar6;
  undefined1 uVar7;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  int iStack_18;
  undefined4 uStack_14;
  
  puVar1 = PTR_DAT_007876e4;
  cVar2 = FUN_00567158(param_1);
  if ((cVar2 != '\0') && (*(int *)PTR_DAT_00787634 != 0)) {
    (**(code **)PTR_DAT_00787634)(0);
  }
  *(undefined1 *)(param_1 + 0x7ab0) = 1;
  FUN_004c1ec0(0);
  FUN_00568290(param_1);
  *(undefined1 *)(*(int *)(param_1 + 0x7888) + 4) = 0;
  uStack_20 = 0xa100;
  uStack_1c = FUN_00408bc8(0,CONCAT22(extraout_var,2));
  uStack_14 = 0;
  iStack_18 = param_1;
  if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
    FUN_00522804(&uStack_20);
  }
  else {
    iVar3 = FUN_00478314(*(undefined4 *)puVar1);
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        iVar4 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
        uVar7 = *(int *)(iVar4 + 8) == 0;
        if (!(bool)uVar7) {
          iVar4 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
          FUN_004056e8(*(undefined4 *)(iVar4 + 8),s_AppBuilder_0055ff70);
          if (!(bool)uVar7) {
            iVar4 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
            iVar4 = FUN_004058e0(s_EditWindow__0055ff84,*(undefined4 *)(iVar4 + 8));
            if (iVar4 < 1) {
              iVar4 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
              iVar4 = FUN_004058e0(s_DockSite_0055ff98,*(undefined4 *)(iVar4 + 8));
              uVar7 = iVar4 == 0;
              if (iVar4 < 1) {
                iVar4 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
                FUN_004056e8(*(undefined4 *)(iVar4 + 8),s_PropertyInspector_0055ffac);
                if (!(bool)uVar7) {
                  uVar5 = FUN_00478300(*(undefined4 *)puVar1,iVar6);
                  FUN_0051cb88(uVar5,&uStack_20);
                  FUN_00522934(&uStack_20);
                }
              }
            }
          }
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  FUN_00562de4(param_1);
  FUN_00562e74(param_1);
  FUN_00406a34(param_1 + 0x7894,PTR_DAT_004b5f0c,1,0);
  *(undefined1 *)(param_1 + 0x7ab0) = 0;
  return;
}

