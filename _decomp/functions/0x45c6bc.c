// rea decompile_all
// name: FUN_0045c6bc
// address: 0x45c6bc
// body: available
// range: 0x45c6bc-0x45c7bd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45c6e2 (push 0x45c7be followed by fs-segment stack chaining); handler 0x45c7be lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045c6bc(int param_1,int *param_2,int param_3,int *param_4)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  puStack_2c = &LAB_0045c7be;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  iVar3 = param_3;
  if (param_3 == 0) {
    iVar3 = *(int *)(param_1 + 0x30);
  }
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_2;
  local_8 = param_1;
  if (iVar3 == 0) {
    local_14 = *(undefined4 *)(param_1 + 8);
    local_10 = 0xb;
    FUN_004077e0(PTR_PTR_00787218,&local_18,param_3,0,&local_14);
    FUN_0041251c(PTR_DAT_00426080,1,local_18);
    FUN_00404c50();
    puVar2 = puStack_28;
  }
  puStack_28 = puVar2;
  *param_4 = *local_c;
  param_4[1] = local_c[1];
  *param_4 = *param_4 + *(int *)(local_8 + 0x40);
  param_4[1] = param_4[1] + *(int *)(local_8 + 0x44);
  for (iVar1 = *(int *)(local_8 + 0x30); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x30)) {
    if (*(int *)(iVar1 + 0x30) != 0) {
      *param_4 = *param_4 + *(int *)(iVar1 + 0x40);
      param_4[1] = param_4[1] + *(int *)(iVar1 + 0x44);
    }
    if (iVar3 == iVar1) break;
  }
  if (iVar1 == 0) {
    local_14 = *(undefined4 *)(local_8 + 8);
    local_10 = 0xb;
    puVar5 = &local_14;
    uVar4 = 0;
    FUN_004077e0(PTR_PTR_00786c40,&local_1c);
    FUN_0041251c(PTR_DAT_00426080,1,local_1c,uVar4,puVar5);
    FUN_00404c50();
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0045c7c5;
  puStack_2c = (undefined1 *)0x45c7bd;
  FUN_00405300(&local_1c,2,puVar2);
  return;
}

