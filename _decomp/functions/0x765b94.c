// rea decompile_all
// name: FUN_00765b94
// address: 0x765b94
// body: available
// range: 0x765b94-0x765d74 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x765bb1 (push 0x765d75 followed by fs-segment stack chaining); handler 0x765d75 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00765b94(int param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  undefined4 local_34;
  undefined *local_30;
  char *local_2c;
  char *local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 *local_18;
  undefined4 local_14;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = (undefined1 *)((int)register0x00000010 + -4);
  iVar1 = 6;
  do {
    local_8 = 0;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  local_18 = &LAB_00765d75;
  local_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  puVar12 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_0078dc84 == '\0') {
    if (DAT_0078dc85 == '\0') {
      local_20 = 0x765cb8;
      FUN_00433a84(PTR_s_UVHFqcTB1vrK1g___00786420,&local_24);
      local_20 = local_24;
      local_24 = DAT_0078dc68;
      local_28 = s_PID__00765db0;
      local_30 = *(undefined **)PTR_DAT_00786608;
      local_2c = (char *)0x0;
      local_34 = 0x765cd9;
      FUN_0040d194(&local_28);
      local_2c = local_28;
      local_30 = (undefined *)0x765ce9;
      FUN_0040565c(&local_20,4);
      local_30 = (undefined *)0x765cf3;
      FUN_0045a1e0(param_1,local_20);
      local_30 = (undefined *)0x765d00;
      FUN_00433a84(PTR_s_UVHFqcTB1vrK1g___00786420,&local_30);
      local_34 = DAT_0078dc68;
      puVar7 = &DAT_00765dc4;
      puVar6 = &DAT_00765dfc;
      puVar4 = &DAT_00765dc4;
      puVar3 = &DAT_00765dec;
      FUN_0040d194(&local_34);
      uVar8 = local_34;
      FUN_0040565c(&local_2c,7);
      iVar1 = **(int **)(param_1 + 0x2f8);
      (**(code **)(iVar1 + 0x3c))
                (*(int **)(param_1 + 0x2f8),local_2c,iVar1,uVar8,puVar3,puVar4,puVar6,puVar7);
    }
    else {
      local_20 = 0x765bdb;
      local_14 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00433a84(PTR_s_UVHFqcTB1vrK1g___00786420,&local_c);
      local_20 = local_c;
      local_24 = DAT_0078dc68;
      local_28 = &DAT_00765d8c;
      local_2c = *(char **)PTR_DAT_00787200;
      local_30 = &DAT_00765d98;
      local_34 = *(undefined4 *)PTR_DAT_00786928;
      FUN_0040d194((int)register0x00000010 + -0x10);
      FUN_0040565c(&local_8,9);
      FUN_0045a1e0(param_1,local_8);
      FUN_00433a84(PTR_s_UVHFqcTB1vrK1g___00786420,&local_18);
      puVar10 = &DAT_00765dc4;
      puVar9 = &DAT_00765dd0;
      uVar8 = *(undefined4 *)PTR_DAT_00786928;
      puVar7 = &DAT_00765dc4;
      puVar6 = &DAT_00765ddc;
      uVar5 = *(undefined4 *)PTR_DAT_00787200;
      puVar4 = &DAT_00765dc4;
      puVar3 = &DAT_00765dec;
      uVar11 = DAT_0078dc68;
      puVar12 = local_18;
      FUN_0040d194(&local_1c);
      uVar2 = local_1c;
      FUN_0040565c(&local_14,0xb);
      iVar1 = **(int **)(param_1 + 0x2f8);
      (**(code **)(iVar1 + 0x3c))
                (*(int **)(param_1 + 0x2f8),local_14,iVar1,uVar2,puVar3,puVar4,uVar5,puVar6,puVar7,
                 uVar8,puVar9,puVar10,uVar11,puVar12);
    }
    local_20 = 0x765d5a;
    FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
    puVar12 = local_14;
  }
  local_14 = puVar12;
  puVar12 = local_14;
  *in_FS_OFFSET = local_1c;
  local_14 = &LAB_00765d7c;
  local_18 = (undefined1 *)0x765d74;
  FUN_00405300(&local_34,0xc,puVar12);
  return;
}

