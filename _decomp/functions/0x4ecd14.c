// rea decompile_all
// name: FUN_004ecd14
// address: 0x4ecd14
// body: available
// range: 0x4ecd14-0x4eceef inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ecd39 (push 0x4ecef0 followed by fs-segment stack chaining); handler 0x4ecef0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ecd14(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  HANDLE h;
  LONG LVar5;
  uint uVar6;
  HFONT pHVar7;
  LOGFONTA *lplf;
  undefined4 *puVar8;
  char *pcVar9;
  undefined4 *puVar10;
  undefined4 *in_FS_OFFSET;
  byte bVar11;
  LPVOID pv;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  bVar11 = 0;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  lplf = (LOGFONTA *)(param_4 + -0x48);
  puVar8 = (undefined4 *)(param_4 + 0xc);
  puStack_24 = &LAB_004ecef0;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  uVar3 = FUN_00435b8c(PTR_PTR_004342e4,1);
  *(undefined4 *)(param_4 + -0x50) = uVar3;
  iVar4 = FUN_0043b8dc(*puVar8);
  (**(code **)(**(int **)(param_4 + -0x50) + 8))
            (*(int **)(param_4 + -0x50),*(undefined4 *)(iVar4 + 0xc));
  *(LOGFONTA **)(param_4 + -0x4c) = lplf;
  pv = *(LPVOID *)(param_4 + -0x4c);
  iVar4 = 0x3c;
  FUN_0043b8dc(*puVar8);
  h = (HANDLE)FUN_00436ed0();
  GetObjectA(h,iVar4,pv);
  *(undefined4 *)(param_4 + -0x40) = param_1;
  iVar4 = FUN_0043b8dc(*puVar8);
  LVar5 = FUN_00435f40(*(undefined4 *)(iVar4 + 0xc));
  lplf->lfHeight = LVar5;
  iVar4 = FUN_0043b8dc(*puVar8);
  uVar6 = FUN_00436020(*(undefined4 *)(iVar4 + 0xc));
  *(bool *)(param_4 + -0x32) = (uVar6 & 8) != 0;
  iVar4 = FUN_0043b8dc(*puVar8);
  uVar6 = FUN_00436020(*(undefined4 *)(iVar4 + 0xc));
  *(bool *)(param_4 + -0x34) = (uVar6 & 2) != 0;
  iVar4 = FUN_0043b8dc(*puVar8);
  uVar6 = FUN_00436020(*(undefined4 *)(iVar4 + 0xc));
  *(bool *)(param_4 + -0x33) = (uVar6 & 4) != 0;
  *(undefined4 *)(param_4 + -0x38) = 400;
  iVar4 = FUN_0043b8dc(*puVar8);
  uVar2 = FUN_00436088(*(undefined4 *)(iVar4 + 0xc));
  *(undefined1 *)(param_4 + -0x31) = uVar2;
  uVar2 = 1;
  *(undefined4 *)(param_4 + -0x44) = 0;
  *(undefined1 *)(param_4 + -0x30) = 0;
  *(undefined1 *)(param_4 + -0x2f) = 0;
  *(undefined4 *)(param_4 + -0x3c) = *(undefined4 *)(param_4 + -0x40);
  *(undefined1 *)(param_4 + -0x2d) = 0;
  *(undefined1 *)(param_4 + -0x2e) = 0;
  iVar4 = FUN_0043b8dc(*puVar8);
  FUN_00435f70(*(undefined4 *)(iVar4 + 0xc),&local_8);
  FUN_0040de54(param_4 + -0x2c,local_8);
  FUN_00435f70(*(undefined4 *)(param_4 + -0x50),&local_c);
  FUN_004056e8(local_c,s_MS_Sans_Serif_004ecf08);
  if ((bool)uVar2) {
    pcVar9 = s_Arial_004ecf18;
    puVar10 = (undefined4 *)(param_4 + -0x2c);
    for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar10 = *(undefined4 *)pcVar9;
      pcVar9 = pcVar9 + ((uint)bVar11 * -2 + 1) * 4;
      puVar10 = puVar10 + (uint)bVar11 * -2 + 1;
    }
  }
  else {
    FUN_00435f70(*(undefined4 *)(param_4 + -0x50),&local_10);
    FUN_0040de54(param_4 + -0x2c,local_10);
  }
  pHVar7 = CreateFontIndirectA(lplf);
  iVar4 = FUN_0043b8dc(*puVar8);
  FUN_00435f1c(*(undefined4 *)(iVar4 + 0xc),pHVar7);
  iVar4 = FUN_0056d940(*(undefined4 *)(*(int *)(param_4 + -0xc) + 0x6c));
  uVar3 = *(undefined4 *)
           (*(int *)(iVar4 + 0x7894) + *(int *)(param_4 + -8) * 300 + 0x10 +
           (uint)(*(int *)(param_4 + -4) != 0) * 0x38);
  iVar4 = FUN_0043b8dc(*puVar8);
  FUN_00435d60(*(undefined4 *)(iVar4 + 0xc),uVar3);
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004ecef7;
  puStack_24 = (undefined1 *)0x4eceef;
  FUN_00405300(&local_10,3,puVar1);
  return;
}

