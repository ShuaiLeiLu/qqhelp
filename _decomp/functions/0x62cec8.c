// rea decompile_all
// name: FUN_0062cec8
// address: 0x62cec8
// body: available
// range: 0x62cec8-0x62cfc6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62cee6 (push 0x62cfc7 followed by fs-segment stack chaining); handler 0x62cfc7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062cec8(byte *param_1,undefined4 *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 *in_stack_ffffffc8;
  undefined4 uVar6;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined1 local_d;
  byte *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_0062cfc7;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  bVar1 = *param_1;
  local_8 = param_2;
  if ((bVar1 == 0) || (0x40 < bVar1)) {
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_004077e0(PTR_PTR_00786d48,&local_14);
    uVar6 = 0x62cf08;
    FUN_00629a24(local_14);
    param_2 = in_stack_ffffffc8;
  }
  else {
    local_d = (param_1[1] & 0x80) != 0;
    uVar3 = (uint)bVar1;
    local_c = param_1 + 2;
    uVar2 = CONCAT31((int3)((uint)local_c >> 8),param_1[1]) & 0xffffff3f;
    if ((char)uVar2 == '\0') {
      iVar4 = uVar3 + 1;
    }
    else {
      uVar2 = 0;
      iVar4 = (int)(char)(bVar1 - (param_1[1] & 0x3f));
    }
    uVar6 = CONCAT31((int3)(uVar2 >> 8),local_d);
    FUN_0062cd80(local_c,uVar3,iVar4,param_2,uVar3 == (param_1[1] & 0x3f));
    if ((*(char *)*local_8 == '-') || (*(char *)*local_8 == '0')) {
      bVar5 = true;
      FUN_004056e8(*local_8,&DAT_0062cfe0);
      if (!bVar5) {
        FUN_004056e8(*local_8,&DAT_0062cfec);
        if (!bVar5) {
          FUN_004056e8(*local_8,&DAT_0062cff8);
          if (!bVar5) goto LAB_0062cfb1;
        }
      }
      FUN_00405330(local_8,&DAT_0062d008);
    }
  }
LAB_0062cfb1:
  *in_FS_OFFSET = param_2;
  FUN_004052dc(&local_14,param_2,uVar6,&LAB_0062cfce);
  return;
}

