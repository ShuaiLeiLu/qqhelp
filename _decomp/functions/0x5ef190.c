// rea decompile_all
// name: FUN_005ef190
// address: 0x5ef190
// body: available
// range: 0x5ef190-0x5ef2b1 inclusive
// range: 0x5ef2b9-0x5ef2d1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ef238 (push 0x5ef2b2 followed by fs-segment stack chaining); handler 0x5ef2b2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ef190(int *param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined **ppuVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 uStack_278;
  undefined1 *puStack_274;
  undefined1 *puStack_270;
  undefined4 *local_260 [7];
  undefined4 local_244;
  undefined4 local_240;
  int local_238;
  undefined4 local_90 [33];
  undefined4 local_c;
  int *local_8;
  
  bVar7 = 0;
  puStack_270 = (undefined1 *)0x5ef1ac;
  local_c = param_3;
  local_8 = param_1;
  FUN_005ef13c(param_1);
  puStack_270 = (undefined1 *)0x5ef1b7;
  FUN_004043ac(local_8[0xb]);
  local_8[0xb] = 0;
  iVar3 = local_8[10];
  puStack_270 = (undefined1 *)0x5ef1d1;
  uVar2 = FUN_0040437c(PTR_PTR_00426a34,1);
  *(undefined4 *)(iVar3 + 8) = uVar2;
  puStack_270 = (undefined1 *)(param_2 >> 0x1f);
  uStack_278 = 0x5ef1e2;
  puStack_274 = (undefined1 *)param_2;
  FUN_0042bb4c(uVar2);
  puStack_270 = (undefined1 *)0x5ef1f2;
  FUN_0042bcf4(local_c,*(undefined4 *)(*(int *)(iVar3 + 8) + 4),param_2);
  if (param_2 < 1) {
    *(undefined1 *)((int)local_8 + 0x22) = 1;
    puStack_270 = (undefined1 *)0x5ef2cb;
    (**(code **)(*local_8 + 0x10))(local_8,local_8);
    return;
  }
  ppuVar5 = &PTR_FUN_00782998;
  puVar6 = local_90;
  for (iVar4 = 0x21; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *ppuVar5;
    ppuVar5 = ppuVar5 + (uint)bVar7 * -2 + 1;
    puVar6 = puVar6 + (uint)bVar7 * -2 + 1;
  }
  local_260[0] = local_90;
  puStack_270 = (undefined1 *)0x5ef22d;
  FUN_005ef49c(local_260,0x3e,0x1d0);
  puStack_274 = &LAB_005ef2b2;
  uStack_278 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_278;
  puStack_270 = (undefined1 *)(local_90 + 0x23);
  FUN_0042bae8(*(undefined4 *)(iVar3 + 8));
  FUN_005f0c08(local_260,*(undefined4 *)(iVar3 + 8));
  FUN_005ef764(local_260,0xffffffff);
  *(undefined4 *)(iVar3 + 0x10) = local_244;
  *(undefined4 *)(iVar3 + 0xc) = local_240;
  *(bool *)(iVar3 + 0x14) = local_238 == 1;
  iVar3 = FUN_005ef8b0(local_260);
  puVar1 = puStack_270;
  *(char *)((int)local_8 + 0x41) = '\x01' - (iVar3 == 0);
  *in_FS_OFFSET = uStack_278;
  puStack_270 = (undefined1 *)0x5ef2b9;
  puStack_274 = (undefined1 *)0x5ef2b1;
  FUN_005ef56c(local_260,uStack_278,puVar1);
  return;
}

