// rea decompile_all
// name: FUN_00531314
// address: 0x531314
// body: available
// range: 0x531314-0x5314b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x531328 (push 0x5314b7 followed by fs-segment stack chaining); handler 0x5314b7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00531314(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uVar8;
  char *pcVar9;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_18 = &LAB_005314b7;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00406a34(param_1 + 0xbc,PTR_DAT_004ae350,1,0);
  uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  cVar2 = FUN_005606c0(uVar3,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x30));
  if (cVar2 != '\0') {
    uVar8 = 0;
    uVar7 = 0;
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    iVar4 = *(int *)(iVar4 + 0x788c) + *(int *)(*(int *)(param_1 + 0xc0) + 0x30) * 0x38;
    uVar3 = FUN_0053afd0(param_1);
    FUN_0050cc4c(param_1 + 0xbc,uVar3,iVar4,uVar7,uVar8);
    iVar4 = *(int *)(param_1 + 0xc0);
    iVar5 = FUN_0056d940(iVar4);
    iVar6 = *(int *)(*(int *)(param_1 + 0xc0) + 0x30);
    iVar5 = *(int *)(*(int *)(param_1 + 0x264) + 0x4c) -
            (int)*(short *)(*(int *)(iVar5 + 0x788c) + 0x32 + iVar6 * 0x38);
    uVar7 = 1;
    iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0),iVar5,iVar6,1,iVar5);
    iVar4 = *(int *)(iVar6 + 0x788c) + *(int *)(iVar4 + 0x30) * 0x38;
    uVar3 = FUN_0053afd0(param_1);
    FUN_0050cc4c(param_1 + 0xbc,uVar3,iVar4,uVar7,iVar5);
  }
  uVar3 = FUN_0053d384(param_1);
  uVar7 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
  pcVar9 = (char *)0x53142a;
  cVar2 = FUN_005606e4(uVar7,uVar3);
  if (cVar2 != '\0') {
    pcVar9 = s_BORDERSMASK_005314cc;
    FUN_0053b3bc(param_1,&local_8);
    uVar7 = local_8;
    uVar8 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    iVar4 = FUN_00566f04(uVar8,uVar3,uVar7);
    uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
    cVar2 = FUN_005606c0(uVar3,iVar4);
    if (cVar2 != '\0') {
      uVar8 = 0;
      uVar7 = 0;
      iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
      iVar6 = *(int *)(iVar6 + 0x788c);
      uVar3 = FUN_0053afd0(param_1);
      FUN_0050cc4c(param_1 + 0xbc,uVar3,iVar6 + iVar4 * 0x38,uVar7,uVar8);
    }
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = pcVar9;
  puStack_18 = &LAB_005314be;
  uStack_1c = 0x5314b6;
  FUN_004052dc(&local_8,pcVar9,puVar1);
  return;
}

