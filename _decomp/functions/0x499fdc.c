// rea decompile_all
// name: FUN_00499fdc
// address: 0x499fdc
// body: available
// range: 0x499fdc-0x49a12a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00499fdc(int param_1,undefined4 param_2)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  uint local_33;
  uint local_2f;
  int iStack_2b;
  undefined4 local_27;
  undefined4 local_1b;
  
  cVar2 = FUN_00460e20(param_1);
  if (cVar2 != '\0') {
    iVar3 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),param_2);
    local_33 = 0x15;
    local_1b = *(undefined4 *)(iVar3 + 0x1c);
    local_27 = FUN_0040579c(*(undefined4 *)(iVar3 + 0x10));
    bVar1 = *(byte *)(iVar3 + 0xc);
    iVar4 = FUN_00429868(iVar3);
    if (iVar4 == 0) {
      local_2f = 0;
    }
    else {
      uVar5 = FUN_004045b4(param_1);
      local_2f = *(uint *)(&DAT_00777310 + (uint)bVar1 * 4 + (uVar5 & 0x7f) * 0xc);
    }
    if (*(int *)(iVar3 + 0x1c) == -1) {
      local_33 = local_33 & 0xffffffef;
    }
    else {
      local_2f = local_2f | 0x8800;
    }
    iStack_2b = *(int *)(iVar3 + 0x24);
    if (iStack_2b < 0) {
      iVar4 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),param_2);
      uVar7 = *(undefined4 *)(iVar4 + 0x28);
      uVar6 = FUN_00460b1c(param_1);
      FUN_0043e588(uVar6,uVar7,&local_33);
      if (*(char *)(param_1 + 0x215) == '\x02') {
        uVar7 = FUN_00460b1c(param_1);
        FUN_0043e5e4(uVar7,0xffffffff,*(undefined4 *)(iVar3 + 0x24));
      }
      else if ((*(char *)(param_1 + 0x215) == '\x03') && (*(char *)(param_1 + 0x244) == '\0')) {
        iVar4 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),param_2);
        uVar7 = *(undefined4 *)(iVar4 + 0x28);
        uVar6 = FUN_00460b1c(param_1);
        FUN_0043e5e4(uVar6,uVar7,*(undefined4 *)(iVar3 + 0x24));
      }
    }
    else {
      local_33 = local_33 | 2;
      iVar3 = FUN_00495824(*(undefined4 *)(param_1 + 0x23c),param_2);
      uVar7 = *(undefined4 *)(iVar3 + 0x28);
      uVar6 = FUN_00460b1c(param_1);
      FUN_0043e588(uVar6,uVar7,&local_33);
    }
  }
  return;
}

