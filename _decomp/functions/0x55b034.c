// rea decompile_all
// name: FUN_0055b034
// address: 0x55b034
// body: available
// range: 0x55b034-0x55b0df inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55b055 (push 0x55b0e0 followed by fs-segment stack chaining); handler 0x55b0e0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055b034(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined1 uVar7;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = 0;
  puStack_2c = &LAB_0055b0e0;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_c = param_3;
  local_8 = param_2;
  uVar2 = FUN_004045f8(*param_1);
  local_10 = (undefined4 *)FUN_004246a4(uVar2,local_8);
  if (local_10 != (undefined4 *)0x0) {
    uVar3 = FUN_004247ec(param_1,local_10);
    iVar4 = FUN_004244f4(*(undefined4 *)*local_10);
    local_14 = **(undefined4 **)(iVar4 + 1);
    uVar5 = 0;
    do {
      bVar6 = uVar5 < 0x1f;
      uVar7 = uVar5 == 0x1f;
      if (uVar5 < 0x20) {
        bVar6 = (uVar3 >> (uVar5 & 0x1f) & 1) != 0;
      }
      if (bVar6) {
        FUN_00424500(local_14,uVar5,&local_18);
        FUN_004056e8(local_18,local_c);
        if ((bool)uVar7) break;
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 != 0x20);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0055b0e7;
  puStack_2c = (undefined1 *)0x55b0df;
  FUN_004052dc(&local_18,uStack_30,puVar1);
  return;
}

