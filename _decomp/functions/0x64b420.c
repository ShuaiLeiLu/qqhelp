// rea decompile_all
// name: FUN_0064b420
// address: 0x64b420
// body: available
// range: 0x64b420-0x64b560 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64b440 (push 0x64b561 followed by fs-segment stack chaining); handler 0x64b561 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064b420(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int *piVar2;
  char cVar3;
  byte bVar4;
  undefined2 uVar5;
  short sVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  int *local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  iVar9 = 5;
  do {
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  puStack_1c = &LAB_0064b561;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_24 = 0x64b44a;
  cVar3 = FUN_004219a0(param_2);
  if (cVar3 == '\0') {
    local_24 = 0x64b455;
    cVar3 = FUN_00421a34(param_2);
    if (cVar3 != '\0') goto LAB_0064b459;
    local_24 = 0x64b475;
    cVar3 = FUN_0064ae5c(param_1);
    if (cVar3 == '\0') {
      local_24 = 0x64b480;
      uVar5 = FUN_00421980(param_2);
      local_24 = 0x64b488;
      uVar7 = FUN_006342cc(uVar5);
      local_24 = 0x64b491;
      FUN_0064aec4(param_1,uVar7);
    }
    local_24 = 0x64b498;
    cVar3 = FUN_0064ae5c(param_1);
    if (cVar3 == '\x0f') {
      local_24 = 0x64b4a3;
      sVar6 = FUN_00421980(param_2);
      if (sVar6 != 0x100) goto LAB_0064b4c0;
      local_24 = 0x64b4b3;
      FUN_0041eae4(&local_28,param_2);
      local_24 = 0x64b4be;
      FUN_00647754(local_28,(int)register0x00000010 + -0x14);
    }
    else {
LAB_0064b4c0:
      local_24 = 0x64b4ca;
      FUN_0041fd64((int)register0x00000010 + -0x14,param_2);
    }
  }
  else {
LAB_0064b459:
    local_24 = 0x64b461;
    FUN_00423834(&local_24);
    local_24 = 0x64b46c;
    FUN_0041fd64((int)register0x00000010 + -0x14,&local_24);
  }
  local_24 = 0x64b4d1;
  bVar4 = FUN_0064ae5c(param_1);
  if ((((bVar4 < 2) || ((byte)(bVar4 - 0xc) < 2)) || ((byte)(bVar4 - 0xf) < 2)) ||
     ((byte)(bVar4 - 0x17) < 2)) {
    local_24 = 0x64b4ee;
    iVar9 = FUN_00647818((int)register0x00000010 + -0x14);
    local_24 = 0x64b4f7;
    iVar8 = FUN_0064b304(param_1);
    if (iVar8 != 0) {
      local_24 = 0x64b502;
      iVar8 = FUN_0064b304(param_1);
      if (iVar9 <= iVar8) goto LAB_0064b50f;
    }
    local_24 = 0x64b50f;
    FUN_0064b364(param_1,iVar9);
  }
LAB_0064b50f:
  local_24 = 0;
  local_2c = unaff_EBX;
  FUN_0064b0f8(param_1,&local_2c);
  piVar1 = local_2c;
  (**(code **)(*local_2c + 0x2c))();
  FUN_00407410();
  piVar2 = local_2c;
  *in_FS_OFFSET = piVar1;
  local_2c = (int *)&LAB_0064b568;
  FUN_00407300(&local_2c,piVar1,piVar2);
  FUN_004052dc(&local_28);
  FUN_0041b448(&local_24);
  FUN_0041b448((int)register0x00000010 + -0x14);
  return;
}

