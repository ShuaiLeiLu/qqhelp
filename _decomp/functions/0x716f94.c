// rea decompile_all
// name: FUN_00716f94
// address: 0x716f94
// body: available
// range: 0x716f94-0x717006 inclusive
// range: 0x71702b-0x717137 inclusive
// range: 0x717142-0x71714a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x716fb0 (push 0x717138 followed by fs-segment stack chaining); handler 0x717138 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00716f94(int param_1,int param_2,undefined3 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  uStack_8 = 0;
  puStack_1c = &LAB_00717138;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (((char)param_3 != '\0') &&
     (cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_ForZJOrder_00717150),
     puVar1 = puStack_18, cVar2 != '\0')) {
    uStack_8 = CONCAT13(1,param_3);
  }
  puStack_18 = puVar1;
  iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0x664));
  if (iVar3 < param_2) {
    *in_FS_OFFSET = uStack_20;
  }
  else {
    if ((char)param_3 != '\0') {
      uStack_8 = 0x1000000;
    }
    switch(param_2) {
    case 1:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit1_0071716c);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 2:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit24_00717188);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 3:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit3_007171a8);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 4:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit24_00717188);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 5:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit5_007171c4);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 6:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit6_007171e0);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 7:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit7_007171fc);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
      break;
    case 8:
      cVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoCommit8_00717218);
      if (cVar2 != '\0') {
        uStack_8 = 0x1000000;
      }
    }
    *in_FS_OFFSET = uStack_20;
  }
  return uStack_8 >> 0x18;
}

