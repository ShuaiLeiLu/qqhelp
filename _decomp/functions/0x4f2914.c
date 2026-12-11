// rea decompile_all
// name: FUN_004f2914
// address: 0x4f2914
// body: available
// range: 0x4f2914-0x4f2ae9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f2914(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  byte bVar8;
  int aiStackY_1824 [1509];
  undefined1 *puVar9;
  char *pcVar10;
  char *pcVar11;
  undefined1 local_74 [8];
  undefined1 local_6c [36];
  int local_48;
  int aiStack_44 [4];
  int local_34;
  undefined1 local_28 [16];
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined1 local_5;
  
  bVar8 = 0;
  local_c = param_1;
  FUN_004f2e08(param_1,local_28);
  pcVar11 = (char *)0x4f2933;
  cVar1 = FUN_004f2298(local_c);
  if (cVar1 == '\0') {
    iVar3 = -1;
  }
  else {
    pcVar11 = s_SLIDERVMASK_004f2af4;
    uVar2 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
    iVar3 = FUN_00566f04(uVar2,*(undefined4 *)(local_c + 0x7c),s_TRACKBAR_004f2b08,pcVar11);
  }
  if (iVar3 == -1) {
    pcVar10 = s_SLIDERMASK_004f2b1c;
    uVar2 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
    iVar3 = FUN_00566f04(uVar2,*(undefined4 *)(local_c + 0x7c),s_TRACKBAR_004f2b08,pcVar10,pcVar11);
  }
  uVar2 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
  cVar1 = FUN_005606c0(uVar2,iVar3);
  if (cVar1 == '\0') {
    return;
  }
  iVar4 = FUN_0056d940(*(undefined4 *)(local_c + 0x6c));
  local_14 = FUN_004b5f40(*(int *)(iVar4 + 0x788c) + iVar3 * 0x38);
  local_10 = FUN_004b5f78(*(int *)(iVar4 + 0x788c) + iVar3 * 0x38);
  cVar1 = FUN_004f2298(local_c);
  if (((cVar1 == '\0') && (iVar5 = FUN_0055aa68(local_28,0), iVar5 == 0x17)) ||
     ((cVar1 = FUN_004f2298(local_c), cVar1 != '\0' &&
      (iVar5 = FUN_0055aa54(local_28,0), iVar5 == 0x17)))) {
    local_5 = 0;
  }
  else {
    iVar5 = FUN_0055aa68(local_28,0);
    if ((iVar5 == local_10) && (iVar5 = FUN_0055aa54(local_28,0), iVar5 == local_14)) {
      local_5 = 0;
    }
    else {
      local_5 = 1;
    }
  }
  FUN_004f26d4(&local_48);
  aiStack_44[3] = local_48;
  aiStack_44[(uint)bVar8 * -2 + 4] = aiStack_44[(uint)bVar8 * -2];
  aiStack_44[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 5] =
       aiStack_44[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
  (aiStack_44 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 5)[(uint)bVar8 * -2 + 1] =
       (aiStack_44 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
  uVar2 = 1;
  iVar3 = *(int *)(iVar4 + 0x788c) + iVar3 * 0x38;
  FUN_0055af0c(local_18,0,0,local_6c);
  puVar9 = local_6c;
  iVar4 = FUN_0055aa68(aiStack_44 + 3,0);
  iVar5 = iVar4 - local_10 >> 1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + (uint)((iVar4 - local_10 & 1U) != 0);
  }
  iVar4 = FUN_0055aa54(aiStack_44 + 3,0);
  iVar6 = iVar4 - local_14 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((iVar4 - local_14 & 1U) != 0);
  }
  FUN_00407b80(iVar6 + aiStack_44[3],iVar5 + local_34,local_74,puVar9,iVar3,uVar2);
  uVar7 = FUN_004f2e34(local_c);
  FUN_00525ecc(local_18,local_74,uVar7,puVar9,iVar3,uVar2);
  FUN_004f2820();
  if (*(int *)(*(int *)(local_c + 0x6c) + 0x4c) != local_18) {
    FUN_00414340(&local_18);
  }
  return;
}

