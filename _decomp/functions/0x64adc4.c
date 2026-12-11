// rea decompile_all
// name: FUN_0064adc4
// address: 0x64adc4
// body: available
// range: 0x64adc4-0x64ae4a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64ade1 (push 0x64ae4b followed by fs-segment stack chaining); handler 0x64ae4b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064adc4(undefined4 param_1,byte param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int *local_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  uVar3 = 0;
  local_10 = (int *)0x0;
  local_9 = param_2;
  local_8 = param_1;
  puStack_1c = &LAB_0064ae4b;
  puStack_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_20;
  iVar5 = 0;
  if (DAT_0064ae58 != param_2) {
    uVar2 = 0;
    piVar4 = &DAT_00785cb8;
    do {
      bVar6 = (byte)uVar2 < 7;
      uVar3 = uVar2;
      if ((byte)uVar2 < 8) {
        uVar3 = uVar2 & 0x7f;
        bVar6 = ((&local_9)[(int)uVar3 >> 3] >> (uVar2 & 7) & 1) != 0;
      }
      if (bVar6) {
        iVar5 = iVar5 + *piVar4;
      }
      uVar2 = uVar2 + 1;
      piVar4 = piVar4 + 1;
    } while ((char)uVar2 != '\x03');
  }
  FUN_0064b0f8(param_1,&local_10,uVar3,iVar5);
  piVar4 = local_10;
  (**(code **)(*local_10 + 0x60))();
  FUN_00407410();
  FUN_00429844(local_8,0);
  puVar1 = puStack_20;
  *in_FS_OFFSET = piVar4;
  puStack_20 = &LAB_0064ae52;
  FUN_00407300(&local_10,piVar4,puVar1);
  return;
}

