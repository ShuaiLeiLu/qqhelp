// rea decompile_all
// name: FUN_00511cb0
// address: 0x511cb0
// body: available
// range: 0x511cb0-0x511fce inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x511cce (push 0x511fcf followed by fs-segment stack chaining); handler 0x511fcf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00511cb0(int param_1,LPCSTR param_2,char param_3,int param_4,byte param_5,int param_6,
                 UINT param_7,LPRECT param_8)

{
  char cVar1;
  HDC pHVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 auStackY_1810 [1516];
  LPCSTR pCVar8;
  tagRECT *ptVar9;
  int iVar10;
  COLORREF CVar11;
  UINT UVar12;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  tagRECT local_34;
  tagRECT local_24;
  uint local_14;
  COLORREF local_10;
  int local_c;
  undefined4 uStack_8;
  
  bVar7 = 0;
  puStack_44 = (undefined1 *)(auStackY_1810 + 0x603);
  puStack_48 = &LAB_00511fcf;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  if (param_2 != (LPCSTR)0x0) {
    uStack_8._3_1_ = param_3;
    local_c = FUN_0040ddbc(param_2);
    if (param_4 == 0) {
      param_4 = *(int *)PTR_DAT_00786e3c;
    }
    iVar10 = 1;
    pHVar2 = (HDC)FUN_00436ed0(param_1);
    SetBkMode(pHVar2,iVar10);
    if (param_4 != 0) {
      cVar1 = FUN_005606e4(param_4,param_6);
      if (cVar1 != '\0') {
        puVar4 = (undefined4 *)((int)param_8 + (uint)bVar7 * -8 + 4);
        local_24.left = param_8->left;
        puVar6 = (undefined4 *)((int)&local_24 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        puVar5 = puVar4 + (uint)bVar7 * -2 + 1;
        *(undefined4 *)((int)&local_24 + (uint)bVar7 * -8 + 4) = *puVar4;
        *puVar6 = *puVar5;
        puVar6[(uint)bVar7 * -2 + 1] = puVar5[(uint)bVar7 * -2 + 1];
        if (uStack_8._3_1_ == '\0') {
          local_34.left = local_24.left;
          puVar5 = (undefined4 *)((int)&local_34 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
          puVar4 = (undefined4 *)((int)&local_24 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
          *(undefined4 *)((int)&local_34 + (uint)bVar7 * -8 + 4) =
               *(undefined4 *)((int)&local_24 + (uint)bVar7 * -8 + 4);
          *puVar5 = *puVar4;
          puVar5[(uint)bVar7 * -2 + 1] = puVar4[(uint)bVar7 * -2 + 1];
          uVar3 = FUN_00515eb8(*(undefined4 *)(*(int *)(param_4 + 0x7894) + 0x10 + param_6 * 300),
                               *(undefined4 *)(*(int *)(param_4 + 0x7894) + 0xc + param_6 * 300),
                               *(int *)(param_4 + 0x7894),*(undefined4 *)PTR_DAT_007874e8,
                               *(undefined4 *)(PTR_DAT_007874e8 + 4));
          FUN_00435d60(*(undefined4 *)(param_1 + 0xc),uVar3);
          ptVar9 = &local_34;
          iVar10 = local_c;
          pHVar2 = (HDC)FUN_00436ed0(param_1);
          DrawTextA(pHVar2,param_2,iVar10,ptVar9,param_7);
        }
        else {
          local_14 = (uint)param_5;
          cVar1 = FUN_005606e4(param_4,param_6);
          if (cVar1 == '\0') {
            ptVar9 = &local_24;
            iVar10 = -1;
            pHVar2 = (HDC)FUN_00436ed0(param_1);
            DrawTextA(pHVar2,param_2,iVar10,ptVar9,param_7);
          }
          else {
            local_10 = *(COLORREF *)
                        (*(int *)(param_4 + 0x7894) + param_6 * 300 + 0x14 + local_14 * 0x38);
            if (local_10 != 0xffffffff) {
              FUN_00407b64(local_24.left + -1,local_24.top,local_24.right + -1,&local_34,
                           local_24.bottom);
              CVar11 = local_10;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              SetTextColor(pHVar2,CVar11);
              ptVar9 = &local_34;
              pCVar8 = param_2;
              iVar10 = local_c;
              UVar12 = param_7;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              DrawTextA(pHVar2,pCVar8,iVar10,ptVar9,UVar12);
            }
            local_10 = *(COLORREF *)
                        (*(int *)(param_4 + 0x7894) + param_6 * 300 + 0x18 + local_14 * 0x38);
            if (local_10 != 0xffffffff) {
              FUN_00407b64(local_24.left,local_24.top + -1,local_24.right,&local_34,
                           local_24.bottom + -1);
              CVar11 = local_10;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              SetTextColor(pHVar2,CVar11);
              ptVar9 = &local_34;
              pCVar8 = param_2;
              iVar10 = local_c;
              UVar12 = param_7;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              DrawTextA(pHVar2,pCVar8,iVar10,ptVar9,UVar12);
            }
            local_10 = *(COLORREF *)
                        (*(int *)(param_4 + 0x7894) + param_6 * 300 + 0x1c + local_14 * 0x38);
            if (local_10 != 0xffffffff) {
              FUN_00407b64(local_24.left + 1,local_24.top,local_24.right + 1,&local_34,
                           local_24.bottom);
              CVar11 = local_10;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              SetTextColor(pHVar2,CVar11);
              ptVar9 = &local_34;
              pCVar8 = param_2;
              iVar10 = local_c;
              UVar12 = param_7;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              DrawTextA(pHVar2,pCVar8,iVar10,ptVar9,UVar12);
            }
            local_10 = *(COLORREF *)
                        (*(int *)(param_4 + 0x7894) + param_6 * 300 + 0x20 + local_14 * 0x38);
            if (local_10 != 0xffffffff) {
              FUN_00407b64(local_24.left,local_24.top + 1,local_24.right,&local_34,
                           local_24.bottom + 1);
              CVar11 = local_10;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              SetTextColor(pHVar2,CVar11);
              ptVar9 = &local_34;
              pCVar8 = param_2;
              iVar10 = local_c;
              UVar12 = param_7;
              pHVar2 = (HDC)FUN_00436ed0(param_1);
              DrawTextA(pHVar2,pCVar8,iVar10,ptVar9,UVar12);
            }
            CVar11 = *(COLORREF *)
                      (*(int *)(param_4 + 0x7894) + param_6 * 300 + 0x10 + local_14 * 0x38);
            local_10 = CVar11;
            pHVar2 = (HDC)FUN_00436ed0(param_1);
            SetTextColor(pHVar2,CVar11);
            ptVar9 = &local_24;
            iVar10 = local_c;
            pHVar2 = (HDC)FUN_00436ed0(param_1);
            DrawTextA(pHVar2,param_2,iVar10,ptVar9,param_7);
          }
        }
        goto LAB_00511fc1;
      }
    }
    iVar10 = local_c;
    pHVar2 = (HDC)FUN_00436ed0(param_1);
    DrawTextA(pHVar2,param_2,iVar10,param_8,param_7);
  }
LAB_00511fc1:
  *in_FS_OFFSET = uStack_4c;
  return;
}

