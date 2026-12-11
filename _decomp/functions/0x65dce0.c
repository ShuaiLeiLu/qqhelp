// rea decompile_all
// name: FUN_0065dce0
// address: 0x65dce0
// body: available
// range: 0x65dce0-0x65e018 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65dd01 (push 0x65e019 followed by fs-segment stack chaining); handler 0x65e019 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065dce0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar10;
  tagRECT *ptVar11;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34 [16];
  int local_24;
  tagRECT local_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_4c = local_34 + 0x30;
  local_3c = 0;
  local_38 = 0;
  local_24 = 0;
  puStack_50 = &LAB_0065e019;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  FUN_0045a1b0(param_1,&local_24);
  if (local_24 == 0) goto LAB_0065dff6;
  FUN_0065d9c8(param_1,local_34);
  iVar3 = FUN_0055aa54(local_34,0);
  local_c = *(int *)(param_1 + 0x48) -
            (iVar3 + *(int *)(param_1 + 0x228) + *(int *)(param_1 + 0x230) * 2 + 2);
  FUN_00407b64(0,0,local_c,&local_20,0);
  if (*(char *)(param_1 + 0x209) == '\0') {
    uVar9 = 0x420;
  }
  else {
    uVar9 = 0x410;
  }
  FUN_0045a1b0(param_1,&local_38);
  uVar7 = local_38;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
  uVar4 = FUN_00436ed0();
  FUN_00510dcc(uVar4,uVar7,&local_20,uVar9);
  iVar3 = FUN_0055aa68(&local_20,0);
  local_10 = FUN_0055aa54(&local_20,0);
  uVar5 = *(int *)(param_1 + 0x4c) - iVar3;
  iVar6 = (int)uVar5 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
  }
  iVar6 = FUN_0043db50(iVar6,*(undefined4 *)(param_1 + 0x230));
  local_8 = iVar3 + iVar6;
  uVar5 = 0;
  if (*(char *)(param_1 + 0x210) == '\x01') {
    cVar2 = FUN_0045a7f4(param_1);
    if (cVar2 == '\0') {
      FUN_00407b64(((*(int *)(param_1 + 0x48) - local_c) - *(int *)(param_1 + 0x230)) + 2,iVar6,
                   ((*(int *)(param_1 + 0x48) - local_c) - *(int *)(param_1 + 0x230)) + 2 + local_10
                   ,&local_20,local_8);
    }
    else {
      FUN_0065d9c8(param_1,local_34);
      iVar3 = FUN_0055aa54(local_34,0);
      local_20.right =
           (((*(int *)(param_1 + 0x48) - *(int *)(param_1 + 0x230)) - iVar3) -
           *(int *)(param_1 + 0x228)) + -4;
      local_20.left = local_20.right - local_10;
      local_20.bottom = local_8;
      local_20.top = iVar6;
      if (*(char *)(param_1 + 0x209) == '\0') {
        uVar5 = 2;
      }
    }
  }
  else {
    FUN_00407b64(*(undefined4 *)(param_1 + 0x230),iVar6,local_c + *(int *)(param_1 + 0x230),
                 &local_20,local_8);
  }
  FUN_00407c24(&local_20,-(uint)*(byte *)(param_1 + 0x209),0xffffffff);
  if (*(char *)(param_1 + 0x209) == '\0') {
    uVar5 = uVar5 | 0x20;
  }
  else {
    uVar5 = uVar5 | 0x10;
  }
  cVar2 = FUN_0045a80c(param_1);
  if (cVar2 != '\0') {
    uVar5 = uVar5 | 0x20000;
  }
  ptVar11 = &local_20;
  uVar9 = *(undefined4 *)(param_1 + 0x218);
  cVar2 = FUN_0056d5dc(*(undefined4 *)(param_1 + 0x218));
  if (cVar2 == '\0') {
LAB_0065dee5:
    uVar7 = 0;
  }
  else {
    cVar2 = FUN_0065e0a8(param_1);
    if (cVar2 != '\0') goto LAB_0065dee5;
    uVar7 = 1;
  }
  uVar10 = 0;
  FUN_0045a1b0(param_1,&local_3c);
  uVar4 = FUN_0040579c(local_3c);
  uVar8 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
  FUN_00511c04(uVar8,uVar4,1,uVar10,uVar7,uVar9,uVar5,ptVar11);
  iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
  FUN_00436328(*(undefined4 *)(iVar3 + 0x10),5);
  iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
  FUN_00436648(*(undefined4 *)(iVar3 + 0x14),0);
  cVar2 = FUN_004045b4(param_1);
  if ((cVar2 != '\0') && (*(char *)(param_1 + 0x22c) != '\0')) {
    local_20.bottom = local_20.bottom - ((*(byte *)(param_1 + 0x209) ^ 1) & 0x7f);
    local_20.top = local_20.top + 1;
    InflateRect(&local_20,2,1);
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    iVar3 = FUN_0043da8c(1,*(undefined4 *)
                            (*(int *)(iVar3 + 0x7894) + 8 +
                            *(int *)(*(int *)(param_1 + 0x218) + 0x34) * 300));
    uVar4 = 0x1fffffff;
    iVar6 = FUN_0056d940(*(undefined4 *)(param_1 + 0x218));
    uVar9 = *(undefined4 *)
             (*(int *)(iVar6 + 0x7894) + *(int *)(*(int *)(param_1 + 0x218) + 0x34) * 300 + 0x10 +
             iVar3 * 0x38);
    uVar7 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
    FUN_00517188(uVar7,&local_20,uVar9,uVar4);
  }
LAB_0065dff6:
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_0065e020;
  puStack_50 = (undefined1 *)0x65e010;
  FUN_00405300(&local_3c,2,puVar1);
  puStack_50 = (undefined1 *)0x65e018;
  FUN_004052dc(&local_24);
  return;
}

