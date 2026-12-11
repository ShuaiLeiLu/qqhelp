// rea decompile_all
// name: FUN_004efc84
// address: 0x4efc84
// body: available
// range: 0x4efc84-0x4eff90 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004efc84(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  int in_stack_00000004;
  undefined1 *puVar10;
  int iVar11;
  undefined4 uVar12;
  undefined1 local_48 [8];
  undefined1 local_40 [36];
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  iVar2 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c));
  if (-1 < *(int *)(iVar2 + 0x7954)) {
    if (((*(int *)(*(int *)(in_stack_00000004 + -8) + 0x7c) == *(int *)(in_stack_00000004 + -4)) &&
        (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x178) != 0)) ||
       (*(char *)(*(int *)(in_stack_00000004 + -4) + 0x16a) != '\0')) {
      iVar9 = 2;
    }
    else if ((*(byte *)(in_stack_00000004 + 0x14) & 0x40) == 0) {
      iVar9 = 0;
    }
    else {
      iVar9 = 1;
    }
    iVar4 = in_stack_00000004;
    uVar3 = FUN_004ef8c8();
    *(undefined4 *)(in_stack_00000004 + -0x24) = uVar3;
    *(undefined4 *)(in_stack_00000004 + -0x1c) =
         *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x48);
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c),in_stack_00000004,
                         iVar4,s_BORDERSMASK_004eff9c);
    uVar3 = FUN_00566f04(uVar3,*(undefined4 *)(iVar2 + 0x794c),s_TOOLBUTTON_004effb0);
    *(undefined4 *)(in_stack_00000004 + -0x28) = uVar3;
    uVar3 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c));
    cVar1 = FUN_005606c0(uVar3,*(undefined4 *)(in_stack_00000004 + -0x28));
    if (cVar1 != '\0') {
      iVar4 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c));
      FUN_00523da0(*(undefined4 *)(in_stack_00000004 + -0x10),in_stack_00000004 + -0x24,
                   in_stack_00000004 + -0x4c,1,iVar9,
                   *(int *)(iVar4 + 0x788c) + *(int *)(in_stack_00000004 + -0x28) * 0x38);
    }
    if (-1 < *(int *)(iVar2 + 0x7954)) {
      iVar4 = FUN_0056d940(*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 0x6c));
      iVar4 = FUN_00406860(*(undefined4 *)(iVar4 + 0x788c));
      if (*(int *)(iVar2 + 0x7954) < iVar4) {
        iVar5 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + *(int *)(iVar2 + 0x7954) * 0x38);
        iVar4 = in_stack_00000004;
        iVar6 = FUN_004ef8a4();
        uVar7 = (iVar6 + -3) - iVar5;
        iVar6 = (int)uVar7 >> 1;
        if (iVar6 < 0) {
          iVar6 = iVar6 + (uint)((uVar7 & 1) != 0);
        }
        iVar11 = in_stack_00000004;
        iVar4 = FUN_004ef8c8(in_stack_00000004,iVar5,iVar4);
        local_8 = iVar6 + iVar4 + 2;
        iVar4 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(iVar2 + 0x7954) * 0x38,
                             *(int *)(iVar2 + 0x788c),iVar11);
        uVar7 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x78) + 0x214) - iVar4;
        local_c = (int)uVar7 >> 1;
        if (local_c < 0) {
          local_c = local_c + (uint)((uVar7 & 1) != 0);
        }
        uVar3 = 1;
        iVar2 = *(int *)(iVar2 + 0x788c) + *(int *)(iVar2 + 0x7954) * 0x38;
        FUN_0055af0c(*(undefined4 *)(in_stack_00000004 + -0x10),0,0,local_40);
        puVar10 = local_40;
        FUN_00407b80(local_8,local_c,local_48,puVar10,iVar2,uVar3);
        FUN_00525ecc(*(undefined4 *)(in_stack_00000004 + -0x10),local_48,iVar9,puVar10,iVar2,uVar3);
        return;
      }
    }
    iVar5 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + *(int *)(iVar2 + 0x7954) * 0x38);
    iVar4 = in_stack_00000004;
    iVar6 = FUN_004ef8a4();
    uVar7 = (iVar6 + -3) - iVar5;
    iVar6 = (int)uVar7 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar7 & 1) != 0);
    }
    iVar11 = in_stack_00000004;
    iVar4 = FUN_004ef8c8(in_stack_00000004,iVar5,iVar4,in_stack_00000004,iVar6);
    local_1c = iVar6 + iVar4 + 2;
    iVar4 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(iVar2 + 0x7954) * 0x38,
                         *(int *)(iVar2 + 0x788c),iVar11);
    uVar7 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x78) + 0x214) - iVar4;
    local_18 = (int)uVar7 >> 1;
    if (local_18 < 0) {
      local_18 = local_18 + (uint)((uVar7 & 1) != 0);
    }
    local_14 = local_1c + 6;
    local_10 = local_18 + 3;
    if ((iVar9 == 2) && (*(char *)(*(int *)(iVar2 + 0xbc) + 5) != '\0')) {
      FUN_00407c24(in_stack_00000004 + -0x24,1,1);
    }
    uVar12 = 3;
    iVar4 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -8) + 0x6c) + 0x34);
    iVar9 = FUN_0043da8c(iVar9 != 0,*(int *)(*(int *)(iVar2 + 0x7894) + 8 + iVar4 * 300) + -1);
    uVar3 = *(undefined4 *)(*(int *)(iVar2 + 0x7894) + iVar4 * 300 + 0x10 + iVar9 * 0x38);
    uVar8 = FUN_0043b8dc(*(undefined4 *)(in_stack_00000004 + -0x10));
    FUN_0050b554(uVar8,uVar3,&local_1c,uVar12);
  }
  return;
}

