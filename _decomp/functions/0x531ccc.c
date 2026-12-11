// rea decompile_all
// name: FUN_00531ccc
// address: 0x531ccc
// body: available
// range: 0x531ccc-0x5321f1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00531ccc(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  HDC pHVar7;
  int cy;
  int cx;
  HDC hdc;
  int iVar8;
  HICON pHVar9;
  int *piVar10;
  int *piVar11;
  int iVar12;
  byte bVar13;
  int aiStackY_181c [1510];
  int x;
  int y;
  undefined1 *puVar14;
  undefined1 *puVar15;
  undefined4 uVar16;
  UINT UVar17;
  undefined *puVar18;
  HBRUSH pHVar19;
  DWORD rop;
  UINT UVar20;
  int *piStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int local_40;
  int aiStack_3c [3];
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [16];
  
  bVar13 = 0;
  cVar1 = FUN_0053a6d4(param_1);
  if (cVar1 != '\0') {
    piVar10 = (int *)(param_1 + 0x8a + (uint)bVar13 * -8);
    local_40 = *(int *)(param_1 + 0x86);
    piVar11 = piVar10 + (uint)bVar13 * -2 + 1;
    aiStack_3c[(uint)bVar13 * -2] = *piVar10;
    aiStack_3c[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1] = *piVar11;
    (aiStack_3c + (uint)bVar13 * -2 + (uint)bVar13 * -2 + 1)[(uint)bVar13 * -2 + 1] =
         piVar11[(uint)bVar13 * -2 + 1];
    cVar1 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x1c))();
    if (cVar1 == '\0') {
      cVar1 = FUN_0043b9c8(*(undefined4 *)(*(int *)(param_1 + 0x40) + 8));
      if (cVar1 != '\a') {
        FUN_0043c8ec(*(undefined4 *)(*(int *)(param_1 + 0x40) + 8),7);
        cVar1 = FUN_0050b4d0(*(undefined4 *)(*(int *)(param_1 + 0x40) + 8),&iStack_5c,&iStack_4c);
        if (cVar1 != '\0') {
          iVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x20))();
          if (-1 < iVar2 + -1) {
            iVar12 = 0;
            iStack_44 = iVar2;
            do {
              iStack_54 = iStack_4c * iVar12 + iStack_5c;
              iVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x2c))();
              if (-1 < iVar2 + -1) {
                iVar3 = 0;
                do {
                  if (*(int *)PTR_DAT_00787244 != *(int *)(iStack_54 + iVar3 * 4)) {
                    *(undefined1 *)(iStack_54 + iVar3 * 4 + 3) = 0xff;
                  }
                  iVar3 = iVar3 + 1;
                  iVar2 = iVar2 + -1;
                } while (iVar2 != 0);
              }
              iVar12 = iVar12 + 1;
              iStack_44 = iStack_44 + -1;
            } while (iStack_44 != 0);
          }
        }
      }
      piVar10 = *(int **)(*(int *)(param_1 + 0x40) + 8);
      (**(code **)(*piVar10 + 0x3c))(piVar10,1);
      FUN_0043ca54(*(undefined4 *)(*(int *)(param_1 + 0x40) + 8),0xff00ff);
      iVar2 = FUN_0053a448(param_1);
      uVar4 = FUN_00531c50(iVar2 + -2);
      iVar2 = FUN_0055a910(CONCAT31((int3)((uint)*(int *)(param_1 + 0x40) >> 8),
                                    *(int *)(*(int *)(param_1 + 0x40) + 0x10) == 0),uVar4,
                           *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x10));
      iVar12 = FUN_0053a448(param_1);
      uVar4 = FUN_00531c50(iVar12 + -2);
      iVar12 = FUN_0055a910(CONCAT31((int3)((uint)*(int *)(param_1 + 0x40) >> 8),
                                     *(int *)(*(int *)(param_1 + 0x40) + 0x10) == 0),uVar4,
                            *(undefined4 *)(*(int *)(param_1 + 0x40) + 0xc));
      cVar1 = FUN_0043b9c8(*(undefined4 *)(*(int *)(param_1 + 0x40) + 8));
      if (cVar1 == '\a') {
        uVar4 = *(undefined4 *)(*(int *)(param_1 + 0x40) + 8);
        uVar16 = 0;
        puVar18 = PTR_DAT_00786d20;
        uVar5 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x20))();
        puVar15 = auStack_30;
        uVar6 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x2c))();
        FUN_00407b64(0,0,uVar6,puVar15,uVar5);
        puVar15 = auStack_30;
        iVar2 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x20))();
        iVar2 = iVar2 + local_40;
        puVar14 = auStack_20;
        iVar12 = (**(code **)(**(int **)(*(int *)(param_1 + 0x40) + 8) + 0x2c))();
        FUN_00407b64(local_40,aiStack_3c[0],iVar12 + local_40,puVar14,iVar2);
        FUN_00513174(auStack_20,puVar15,*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),uVar16,
                     puVar18,uVar4);
      }
      else {
        FUN_00407b64(local_40,aiStack_3c[0],local_40 + iVar2,auStack_30,iVar12 + aiStack_3c[0]);
        puVar15 = auStack_30;
        uVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        FUN_00436b34(uVar4,puVar15,*(undefined4 *)(*(int *)(param_1 + 0x40) + 8));
      }
    }
    else {
      uVar4 = FUN_0055aa68(&local_40,0);
      uVar5 = FUN_0055aa54(&local_40,0);
      piStack_60 = (int *)FUN_00515d88(uVar5,uVar4);
      iVar12 = aiStack_3c[0];
      iVar2 = local_40;
      rop = 0xcc0020;
      iVar3 = local_40;
      iVar8 = aiStack_3c[0];
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
      pHVar7 = (HDC)FUN_00436ed0();
      cy = (**(code **)(*piStack_60 + 0x20))();
      cx = (**(code **)(*piStack_60 + 0x2c))();
      y = 0;
      x = 0;
      FUN_0043b8dc(piStack_60);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,cx,cy,pHVar7,iVar3,iVar8,rop);
      iVar3 = FUN_0043d03c(*(undefined4 *)(*(int *)(param_1 + 0x264) + 0x240));
      if (iVar3 == 0) {
        iVar3 = FUN_0043d03c(*(undefined4 *)(*(int *)PTR_DAT_007870d0 + 0x98));
        if (iVar3 == 0) {
          iVar2 = FUN_00532494(param_1,1);
          iVar2 = FUN_0055a910(CONCAT31((int3)((uint)*(int *)(param_1 + 0x40) >> 8),
                                        *(int *)(*(int *)(param_1 + 0x40) + 0x10) == 0),
                               iVar2 - aiStack_3c[0],
                               *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x10));
          iVar12 = FUN_00532494(param_1,1);
          iVar12 = FUN_0055a910(CONCAT31((int3)((uint)*(int *)(param_1 + 0x40) >> 8),
                                         *(int *)(*(int *)(param_1 + 0x40) + 0xc) == 0),
                                iVar12 - aiStack_3c[0],
                                *(undefined4 *)(*(int *)(param_1 + 0x40) + 0xc));
          if ((iVar12 < 0x11) || (*(int *)PTR_DAT_007866dc == 0)) {
            if (*(int *)PTR_DAT_00787294 == 0) {
              UVar20 = 3;
              pHVar19 = (HBRUSH)0x0;
              UVar17 = 0;
              iVar3 = FUN_00531ca0(param_1);
              iVar8 = FUN_00531c74(param_1);
              pHVar9 = LoadIconA((HINSTANCE)0x0,&DAT_00007f00);
              iVar2 = local_40;
              iVar12 = aiStack_3c[0];
              FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
              pHVar7 = (HDC)FUN_00436ed0();
              DrawIconEx(pHVar7,iVar2,iVar12,pHVar9,iVar8,iVar3,UVar17,pHVar19,UVar20);
            }
            else {
              UVar20 = 3;
              pHVar19 = (HBRUSH)0x0;
              UVar17 = 0;
              pHVar9 = (HICON)FUN_0043d03c(*(undefined4 *)PTR_DAT_00787294);
              iVar3 = local_40;
              iVar8 = aiStack_3c[0];
              FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
              pHVar7 = (HDC)FUN_00436ed0();
              DrawIconEx(pHVar7,iVar3,iVar8,pHVar9,iVar2,iVar12,UVar17,pHVar19,UVar20);
            }
          }
          else {
            UVar20 = 3;
            pHVar19 = (HBRUSH)0x0;
            UVar17 = 0;
            pHVar9 = (HICON)FUN_0043d03c(*(undefined4 *)PTR_DAT_007866dc);
            iVar3 = local_40;
            iVar8 = aiStack_3c[0];
            FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
            pHVar7 = (HDC)FUN_00436ed0();
            DrawIconEx(pHVar7,iVar3,iVar8,pHVar9,iVar2,iVar12,UVar17,pHVar19,UVar20);
          }
        }
        else {
          pHVar9 = (HICON)SendMessageA(*(HWND *)(*(int *)PTR_DAT_007870d0 + 0x30),0x7f,2,0);
          if (pHVar9 != (HICON)0x0) {
            UVar20 = 3;
            pHVar19 = (HBRUSH)0x0;
            UVar17 = 0;
            iVar3 = FUN_00531ca0(param_1);
            iVar8 = FUN_00531c74(param_1);
            FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
            pHVar7 = (HDC)FUN_00436ed0();
            DrawIconEx(pHVar7,iVar2,iVar12,pHVar9,iVar8,iVar3,UVar17,pHVar19,UVar20);
          }
        }
      }
      else {
        UVar20 = 3;
        pHVar19 = (HBRUSH)0x0;
        UVar17 = 0;
        iVar3 = FUN_00531ca0(param_1);
        iVar8 = FUN_00531c74(param_1);
        pHVar9 = (HICON)FUN_0043d03c(*(undefined4 *)(*(int *)(param_1 + 0x264) + 0x240));
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c));
        pHVar7 = (HDC)FUN_00436ed0();
        DrawIconEx(pHVar7,iVar2,iVar12,pHVar9,iVar8,iVar3,UVar17,pHVar19,UVar20);
      }
      cVar1 = FUN_0050b4d0(piStack_60,&iStack_5c,&iStack_4c);
      if (cVar1 != '\0') {
        cVar1 = FUN_0050b4d0(*(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x4c),&iStack_58,&iStack_48)
        ;
        if (cVar1 != '\0') {
          iVar2 = (**(code **)(*piStack_60 + 0x20))();
          if (-1 < iVar2 + -1) {
            iVar12 = 0;
            iStack_44 = iVar2;
            do {
              iStack_54 = iStack_4c * iVar12 + iStack_5c;
              iStack_50 = (aiStack_3c[0] + iVar12) * iStack_48 + iStack_58;
              iVar2 = (**(code **)(*piStack_60 + 0x2c))();
              if (-1 < iVar2 + -1) {
                iVar3 = 0;
                do {
                  piVar10 = (int *)(iStack_50 + (local_40 + iVar3) * 4);
                  iVar8 = *(int *)(iStack_54 + iVar3 * 4);
                  if (iVar8 == *piVar10) {
                    *piVar10 = iVar8;
                  }
                  else {
                    *(undefined1 *)((int)piVar10 + 3) = 0xff;
                  }
                  iVar3 = iVar3 + 1;
                  iVar2 = iVar2 + -1;
                } while (iVar2 != 0);
              }
              iVar12 = iVar12 + 1;
              iStack_44 = iStack_44 + -1;
            } while (iStack_44 != 0);
          }
        }
      }
      FUN_00414340(&piStack_60);
    }
  }
  return;
}

