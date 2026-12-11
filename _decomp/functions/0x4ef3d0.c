// rea decompile_all
// name: FUN_004ef3d0
// address: 0x4ef3d0
// body: available
// range: 0x4ef3d0-0x4ef5bf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4ef43b (push 0x4ef5c0 followed by fs-segment stack chaining); handler 0x4ef5c0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004ef3d0(int param_1,int param_2,int *param_3,HDC param_4,int *param_5)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  HDC hdcSrc;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  DWORD rop;
  undefined4 uVar9;
  undefined1 local_40 [2];
  undefined1 auStack_3e [17];
  int local_2d;
  int local_29;
  int local_25;
  int local_21;
  int local_1d;
  int local_19;
  int iStack_15;
  int iStack_11;
  char local_d;
  int local_c;
  int local_8;
  
  local_2d = *param_5;
  local_29 = param_5[1];
  local_25 = param_5[2];
  local_21 = param_5[3];
  local_1d = *param_3;
  local_19 = param_3[1];
  iStack_15 = param_3[2];
  iStack_11 = param_3[3];
  local_8 = param_2;
  FUN_00527f4c(param_2,0,DAT_004ef5d0);
  local_c = SaveDC(param_4);
  IntersectClipRect(param_4,local_2d,local_29,local_25,local_21);
  local_d = (*(byte *)(param_1 + 0x1c) & 0x10) != 0;
  uVar9 = *in_FS_OFFSET;
  *in_FS_OFFSET = local_40 + -0x18;
  iVar2 = FUN_0045d814(param_1);
  if (-1 < iVar2 + -1) {
    iVar8 = 0;
    do {
      uVar3 = FUN_0045d7d8(param_1,iVar8);
      cVar1 = FUN_00404544(uVar3,DAT_007750d8);
      if ((cVar1 == '\0') || ((*(byte *)(param_1 + 0x1c) & 0x10) == 0)) {
        uVar3 = FUN_0045d7d8(param_1,iVar8);
        cVar1 = FUN_00404544(uVar3,PTR_PTR_004562fc);
        if ((cVar1 == '\0') || (*PTR_PTR_00786490 == '\0')) {
          iVar4 = FUN_0045d7d8(param_1,iVar8);
          if (*(char *)(iVar4 + 0x57) != '\0') {
            uVar3 = FUN_0045d7d8(param_1,iVar8);
            FUN_00459b50(uVar3,local_40);
            cVar1 = FUN_0055a9c4(&local_2d,local_40);
            if (cVar1 != '\0') {
              iVar4 = FUN_0045d7d8(param_1,iVar8);
              if ((*(byte *)(iVar4 + 0x50) & 0x40) == 0) {
                uVar3 = FUN_0045d7d8(param_1,iVar8);
                cVar1 = FUN_00404544(uVar3,PTR_PTR_004562fc);
                if ((cVar1 == '\0') && (local_d == '\0')) goto LAB_004ef558;
              }
              iVar4 = FUN_0045d7d8(param_1,iVar8);
              iVar4 = *(int *)(iVar4 + 0x44);
              iVar5 = FUN_0045d7d8(param_1,iVar8);
              iVar4 = iVar4 + *(int *)(iVar5 + 0x4c);
              iVar5 = FUN_0045d7d8(param_1,iVar8);
              iVar5 = *(int *)(iVar5 + 0x40);
              iVar6 = FUN_0045d7d8(param_1,iVar8);
              iVar5 = iVar5 + *(int *)(iVar6 + 0x48);
              iVar6 = FUN_0045d7d8(param_1,iVar8);
              iVar6 = *(int *)(iVar6 + 0x44);
              iVar7 = FUN_0045d7d8(param_1,iVar8);
              ExcludeClipRect(param_4,*(int *)(iVar7 + 0x40),iVar6,iVar5,iVar4);
            }
          }
        }
      }
LAB_004ef558:
      iVar8 = iVar8 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  rop = 0xcc0020;
  iVar2 = local_1d;
  iVar8 = local_19;
  FUN_0043b8dc(*(undefined4 *)(local_8 + 0x4c));
  hdcSrc = (HDC)FUN_00436ed0();
  iVar4 = FUN_0055aa68(&local_2d,0);
  iVar5 = FUN_0055aa54(&local_2d,0);
  BitBlt(param_4,local_2d,local_29,iVar5,iVar4,hdcSrc,iVar2,iVar8,rop);
  *in_FS_OFFSET = uVar9;
  RestoreDC(param_4,local_c);
  return;
}

