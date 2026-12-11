// rea decompile_all
// name: FUN_0047d2d0
// address: 0x47d2d0
// body: available
// range: 0x47d2d0-0x47d408 inclusive
// range: 0x47d410-0x47d42a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47d2ef (push 0x47d42b followed by fs-segment stack chaining); handler 0x47d42b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47d341 (push 0x47d409 followed by fs-segment stack chaining); handler 0x47d409 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047d2d0(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  int extraout_EDX;
  int *in_FS_OFFSET;
  int iStack_3c;
  undefined1 *puStack_38;
  int iStack_34;
  int *piStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int iStack_20;
  int *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  iStack_20 = (int)register0x00000010 + -4;
  local_10 = 0;
  puStack_24 = &LAB_0047d42b;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_28;
  uStack_2c = 0;
  piStack_30 = &local_10;
  iStack_34 = 0x47d303;
  local_8 = param_3;
  (**(code **)*param_1)(param_1,param_2,param_3);
  puVar1 = puStack_28;
  if (local_10 == 0) {
    local_c = 0;
    *in_FS_OFFSET = (int)piStack_30;
    puStack_28 = &LAB_0047d432;
    uStack_2c = 0x47d42a;
    FUN_004052dc(&local_10,piStack_30,puVar1);
    return;
  }
  iStack_34 = 0x47d31b;
  cVar2 = FUN_00404544(param_4,PTR_PTR_00426a34);
  if (cVar2 == '\0') {
    iStack_34 = 0x47d333;
    local_14 = (int *)FUN_0040437c(PTR_PTR_00426a34,1);
  }
  else {
    local_14 = param_4;
  }
  puStack_38 = &LAB_0047d409;
  iStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_3c;
  iStack_34 = (int)register0x00000010 + -4;
  iVar3 = FUN_0042bac8(local_14);
  iVar4 = (**(code **)*local_14)();
  uVar5 = FUN_0040559c(local_10);
  iVar6 = (int)uVar5 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
  }
  (**(code **)(*local_14 + 4))(local_14,iVar4 + iVar6);
  uVar5 = FUN_0040559c(local_10);
  iVar4 = (int)uVar5 >> 1;
  if (iVar4 < 0) {
    iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
  }
  uVar7 = FUN_0042bac8(local_14);
  uVar5 = local_14[1];
  uVar8 = FUN_0040579c(local_10,((int)uVar5 >> 0x1f) + extraout_EDX + (uint)CARRY4(uVar5,uVar7));
  FUN_00431abc(uVar8,uVar5 + uVar7,iVar4);
  FUN_0042bae8(local_14);
  if (param_4 != local_14) {
    FUN_0040559c(local_10);
    FUN_0042bd64(param_4,local_14);
  }
  local_c = (**(code **)*local_14)();
  iVar4 = iStack_34;
  local_c = local_c - iVar3;
  *in_FS_OFFSET = iStack_3c;
  iStack_34 = 0x47d415;
  if (param_4 != local_14) {
    puStack_38 = (undefined1 *)0x47d408;
    FUN_004043ac(local_14,iStack_3c,iVar4);
  }
  return;
}

