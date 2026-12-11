// rea decompile_all
// name: FUN_004f7a3c
// address: 0x4f7a3c
// body: available
// range: 0x4f7a3c-0x4f7d85 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4f7a62 (push 0x4f7d86 followed by fs-segment stack chaining); handler 0x4f7d86 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f7a3c(HWND param_1,int param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  LPCSTR lpString2;
  int iVar7;
  undefined4 uVar8;
  HWND pHVar9;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar10;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  HWND local_18;
  int local_14;
  LPCSTR local_10;
  int local_c;
  char local_5;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  puStack_3c = &LAB_004f7d86;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_5 = '\0';
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (((*(int *)PTR_DAT_00786e3c == 0) ||
      (puVar2 = (undefined1 *)((int)register0x00000010 + -4),
      (*(byte *)(*(int *)PTR_DAT_007870d0 + 0x1c) & 8) != 0)) ||
     (cVar3 = FUN_0051ca84(param_1,7), puVar2 = puStack_38, cVar3 != '\0')) goto LAB_004f7d6b;
  if (param_2 == 0) {
LAB_004f7abf:
    FUN_0051cd54(param_1,&local_20);
    local_10 = (LPCSTR)FUN_0040579c(local_20);
  }
  else {
    FUN_004054d4(&local_1c,*(undefined4 *)(param_2 + 0x28));
    iVar4 = FUN_0040559c(local_1c);
    if (iVar4 < 1) goto LAB_004f7abf;
    local_10 = *(LPCSTR *)(param_2 + 0x28);
  }
  uVar5 = GetWindowLongA(param_1,-0x10);
  if ((((uVar5 & 0x80000000) == 0x80000000) &&
      (uVar5 = GetWindowLongA(param_1,-0x10), puVar2 = puStack_38, (uVar5 & 0x800000) != 0x800000))
     || (iVar4 = FUN_004f7934(param_1), puVar2 = puStack_38, iVar4 != 0)) goto LAB_004f7d6b;
  iVar4 = FUN_004f798c(param_1);
  uVar10 = iVar4 == 0;
  if ((bool)uVar10) {
    FUN_004054d4(&local_28,local_10);
    FUN_004056e8(local_28,s__32770_004f7db0);
    puVar2 = puStack_38;
    if (((!(bool)uVar10) || (pHVar9 = GetParent(param_1), puVar2 = puStack_38, pHVar9 != (HWND)0x0))
       || ((*(byte *)(*(int *)PTR_DAT_00786e3c + 0x75) & 2) == 0)) goto LAB_004f7d6b;
    iVar4 = FUN_004f7594();
    if ((*(int *)PTR_DAT_00786df0 + -1 < iVar4) &&
       (cVar3 = FUN_004f75e0(param_1,s_toolbarwindow32_004f7dc0), cVar3 == '\0')) {
      local_5 = '\0';
      puVar2 = puStack_38;
      goto LAB_004f7d6b;
    }
    if (*(short *)(*(int *)PTR_DAT_00786e3c + 0xaa) == 0) {
      local_5 = '\x01';
    }
    else {
      local_5 = '\x01';
      local_18 = param_1;
      (**(code **)(*(int *)PTR_DAT_00786e3c + 0xa8))
                (*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0xac),param_1,&local_5);
    }
    if (local_5 != '\0') {
      local_c = FUN_004322c8(PTR_PTR_004f7094,1,0);
      cVar3 = FUN_004f8f00(local_c,param_1);
      if (cVar3 == '\0') {
        FUN_00414340(&local_c);
      }
      else {
        FUN_00428b94(DAT_0078cbbc,local_c);
      }
    }
  }
  else {
    puVar2 = puStack_38;
    if ((*(uint *)(iVar4 + 0xc) & 0x100) == 0x100) goto LAB_004f7d6b;
    if (((*(byte *)(iVar4 + 0x1c) & 1) == 0) || (*(char *)(iVar4 + 0x22f) == '\x01')) {
      iVar6 = (**(code **)(**(int **)PTR_DAT_007873d0 + 0x14))();
      if (-1 < iVar6 + -1) {
        local_14 = 0;
        do {
          (**(code **)(**(int **)PTR_DAT_007873d0 + 0xc))
                    (*(int **)PTR_DAT_007873d0,local_14,&local_24);
          lpString2 = (LPCSTR)FUN_0040579c(local_24);
          iVar7 = lstrcmpA(local_10,lpString2);
          puVar2 = puStack_38;
          if (iVar7 == 0) goto LAB_004f7d6b;
          local_14 = local_14 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
      iVar6 = lstrcmpA(local_10,s_TMessageForm_004f7d98);
      if (iVar6 == 0) {
        bVar1 = *(byte *)(*(int *)PTR_DAT_00786e3c + 0x75) & 2;
      }
      else {
        bVar1 = *(byte *)(*(int *)PTR_DAT_00786e3c + 0x75) & 1;
      }
      puVar2 = puStack_38;
      if (bVar1 == 0) goto LAB_004f7d6b;
      local_c = FUN_004322c8(PTR_PTR_004f7094,1,iVar4);
      FUN_00428b94(DAT_0078cbbc,local_c);
      FUN_004f8c9c(local_c,iVar4);
      if (*(int *)(local_c + 0x34) != 0) {
        *(undefined1 *)(*(int *)(local_c + 0x34) + 0x3c) = 0;
      }
      if ((*(char *)(iVar4 + 0x22f) == '\x02') && (iVar6 = FUN_0047474c(iVar4), -1 < iVar6 + -1)) {
        local_14 = 0;
        do {
          FUN_00474798(iVar4,local_14);
          uVar8 = FUN_00460b1c();
          cVar3 = FUN_0051ca84(uVar8,7);
          if (cVar3 == '\0') {
            uVar8 = FUN_00474798(iVar4,local_14);
            local_c = FUN_004322c8(PTR_PTR_004f7094,1,uVar8);
            FUN_00428b94(DAT_0078cbbc,local_c);
            uVar8 = FUN_00474798(iVar4,local_14);
            FUN_004f8c9c(local_c,uVar8);
          }
          local_14 = local_14 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
    }
  }
  local_5 = '\x01';
  puVar2 = puStack_38;
LAB_004f7d6b:
  puStack_38 = puVar2;
  puVar2 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_004f7d8d;
  puStack_3c = (undefined1 *)0x4f7d85;
  FUN_00405300(&local_28,4,puVar2);
  return;
}

