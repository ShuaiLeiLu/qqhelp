// rea decompile_all
// name: FUN_00566f04
// address: 0x566f04
// body: available
// range: 0x566f04-0x56700e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x566f25 (push 0x56700f followed by fs-segment stack chaining); handler 0x56700f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00566f04(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  puStack_2c = &LAB_0056700f;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_10 = -1;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_3;
  local_8 = param_2;
  if ((-1 < param_2) && (puVar1 = (undefined1 *)((int)register0x00000010 + -4), param_3 != 0)) {
    iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0x788c));
    local_14 = iVar3;
    if (-1 < iVar3 + -1) {
      iVar4 = 0;
      do {
        bVar5 = iVar4 * 7 == 0;
        FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x788c) + 4 + iVar4 * 0x38),local_c);
        if (bVar5) {
          bVar5 = iVar4 * 7 == 0;
          uStack_34 = 0x566f90;
          FUN_004056e8(*(undefined4 *)(*(int *)(param_1 + 0x788c) + 8 + iVar4 * 0x38),param_4);
          if (bVar5) {
            puVar1 = puStack_28;
            local_10 = iVar4;
            goto LAB_00566ff9;
          }
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    uStack_34 = 0x566faa;
    cVar2 = FUN_0055a91c(local_8,0xffffffff,local_14 + -1);
    puVar1 = puStack_28;
    if (cVar2 != '\0') {
      uStack_34 = 0x566fc3;
      FUN_00405374(&local_18,*(undefined4 *)(*(int *)(param_1 + 0x7894) + local_8 * 300));
      bVar5 = local_18 == 0;
      puVar1 = puStack_28;
      if (!bVar5) {
        uStack_34 = 0x566fd4;
        FUN_004056e8(local_c,local_18);
        puVar1 = puStack_28;
        if (!bVar5) {
          uStack_34 = 0x566fe0;
          iVar3 = FUN_00566eac(param_1,local_18);
          puVar1 = puStack_28;
          if (-1 < iVar3) {
            uStack_34 = param_4;
            local_10 = FUN_00566f04(param_1,iVar3,local_18);
            puVar1 = puStack_28;
          }
        }
      }
    }
  }
LAB_00566ff9:
  puStack_28 = puVar1;
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00567016;
  uStack_30 = 0x56700e;
  FUN_004052dc(&local_18,uStack_34,puVar1);
  return;
}

