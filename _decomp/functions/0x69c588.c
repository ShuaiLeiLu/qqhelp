// rea decompile_all
// name: FUN_0069c588
// address: 0x69c588
// body: available
// range: 0x69c588-0x69c751 inclusive
// range: 0x69c76d-0x69c78f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69c5a8 (push 0x69c790 followed by fs-segment stack chaining); handler 0x69c790 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69c5ba (push 0x69c763 followed by fs-segment stack chaining); handler 0x69c763 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69c617 (push 0x69c752 followed by fs-segment stack chaining); handler 0x69c752 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0069c588(int param_1)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  char *pcVar6;
  undefined1 *puVar7;
  char *pcVar8;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 6;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_0069c790;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_0069c763;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  if (*PTR_DAT_007867dc != '\0') {
    *in_FS_OFFSET = uStack_30;
    *in_FS_OFFSET = local_24;
    local_1c = &LAB_0069c797;
    local_20 = (undefined1 *)0x69c782;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041b448((int)register0x00000010 + -0x34,local_24,(int)register0x00000010 + -4);
    local_20 = (undefined1 *)0x69c78f;
    FUN_00405300(&local_24,4);
    return;
  }
  uStack_38 = (undefined1 *)0x69c5db;
  CoInitialize((LPVOID)0x0);
  FUN_00406b60(param_1 + 0x68,PTR_DAT_00699b48);
  FUN_00406b60(param_1 + 0x6c,PTR_DAT_00699ce0);
  piVar2 = (int *)FUN_004adc44(*(undefined4 *)PTR_DAT_007875c0);
  uStack_38 = &LAB_0069c752;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  piVar3 = (int *)FUN_00653d54(piVar2);
  (**(code **)(*piVar3 + 0x44))();
  pcVar8 = s_SELECT___FROM_Animals_WHERE_uId__0069c7ac;
  FUN_0040d194(&local_20);
  FUN_0040cb90(local_20,&local_1c);
  pcVar6 = s_ORDER_BY_sId_0069c7d8;
  puVar7 = local_1c;
  FUN_0040565c((int)register0x00000010 + -0x18,3);
  piVar3 = (int *)FUN_00653d54(piVar2);
  (**(code **)(*piVar3 + 0x38))(piVar3,unaff_EDI,*piVar3,pcVar6,puVar7);
  FUN_0063f524(piVar2);
  cVar1 = FUN_00641974(piVar2);
  if (cVar1 == '\0') {
    FUN_00640458(piVar2,&PTR_LAB_0069c7f0,(int)register0x00000010 + -0x34);
    FUN_0041eae4(&local_24,(int)register0x00000010 + -0x34);
    iVar5 = FUN_0040559c(local_24);
    if (7 < iVar5) {
      uVar4 = (**(code **)(*piVar2 + 0x14c))();
      FUN_00406a34(param_1 + 0x68,PTR_DAT_00699b48,1,uVar4);
      iVar5 = (**(code **)(*piVar2 + 0x14c))();
      if (-1 < iVar5 + -1) {
        do {
          FUN_0069c280();
          FUN_00641d64(piVar2);
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
    }
    FUN_0069be68(param_1);
  }
  *in_FS_OFFSET = pcVar6;
  FUN_0063f530(piVar2,pcVar6,pcVar8,&DAT_0069c759);
  FUN_004ae074(*(undefined4 *)PTR_DAT_007875c0,piVar2);
  if (*(char *)(param_1 + 0x80) != '\0') {
    *(byte *)(param_1 + 0x80) = *(byte *)(param_1 + 0xcc) ^ 1;
  }
  return;
}

