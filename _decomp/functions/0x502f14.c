// rea decompile_all
// name: FUN_00502f14
// address: 0x502f14
// body: available
// range: 0x502f14-0x50370d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x502f31 (push 0x50370e followed by fs-segment stack chaining); handler 0x50370e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00502f14(int *param_1,char param_2)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  HDC pHVar5;
  int iVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 auStackY_1814 [7];
  undefined4 auStackY_17f5 [501];
  undefined4 auStackY_1020 [7];
  undefined4 auStackY_1001 [998];
  tagRECT *ptVar9;
  undefined4 uVar10;
  UINT UVar11;
  int *piVar12;
  UINT UVar13;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 auStack_34 [3];
  undefined1 local_28 [15];
  tagRECT local_19;
  char local_9;
  undefined4 local_8;
  
  bVar8 = 0;
  puStack_50 = local_28 + 0x24;
  local_8 = (int *)0x0;
  puStack_54 = &LAB_0050370e;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  FUN_004369bc(param_1[0x58]);
  cVar2 = (**(code **)(*param_1 + 0x50))();
  if (cVar2 == '\0') {
    *(undefined1 *)((int)param_1 + 0x182) = 1;
  }
  else if (*(char *)((int)param_1 + 0x182) == '\x01') {
    if (((char)param_1[0x5c] == '\0') || (param_1[0x5a] == 0)) {
      *(undefined1 *)((int)param_1 + 0x182) = 0;
    }
    else {
      *(undefined1 *)((int)param_1 + 0x182) = 3;
    }
  }
  (**(code **)(**(int **)(param_1[0x58] + 0xc) + 8))(*(int **)(param_1[0x58] + 0xc),param_1[0x1a]);
  if (*(char *)((int)param_1 + 0x1ca) != '\x03') {
    if (*(char *)((int)param_1 + 0x1ca) == '\x04') {
      (**(code **)(*param_1 + 0x44))(param_1,&local_19);
      uVar3 = FUN_0055aa54(&local_19,0);
      local_19.left = (int)uVar3 >> 1;
      if (local_19.left < 0) {
        local_19.left = local_19.left + (uint)((uVar3 & 1) != 0);
      }
      local_19.left = local_19.left + -1;
      cVar2 = FUN_0051d444();
      if (cVar2 == '\0') {
        local_19.right = local_19.left + 2;
        UVar13 = 0xf;
        UVar11 = 2;
        ptVar9 = &local_19;
        pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
        DrawEdge(pHVar5,ptVar9,UVar11,UVar13);
      }
      else {
        local_19.right = local_19.left + 4;
        uVar4 = FUN_00436ed0(param_1[0x58]);
        FUN_004572e8(param_1,uVar4);
        FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,0x1a,local_28);
        ptVar9 = &local_19;
        uVar10 = 0;
        uVar4 = FUN_00436ed0(param_1[0x58]);
        FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_28,uVar10,ptVar9);
      }
    }
    else {
      if (param_2 != '\0') {
        if ((*(char *)((int)param_1 + 0x1ca) == '\x02') && (*(short *)((int)param_1 + 0x122) != 0))
        {
          (**(code **)(*param_1 + 0x44))(param_1,&local_19);
          iVar6 = FUN_005005d0(param_1);
          local_19.right = local_19.right - iVar6;
        }
        else {
          (**(code **)(*param_1 + 0x44))(param_1,&local_19);
        }
        cVar2 = FUN_0051d444();
        if (cVar2 == '\0') {
          if ((char)param_1[0x60] == '\0') {
            UVar11 = 0x2010;
            if ((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) {
              UVar11 = 0x2210;
            }
            UVar13 = 4;
            ptVar9 = &local_19;
            pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
            DrawFrameControl(pHVar5,ptVar9,UVar13,UVar11);
          }
          else {
            if (((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) ||
               (((*(char *)((int)param_1 + 0x181) != '\0' &&
                 (*(char *)((int)param_1 + 0x182) != '\x01')) ||
                ((*(byte *)(param_1 + 7) & 0x10) != 0)))) {
              uVar3 = *(uint *)(&DAT_0077ae0c + (uint)*(byte *)(param_1 + 0x5e) * 4) | 0xf;
              UVar11 = *(UINT *)(&DAT_0077ae04 +
                                (uint)((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) * 4);
              ptVar9 = &local_19;
              pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
              DrawEdge(pHVar5,ptVar9,UVar11,uVar3);
            }
            else if ((char)param_1[0x5e] == '\0') {
              FUN_0043652c(*(undefined4 *)(param_1[0x58] + 0x14),param_1[0x1c]);
              FUN_00436904(param_1[0x58],&local_19);
            }
            InflateRect(&local_19,-1,-1);
          }
          if ((((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) &&
              (*(char *)((int)param_1 + 0x182) == '\x03')) &&
             (((char)param_1[0x60] == '\0' || (*(char *)((int)param_1 + 0x181) == '\0')))) {
            uVar4 = FUN_0043d7a0(0xff00000f,0xff000014);
            FUN_00436500(*(undefined4 *)(param_1[0x58] + 0x14),uVar4);
            FUN_00436904(param_1[0x58],&local_19);
          }
          if (*(char *)((int)param_1 + 0x1ca) == '\x02') {
            (**(code **)(*param_1 + 0x44))(param_1,&local_19);
            local_19.left = FUN_005005d0(param_1);
            local_19.left = local_19.right - local_19.left;
            if (*(short *)((int)param_1 + 0x122) != 0) {
              if (((param_1[0x73] == 0) || (*(char *)((int)param_1 + 0x1e5) == '\0')) &&
                 (((char)param_1[0x5c] == '\0' && (1 < (byte)(*(char *)((int)param_1 + 0x182) - 2U))
                  ))) {
                if ((char)param_1[0x60] == '\0') {
                  UVar13 = 0x2010;
                  UVar11 = 4;
                  ptVar9 = &local_19;
                  pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
                  DrawFrameControl(pHVar5,ptVar9,UVar11,UVar13);
                }
                else if (*(char *)((int)param_1 + 0x181) != '\0') {
                  uVar3 = *(uint *)(&DAT_0077ae0c + (uint)*(byte *)(param_1 + 0x5e) * 4) | 0xf;
                  UVar11 = *(UINT *)(&DAT_0077ae04 +
                                    (uint)((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) * 4);
                  ptVar9 = &local_19;
                  pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
                  DrawEdge(pHVar5,ptVar9,UVar11,uVar3);
                }
              }
              else if ((char)param_1[0x60] == '\0') {
                UVar13 = 0x2210;
                UVar11 = 4;
                ptVar9 = &local_19;
                pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
                DrawFrameControl(pHVar5,ptVar9,UVar11,UVar13);
              }
              else {
                uVar3 = *(uint *)(&DAT_0077ae0c + (uint)*(byte *)(param_1 + 0x5e) * 4) | 0xf;
                ptVar9 = &local_19;
                UVar11 = DAT_0077ae08;
                pHVar5 = (HDC)FUN_00436ed0(param_1[0x58]);
                DrawEdge(pHVar5,ptVar9,UVar11,uVar3);
              }
            }
            FUN_00406a34(&local_8,PTR_DAT_00502eec,1,3);
            iVar6 = FUN_0055aa68(&local_19,0);
            iVar7 = (int)(iVar6 - 5U) >> 1;
            if (iVar7 < 0) {
              iVar7 = iVar7 + (uint)((iVar6 - 5U & 1) != 0);
            }
            FUN_00407b80((uint)((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) +
                         param_1[0x12] + -0xc,
                         iVar7 + local_19.top +
                         (uint)((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2),&local_40);
            *local_8 = local_40;
            local_8[1] = local_3c;
            FUN_00407b80(*local_8 + 5,local_8[1],&local_40);
            local_8[2] = local_40;
            local_8[3] = local_3c;
            FUN_00407b80(*local_8 + 2,local_8[1] + 5,&local_40);
            local_8[4] = local_40;
            local_8[5] = local_3c;
            FUN_00436648(*(undefined4 *)(param_1[0x58] + 0x14),0);
            FUN_0043652c(*(undefined4 *)(param_1[0x58] + 0x14),0xff000012);
            FUN_0043624c(*(undefined4 *)(param_1[0x58] + 0x10),0xff000012);
            uVar4 = FUN_00406860(local_8);
            FUN_00436a10(param_1[0x58],local_8,uVar4);
          }
        }
        else {
          uVar4 = FUN_00436ed0(param_1[0x58]);
          FUN_004572e8(param_1,uVar4);
          cVar2 = (**(code **)(*param_1 + 0x50))();
          if (cVar2 == '\0') {
            local_9 = '\x05';
          }
          else if ((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2) {
            local_9 = '\x04';
          }
          else if (*(char *)((int)param_1 + 0x181) == '\0') {
            local_9 = '\x02';
          }
          else {
            local_9 = '\x03';
          }
          cVar2 = '\0';
          if ((char)param_1[0x60] != '\0') {
            if (local_9 == '\x02') {
              cVar2 = '\x02';
            }
            else if (local_9 == '\x03') {
              cVar2 = '\x03';
            }
            else if (local_9 == '\x04') {
              cVar2 = '\x04';
            }
            else if (local_9 == '\x05') {
              cVar2 = '\x05';
            }
          }
          if (cVar2 == '\0') {
            FUN_004426f8(*(undefined4 *)PTR_DAT_007874bc,local_9,local_28);
            ptVar9 = &local_19;
            uVar10 = 0;
            uVar4 = FUN_00436ed0(param_1[0x58]);
            FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_28,uVar10,ptVar9);
            ptVar9 = &local_19;
            piVar12 = &local_38;
            uVar4 = FUN_00436ed0(param_1[0x58]);
            FUN_00442504(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_28,piVar12,ptVar9);
            local_19.left = local_38;
            *(undefined4 *)(local_28 + (uint)bVar8 * -8 + 0x13) = auStack_34[(uint)bVar8 * -2];
            *(undefined4 *)(local_28 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 0x17) =
                 auStack_34[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
            *(undefined4 *)
             ((int)(local_28 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 0x17) +
             ((uint)bVar8 * -2 + 1) * 4) =
                 (auStack_34 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
          }
          else {
            FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,cVar2,local_28);
            ptVar9 = &local_19;
            uVar10 = 0;
            uVar4 = FUN_00436ed0(param_1[0x58]);
            FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_28,uVar10,ptVar9);
            ptVar9 = &local_19;
            piVar12 = &local_38;
            uVar4 = FUN_00436ed0(param_1[0x58]);
            FUN_00442504(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_28,piVar12,ptVar9);
            local_19.left = local_38;
            *(undefined4 *)(local_28 + (uint)bVar8 * -8 + 0x13) = auStack_34[(uint)bVar8 * -2];
            *(undefined4 *)(local_28 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 0x17) =
                 auStack_34[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
            *(undefined4 *)
             ((int)(local_28 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 0x17) +
             ((uint)bVar8 * -2 + 1) * 4) =
                 (auStack_34 + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
          }
          if (*(char *)((int)param_1 + 0x1ca) == '\x02') {
            (**(code **)(*param_1 + 0x44))(param_1,&local_19);
            local_19.left = FUN_005005d0(param_1);
            local_19.left = local_19.right - local_19.left;
            if ((((param_1[0x73] != 0) && (*(char *)((int)param_1 + 0x1e5) != '\0')) ||
                ((char)param_1[0x5c] != '\0')) || ((byte)(*(char *)((int)param_1 + 0x182) - 2U) < 2)
               ) {
              if (cVar2 == '\0') {
                local_9 = '\x04';
                FUN_004426f8(*(undefined4 *)PTR_DAT_007874bc,
                             CONCAT31((int3)((uint)local_19.left >> 8),4),local_28);
              }
              else {
                cVar2 = '\x04';
                FUN_00442920(*(undefined4 *)PTR_DAT_007874bc,4,local_28);
              }
            }
            ptVar9 = &local_19;
            uVar10 = 0;
            uVar4 = FUN_00436ed0(param_1[0x58]);
            FUN_004425a0(*(undefined4 *)PTR_DAT_007874bc,uVar4,local_28,uVar10,ptVar9);
            FUN_00406a34(&local_8,PTR_DAT_00502eec,1,3);
            iVar6 = FUN_0055aa68(&local_19,0);
            iVar7 = (int)(iVar6 - 5U) >> 1;
            if (iVar7 < 0) {
              iVar7 = iVar7 + (uint)((iVar6 - 5U & 1) != 0);
            }
            FUN_00407b80((uint)(cVar2 == '\x04') + param_1[0x12] + -0xc,
                         iVar7 + local_19.top + (uint)(cVar2 == '\x04'),&local_40);
            *local_8 = local_40;
            local_8[1] = local_3c;
            FUN_00407b80(*local_8 + 5,local_8[1],&local_40);
            local_8[2] = local_40;
            local_8[3] = local_3c;
            FUN_00407b80(*local_8 + 2,local_8[1] + 5,&local_40);
            local_8[4] = local_40;
            local_8[5] = local_3c;
            FUN_00436648(*(undefined4 *)(param_1[0x58] + 0x14),0);
            FUN_0043652c(*(undefined4 *)(param_1[0x58] + 0x14),0xff000012);
            FUN_0043624c(*(undefined4 *)(param_1[0x58] + 0x10),0xff000012);
            uVar4 = FUN_00406860(local_8);
            FUN_00436a10(param_1[0x58],local_8,uVar4);
          }
        }
      }
      FUN_00500f08(param_1);
      (**(code **)(*param_1 + 0x94))();
    }
  }
  FUN_00436da4(param_1[0x58]);
  puVar1 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_00503715;
  puStack_54 = (undefined1 *)0x50370d;
  FUN_00406b60(&local_8,PTR_DAT_00502eec,puVar1);
  return;
}

