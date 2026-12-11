// rea decompile_all
// name: FUN_0065fa50
// address: 0x65fa50
// body: available
// range: 0x65fa50-0x65fc9a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65fa6e (push 0x65fc9b followed by fs-segment stack chaining); handler 0x65fc9b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065fa50(int param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  int aiStack_17f8 [1521];
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  int local_1c;
  int local_18 [4];
  int *local_8;
  
  bVar9 = 0;
  puStack_30 = (undefined1 *)(local_18 + 5);
  local_20 = 0;
  puStack_34 = &LAB_0065fc9b;
  aiStack_17f8[0x5f0] = *in_FS_OFFSET;
  *in_FS_OFFSET = aiStack_17f8 + 0x5f0;
  local_18[0] = 0;
  local_8 = param_2;
  cVar3 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x218),0);
  if (cVar3 == '\0') {
    iVar6 = FUN_0066023c(param_1);
    local_18[2] = iVar6 + local_18[0] + *(int *)(*(int *)(param_1 + 0x220) + 0xc) +
                  *(int *)(*(int *)(param_1 + 0x220) + 0x14);
  }
  else {
    iVar4 = FUN_0066023c(param_1);
    iVar6 = *(int *)(param_1 + 0x214);
    local_18[2] = iVar4 + local_18[0] + iVar6 + *(int *)(*(int *)(param_1 + 0x220) + 0xc) +
                  *(int *)(*(int *)(param_1 + 0x220) + 0x14);
    if (iVar6 < 0) {
      local_18[0] = local_18[0] + iVar6;
    }
  }
  local_18[3] = *(int *)(*(int *)(param_1 + 0x220) + 8) + *(int *)(*(int *)(param_1 + 0x220) + 0x10)
  ;
  iVar6 = *(int *)(param_1 + 0x224);
  if (iVar6 == 0) {
    FUN_0045a1b0(param_1,&local_20);
    uVar2 = local_20;
    uVar5 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
    iVar6 = FUN_00510dfc(uVar5,uVar2);
    if (*(char *)(param_1 + 0x210) == '\x01') {
      uVar7 = ((*(int *)(param_1 + 0x48) - iVar6) - local_18[3]) - 6;
      local_1c = (int)uVar7 >> 1;
      if (local_1c < 0) {
        local_1c = local_1c + (uint)((uVar7 & 1) != 0);
      }
    }
    else if (((*(char *)(param_1 + 0x210) == '\0') && (cVar3 = FUN_004045b4(param_1), cVar3 == '\0')
             ) || ((*(char *)(param_1 + 0x210) == '\x02' &&
                   (cVar3 = FUN_004045b4(param_1), cVar3 != '\0')))) {
      local_1c = 6;
    }
    else {
      local_1c = (*(int *)(param_1 + 0x48) - iVar6) + local_18[3] * -2 + -6;
    }
    if (local_1c < 0) {
      local_1c = 0;
    }
    local_18[1] = local_1c + iVar6 + local_18[3] * 2;
    if (*(int *)(param_1 + 0x48) < local_18[1]) {
      local_18[1] = *(int *)(param_1 + 0x48);
    }
    iVar4 = FUN_0055aa54(&local_1c,0);
    iVar6 = *(int *)(param_1 + 0x168);
    if (iVar4 < iVar6 * 2) {
      local_1c = local_1c - iVar6;
      local_18[1] = local_18[1] + iVar6;
    }
  }
  else {
    if (*(char *)(param_1 + 0x210) == '\x01') {
      uVar7 = (*(int *)(param_1 + 0x48) - iVar6) - 6;
      local_1c = (int)uVar7 >> 1;
      if (local_1c < 0) {
        local_1c = local_1c + (uint)((uVar7 & 1) != 0);
      }
    }
    else if (((*(char *)(param_1 + 0x210) == '\0') && (cVar3 = FUN_004045b4(param_1), cVar3 == '\0')
             ) || ((*(char *)(param_1 + 0x210) == '\x02' &&
                   (cVar3 = FUN_004045b4(param_1), cVar3 != '\0')))) {
      local_1c = *(int *)(*(int *)(param_1 + 0x220) + 8) + 6;
    }
    else {
      local_1c = ((*(int *)(param_1 + 0x48) - iVar6) + -6) -
                 *(int *)(*(int *)(param_1 + 0x220) + 0x10);
    }
    if (local_1c < 0) {
      local_1c = 0;
    }
    local_18[1] = local_1c + iVar6 + *(int *)(*(int *)(param_1 + 0x220) + 8);
    if (*(int *)(param_1 + 0x48) < local_18[1]) {
      local_18[1] = *(int *)(param_1 + 0x48);
    }
    iVar4 = FUN_0055aa54(&local_1c,0);
    iVar6 = *(int *)(param_1 + 0x168);
    if (iVar4 < iVar6 * 2) {
      local_1c = local_1c - iVar6;
      local_18[1] = local_18[1] + iVar6;
    }
  }
  puVar1 = puStack_30;
  piVar8 = local_8 + (uint)bVar9 * -2 + 1;
  *local_8 = local_1c;
  *piVar8 = local_18[(uint)bVar9 * -2];
  piVar8[(uint)bVar9 * -2 + 1] = local_18[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
       (local_18 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  *in_FS_OFFSET = aiStack_17f8[0x5f0];
  puStack_30 = &LAB_0065fca2;
  puStack_34 = (undefined1 *)0x65fc9a;
  FUN_004052dc(&local_20,aiStack_17f8[0x5f0],puVar1);
  return;
}

