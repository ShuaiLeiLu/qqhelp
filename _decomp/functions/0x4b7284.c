// rea decompile_all
// name: FUN_004b7284
// address: 0x4b7284
// body: available
// range: 0x4b7284-0x4b73e9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b72a0 (push 0x4b73ea followed by fs-segment stack chaining); handler 0x4b73ea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b7284(int param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_004b73ea;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  FUN_00406a34(param_2,PTR_DAT_004ae694,1,0);
  if (param_1 != 0) {
    iVar3 = FUN_0055ad5c(param_1,&DAT_004b73f8);
    iVar3 = iVar3 / 5;
    FUN_00406a34(param_2,PTR_DAT_004ae694,1,iVar3);
    if (-1 < iVar3 + -1) {
      iVar5 = 0;
      local_8 = iVar3;
      do {
        FUN_0055abd8(iVar5 * 5 + 1,param_1,&DAT_004b73f8,&local_c);
        FUN_0040d214(local_c);
        uVar4 = FUN_004358a0();
        *(undefined4 *)(*param_2 + iVar5 * 0x11) = uVar4;
        FUN_0055abd8(iVar5 * 5 + 2,param_1,&DAT_004b73f8,&local_10);
        FUN_0040d214(local_10);
        uVar4 = FUN_004358a0();
        *(undefined4 *)(*param_2 + 4 + iVar5 * 0x11) = uVar4;
        FUN_0055abd8(iVar5 * 5 + 3,param_1,&DAT_004b73f8,&local_14);
        uVar4 = FUN_0040d214(local_14);
        uVar4 = FUN_0043da8c(100,uVar4);
        uVar2 = FUN_0043db50(0,uVar4);
        *(undefined1 *)(*param_2 + 8 + iVar5 * 0x11) = uVar2;
        FUN_0055abd8(iVar5 * 5 + 4,param_1,&DAT_004b73f8,&local_18);
        uVar4 = FUN_0040d214(local_18);
        *(undefined4 *)(*param_2 + 9 + iVar5 * 0x11) = uVar4;
        iVar5 = iVar5 + 1;
        local_8 = local_8 + -1;
      } while (local_8 != 0);
    }
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004b73f1;
  puStack_2c = (undefined1 *)0x4b73e9;
  FUN_00405300(&local_18,4,puVar1);
  return;
}

