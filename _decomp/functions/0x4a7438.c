// rea decompile_all
// name: FUN_004a7438
// address: 0x4a7438
// body: available
// range: 0x4a7438-0x4a7587 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a7459 (push 0x4a7588 followed by fs-segment stack chaining); handler 0x4a7588 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a7438(char *param_1,undefined1 *param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x4a744e;
  local_8 = param_1;
  FUN_0040578c(param_1);
  puStack_20 = &LAB_004a7588;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  while (*local_8 == '0') {
    iVar3 = FUN_0040559c(local_8);
    if (iVar3 < 2) break;
    FUN_0040583c(&local_8,1,1);
  }
  iVar3 = FUN_0040559c(local_8);
  local_c = iVar3 / 0x1f;
  iVar3 = FUN_0040559c(local_8,iVar3 % 0x1f);
  if (iVar3 % 0x1f != 0) {
    local_c = local_c + 1;
  }
  FUN_00406a34(param_2 + 4,PTR_DAT_004a5cf0,1,local_c + 1);
  piVar1 = *(int **)(param_2 + 4);
  *piVar1 = local_c;
  piVar1[1] = local_c >> 0x1f;
  iVar6 = 1;
  iVar3 = *(int *)(param_2 + 4);
  *(undefined4 *)(iVar3 + 8) = 0;
  *(undefined4 *)(iVar3 + 0xc) = 0;
  iVar3 = 0;
  while( true ) {
    iVar5 = FUN_0040559c(local_8);
    puVar2 = puStack_1c;
    if (iVar5 < 1) break;
    iVar5 = FUN_0040559c(local_8);
    if (local_8[iVar5 + -1] == '1') {
      uVar4 = *(undefined4 *)(*(int *)(param_2 + 4) + 4 + iVar6 * 8);
      iVar5 = *(int *)(param_2 + 4);
      *(uint *)(iVar5 + iVar6 * 8) =
           *(uint *)(*(int *)(param_2 + 4) + iVar6 * 8) | 1 << ((byte)iVar3 & 0x1f);
      *(undefined4 *)(iVar5 + 4 + iVar6 * 8) = uVar4;
    }
    iVar3 = iVar3 + 1;
    if (iVar3 == 0x1f) {
      iVar3 = 0;
      iVar6 = iVar6 + 1;
      if (iVar6 <= local_c) {
        iVar5 = *(int *)(param_2 + 4);
        *(undefined4 *)(iVar5 + iVar6 * 8) = 0;
        *(undefined4 *)(iVar5 + 4 + iVar6 * 8) = 0;
      }
    }
    uVar4 = FUN_0040559c(local_8);
    FUN_0040583c(&local_8,uVar4,1);
  }
  *param_2 = 1;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004a758f;
  puStack_20 = (undefined1 *)0x4a7587;
  FUN_004052dc(&local_8,uStack_24,puVar2);
  return;
}

