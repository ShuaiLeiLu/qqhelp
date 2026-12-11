// rea decompile_all
// name: FUN_006ef1b8
// address: 0x6ef1b8
// body: available
// range: 0x6ef1b8-0x6ef318 inclusive
// range: 0x6ef354-0x6ef36e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ef1da (push 0x6ef36f followed by fs-segment stack chaining); handler 0x6ef36f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ef1ec (push 0x6ef34a followed by fs-segment stack chaining); handler 0x6ef34a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ef227 (push 0x6ef319 followed by fs-segment stack chaining); handler 0x6ef319 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ef1b8(int param_1)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  char *pcVar5;
  undefined4 uVar6;
  char *pcVar7;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_11;
  int *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_006ef36f;
  local_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_38;
  local_11 = 0;
  puStack_40 = &LAB_006ef34a;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_8 = param_1;
  if (*PTR_DAT_007867dc != '\0') {
    *in_FS_OFFSET = uStack_44;
    *in_FS_OFFSET = local_38;
    puStack_30 = &LAB_006ef376;
    puStack_34 = (undefined1 *)0x6ef36e;
    puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00405300(&local_20,3,(int)register0x00000010 + -4);
    return;
  }
  puStack_4c = (undefined1 *)0x6ef20d;
  CoInitialize((LPVOID)0x0);
  local_10 = (int *)FUN_004adc44(*(undefined4 *)PTR_DAT_007875c0);
  puStack_4c = &LAB_006ef319;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  piVar2 = (int *)FUN_00653d54(local_10);
  (**(code **)(*piVar2 + 0x44))();
  pcVar7 = s_SELECT___FROM_Lands_WHERE_uId__006ef388;
  FUN_0040d194(&local_20);
  FUN_0040cb90(local_20,&local_1c);
  pcVar5 = s_ORDER_BY_LandID_006ef3b0;
  uVar6 = local_1c;
  FUN_0040565c(&local_18,3);
  uVar3 = local_18;
  piVar2 = (int *)FUN_00653d54(local_10);
  (**(code **)(*piVar2 + 0x38))(piVar2,uVar3,*piVar2,pcVar5,uVar6);
  FUN_0063f524(local_10);
  cVar1 = FUN_00641974(local_10);
  if (cVar1 == '\0') {
    uVar3 = (**(code **)(*local_10 + 0x14c))();
    FUN_00406a34(local_8 + 0xa0,PTR_DAT_006eb4f4,1,uVar3);
    iVar4 = FUN_00406858(*(undefined4 *)(local_8 + 0xa0));
    if (-1 < iVar4 + -1) {
      local_c = 0;
      do {
        FUN_006eed50();
        FUN_00641d64(local_10);
        local_c = local_c + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    FUN_006ee700(local_8);
  }
  *in_FS_OFFSET = pcVar5;
  FUN_0063f530(local_10,pcVar5,pcVar7,&DAT_006ef320);
  FUN_004ae074(*(undefined4 *)PTR_DAT_007875c0,local_10);
  return;
}

