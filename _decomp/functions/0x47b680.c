// rea decompile_all
// name: FUN_0047b680
// address: 0x47b680
// body: available
// range: 0x47b680-0x47b79c inclusive
// range: 0x47b7d3-0x47b7dc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47b6b9 (push 0x47b7cc followed by fs-segment stack chaining); handler 0x47b7cc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47b6e3 (push 0x47b79d followed by fs-segment stack chaining); handler 0x47b79d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0047b680(void)

{
  undefined1 *puVar1;
  char cVar2;
  HCURSOR hIcon;
  BOOL BVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  ICONINFO *piconinfo;
  ICONINFO local_2c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_8 = (**(code **)PTR_DAT_00786acc)();
  piconinfo = &local_2c;
  hIcon = GetCursor();
  uStack_48 = 0x47b6a6;
  BVar3 = GetIconInfo(hIcon,piconinfo);
  if (BVar3 == 0) {
    return local_8;
  }
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puStack_4c = (undefined1 *)0x47b6ca;
  FUN_004381a0(local_2c.hbmMask,&local_c,&local_10);
  puStack_4c = (undefined1 *)0x47b6d5;
  local_14 = FUN_0040c77c(local_c + local_10);
  puStack_50 = &LAB_0047b79d;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  local_18 = local_14 + local_c;
  puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_00438258(local_2c.hbmMask,0,local_14,local_18);
  iVar4 = local_14;
  if ((cVar2 != '\0') && (*(short *)(local_14 + 0xe) == 1)) {
    uVar6 = *(int *)(local_14 + 4) * (uint)*(ushort *)(local_14 + 0xe) + 0x1f & 0xffffffe0;
    if ((int)uVar6 < 0) {
      uVar6 = uVar6 + 7;
    }
    iVar5 = *(int *)(local_14 + 4) * ((int)uVar6 >> 3);
    local_18 = (local_18 + local_10) - iVar5;
    local_8 = FUN_0047b670(local_18,iVar5,0xff);
    if ((local_8 == 0) && (*(int *)(iVar4 + 4) * 2 <= *(int *)(iVar4 + 8))) {
      local_8 = FUN_0047b670(local_18 - iVar5,iVar5,0);
    }
    local_8 = local_8 / ((int)uVar6 >> 3) - local_2c.yHotspot;
  }
  puVar1 = puStack_4c;
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_0047b7a4;
  puStack_50 = (undefined1 *)0x47b79c;
  iVar4 = FUN_00402f10(local_14,local_c + local_10,puVar1);
  return iVar4;
}

