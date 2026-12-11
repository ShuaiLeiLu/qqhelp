// rea decompile_all
// name: FUN_0045da9c
// address: 0x45da9c
// body: available
// range: 0x45da9c-0x45dc5c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45dabc (push 0x45dc5d followed by fs-segment stack chaining); handler 0x45dc5d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045da9c(int *param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char cVar3;
  ATOM AVar4;
  BOOL BVar5;
  uint uVar6;
  LONG LVar7;
  undefined4 uVar8;
  undefined4 *in_FS_OFFSET;
  int *piVar9;
  undefined4 uVar10;
  undefined4 uStack_d8;
  undefined1 *puStack_d4;
  undefined1 *puStack_d0;
  undefined4 local_c4;
  int local_c0;
  undefined1 local_bc;
  tagWNDCLASSA local_b8;
  undefined1 local_90 [7];
  byte local_89;
  int local_74;
  WNDCLASSA local_6c;
  CHAR local_44 [64];
  
  puStack_d0 = local_44 + 0x40;
  local_c4 = 0;
  puStack_d4 = &LAB_0045dc5d;
  uStack_d8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d8;
  (**(code **)(*param_1 + 0x98))(param_1,local_90);
  if ((local_74 == 0) && ((local_89 & 0x40) != 0)) {
    iVar1 = param_1[1];
    if ((iVar1 != 0) && ((*(byte *)(iVar1 + 0x1c) & 2) != 0)) {
      cVar3 = FUN_00404544(iVar1,PTR_LAB_00455f20);
      if (cVar3 != '\0') {
        local_74 = FUN_00460b1c(iVar1);
        goto LAB_0045db48;
      }
    }
    local_c0 = param_1[2];
    local_bc = 0xb;
    piVar9 = &local_c0;
    uVar8 = 0;
    FUN_004077e0(PTR_PTR_00787218,&local_c4);
    FUN_0041251c(PTR_DAT_00426080,1,local_c4,uVar8,piVar9);
    FUN_00404c50();
  }
LAB_0045db48:
  param_1[0x5d] = (int)local_6c.lpfnWndProc;
  BVar5 = GetClassInfoA(local_6c.hInstance,local_44,&local_b8);
  if ((BVar5 == 0) || (local_b8.lpfnWndProc != FUN_00456f34)) {
    if (BVar5 != 0) {
      UnregisterClassA(local_44,local_6c.hInstance);
    }
    local_6c.lpfnWndProc = FUN_00456f34;
    local_6c.lpszClassName = local_44;
    AVar4 = RegisterClassA(&local_6c);
    if (AVar4 == 0) {
      FUN_00413be0();
    }
  }
  DAT_00776d40 = param_1;
  (**(code **)(*param_1 + 0x9c))(param_1,local_90);
  if (param_1[0x60] == 0) {
    FUN_00413be0();
  }
  uVar6 = GetWindowLongA((HWND)param_1[0x60],-0x10);
  if ((uVar6 & 0x40000000) != 0) {
    LVar7 = GetWindowLongA((HWND)param_1[0x60],-0xc);
    if (LVar7 == 0) {
      SetWindowLongA((HWND)param_1[0x60],-0xc,(LONG)param_1[0x60]);
    }
  }
  FUN_0040e034(param_1[0x19]);
  param_1[0x19] = 0;
  FUN_00460e2c(param_1);
  uVar10 = 1;
  uVar8 = FUN_00435d74(param_1[0x1a]);
  FUN_0045b388(param_1,0x30,uVar8,uVar10);
  if ((char)param_1[0x17] != '\0') {
    FUN_004045b4(param_1);
  }
  puVar2 = puStack_d0;
  *in_FS_OFFSET = uStack_d8;
  puStack_d0 = &LAB_0045dc64;
  puStack_d4 = (undefined1 *)0x45dc5c;
  FUN_004052dc(&local_c4,uStack_d8,puVar2);
  return;
}

