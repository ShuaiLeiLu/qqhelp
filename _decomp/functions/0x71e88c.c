// rea decompile_all
// name: FUN_0071e88c
// address: 0x71e88c
// body: available
// range: 0x71e88c-0x71e94b inclusive
// range: 0x71e956-0x71e96b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71e8a8 (push 0x71e96c followed by fs-segment stack chaining); handler 0x71e96c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x71e8ba (push 0x71e94c followed by fs-segment stack chaining); handler 0x71e94c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0071e88c(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_EDX;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (int *)0x0;
  puStack_24 = &LAB_0071e96c;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_9 = 0;
  puStack_30 = &LAB_0071e94c;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_2;
  iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x5c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTFriCrops_0071e984);
  if (iVar2 != 0) {
    iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x5c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTFriCrops_0071e984);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        uVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x5c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_XTFriCrops_0071e984);
        FUN_005ecadc(uVar3,iVar5,&local_10);
        iVar4 = (**(code **)(*local_10 + 0x80))();
        if (local_8 >> 0x1f == extraout_EDX && local_8 == iVar4) {
          local_9 = 1;
          *in_FS_OFFSET = uStack_34;
          goto LAB_0071e956;
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  *in_FS_OFFSET = uStack_34;
LAB_0071e956:
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0071e973;
  puStack_24 = (undefined1 *)0x71e96b;
  FUN_00407300(&local_10,uStack_28,puVar1);
  return;
}

