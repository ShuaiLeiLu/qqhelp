// rea decompile_all
// name: FUN_0055f120
// address: 0x55f120
// body: available
// range: 0x55f120-0x55f5d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055f120(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  byte local_9;
  undefined1 local_8 [4];
  
  piVar1 = (int *)(param_1 + 0x789c);
  iVar2 = FUN_00566eac(param_1,s_GLOBALINFO_0055f5e0);
  *piVar1 = iVar2;
  if (iVar2 < 0) {
    *(undefined4 *)(param_1 + 0x7a38) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a3c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a40) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a44) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a48) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a4c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a50) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a54) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a58) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x78a0) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a5c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a60) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x7a64) = 0xffffffff;
  }
  else {
    uVar3 = FUN_00566f04(param_1,iVar2,s_GLOBALINFO_0055f5e0,s_BOXCHECKED_0055f5f4);
    *(undefined4 *)(param_1 + 0x7a38) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BOXUNCHECKED_0055f608);
    *(undefined4 *)(param_1 + 0x7a3c) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BOXGRAYED_0055f620);
    *(undefined4 *)(param_1 + 0x7a40) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_RADIOCHECKED_0055f634);
    *(undefined4 *)(param_1 + 0x7a44) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_RADIOUNCHECKED_0055f64c);
    *(undefined4 *)(param_1 + 0x7a48) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_RADIOGRAYED_0055f664);
    *(undefined4 *)(param_1 + 0x7a4c) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SMALLCHECKED_0055f678);
    *(undefined4 *)(param_1 + 0x7a50) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SMALLUNCHECKED_0055f690);
    *(undefined4 *)(param_1 + 0x7a54) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SMALLGRAYED_0055f6a8);
    *(undefined4 *)(param_1 + 0x7a58) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_EXBORDER_0055f6bc);
    *(undefined4 *)(param_1 + 0x78a0) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_GRIPIMAGE_0055f6d0);
    *(undefined4 *)(param_1 + 0x7a5c) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_GRIPHORZ_0055f6e4);
    *(undefined4 *)(param_1 + 0x7a60) = uVar3;
    uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_GRIPVERT_0055f6f8);
    *(undefined4 *)(param_1 + 0x7a64) = uVar3;
  }
  FUN_00405330(param_1 + 0x7a08,s_COMBOBTN_0055f70c);
  FUN_0055f054(param_1 + 0x79f4);
  uVar3 = FUN_0056725c(param_1,s_COMBOBOX_0055f734,s_GLYPHMASK_0055f720);
  *(undefined4 *)(param_1 + 0x79fc) = uVar3;
  FUN_00405330(param_1 + 0x78b8,s_TABLEFT_0055f748);
  FUN_00405330(param_1 + 0x78d0,s_TABTOP_0055f758);
  FUN_00405330(param_1 + 0x78e8,s_TABRIGHT_0055f768);
  FUN_00405330(param_1 + 0x7900,s_TABBOTTOM_0055f77c);
  bVar4 = 0;
  do {
    puVar6 = local_8 + 4;
    FUN_0055f054(param_1 + 0x78a4 + (uint)bVar4 * 0x18);
    bVar4 = bVar4 + 1;
  } while (bVar4 != 4);
  FUN_00405330(param_1 + 31000,s_SCROLLBTNLEFT_0055f790,puVar6);
  FUN_00405330(param_1 + 0x7930,s_SCROLLBTNTOP_0055f7a8);
  FUN_00405330(param_1 + 0x7948,s_SCROLLBTNRIGHT_0055f7c0);
  FUN_00405330(param_1 + 0x7960,s_SCROLLBTNBOTTOM_0055f7d8);
  bVar4 = 0;
  do {
    puVar6 = local_8 + 4;
    FUN_0055f054(param_1 + 0x7904 + (uint)bVar4 * 0x18);
    bVar4 = bVar4 + 1;
  } while (bVar4 != 4);
  FUN_00405330(param_1 + 0x79d8,s_SCROLLSLIDERH_0055f7f0,puVar6);
  FUN_00405330(param_1 + 0x79f0,s_SCROLLSLIDERV_0055f808);
  bVar4 = 0;
  do {
    puVar6 = local_8 + 4;
    FUN_0055f054(param_1 + 0x79c4 + (uint)bVar4 * 0x18);
    bVar4 = bVar4 + 1;
  } while (bVar4 != 2);
  FUN_00405330(param_1 + 0x7978,s_SCROLLBAR1H_0055f820,puVar6);
  FUN_00405330(param_1 + 0x7990,s_SCROLLBAR1V_0055f834);
  FUN_00405330(param_1 + 0x79a8,s_SCROLLBAR2H_0055f848);
  FUN_00405330(param_1 + 0x79c0,s_SCROLLBAR2V_0055f85c);
  bVar4 = 0;
  do {
    FUN_0055f054(param_1 + 0x7964 + (uint)bVar4 * 0x18);
    bVar4 = bVar4 + 1;
  } while (bVar4 != 4);
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BICONCLOSE_0055f870);
  *(undefined4 *)(param_1 + 0x7a0c) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BICLOSEALONE_0055f884);
  *(undefined4 *)(param_1 + 0x7a10) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BICONMAX_0055f89c);
  *(undefined4 *)(param_1 + 0x7a14) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BICONNORM_0055f8b0);
  *(undefined4 *)(param_1 + 0x7a18) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BICONMIN_0055f8c4);
  *(undefined4 *)(param_1 + 0x7a1c) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_BICONHELP_0055f8d8);
  *(undefined4 *)(param_1 + 0x7a20) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SICONCLOSE_0055f8ec);
  *(undefined4 *)(param_1 + 0x7a24) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SICONMAX_0055f900);
  *(undefined4 *)(param_1 + 0x7a28) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SICONNORM_0055f914);
  *(undefined4 *)(param_1 + 0x7a2c) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SICONMIN_0055f928);
  *(undefined4 *)(param_1 + 0x7a30) = uVar3;
  uVar3 = FUN_00566f04(param_1,*piVar1,s_GLOBALINFO_0055f5e0,s_SICONHELP_0055f93c);
  *(undefined4 *)(param_1 + 0x7a34) = uVar3;
  local_9 = 0;
  puVar5 = (undefined4 *)PTR_PTR_00787374;
  do {
    uVar3 = FUN_00566eac(param_1,*puVar5);
    *(undefined4 *)(param_1 + 0x7a68 + (uint)local_9 * 4) = uVar3;
    local_9 = local_9 + 1;
    puVar5 = puVar5 + 1;
  } while (local_9 != 6);
  FUN_0055f948(param_1);
  FUN_005686f4(param_1);
  return;
}

