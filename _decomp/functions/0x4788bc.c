// rea decompile_all
// name: FUN_004788bc
// address: 0x4788bc
// body: available
// range: 0x4788bc-0x478a00 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4788ee (push 0x478a01 followed by fs-segment stack chaining); handler 0x478a01 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004788bc(int param_1)

{
  undefined1 *puVar1;
  BOOL BVar2;
  HFONT pHVar3;
  HGDIOBJ pvVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1a8;
  undefined1 *puStack_1a4;
  undefined1 *puStack_1a0;
  undefined4 local_195 [40];
  LOGFONTA local_f5;
  LOGFONTA local_b9 [2];
  LOGFONTA local_41;
  undefined1 local_5;
  
  puStack_1a0 = (undefined1 *)((int)&(&local_41)[1].lfHeight + 1);
  local_5 = 0;
  if (DAT_0078af2c != 0) {
    local_5 = *(undefined1 *)(DAT_0078af2c + 0x88);
  }
  puStack_1a4 = &LAB_00478a01;
  uStack_1a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1a8;
  puVar1 = (undefined1 *)((int)&(&local_41)[1].lfHeight + 1);
  if (DAT_0078af2c != 0) {
    FUN_0047afc4(DAT_0078af2c,0);
    puVar1 = puStack_1a0;
  }
  puStack_1a0 = puVar1;
  BVar2 = SystemParametersInfoA(0x1f,0x3c,&local_41,0);
  if (BVar2 == 0) {
    pvVar4 = GetStockObject(0xd);
    FUN_00435f1c(*(undefined4 *)(param_1 + 0x84),pvVar4);
  }
  else {
    pHVar3 = CreateFontIndirectA(&local_41);
    FUN_00435f1c(*(undefined4 *)(param_1 + 0x84),pHVar3);
  }
  local_195[0] = 0x154;
  BVar2 = SystemParametersInfoA(0x29,0,local_195,0);
  if (BVar2 == 0) {
    FUN_00436000(*(undefined4 *)(param_1 + 0x80),8);
    pvVar4 = GetStockObject(0xd);
    FUN_00435f1c(*(undefined4 *)(param_1 + 0x88),pvVar4);
  }
  else {
    pHVar3 = CreateFontIndirectA(local_b9);
    FUN_00435f1c(*(undefined4 *)(param_1 + 0x80),pHVar3);
    pHVar3 = CreateFontIndirectA(&local_f5);
    FUN_00435f1c(*(undefined4 *)(param_1 + 0x88),pHVar3);
  }
  FUN_00435d60(*(undefined4 *)(param_1 + 0x80),0xff000017);
  FUN_00435d60(*(undefined4 *)(param_1 + 0x88),0xff000007);
  puVar1 = puStack_1a0;
  *in_FS_OFFSET = uStack_1a8;
  puStack_1a0 = &LAB_00478a08;
  if (DAT_0078af2c != 0) {
    puStack_1a4 = (undefined1 *)0x478a00;
    FUN_0047afc4(DAT_0078af2c,local_5,puVar1);
  }
  return;
}

