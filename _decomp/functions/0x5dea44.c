// rea decompile_all
// name: FUN_005dea44
// address: 0x5dea44
// body: available
// range: 0x5dea44-0x5dec63 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dea67 (push 0x5dec64 followed by fs-segment stack chaining); handler 0x5dec64 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dea44(int param_1,char *param_2)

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
  undefined1 *local_30;
  char *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  char *local_c;
  undefined4 local_8;
  
  local_20 = (char *)((int)register0x00000010 + -4);
  local_10 = 5;
  do {
    local_8 = (int *)0x0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_005dec64;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = (char *)0x5dea72;
  local_c = param_2;
  uVar2 = FUN_00407300(&local_8);
  local_2c = (char *)0x5dea81;
  cVar1 = FUN_00414374(*(undefined4 *)(param_1 + 4),&DAT_005dec74,uVar2);
  if (cVar1 == '\0') {
    piVar3 = (int *)0x0;
  }
  else {
    local_2c = (char *)0x5dea8d;
    piVar3 = (int *)(**(code **)(*local_8 + 0x18))();
  }
  local_2c = *(char **)(*(int *)(param_1 + 0x14) + 0x28);
  local_30 = (undefined1 *)0x5deaa3;
  iVar4 = (**(code **)PTR_DAT_00786dd4)();
  pcVar9 = local_2c;
  *(int *)(param_1 + 0xc) = iVar4;
  if (iVar4 == 0) {
    local_2c = (char *)0x5deaba;
    FUN_004077e0(PTR_PTR_00786464,(int)register0x00000010 + -0x14,pcVar9);
    local_2c = (char *)0x5deac9;
    FUN_00594e4c(PTR_PTR_005db36c,1,unaff_EBX);
    local_2c = (char *)0x5deace;
    FUN_00404c50();
  }
  local_2c = (char *)0x5dead8;
  iVar4 = FUN_005d9784(*(undefined4 *)(param_1 + 0xc),param_1);
  if (iVar4 < 1) {
    local_2c = (char *)0x5deaeb;
    FUN_004077e0(PTR_PTR_00787428,(int)register0x00000010 + -0x18);
    local_30 = (undefined1 *)0x5deafe;
    func_0x005d1878(PTR_PTR_005db6bc,*(undefined4 *)(param_1 + 0xc),iVar4);
  }
  local_2c = local_c;
  local_30 = *(undefined1 **)(param_1 + 0xc);
  iVar4 = (**(code **)PTR_DAT_00786c2c)();
  if (iVar4 < 1) {
    local_2c = (char *)0x5deb25;
    FUN_004077e0(PTR_PTR_00787424,(int)register0x00000010 + -0x1c);
    local_30 = (undefined1 *)0x5deb38;
    func_0x005d1878(PTR_PTR_005db658,*(undefined4 *)(param_1 + 0xc),iVar4);
  }
  if (((piVar3 != (int *)0x0) && (piVar3[0x46] != 0)) && (param_1 != piVar3[0x46])) {
    local_2c = *(char **)(piVar3[0x46] + 0xc);
    local_30 = *(undefined1 **)(param_1 + 0xc);
    (**(code **)PTR_DAT_00787028)();
  }
  local_2c = (char *)0x5deb72;
  FUN_005d9834(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x18));
  local_2c = *(char **)(param_1 + 0xc);
  local_30 = (undefined1 *)0x5deb83;
  iVar4 = (**(code **)PTR_DAT_00786b40)();
  pcVar9 = local_2c;
  if (iVar4 < 1) {
    local_2c = (char *)0x5deb97;
    FUN_004077e0(PTR_PTR_007871b0,&local_20,pcVar9);
    local_2c = local_20;
    local_30 = (undefined1 *)0x5debaa;
    func_0x005d1878(PTR_PTR_005db788,*(undefined4 *)(param_1 + 0xc),iVar4);
  }
  if (piVar3 != (int *)0x0) {
    local_2c = s_Cipher__name___005dec8c;
    local_30 = (undefined1 *)0x5debbe;
    uVar2 = FUN_005dedac(param_1);
    local_30 = (undefined1 *)0x5debc6;
    FUN_005def9c(uVar2,&local_24);
    local_30 = local_24;
    uVar2 = FUN_005dedac(param_1);
    FUN_005def54(uVar2,&local_28);
    FUN_005dedac(param_1);
    uVar2 = FUN_005defcc();
    FUN_0040d0a8(uVar2,&local_2c);
    puVar8 = &DAT_005deca4;
    pcVar7 = s_version___005decd8;
    pcVar9 = local_2c;
    uVar2 = FUN_005dedac(param_1);
    FUN_005deff8(uVar2,&local_30);
    puVar5 = &DAT_005deca4;
    puVar6 = local_30;
    FUN_0040565c(&local_10,0xc);
    (**(code **)(*piVar3 + 0x108))(piVar3,local_10,*piVar3,puVar5,puVar6,pcVar7,puVar8,pcVar9);
  }
  pcVar9 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_005dec6b;
  local_24 = (undefined1 *)0x5dec5b;
  FUN_00405300(&local_30,9,pcVar9);
  local_24 = (undefined1 *)0x5dec63;
  FUN_00407300(&local_8);
  return;
}

