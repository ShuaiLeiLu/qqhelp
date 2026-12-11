// rea decompile_all
// name: FUN_004f92fc
// address: 0x4f92fc
// body: available
// range: 0x4f92fc-0x4f943b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f92fc(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  char *pcVar7;
  
  FUN_00406a34(param_1 + 0xa0,PTR_DAT_004ae350,1,0);
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  cVar1 = FUN_005606c0(uVar2,*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x30));
  if (cVar1 != '\0') {
    uVar6 = 0;
    uVar2 = 0;
    iVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    FUN_0050cc4c(param_1 + 0xa0,*(undefined4 *)(param_1 + 0x199),
                 *(int *)(iVar3 + 0x788c) + *(int *)(*(int *)(param_1 + 0x6c) + 0x30) * 0x38,uVar2,
                 uVar6);
    iVar3 = *(int *)(param_1 + 0x6c);
    iVar4 = FUN_0056d940(iVar3);
    iVar5 = *(int *)(*(int *)(param_1 + 0x6c) + 0x30);
    iVar4 = *(int *)(param_1 + 0x19d) -
            (int)*(short *)(*(int *)(iVar4 + 0x788c) + 0x32 + iVar5 * 0x38);
    uVar2 = 1;
    iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c),iVar4,iVar5,1,iVar4);
    FUN_0050cc4c(param_1 + 0xa0,*(undefined4 *)(param_1 + 0x199),
                 *(int *)(iVar5 + 0x788c) + *(int *)(iVar3 + 0x30) * 0x38,uVar2,iVar4);
  }
  uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  cVar1 = FUN_005606e4(uVar2,*(undefined4 *)(param_1 + 0x1b8));
  if (cVar1 != '\0') {
    pcVar7 = s_BORDERSMASK_004f9444;
    uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    iVar3 = FUN_00566f04(uVar2,*(undefined4 *)(param_1 + 0x1b8),*(undefined4 *)(param_1 + 0x1bc),
                         pcVar7);
    uVar2 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
    cVar1 = FUN_005606c0(uVar2,iVar3);
    if (cVar1 != '\0') {
      uVar6 = 0;
      uVar2 = 0;
      iVar5 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
      FUN_0050cc4c(param_1 + 0xa0,*(undefined4 *)(param_1 + 0x199),
                   *(int *)(iVar5 + 0x788c) + iVar3 * 0x38,uVar2,uVar6);
    }
  }
  return;
}

