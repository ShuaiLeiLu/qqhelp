// rea decompile_all
// name: FUN_004c6bc0
// address: 0x4c6bc0
// body: available
// range: 0x4c6bc0-0x4c6e66 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c6be4 (push 0x4c6e67 followed by fs-segment stack chaining); handler 0x4c6e67 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c6bc0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = 0;
  puStack_28 = &LAB_004c6e67;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_3;
  if (DAT_0078cb30 != 0) {
    cVar2 = FUN_004c668c(DAT_0078cb30);
    if (((cVar2 != '\0') && (*(int *)PTR_DAT_00786e3c != 0)) &&
       (*(char *)(*(int *)PTR_DAT_00786e3c + 0x3c) != '\0')) {
      iVar3 = FUN_00566eac(*(undefined4 *)PTR_DAT_00786e3c,*(undefined4 *)(DAT_0078cb30 + 0x50));
      *(int *)(param_1 + 0x238) = iVar3;
      if (iVar3 < 0) {
        uVar4 = FUN_00566eac(*(undefined4 *)PTR_DAT_00786e3c,&LAB_004c6ea4);
        *(undefined4 *)(param_1 + 0x238) = uVar4;
        uVar4 = FUN_0056725c(*(undefined4 *)PTR_DAT_00786e3c,&LAB_004c6ea4,s_BORDERSMASK_004c6e80);
        *(undefined4 *)(param_1 + 0x23c) = uVar4;
        uVar4 = FUN_00567164(*(undefined4 *)PTR_DAT_00786e3c,*(undefined4 *)(param_1 + 0x238),
                             &LAB_004c6ea4,s_PATTERN_004c6e94);
        *(undefined4 *)(param_1 + 0x240) = uVar4;
      }
      else {
        uVar4 = FUN_0056725c(*(undefined4 *)PTR_DAT_00786e3c,*(undefined4 *)(DAT_0078cb30 + 0x50),
                             s_BORDERSMASK_004c6e80);
        *(undefined4 *)(param_1 + 0x23c) = uVar4;
        uVar4 = FUN_00567164(*(undefined4 *)PTR_DAT_00786e3c,*(undefined4 *)(param_1 + 0x238),
                             *(undefined4 *)(DAT_0078cb30 + 0x50),s_PATTERN_004c6e94);
        *(undefined4 *)(param_1 + 0x240) = uVar4;
      }
    }
    iVar3 = *(int *)(DAT_0078cb30 + 0xc4);
    if (iVar3 == 0) {
      FUN_00405374(&local_10,local_8);
      uVar7 = 0;
      iVar3 = param_4;
      uVar4 = FUN_00478294(*(undefined4 *)PTR_DAT_007876e4);
      uVar4 = FUN_0055a910(*(int *)(DAT_0078cb30 + 0x4c) < 1,uVar4,
                           *(undefined4 *)(DAT_0078cb30 + 0x4c),iVar3,uVar7);
      FUN_00407b64(0,0,uVar4,iVar3,uVar7);
      cVar2 = FUN_004c668c(DAT_0078cb30);
      if (cVar2 != '\0') {
        iVar3 = FUN_0043b8dc(*(undefined4 *)(DAT_0078cb30 + 0xb8));
        (**(code **)(**(int **)(iVar3 + 0xc) + 8))
                  (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)PTR_DAT_007876e4 + 0x80));
      }
      if (*(char *)(DAT_0078cb30 + 0x34) == '\0') {
        uVar5 = FUN_0045c4fc(param_1);
        uVar5 = uVar5 | 0xc15;
        FUN_0043b8dc(*(undefined4 *)(DAT_0078cb30 + 0xb8));
        uVar4 = FUN_00436ed0();
        uVar7 = FUN_0040579c(local_10);
        FUN_004054d4(&local_14,uVar7);
        FUN_00510dcc(uVar4,local_14,param_4,uVar5);
      }
      else {
        local_c = FUN_0040437c(PTR_DAT_004c3a94,1);
        FUN_004c5814(local_c,*(undefined4 *)(DAT_0078cb30 + 0xb8),local_10,param_4);
        FUN_004c5650(local_c,1,param_4);
        FUN_00414340(&local_c);
      }
    }
    else {
      FUN_00407b64(0,0,*(undefined4 *)(iVar3 + 0x48),param_4,*(undefined4 *)(iVar3 + 0x4c));
    }
    cVar2 = FUN_004c668c(DAT_0078cb30);
    puVar1 = puStack_24;
    if (cVar2 != '\0') {
      iVar3 = FUN_004c79e4(param_1,0);
      iVar6 = FUN_004c79e4(param_1,2);
      *(int *)(param_4 + 8) = *(int *)(param_4 + 8) + iVar3 + iVar6 + 8;
      iVar3 = FUN_004c79e4(param_1,1);
      iVar6 = FUN_004c79e4(param_1,3);
      *(int *)(param_4 + 0xc) = *(int *)(param_4 + 0xc) + iVar3 + iVar6 + 8;
      puVar1 = puStack_24;
    }
  }
  puStack_24 = puVar1;
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_004c6e6e;
  puStack_28 = (undefined1 *)0x4c6e66;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

