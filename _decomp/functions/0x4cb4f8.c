// rea decompile_all
// name: FUN_004cb4f8
// address: 0x4cb4f8
// body: available
// range: 0x4cb4f8-0x4cb712 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4cb518 (push 0x4cb713 followed by fs-segment stack chaining); handler 0x4cb713 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cb4f8(int param_1,undefined4 *param_2)

{
  byte bVar1;
  HGDIOBJ h;
  HDC hdc;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  uint uVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  int local_20 [2];
  int local_18;
  undefined1 local_14 [16];
  
  puStack_34 = local_14 + 0x10;
  local_24 = 0;
  local_18 = 0;
  puStack_38 = &LAB_004cb713;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  FUN_0045a1b0(param_1,&local_18);
  if (local_18 == 0) {
    *param_2 = 0;
    param_2[1] = 0;
  }
  else {
    h = (HGDIOBJ)FUN_00435d74(*(undefined4 *)(param_1 + 0x68));
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    SelectObject(hdc,h);
    if (*(char *)(param_1 + 0x24f) == '\x01') {
      iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      bVar1 = FUN_00436020(*(undefined4 *)(iVar2 + 0xc));
      uVar5 = (uint)(bVar1 | DAT_004cb724);
      iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      FUN_0043602c(*(undefined4 *)(iVar2 + 0xc),uVar5);
      iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      iVar2 = FUN_00435fe4(*(undefined4 *)(iVar2 + 0xc));
      iVar2 = iVar2 + 2;
      iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      FUN_00436000(*(undefined4 *)(iVar3 + 0xc),iVar2);
    }
    if (*(char *)(param_1 + 0x209) == '\0') {
      uVar6 = 0x461;
    }
    else {
      uVar6 = 0x451;
    }
    if (*(char *)(param_1 + 0x24f) == '\0') {
      FUN_00407b64(*(undefined4 *)(param_1 + 0x250),0,
                   *(int *)(param_1 + 0x48) - *(int *)(param_1 + 0x250),local_14,0);
    }
    else {
      uVar8 = 0;
      puVar7 = local_14;
      FUN_004cb478(param_1,1,local_20,puVar7,0);
      FUN_00407b64(*(undefined4 *)(param_1 + 0x250),0,
                   (((*(int *)(param_1 + 0x48) + *(int *)(param_1 + 0x250) * -2) - local_20[0]) + -6
                   ) - *(int *)(param_1 + 0x250),puVar7,uVar8);
    }
    FUN_0045a1b0(param_1,&local_24);
    uVar8 = local_24;
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
    uVar4 = FUN_00436ed0();
    FUN_00510dcc(uVar4,uVar8,local_14,uVar6);
    if (*(char *)(param_1 + 0x24f) == '\x01') {
      iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      bVar1 = FUN_00436020(*(undefined4 *)(iVar2 + 0xc));
      uVar5 = ~CONCAT31((int3)((uint)extraout_EDX >> 8),DAT_004cb724);
      uVar6 = CONCAT31((int3)(uVar5 >> 8),(byte)uVar5 & bVar1);
      iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      FUN_0043602c(*(undefined4 *)(iVar2 + 0xc),uVar6);
      iVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      iVar2 = FUN_00435fe4(*(undefined4 *)(iVar2 + 0xc));
      iVar2 = iVar2 + -2;
      iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      FUN_00436000(*(undefined4 *)(iVar3 + 0xc),iVar2);
    }
    uVar6 = FUN_0055aa54(local_14,0);
    *param_2 = uVar6;
    uVar6 = FUN_0055aa68(local_14,0);
    param_2[1] = uVar6;
  }
  puVar7 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_004cb71a;
  puStack_38 = (undefined1 *)0x4cb70a;
  FUN_004052dc(&local_24,uStack_3c,puVar7);
  puStack_38 = (undefined1 *)0x4cb712;
  FUN_004052dc(&local_18);
  return;
}

