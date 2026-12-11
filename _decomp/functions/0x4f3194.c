// rea decompile_all
// name: FUN_004f3194
// address: 0x4f3194
// body: available
// range: 0x4f3194-0x4f3317 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f3194(int param_1,int *param_2,char param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  int *piVar6;
  undefined4 uVar7;
  char *local_50;
  int local_4c;
  int local_48;
  undefined1 local_44 [16];
  undefined1 local_34 [40];
  
  local_4c = *param_2;
  local_48 = param_2[1];
  if (param_3 == '\0') {
    local_50 = s_TICKVERT_004f3348;
    uVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    iVar2 = FUN_00566f04(uVar1,*(undefined4 *)(param_1 + 0x7c),s_TRACKBAR_004f3334);
  }
  else {
    local_50 = s_TICKHORZ_004f3320;
    uVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    iVar2 = FUN_00566f04(uVar1,*(undefined4 *)(param_1 + 0x7c),s_TRACKBAR_004f3334);
  }
  if (iVar2 == -1) {
    if (param_3 == '\0') {
      FUN_00407b64(local_50,local_4c,local_50 + *(int *)(param_1 + 0x80),local_44,local_4c + 2);
    }
    else {
      FUN_00407b64(local_50,local_4c,local_50 + 2,local_44,local_4c + *(int *)(param_1 + 0x80));
    }
    local_48 = 1;
    uVar1 = FUN_004358a0(0xffffff);
    piVar6 = &local_48;
    uVar7 = FUN_004358a0(0xff000010);
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    uVar4 = FUN_00436ed0();
    FUN_0051601c(uVar4,local_44,uVar7,piVar6,uVar1);
  }
  else {
    if (param_3 == '\0') {
      iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar3 = FUN_004b5f78(*(int *)(iVar3 + 0x788c) + iVar2 * 0x38);
      local_4c = local_4c - iVar3;
    }
    else {
      iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      iVar3 = FUN_004b5f40(*(int *)(iVar3 + 0x788c) + iVar2 * 0x38);
      local_50 = local_50 + -iVar3;
    }
    uVar7 = 1;
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    iVar2 = *(int *)(iVar3 + 0x788c) + iVar2 * 0x38;
    FUN_0055af0c(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,local_34);
    puVar5 = local_34;
    uVar1 = FUN_004f2e34(param_1);
    FUN_00525ecc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),&local_50,uVar1,puVar5,iVar2,uVar7
                );
  }
  return;
}

