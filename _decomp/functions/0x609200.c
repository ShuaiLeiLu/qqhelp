// rea decompile_all
// name: FUN_00609200
// address: 0x609200
// body: available
// range: 0x609200-0x6092c6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x609217 (push 0x6092c7 followed by fs-segment stack chaining); handler 0x6092c7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00609200(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  bVar8 = 0;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_006092c7;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar2 = FUN_00404544(param_2,PTR_PTR_00607c94);
  if (cVar2 == '\0') {
    FUN_004077e0(PTR_PTR_00786e80,&local_8);
    FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_00607478,local_8);
  }
  else {
    puVar5 = (undefined4 *)(param_1 + 0x458 + (uint)bVar8 * -8);
    puVar4 = (undefined4 *)(param_2 + 0x458 + (uint)bVar8 * -8);
    *(undefined4 *)(param_1 + 0x454) = *(undefined4 *)(param_2 + 0x454);
    puVar6 = puVar5 + (uint)bVar8 * -2 + 1;
    puVar7 = puVar4 + (uint)bVar8 * -2 + 1;
    *puVar5 = *puVar4;
    *puVar6 = *puVar7;
    *(undefined1 *)(puVar6 + (uint)bVar8 * -2 + 1) = *(undefined1 *)(puVar7 + (uint)bVar8 * -2 + 1);
    FUN_00609560(param_1);
    FUN_00408b14(*(undefined4 *)(param_1 + 0x44c),*(undefined4 *)(param_2 + 0x44c),
                 *(int *)(param_1 + 0x448) * *(int *)(param_1 + 0x458));
    FUN_00408b14(*(undefined4 *)(param_1 + 0x450),*(undefined4 *)(param_2 + 0x450),
                 *(int *)(param_1 + 0x454) * *(int *)(param_1 + 0x458));
    puVar4 = (undefined4 *)(param_2 + 0x45);
    puVar7 = (undefined4 *)(param_1 + 0x45);
    for (iVar3 = 0x100; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar7 = *puVar4;
      puVar4 = puVar4 + (uint)bVar8 * -2 + 1;
      puVar7 = puVar7 + (uint)bVar8 * -2 + 1;
    }
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_006092ce;
  puStack_1c = (undefined1 *)0x6092c6;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

