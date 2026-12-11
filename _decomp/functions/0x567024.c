// rea decompile_all
// name: FUN_00567024
// address: 0x567024
// body: available
// range: 0x567024-0x567119 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x567045 (push 0x56711a followed by fs-segment stack chaining); handler 0x56711a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00567024(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  puStack_28 = &LAB_0056711a;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_10 = -1;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_3;
  local_8 = param_2;
  if (-1 < param_2) {
    uStack_30 = 0x567064;
    iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x7890));
    puVar1 = puStack_24;
    if ((0 < iVar2) && (local_c != 0)) {
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        bVar4 = true;
        do {
          FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x7890) + 8 + iVar3 * 0xc),param_4);
          if (bVar4) {
            uStack_30 = 0x5670ae;
            FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x7890) + 4 + iVar3 * 0xc),local_c);
            if (bVar4) {
              puVar1 = puStack_24;
              local_10 = iVar3;
              goto LAB_00567104;
            }
          }
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + -1;
          bVar4 = iVar2 == 0;
        } while (!bVar4);
      }
      uStack_30 = 0x5670ce;
      FUN_00405374(&local_14,*(undefined4 *)(*(int *)(param_1 + 0x7894) + local_8 * 300));
      bVar4 = local_14 == 0;
      puVar1 = puStack_24;
      if (!bVar4) {
        uStack_30 = 0x5670df;
        FUN_004056e8(local_c,local_14);
        puVar1 = puStack_24;
        if (!bVar4) {
          uStack_30 = 0x5670eb;
          iVar2 = FUN_00566eac(param_1,local_14);
          puVar1 = puStack_24;
          if (-1 < iVar2) {
            uStack_30 = param_4;
            local_10 = FUN_00567024(param_1,iVar2,local_14);
            puVar1 = puStack_24;
          }
        }
      }
    }
  }
LAB_00567104:
  puStack_24 = puVar1;
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00567121;
  uStack_2c = 0x567119;
  FUN_004052dc(&local_14,uStack_30,puVar1);
  return;
}

