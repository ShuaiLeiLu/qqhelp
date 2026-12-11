// rea decompile_all
// name: FUN_006ca71c
// address: 0x6ca71c
// body: available
// range: 0x6ca71c-0x6ca914 inclusive
// range: 0x6ca91f-0x6ca939 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ca73c (push 0x6ca93a followed by fs-segment stack chaining); handler 0x6ca93a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6ca74a (push 0x6ca915 followed by fs-segment stack chaining); handler 0x6ca915 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006ca71c(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int iVar4;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 7;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006ca93a;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &LAB_006ca915;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x6ca754;
  FUN_006c82bc(param_1);
  local_38 = 0x6ca762;
  (**(code **)(**(int **)(param_1 + 900) + 0x1c))(*(int **)(param_1 + 900),&local_8);
  if (local_8 == 0) {
    local_38 = 0x6ca777;
    FUN_0042a4a4(*(undefined4 *)PTR_DAT_00786504,&local_c);
    local_38 = 0x6ca785;
    FUN_0042b0d4(*(undefined4 *)(param_1 + 900),local_c);
  }
  local_38 = 0x6ca79a;
  FUN_004055e8((int)register0x00000010 + -0x14,*(undefined4 *)PTR_DAT_0078762c,s_cookie_006ca950);
  local_38 = 0x6ca7ab;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),unaff_EBX,&local_10);
  local_38 = 0x6ca7ba;
  FUN_0042b0d4(*(undefined4 *)PTR_DAT_00786504,local_10);
  local_38 = 0x6ca7c5;
  iVar3 = (**(code **)(**(int **)(param_1 + 900) + 0x14))();
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      local_38 = 0x6ca7df;
      FUN_0042a698(*(undefined4 *)(param_1 + 900),iVar4,(int)register0x00000010 + -0x1c);
      local_38 = 0x6ca7f0;
      FUN_0042a880(*(undefined4 *)(param_1 + 900),unaff_EDI,(int)register0x00000010 + -0x18);
      local_3c = 0x6ca804;
      local_38 = unaff_ESI;
      FUN_0042a698(*(undefined4 *)(param_1 + 900),iVar4,&local_20);
      uVar1 = local_38;
      local_38 = 0x6ca814;
      FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,local_20,uVar1);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  local_38 = 0x6ca82d;
  FUN_004055e8(&local_28,*(undefined4 *)PTR_DAT_0078762c,&DAT_006ca960);
  local_38 = 0x6ca83e;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),local_28,&local_24);
  local_38 = 0x6ca852;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,&DAT_006ca960,local_24);
  local_38 = 0x6ca867;
  FUN_004055e8(&local_30,*(undefined4 *)PTR_DAT_0078762c,&DAT_006ca970);
  local_38 = 0x6ca878;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),local_30,&local_2c);
  local_38 = 0x6ca88c;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,&DAT_006ca970,local_2c);
  local_38 = 0x6ca8a1;
  FUN_004055e8(&local_38,*(undefined4 *)PTR_DAT_0078762c,s_openid_006ca980);
  uVar1 = local_38;
  local_38 = 0x6ca8b2;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),uVar1,&local_34);
  local_38 = 0x6ca8c6;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,s_openid_006ca980,local_34);
  local_38 = 0x6ca8db;
  FUN_004055e8(&local_40,*(undefined4 *)PTR_DAT_0078762c,s_token_006ca990);
  local_38 = 0x6ca8ec;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),local_40,&local_3c);
  local_38 = 0x6ca900;
  FUN_0061cf28(*(undefined4 *)PTR_DAT_00786504,s_token_006ca990,local_3c);
  local_38 = 0x6ca90b;
  FUN_004052dc(param_1 + 0x370);
  puVar2 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_006ca941;
  local_24 = (undefined1 *)0x6ca939;
  FUN_00405300(&local_40,0xf,puVar2);
  return;
}

