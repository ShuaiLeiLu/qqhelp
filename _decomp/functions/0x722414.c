// rea decompile_all
// name: FUN_00722414
// address: 0x722414
// body: available
// range: 0x722414-0x722546 inclusive
// range: 0x722551-0x722596 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72243c (push 0x722597 followed by fs-segment stack chaining); handler 0x722597 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x72244e (push 0x722547 followed by fs-segment stack chaining); handler 0x722547 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00722414(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_EDX;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined4 local_14;
  undefined1 local_d;
  int local_c;
  undefined4 local_8;
  
  local_24 = (int *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 4;
  do {
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  local_c = 0;
  local_28 = &LAB_00722597;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_d = 0;
  puStack_34 = &LAB_00722547;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = param_2;
  FUN_0040d0a8(param_2,(int)register0x00000010 + -0x18);
  FUN_004055a4((int)register0x00000010 + -0x18,s__cache_XTSaleCrops_007225b0);
  FUN_00405b74(&local_14,unaff_EBX);
  iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x5c))
                    (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_14);
  if (iVar2 != 0) {
    FUN_0040d0a8(local_8,(int)register0x00000010 + -0x20);
    FUN_004055a4((int)register0x00000010 + -0x20,s__cache_XTSaleCrops_007225b0);
    FUN_00405b74((int)register0x00000010 + -0x1c,unaff_EDI);
    iVar2 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x5c))
                      (*(int **)(*(int *)PTR_DAT_00786530 + 4),unaff_ESI);
    iVar2 = *(int *)(iVar2 + 8);
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        FUN_0040d0a8(local_8,&local_2c);
        FUN_004055a4(&local_2c,s__cache_XTSaleCrops_007225b0);
        FUN_00405b74(&local_28,local_2c);
        uVar3 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x5c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),local_28);
        FUN_005ecadc(uVar3,iVar5,&local_24);
        iVar4 = (**(code **)(*local_24 + 0x80))();
        if (local_c >> 0x1f == extraout_EDX && local_c == iVar4) {
          local_d = 1;
          *in_FS_OFFSET = uStack_38;
          goto LAB_00722551;
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  *in_FS_OFFSET = uStack_38;
LAB_00722551:
  piVar1 = local_24;
  *in_FS_OFFSET = local_2c;
  local_24 = (int *)&LAB_0072259e;
  local_28 = (undefined1 *)0x722566;
  FUN_004052dc(&local_2c,local_2c,piVar1);
  local_28 = (undefined1 *)0x72256e;
  FUN_004059e8(&local_28);
  local_28 = (undefined1 *)0x722576;
  FUN_00407300(&local_24);
  local_28 = (undefined1 *)0x72257e;
  FUN_004052dc((int)register0x00000010 + -0x20);
  local_28 = (undefined1 *)0x722586;
  FUN_004059e8((int)register0x00000010 + -0x1c);
  local_28 = (undefined1 *)0x72258e;
  FUN_004052dc((int)register0x00000010 + -0x18);
  local_28 = (undefined1 *)0x722596;
  FUN_004059e8(&local_14);
  return;
}

