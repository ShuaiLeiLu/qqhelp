// rea decompile_all
// name: FUN_0046abec
// address: 0x46abec
// body: available
// range: 0x46abec-0x46adcf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x46ac10 (push 0x46add0 followed by fs-segment stack chaining); handler 0x46add0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0046ac38) */
/* WARNING: Removing unreachable block (ram,0x0046ac42) */

void FUN_0046abec(int param_1,int param_2,undefined4 param_3,uint param_4,char param_5,
                 LPRECT param_6)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  char cVar3;
  byte bVar4;
  int iVar5;
  HDC pHVar6;
  LPCSTR pCVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar12;
  undefined4 auStackY_17fc [1516];
  tagRECT *qrc;
  UINT edge;
  LPRECT lprc;
  UINT grfFlags;
  uint format;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  tagRECT local_20;
  char *local_10;
  undefined4 local_c;
  undefined1 *local_8;
  
  bVar4 = 0;
  puStack_30 = (undefined1 *)(auStackY_17fc + 0x5fe);
  local_10 = (char *)0x0;
  puStack_34 = &LAB_0046add0;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_c = param_3;
  local_8 = (undefined1 *)param_2;
  iVar5 = thunk_FUN_0046cbc8(param_1);
  if ((iVar5 != 0) && (cVar3 = FUN_0046e374(iVar5), cVar3 != '\0')) {
    param_4 = param_4 | 0x20002;
  }
  FUN_00405374(&local_10,local_c);
  uVar12 = (param_4 & 0x400) == 0;
  if ((!(bool)uVar12) &&
     ((uVar12 = true, local_10 == (char *)0x0 ||
      ((uVar12 = 0, *local_10 == '&' && (uVar12 = local_10[1] == '\0', (bool)uVar12)))))) {
    FUN_004055a4(&local_10,&DAT_0046ade8);
  }
  FUN_004056e8(local_10,&DAT_0046adf4);
  if ((bool)uVar12) {
    if ((param_4 & 0x400) == 0) {
      puVar9 = (undefined4 *)((int)param_6 + (uint)bVar4 * -8 + 4);
      local_20.left = param_6->left;
      puVar11 = (undefined4 *)((int)&local_20 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
      puVar10 = puVar9 + (uint)bVar4 * -2 + 1;
      *(undefined4 *)((int)&local_20 + (uint)bVar4 * -8 + 4) = *puVar9;
      *puVar11 = *puVar10;
      puVar11[(uint)bVar4 * -2 + 1] = puVar10[(uint)bVar4 * -2 + 1];
      local_20.top = local_20.top + 4;
      grfFlags = 2;
      edge = 6;
      qrc = &local_20;
      pHVar6 = (HDC)FUN_00436ed0(local_8);
      DrawEdge(pHVar6,qrc,edge,grfFlags);
    }
    goto LAB_0046adba;
  }
  FUN_00436648(*(undefined4 *)((int)local_8 + 0x14),1);
  if (*(char *)(param_1 + 0x3a) != '\0') {
    uVar1 = *(undefined4 *)((int)local_8 + 0xc);
    bVar4 = FUN_00436020(uVar1);
    FUN_0043602c(uVar1,bVar4 | DAT_0046adf8);
  }
  if (*(char *)(param_1 + 0x39) == '\0') {
    if (param_5 == '\0') {
      OffsetRect(param_6,1,1);
      FUN_00435d60(*(undefined4 *)((int)local_8 + 0xc),0xff000014);
      lprc = param_6;
      format = param_4;
      iVar5 = FUN_0040559c(local_10);
      pCVar7 = (LPCSTR)FUN_0040579c(local_10);
      pHVar6 = (HDC)FUN_00436ed0(local_8);
      DrawTextA(pHVar6,pCVar7,iVar5,lprc,format);
      OffsetRect(param_6,-1,-1);
    }
    else {
      iVar5 = FUN_004358a0(0xff00000d);
      iVar8 = FUN_004358a0(0xff000010);
      if (iVar5 == iVar8) {
        FUN_00435d60(*(undefined4 *)((int)local_8 + 0xc),0xff000014);
        goto LAB_0046ad95;
      }
    }
    FUN_00435d60(*(undefined4 *)((int)local_8 + 0xc),0xff000010);
  }
LAB_0046ad95:
  iVar5 = FUN_0040559c(local_10);
  pCVar7 = (LPCSTR)FUN_0040579c(local_10);
  pHVar6 = (HDC)FUN_00436ed0(local_8);
  DrawTextA(pHVar6,pCVar7,iVar5,param_6,param_4);
LAB_0046adba:
  puVar2 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0046add7;
  puStack_34 = (undefined1 *)0x46adcf;
  FUN_004052dc(&local_10,uStack_38,puVar2);
  return;
}

