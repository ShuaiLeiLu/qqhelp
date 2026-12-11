// rea decompile_all
// name: FUN_00440dec
// address: 0x440dec
// body: available
// range: 0x440dec-0x440f88 inclusive
// range: 0x440fab-0x440fc8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x440e1a (push 0x440fc9 followed by fs-segment stack chaining); handler 0x440fc9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x440e8e (push 0x440f89 followed by fs-segment stack chaining); handler 0x440f89 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00440dec(undefined4 param_1)

{
  char cVar1;
  BOOL BVar2;
  DWORD DVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar11;
  undefined1 *puVar12;
  CHAR *pCVar13;
  undefined4 uStack_440;
  undefined1 *puStack_43c;
  undefined1 *puStack_438;
  undefined4 local_428;
  undefined4 local_424;
  undefined4 local_420;
  CHAR local_41c [1024];
  LPBYTE local_1c;
  undefined4 local_18;
  CHAR *local_14;
  DWORD local_10;
  DWORD local_c;
  undefined4 local_8;
  
  puStack_438 = local_41c + 0x418;
  pCVar13 = local_41c + 0x418;
  local_428 = 0;
  local_424 = 0;
  local_420 = 0;
  puStack_43c = &LAB_00440fc9;
  uStack_440 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_440;
  local_c = 0;
  local_10 = 0;
  local_8 = param_1;
  BVar2 = EnumPrintersA(1,(LPSTR)0x0,5,(LPBYTE)0x0,0,&local_c,&local_10);
  if (BVar2 == 0) {
    DVar3 = GetLastError();
    if (DVar3 != 0x7a) {
      DVar3 = GetLastError();
      if (DVar3 == 0x7b) {
        FUN_004077e0(PTR_PTR_007868c4,&local_420);
        FUN_004401f0(local_420);
      }
      else {
        FUN_00413be0();
      }
    }
  }
  local_1c = (LPBYTE)FUN_0040c77c(local_c);
  puVar12 = &LAB_00440f89;
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_41c + -0x30;
  EnumPrintersA(1,(LPSTR)0x0,5,local_1c,local_c,&local_c,&local_10);
  if (local_10 == 0) {
    GetProfileStringA(s_windows_00440fe4,s_device_00440fdc,&DAT_00440fd8,local_41c,0x3ff);
    local_14 = local_41c;
    local_18 = FUN_004401a0(&local_14);
  }
  else {
    local_18 = *(undefined4 *)local_1c;
  }
  piVar4 = (int *)FUN_00440b9c(local_8);
  iVar5 = (**(code **)(*piVar4 + 0x14))();
  if (-1 < iVar5 + -1) {
    iVar10 = 0;
    do {
      iVar6 = (**(code **)(*piVar4 + 0x18))(piVar4,iVar10);
      uVar8 = *(undefined4 *)(iVar6 + 8);
      FUN_004054d4(&local_424,local_18);
      cVar1 = FUN_0040ca50(uVar8,local_424);
      if (cVar1 != '\0') {
        iVar5 = (**(code **)(*piVar4 + 0x18))(piVar4,iVar10);
        uVar7 = FUN_0040579c(*(undefined4 *)(iVar5 + 0xc));
        uVar11 = 0;
        uVar8 = FUN_0040579c(*(undefined4 *)(iVar5 + 4));
        uVar9 = FUN_0040579c(*(undefined4 *)(iVar5 + 8));
        FUN_004408c4(local_8,uVar9,uVar8,uVar11,uVar7);
        FUN_00404cfc();
        uVar7 = uStack_440;
        *in_FS_OFFSET = puVar12;
        uStack_440 = &LAB_00440fd0;
        FUN_00405300(&local_428,3,uVar7);
        return;
      }
      iVar10 = iVar10 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = uVar7;
  FUN_00402f10(local_1c,uVar7,pCVar13);
  return;
}

