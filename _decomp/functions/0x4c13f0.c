// rea decompile_all
// name: FUN_004c13f0
// address: 0x4c13f0
// body: available
// range: 0x4c13f0-0x4c152c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4c14eb (push 0x4c152d followed by fs-segment stack chaining); handler 0x4c152d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c13f0(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  ICONINFO local_44;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  HICON local_c;
  undefined4 local_8;
  
  puStack_4c = (undefined1 *)0x4c1406;
  local_8 = param_1;
  local_10 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  puStack_4c = (undefined1 *)0x4c1413;
  FUN_0043c8ec(local_10,3);
  puStack_4c = (undefined1 *)0x4c141b;
  uVar3 = (**(code **)(*local_8 + 0x2c))();
  puStack_4c = (undefined1 *)0x4c1425;
  (**(code **)(*local_10 + 0x40))(local_10,uVar3);
  puStack_4c = (undefined1 *)0x4c142d;
  uVar3 = (**(code **)(*local_8 + 0x20))();
  puStack_4c = (undefined1 *)0x4c1437;
  (**(code **)(*local_10 + 0x34))(local_10,uVar3);
  puStack_4c = (undefined1 *)0x4c1443;
  local_14 = FUN_00522d20(local_8,0,0);
  puStack_4c = (undefined1 *)0x4c1450;
  FUN_0043c8ec(local_8,7);
  puStack_4c = (undefined1 *)0x4c145e;
  cVar2 = FUN_0050b4d0(local_8,&local_18,&local_28);
  if (cVar2 != '\0') {
    puStack_4c = (undefined1 *)0x4c1470;
    cVar2 = FUN_0050b4d0(local_10,&local_20,&local_2c);
    if (cVar2 != '\0') {
      puStack_4c = (undefined1 *)0x4c147c;
      iVar4 = (**(code **)(*local_8 + 0x20))();
      if (-1 < iVar4 + -1) {
        iVar6 = 0;
        local_30 = iVar4;
        do {
          local_1c = local_28 * iVar6 + local_18;
          local_24 = local_2c * iVar6 + local_20;
          puStack_4c = (undefined1 *)0x4c14a5;
          iVar4 = (**(code **)(*local_8 + 0x2c))();
          if (-1 < iVar4 + -1) {
            iVar5 = 0;
            do {
              if (*(int *)(local_1c + iVar5 * 4) == local_14) {
                *(undefined1 *)(local_24 + iVar5) = 0xff;
              }
              else {
                *(undefined1 *)(local_24 + iVar5) = 0;
              }
              iVar5 = iVar5 + 1;
              iVar4 = iVar4 + -1;
            } while (iVar4 != 0);
          }
          iVar6 = iVar6 + 1;
          local_30 = local_30 + -1;
        } while (local_30 != 0);
      }
    }
  }
  puStack_4c = (undefined1 *)0x4c14e0;
  FUN_0043c8ec(local_10,1);
  puStack_50 = &LAB_004c152d;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  local_44.fIcon = -1;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  local_44.hbmColor = (HBITMAP)(**(code **)(*local_8 + 100))();
  local_44.hbmMask = (HBITMAP)(**(code **)(*local_10 + 100))();
  local_c = CreateIconIndirect(&local_44);
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_004c1534;
  puStack_50 = (undefined1 *)0x4c152c;
  FUN_00414340(&local_10,uStack_54,puVar1);
  return;
}

