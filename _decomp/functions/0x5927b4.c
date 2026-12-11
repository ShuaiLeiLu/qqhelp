// rea decompile_all
// name: FUN_005927b4
// address: 0x5927b4
// body: available
// range: 0x5927b4-0x592a0b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5927e1 (push 0x592a0c followed by fs-segment stack chaining); handler 0x592a0c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005927b4(int param_1,char param_2,undefined4 param_3,double param_4)

{
  undefined1 *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  undefined *local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = 0;
  local_24 = 0;
  local_28 = 0;
  local_1c = 0;
  local_18 = 0;
  puStack_40 = &LAB_00592a0c;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_c = param_3;
  local_5 = param_2;
  if ((param_1 < 1) || (puVar1 = (undefined1 *)((int)register0x00000010 + -4), 9 < param_1)) {
    FUN_004077e0(&PTR_DAT_0058905c,&local_1c);
    FUN_004124e0(PTR_DAT_0040ba38,1,local_1c);
    FUN_00404c50();
    puVar1 = puStack_3c;
  }
  puStack_3c = puVar1;
  if (param_4 == (double)_DAT_00592a1c) {
    FUN_00405330(local_c,&DAT_00592a28);
  }
  else {
    if ((double)_DAT_00592a1c <= param_4) {
      FUN_004052dc(local_c);
    }
    else {
      FUN_00405330(local_c,&DAT_00592a34);
      param_4 = -param_4;
    }
    local_10 = (&PTR_LAB_0077f3fc)[param_1];
    local_20 = (int)local_10 / 10;
    iVar3 = param_1;
    for (; param_4 < (double)local_20; param_4 = param_4 * (double)_DAT_00592a38) {
      iVar3 = iVar3 + -1;
    }
    for (; (double)(int)local_10 <= param_4; param_4 = (double)(_DAT_00592a3c * (float10)param_4)) {
      iVar3 = iVar3 + 1;
    }
    puVar2 = (undefined *)FUN_004034f4();
    if (puVar2 == local_10) {
      puVar2 = (undefined *)((int)puVar2 / 10);
      iVar3 = iVar3 + 1;
    }
    for (; ((int)puVar2 % 10 == 0 && (iVar3 < param_1)); param_1 = param_1 + -1) {
      puVar2 = (undefined *)((int)puVar2 / 10);
    }
    local_14 = 0;
    if ((local_5 != '\0') && ((iVar3 < -1 || (param_1 + 2 < iVar3)))) {
      local_14 = iVar3 + -1;
      iVar3 = iVar3 - local_14;
    }
    FUN_0040d0a8(puVar2,&local_18);
    for (; param_1 < iVar3; param_1 = param_1 + 1) {
      FUN_004055a4(&local_18,&DAT_00592a28);
    }
    for (; iVar3 < 0; iVar3 = iVar3 + 1) {
      FUN_004055e8(&local_18,&DAT_00592a28,local_18);
    }
    if (iVar3 == 0) {
      FUN_004055e8(&local_18,&DAT_00592a50,local_18);
    }
    else if (iVar3 < param_1) {
      FUN_004057fc(local_18,1,iVar3,&local_24);
      FUN_004057fc(local_18,iVar3 + 1,param_1,&local_28);
      FUN_0040565c(&local_18,3);
    }
    if (local_14 == 0) {
      FUN_004055a4(local_c,local_18);
    }
    else {
      FUN_0040d0a8(local_14,&local_2c);
      FUN_0040565c(local_c,4);
    }
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_00592a13;
  puStack_40 = (undefined1 *)0x5929ee;
  FUN_004052dc(&local_2c,uStack_44,puVar1);
  puStack_40 = (undefined1 *)0x5929fb;
  FUN_00405300(&local_28,2);
  puStack_40 = (undefined1 *)0x592a03;
  FUN_004052dc(&local_1c);
  puStack_40 = (undefined1 *)0x592a0b;
  FUN_004052dc(&local_18);
  return;
}

