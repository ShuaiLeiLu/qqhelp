// rea decompile_all
// name: FUN_005de7e0
// address: 0x5de7e0
// body: available
// range: 0x5de7e0-0x5de9c4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5de801 (push 0x5de9c5 followed by fs-segment stack chaining); handler 0x5de9c5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005de7e0(int param_1,char *param_2)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined *puVar5;
  undefined1 *puVar6;
  char *pcVar7;
  undefined *puVar8;
  char *pcVar9;
  undefined1 *local_2c;
  char *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (char *)((int)register0x00000010 + -4);
  iVar4 = 5;
  do {
    local_8 = (int *)0x0;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_20 = &LAB_005de9c5;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = *(char **)(*(int *)(param_1 + 0x14) + 0x28);
  local_2c = (undefined1 *)0x5de814;
  iVar4 = (**(code **)PTR_DAT_00786dd4)();
  pcVar9 = local_28;
  *(int *)(param_1 + 0xc) = iVar4;
  if (iVar4 == 0) {
    local_28 = (char *)0x5de82b;
    FUN_004077e0(PTR_PTR_00786464,(int)register0x00000010 + -0x10,pcVar9);
    local_28 = (char *)0x5de83a;
    FUN_00594e4c(PTR_PTR_005db36c,1,unaff_EBX);
    local_28 = (char *)0x5de83f;
    FUN_00404c50();
  }
  local_28 = (char *)0x5de849;
  iVar4 = FUN_005d9784(*(undefined4 *)(param_1 + 0xc),param_1);
  if (iVar4 < 1) {
    local_28 = (char *)0x5de85c;
    FUN_004077e0(PTR_PTR_00787428,(int)register0x00000010 + -0x14);
    local_2c = (undefined1 *)0x5de86f;
    func_0x005d1878(PTR_PTR_005db6bc,*(undefined4 *)(param_1 + 0xc),iVar4);
  }
  local_2c = *(undefined1 **)(param_1 + 0xc);
  local_28 = param_2;
  iVar4 = (**(code **)PTR_DAT_00786c2c)();
  if (iVar4 < 1) {
    local_28 = (char *)0x5de893;
    FUN_004077e0(PTR_PTR_00787424,(int)register0x00000010 + -0x18);
    local_2c = (undefined1 *)0x5de8a6;
    func_0x005d1878(PTR_PTR_005db658,*(undefined4 *)(param_1 + 0xc),iVar4);
  }
  local_28 = *(char **)(param_1 + 0xc);
  local_2c = (undefined1 *)0x5de8b3;
  iVar4 = (**(code **)PTR_DAT_00786de8)();
  pcVar9 = local_28;
  if (iVar4 < 1) {
    local_28 = (char *)0x5de8c7;
    FUN_004077e0(PTR_PTR_00787450,&local_1c,pcVar9);
    local_28 = local_1c;
    local_2c = (undefined1 *)0x5de8da;
    func_0x005d1878(PTR_PTR_005db724,*(undefined4 *)(param_1 + 0xc),iVar4);
  }
  local_28 = (char *)0x5de8e2;
  uVar2 = FUN_00407300(&local_8);
  local_28 = (char *)0x5de8f1;
  cVar1 = FUN_00414374(*(undefined4 *)(param_1 + 4),&DAT_005de9d4,uVar2);
  if (cVar1 != '\0') {
    local_28 = (char *)0x5de901;
    piVar3 = (int *)(**(code **)(*local_8 + 0x18))();
    if (piVar3 != (int *)0x0) {
      local_28 = s_Cipher__name___005de9ec;
      local_2c = (undefined1 *)0x5de917;
      uVar2 = FUN_005dedac(param_1);
      local_2c = (undefined1 *)0x5de91f;
      FUN_005def9c(uVar2,&local_20);
      local_2c = local_20;
      uVar2 = FUN_005dedac(param_1);
      FUN_005def54(uVar2,&local_24);
      FUN_005dedac(param_1);
      uVar2 = FUN_005defcc();
      FUN_0040d0a8(uVar2,&local_28);
      puVar8 = &DAT_005dea04;
      pcVar7 = s_version___005dea38;
      pcVar9 = local_28;
      uVar2 = FUN_005dedac(param_1);
      FUN_005deff8(uVar2,&local_2c);
      puVar5 = &DAT_005dea04;
      puVar6 = local_2c;
      FUN_0040565c(&local_c,0xc);
      (**(code **)(*piVar3 + 0x108))(piVar3,local_c,*piVar3,puVar5,puVar6,pcVar7,puVar8,pcVar9);
    }
    local_28 = (char *)0x5de9a2;
    FUN_00407300(&local_8);
  }
  pcVar9 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_005de9cc;
  local_20 = (undefined1 *)0x5de9bc;
  FUN_00405300(&local_2c,9,pcVar9);
  local_20 = (undefined1 *)0x5de9c4;
  FUN_00407300(&local_8);
  return;
}

