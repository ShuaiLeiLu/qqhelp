// rea decompile_all
// name: FUN_006084c0
// address: 0x6084c0
// body: available
// range: 0x6084c0-0x608576 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6084e2 (push 0x608577 followed by fs-segment stack chaining); handler 0x608577 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006084c0(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_14 = 0;
  puStack_28 = &LAB_00608577;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar6 = PTR_PTR_00607bc0;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_2;
  local_8 = param_1;
  if ((DAT_0078d2d8 != 0) &&
     (iVar4 = *(int *)(DAT_0078d2d8 + 8), puStack_24 = (undefined1 *)((int)register0x00000010 + -4),
     -1 < iVar4 + -1)) {
    iVar5 = 0;
    uVar7 = true;
    puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      puVar3 = (undefined4 *)FUN_00608944(DAT_0078d2d8,iVar5);
      (**(code **)*puVar3)((undefined4 *)*puVar3,&local_10);
      uVar2 = local_10;
      FUN_0040554c(&local_14,&local_c,4);
      FUN_004056e8(uVar2,local_14);
      if ((bool)uVar7) {
        puVar3 = (undefined4 *)FUN_00608944(DAT_0078d2d8,iVar5);
        puVar6 = (undefined *)*puVar3;
        break;
      }
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
      uVar7 = iVar4 == 0;
    } while (!(bool)uVar7);
  }
  iVar4 = (**(code **)(puVar6 + 8))(puVar6,1,local_8);
  puVar1 = puStack_24;
  *(undefined4 *)(iVar4 + 0x10) = local_c;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0060857e;
  puStack_28 = (undefined1 *)0x608576;
  FUN_00405300(&local_14,2,puVar1);
  return;
}

