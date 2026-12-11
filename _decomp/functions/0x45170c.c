// rea decompile_all
// name: FUN_0045170c
// address: 0x45170c
// body: available
// range: 0x45170c-0x4517fd inclusive
// range: 0x45198e-0x451992 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045170c(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 auStack_20 [16];
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  iVar3 = *(int *)(param_1 + 0x160);
  local_8 = param_1;
  if ((*(byte *)(param_1 + 0x1c) & 0x10) != 0) {
    if (*(char *)(param_1 + 0x169) == '\x06') {
      FUN_00436328(*(undefined4 *)(iVar3 + 0x10),2);
      FUN_0043630c(*(undefined4 *)(iVar3 + 0x10),0xe);
      FUN_0043624c(*(undefined4 *)(iVar3 + 0x10),0xffd8ce);
      FUN_00436648(*(undefined4 *)(iVar3 + 0x14),1);
      uVar1 = FUN_00459bb4(local_8);
      uVar2 = FUN_00459bf8(local_8);
      FUN_00436a80(iVar3,0,0,uVar2,uVar1);
      return;
    }
    FUN_00436328(*(undefined4 *)(iVar3 + 0x10),0);
    FUN_0043630c(*(undefined4 *)(iVar3 + 0x10),4);
    FUN_0043624c(*(undefined4 *)(iVar3 + 0x10),0);
    FUN_00436648(*(undefined4 *)(iVar3 + 0x14),0);
  }
  FUN_00436358(*(undefined4 *)(iVar3 + 0x10),1);
  if (*(char *)(local_8 + 0x168) == '\0') {
    local_c = 0xff000010;
    local_10 = 0xff000014;
  }
  else {
    local_c = 0xff000014;
    local_10 = 0xff000010;
  }
  uVar1 = local_c;
  switch(*(undefined1 *)(local_8 + 0x169)) {
  case 0:
    FUN_0042742c(0,0,*(int *)(local_8 + 0x48) + -1,auStack_20,*(int *)(local_8 + 0x4c) + -1);
    func_0x004515dc(auStack_20);
    break;
  case 1:
    local_c = local_10;
    FUN_0042742c(1,1,*(int *)(local_8 + 0x48) + -1,auStack_20,*(int *)(local_8 + 0x4c) + -1);
    func_0x004515dc(auStack_20);
    local_10 = uVar1;
    local_c = uVar1;
    FUN_0042742c(0,0,*(int *)(local_8 + 0x48) + -2,auStack_20,*(int *)(local_8 + 0x4c) + -2);
    func_0x004515dc(auStack_20);
    break;
  case 2:
    FUN_004516cc(local_c,0,0,0,*(undefined4 *)(local_8 + 0x48));
    FUN_004516cc(local_10,0,1,1,*(undefined4 *)(local_8 + 0x48));
    break;
  case 3:
    iVar3 = *(int *)(local_8 + 0x4c) + -2;
    FUN_004516cc(local_c,0,iVar3,iVar3,*(undefined4 *)(local_8 + 0x48));
    iVar3 = *(int *)(local_8 + 0x4c) + -1;
    FUN_004516cc(local_10,0,iVar3,iVar3,*(undefined4 *)(local_8 + 0x48));
    break;
  case 4:
    FUN_004516cc(local_c,0,0,*(undefined4 *)(local_8 + 0x4c),0);
    FUN_004516cc(local_10,1,0,*(undefined4 *)(local_8 + 0x4c),1);
    break;
  case 5:
    iVar3 = *(int *)(local_8 + 0x48) + -2;
    FUN_004516cc(local_c,iVar3,0,*(undefined4 *)(local_8 + 0x4c),iVar3);
    iVar3 = *(int *)(local_8 + 0x48) + -1;
    FUN_004516cc(local_10,iVar3,0,*(undefined4 *)(local_8 + 0x4c),iVar3);
  }
  return;
}

