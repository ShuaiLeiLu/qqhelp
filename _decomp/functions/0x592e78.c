// rea decompile_all
// name: FUN_00592e78
// address: 0x592e78
// body: available
// range: 0x592e78-0x592fd0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x592e9f (push 0x592fd1 followed by fs-segment stack chaining); handler 0x592fd1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00592e78(int *param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined4 local_118;
  byte abStack_114 [256];
  int local_14;
  undefined1 *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_128 = abStack_114 + 0x110;
  local_118 = 0;
  puStack_12c = &LAB_00592fd1;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  local_c = param_3;
  local_8 = param_2;
  iVar2 = FUN_0040559c(*param_1);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  iVar2 = iVar2 >> 2;
  if (iVar2 * 3 < local_c) {
    FUN_004077e0(&PTR_DAT_00589064,&local_118);
    FUN_004124e0(PTR_DAT_00425cf8,1,local_118);
    FUN_00404c50();
  }
  iVar6 = 0;
  pbVar3 = &DAT_0077f278;
  do {
    abStack_114[*pbVar3] = (byte)iVar6;
    iVar6 = iVar6 + 1;
    pbVar3 = pbVar3 + 1;
  } while (iVar6 != 0x40);
  local_10 = local_8;
  iVar6 = FUN_0040559c(*param_1);
  if ((0 < iVar6) && (*(char *)(*param_1 + -1 + iVar6) == (char)PTR_s__00408d2c_0x11_0077f2b8)) {
    iVar4 = thunk_FUN_004057a8(param_1);
    *(undefined1 *)(iVar4 + -1 + iVar6) = DAT_0077f278;
    iVar6 = iVar6 + -1;
    if ((0 < iVar6) && (*(char *)(*param_1 + -1 + iVar6) == (char)PTR_s__00408d2c_0x11_0077f2b8)) {
      iVar4 = thunk_FUN_004057a8(param_1);
      *(undefined1 *)(iVar4 + -1 + iVar6) = DAT_0077f278;
    }
  }
  puVar1 = puStack_128;
  if (-1 < iVar2 + -1) {
    local_14 = iVar2;
    iVar2 = 0;
    do {
      uVar5 = 0;
      iVar6 = 0;
      do {
        uVar5 = (uint)abStack_114[*(byte *)(*param_1 + iVar2 * 4 + iVar6)] + uVar5 * 0x40;
        iVar6 = iVar6 + 1;
      } while (iVar6 != 4);
      iVar6 = 2;
      do {
        if (local_c <= (int)local_10 - (int)local_8) goto LAB_00592fb8;
        *local_10 = (char)(uVar5 >> ((byte)(iVar6 << 3) & 0x1f));
        local_10 = local_10 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != -1);
      iVar2 = iVar2 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
LAB_00592fb8:
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_00592fd8;
  puStack_12c = (undefined1 *)0x592fd0;
  FUN_004052dc(&local_118,uStack_130,puVar1);
  return;
}

