// rea decompile_all
// name: FUN_00686880
// address: 0x686880
// body: available
// range: 0x686880-0x68695d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x68689b (push 0x68695e followed by fs-segment stack chaining); handler 0x68695e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00686880(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_0068695e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_c = 0;
  local_8 = 0;
  iVar3 = FUN_00496560(*(undefined4 *)(*(int *)(param_1 + 0x340) + 0x22c));
  if (-1 < iVar3 + -1) {
    iVar7 = 0;
    do {
      FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x340) + 0x22c),iVar7);
      cVar2 = FUN_00495eec();
      if (cVar2 != '\0') {
        iVar4 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x340) + 0x22c),iVar7);
        iVar4 = *(int *)(**(int **)(iVar4 + 0xc) + 0x54);
        iVar5 = FUN_00496590(*(undefined4 *)(*(int *)(param_1 + 0x340) + 0x22c),iVar7);
        uVar6 = iVar4 * *(int *)(*(int *)(iVar5 + 0xc) + 4);
        bVar8 = CARRY4(uVar6,local_c);
        local_c = uVar6 + local_c;
        local_8 = ((int)uVar6 >> 0x1f) + local_8 + (uint)bVar8;
      }
      iVar7 = iVar7 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_0040d194(&local_10);
  FUN_0045a1e0(*(undefined4 *)(param_1 + 0x304),local_10);
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00686965;
  puStack_24 = (undefined1 *)0x68695d;
  FUN_004052dc(&local_10,uStack_28,puVar1);
  return;
}

