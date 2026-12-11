// rea decompile_all
// name: FUN_004d3640
// address: 0x4d3640
// body: available
// range: 0x4d3640-0x4d374b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d3640(int *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_2c;
  char cStack_25;
  int local_24;
  int iStack_20;
  int local_1c;
  undefined4 uStack_18;
  int iStack_14;
  
  local_2c = 0xff00ff;
  cVar1 = FUN_0050b4d0(param_1,&local_24,&local_1c);
  if (cVar1 != '\0') {
    iVar2 = (**(code **)(*param_1 + 0x20))();
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      iStack_14 = iVar2;
      do {
        iStack_20 = local_1c * iVar5 + local_24;
        iVar2 = (**(code **)(*param_1 + 0x2c))();
        if (-1 < iVar2 + -1) {
          iVar4 = 0;
          do {
            cStack_25 = (char)((uint)*(undefined4 *)(iStack_20 + iVar4 * 4) >> 0x18);
            if (cStack_25 != '\0') {
              local_2c = 0x1fffffff;
              break;
            }
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        if (local_2c == 0x1fffffff) break;
        iVar5 = iVar5 + 1;
        iStack_14 = iStack_14 + -1;
      } while (iStack_14 != 0);
    }
  }
  if (local_2c == 0xff00ff) {
    iVar2 = (**(code **)(*param_1 + 0x20))();
    iVar2 = iVar2 + -1;
    uVar3 = FUN_0043b8dc(param_1);
    iVar2 = FUN_00436e38(uVar3,0,iVar2);
    iStack_14 = (**(code **)(*param_1 + 0x2c))();
    if (-1 < iStack_14 + -1) {
      iVar5 = 0;
      do {
        iVar4 = (**(code **)(*param_1 + 0x20))();
        if (-1 < iVar4 + -1) {
          iVar6 = 0;
          do {
            uStack_18 = FUN_00522d20(param_1,iVar5,iVar6);
            if (uStack_18 != iVar2) {
              uStack_18 = CONCAT13(0xff,(undefined3)uStack_18);
              FUN_00522d4c(param_1,iVar5,iVar6,uStack_18);
            }
            iVar6 = iVar6 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        iVar5 = iVar5 + 1;
        iStack_14 = iStack_14 + -1;
      } while (iStack_14 != 0);
    }
  }
  return;
}

