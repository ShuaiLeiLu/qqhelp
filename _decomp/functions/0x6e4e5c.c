// rea decompile_all
// name: FUN_006e4e5c
// address: 0x6e4e5c
// body: available
// range: 0x6e4e5c-0x6e4f4c inclusive
// range: 0x6e4f57-0x6e4f6c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e4e77 (push 0x6e4f6d followed by fs-segment stack chaining); handler 0x6e4f6d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6e4e85 (push 0x6e4f4d followed by fs-segment stack chaining); handler 0x6e4f4d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006e4e5c(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  undefined1 *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  bool bVar8;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18;
  int local_14;
  int local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  puStack_2c = &LAB_006e4f6d;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  puStack_38 = &LAB_006e4f4d;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  FUN_0061ceac(DAT_0078da7c,s_p_skey_006e4f84,&local_18);
  if (local_18 == 0) {
    FUN_0061ceac(DAT_0078da7c,&DAT_006e4f94,&local_18);
  }
  if (local_18 == 0) {
    FUN_004052dc(param_2);
    *in_FS_OFFSET = uStack_3c;
  }
  else {
    local_c = 0x1505;
    local_8 = 0;
    local_14 = FUN_0040559c(local_18);
    local_10 = local_14 >> 0x1f;
    iVar6 = local_14;
    if (0 < local_14) {
      iVar7 = 1;
      iVar5 = local_14;
      do {
        uVar4 = (uint)*(byte *)(local_18 + -1 + iVar7);
        uVar1 = local_c >> 0x1b;
        bVar8 = CARRY4(local_c * 0x20,local_c);
        uVar2 = local_c * 0x21;
        local_c = uVar2 + uVar4;
        local_8 = (local_8 << 5 | uVar1) + local_8 + (uint)bVar8 + (uint)CARRY4(uVar2,uVar4);
        iVar7 = iVar7 + 1;
        iVar5 = iVar5 + -1;
        iVar6 = 0;
      } while (iVar5 != 0);
    }
    FUN_0040d194(param_2,0,iVar6,local_c & 0x7fffffff,0);
    *in_FS_OFFSET = uStack_3c;
  }
  puVar3 = puStack_28;
  *in_FS_OFFSET = local_30;
  puStack_28 = &LAB_006e4f74;
  puStack_2c = (undefined1 *)0x6e4f6c;
  FUN_004052dc(&local_18,local_30,puVar3);
  return;
}

