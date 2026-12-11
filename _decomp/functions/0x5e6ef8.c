// rea decompile_all
// name: FUN_005e6ef8
// address: 0x5e6ef8
// body: available
// range: 0x5e6ef8-0x5e6fe2 inclusive
// range: 0x5e7063-0x5e81db inclusive
// range: 0x5e8203-0x5e8d3d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e6f21 (push 0x5e8d3e followed by fs-segment stack chaining); handler 0x5e8d3e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x005e7c3d) */

void FUN_005e6ef8(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined1 param_5,undefined4 param_6,byte param_7,int *param_8,char param_9,
                 int param_10)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 *puVar3;
  char cVar4;
  ushort uVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  char *pcVar9;
  char *pcVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  code *pcVar13;
  int iVar14;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  ushort *puVar15;
  int *in_FS_OFFSET;
  bool bVar16;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar17;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  short *local_34;
  undefined8 local_30;
  int local_28;
  undefined8 local_24;
  ushort local_e;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar14 = 0x15;
  do {
    local_c = 0;
    iVar14 = iVar14 + -1;
  } while (iVar14 != 0);
  LOCK();
  puVar15 = (ushort *)0x0;
  UNLOCK();
  local_24 = (double)CONCAT44((int)register0x00000010 + -4,&LAB_005e8d3e);
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_30._0_4_ = 0;
  local_30._4_4_ = (char *)0x5e6f31;
  local_8 = param_2;
  FUN_00407300(&local_c);
  local_30._4_4_ = (char *)0x5e6f39;
  FUN_00407300(param_4);
  local_30._4_4_ = (char *)(local_8 + *(int *)(local_8 + 0xc) * 0x18 + 0x28);
  *(undefined4 *)(local_8 + 0x1c) = 0;
  *(undefined1 *)(local_8 + 0x20) = 0;
LAB_005e6f57:
  if (*(int *)(local_8 + 0x1c) != param_10) {
    local_e = *puVar15;
    if (local_e == 9) {
      *(int *)(local_8 + 0x32c) = *(int *)(local_8 + 0x32c) + 4;
    }
    else if (local_e == 10) {
      *(int *)(local_8 + 0x328) = *(int *)(local_8 + 0x328) + 1;
      *(undefined4 *)(local_8 + 0x32c) = 0;
    }
    else {
      *(int *)(local_8 + 0x32c) = *(int *)(local_8 + 0x32c) + 1;
    }
    do {
      switch(*local_30._4_4_) {
      case '\0':
        if ((local_e < 0x100) &&
           ((((byte)((byte)local_e - 8) < 3 || ((byte)((byte)local_e - 0xc) < 2)) ||
            ((byte)local_e == 0x20)))) goto switchD_005e6fdc_default;
        if (local_e == 0x2f) {
          local_30._4_4_ = (char *)0x5e709a;
          (**(code **)(**(int **)(local_8 + 8) + 8))();
          local_30._4_4_ = (char *)0x5e70ab;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
                    /* WARNING (jumptable): Read-only address (ram,0x005e70ab) is written */
          *local_30._4_4_ = '\x04';
          goto switchD_005e6fdc_default;
        }
        *local_30._4_4_ = local_30._4_4_[1];
        break;
      case '\x01':
        uVar6 = (uint)local_e;
        if (0x4e < uVar6) {
          if (uVar6 < 0x6f) {
            if (uVar6 == 0x6e) goto LAB_005e7287;
            if (uVar6 != 0x54) {
              if (uVar6 == 0x5b) {
                *local_30._4_4_ = '\0';
                local_30._4_4_[1] = '\x0f';
                local_30._4_4_ = (char *)0x5e7237;
                iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,6);
                if (iVar14 != 0) {
                  iVar14 = iVar14 + 0x1c;
                }
                iVar7 = (int)local_30._4_4_ + 8;
                local_30._4_4_ = (char *)0x5e724b;
                FUN_00407318(iVar7,iVar14);
                goto switchD_005e6fdc_default;
              }
              if (uVar6 != 0x66) goto LAB_005e72bf;
            }
          }
          else if (uVar6 != 0x74) {
            if (uVar6 != 0x7b) goto LAB_005e72bf;
            *local_30._4_4_ = '\0';
            local_30._4_4_[1] = '\x12';
            local_30._4_4_ = (char *)0x5e7203;
            iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e7217;
            FUN_00407318(iVar7,iVar14);
            goto switchD_005e6fdc_default;
          }
LAB_005e72a3:
          *local_30._4_4_ = '\r';
          local_30._4_4_ = (char *)0x5e72b3;
          (**(code **)(**(int **)(local_8 + 8) + 8))();
          *(undefined4 *)(local_8 + 0x18) = 0;
          break;
        }
        if (uVar6 == 0x4e) {
LAB_005e7287:
          *local_30._4_4_ = '\x03';
          local_30._4_4_ = (char *)0x5e7297;
          (**(code **)(**(int **)(local_8 + 8) + 8))();
          *(undefined4 *)(local_8 + 0x18) = 0;
          break;
        }
        if (uVar6 < 0x2e) {
          if (uVar6 == 0x2d) {
            *local_30._4_4_ = '\x0e';
            local_30._4_4_ = (char *)0x5e7181;
            (**(code **)(**(int **)(local_8 + 8) + 8))();
            *(undefined4 *)(local_8 + 0x10) = 0;
            *(undefined4 *)(local_8 + 0x14) = 0xffffffff;
            break;
          }
          if ((uVar6 == 0x22) || (uVar6 == 0x27)) {
            *local_30._4_4_ = '\b';
            local_30._4_4_ = (char *)0x5e7162;
            (**(code **)(**(int **)(local_8 + 8) + 8))();
            *(ushort *)(local_8 + 0x24) = local_e;
            goto switchD_005e6fdc_default;
          }
          if (uVar6 == 0x28) {
            if (*(int *)(local_8 + 0xc) == 0) {
              local_30._4_4_ = (char *)0x5e7266;
              cVar4 = FUN_005e5b38(param_8,8);
              if (cVar4 != '\0') {
                pcVar9 = local_30._4_4_ + 8;
                local_30._4_4_ = (char *)0x5e727c;
                FUN_00407318(pcVar9,param_8);
                    /* WARNING (jumptable): Read-only address (ram,0x005e727c) is written */
                *local_30._4_4_ = '\x1c';
              }
            }
            goto switchD_005e6fdc_default;
          }
        }
        else {
          if (uVar6 - 0x30 < 10) {
            if (*(int *)(local_8 + 0xc) == 0) {
              local_30._4_4_ = (char *)0x5e71a6;
              cVar4 = FUN_005e5b5c(param_8);
              if (cVar4 == '\x05') {
                    /* WARNING (jumptable): Read-only address (ram,0x005e71a6) is written */
                *local_30._4_4_ = '\n';
                pcVar9 = local_30._4_4_ + 8;
                local_30._4_4_ = (char *)0x5e71be;
                FUN_00407318(pcVar9,param_8);
                break;
              }
            }
            *local_30._4_4_ = '\x0e';
            local_30._4_4_ = (char *)0x5e71d3;
            (**(code **)(**(int **)(local_8 + 8) + 8))();
            *(undefined4 *)(local_8 + 0x10) = 0;
            *(undefined4 *)(local_8 + 0x14) = 0xffffffff;
            break;
          }
          if (uVar6 == 0x46) goto LAB_005e72a3;
        }
LAB_005e72bf:
        *local_30._4_4_ = '\n';
        local_30._4_4_ = (char *)0x5e72cf;
        (**(code **)(**(int **)(local_8 + 8) + 8))();
        break;
      case '\x02':
        iVar14 = *(int *)(local_8 + 0xc);
        if (iVar14 == 0) goto LAB_005e8bef;
        pcVar9 = local_30._4_4_ + 8;
        local_30._4_4_ = (char *)0x5e72ef;
        FUN_00407318(&local_c,*(undefined4 *)pcVar9);
        local_30._4_4_ = (char *)0x5e72f8;
        FUN_005ed0d8(local_8,iVar14);
        *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + -1;
        local_30._4_4_ = (char *)(local_8 + *(int *)(local_8 + 0xc) * 0x18 + 0x28);
        break;
      case '\x03':
        local_30._4_4_ = (char *)0x5e7324;
        (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        local_30._4_4_ = (char *)0x5e7334;
        uVar8 = FUN_005e6e8c(*(int *)(local_8 + 0x18) + 1,4);
        local_30._4_4_ = (char *)0x5e7348;
        iVar14 = FUN_005e591c(PTR_u_null_0078295c,*(undefined4 *)(*(int *)(local_8 + 8) + 4),uVar8);
        if (iVar14 != 0) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e7348) is written */
          *local_30._4_4_ = '\n';
          *(undefined2 *)(*(int *)(*(int *)(local_8 + 8) + 4) + *(int *)(local_8 + 0x18) * 2) = 0;
          piVar2 = (int *)(*(int *)(local_8 + 8) + 8);
          *piVar2 = *piVar2 + -1;
          break;
        }
        if (*(int *)(local_8 + 0x18) == 4) {
          if (((0xff < local_e) ||
              (((((byte)local_e != '.' && (0x19 < (byte)((byte)local_e + 0xbf))) &&
                ((byte)local_e != '_')) && (0x19 < (byte)((byte)local_e + 0x9f))))) &&
             (local_e < 0x100)) {
            local_30._4_4_ = (char *)0x5e739b;
            iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,0);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e73af;
            FUN_00407318(iVar7,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e73b0) is written */
            local_30._4_4_[1] = '\x02';
                    /* WARNING (jumptable): Read-only address (ram,0x005e73af) is written */
            *local_30._4_4_ = '\0';
            break;
          }
                    /* WARNING (jumptable): Read-only address (ram,0x005e7348) is written */
          *local_30._4_4_ = '\n';
        }
        *(int *)(local_8 + 0x18) = *(int *)(local_8 + 0x18) + 1;
        goto switchD_005e6fdc_default;
      case '\x04':
        goto switchD_005e6fdc_caseD_4;
      case '\x05':
        if (local_e == 0x2a) {
          *local_30._4_4_ = '\a';
        }
        local_30._4_4_ = (char *)0x5e744e;
        (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        goto switchD_005e6fdc_default;
      case '\x06':
        if (local_e == 10) {
          *local_30._4_4_ = '\0';
        }
        else {
          local_30._4_4_ = (char *)0x5e7476;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        }
        goto switchD_005e6fdc_default;
      case '\a':
        local_30._4_4_ = (char *)0x5e748c;
        (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        if (local_e == 0x2f) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e748c) is written */
          *local_30._4_4_ = '\0';
        }
        else {
                    /* WARNING (jumptable): Read-only address (ram,0x005e748c) is written */
          *local_30._4_4_ = '\x05';
        }
        goto switchD_005e6fdc_default;
      case '\b':
        if (*(ushort *)(local_8 + 0x24) == local_e) {
          local_30._4_4_ = (char *)0x5e74c2;
          FUN_005ecd04(*(undefined4 *)(local_8 + 8),&local_38);
          local_30._4_4_ = (char *)0x5e74d1;
          iVar14 = FUN_005e91d4(PTR_PTR_005e5740,1,local_38);
          if (iVar14 != 0) {
            iVar14 = iVar14 + 0x1c;
          }
          iVar7 = (int)local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e74e5;
          FUN_00407318(iVar7,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e74e6) is written */
          local_30._4_4_[1] = '\x02';
                    /* WARNING (jumptable): Read-only address (ram,0x005e74e5) is written */
          *local_30._4_4_ = '\0';
        }
        else if (local_e == 0x5c) {
          local_30._4_4_[1] = '\b';
          *local_30._4_4_ = '\t';
        }
        else {
          local_30._4_4_ = (char *)0x5e7521;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        }
        goto switchD_005e6fdc_default;
      case '\t':
        switch(local_e) {
        case 0x62:
        case 0x66:
        case 0x6e:
        case 0x72:
        case 0x74:
          if (local_e == 0x62) {
            local_30._4_4_ = (char *)0x5e821e;
            (**(code **)**(undefined4 **)(local_8 + 8))
                      (*(undefined4 **)(local_8 + 8),PTR_DAT_00782948,1);
          }
          else if (local_e == 0x6e) {
            local_30._4_4_ = (char *)0x5e823b;
            (**(code **)**(undefined4 **)(local_8 + 8))
                      (*(undefined4 **)(local_8 + 8),PTR_DAT_00782950,1);
          }
          else if (local_e == 0x72) {
            local_30._4_4_ = (char *)0x5e8258;
            (**(code **)**(undefined4 **)(local_8 + 8))
                      (*(undefined4 **)(local_8 + 8),PTR_DAT_00782958,1);
          }
          else if (local_e == 0x74) {
            local_30._4_4_ = (char *)0x5e8275;
            (**(code **)**(undefined4 **)(local_8 + 8))
                      (*(undefined4 **)(local_8 + 8),PTR_DAT_0078294c,1);
          }
          else if (local_e == 0x66) {
            local_30._4_4_ = (char *)0x5e8292;
            (**(code **)**(undefined4 **)(local_8 + 8))
                      (*(undefined4 **)(local_8 + 8),PTR_DAT_00782954,1);
          }
          *local_30._4_4_ = local_30._4_4_[1];
          break;
        default:
          local_30._4_4_ = (char *)0x5e82e7;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
                    /* WARNING (jumptable): Read-only address (ram,0x005e82e7) is written */
          *local_30._4_4_ = local_30._4_4_[1];
          break;
        case 0x75:
          *(undefined2 *)(local_8 + 0x22) = 0;
          *(undefined4 *)(local_8 + 0x18) = 0;
          *local_30._4_4_ = '\v';
          break;
        case 0x78:
          *(undefined2 *)(local_8 + 0x22) = 0;
          *(undefined4 *)(local_8 + 0x18) = 0;
          *local_30._4_4_ = '\f';
        }
        goto switchD_005e6fdc_default;
      case '\n':
        if (param_8 != (int *)0x0) {
          if (local_e < 0x100) {
            bVar16 = (byte)local_e < 0x7f;
            if ((byte)local_e < 0x80) {
              bVar16 = ((byte)(&DAT_005e8d54)[(int)(uint)(byte)local_e >> 3] >> ((byte)local_e & 7)
                       & 1) != 0;
            }
            if (bVar16) {
              pcVar10 = local_30._4_4_ + 0x14;
              pcVar9 = local_30._4_4_ + 0x10;
              local_30._4_4_ = (char *)0x5e7928;
              FUN_00407318(pcVar10,*(undefined4 *)pcVar9);
              if (*(int *)((int)local_30._4_4_ + 8) == 0) {
                iVar14 = (int)local_30._4_4_ + 0x10;
                local_30._4_4_ = (char *)0x5e793f;
                FUN_00407318(iVar14,param_8);
              }
              else {
                iVar14 = (int)local_30._4_4_ + 0x10;
                puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
                local_30._4_4_ = (char *)0x5e7952;
                FUN_00407318(iVar14,*puVar3);
              }
              puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
              local_30._4_4_ = (char *)0x5e795d;
              cVar4 = FUN_005e5b5c(*puVar3);
              if (cVar4 == '\x05') {
                if (local_e == 0x28) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e795d) is written */
                  *local_30._4_4_ = '\x1b';
                  if (0 < *(int *)(*(int *)(local_8 + 8) + 8)) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e7a5e;
                    local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                    local_30._0_4_ = 0x5e7a6f;
                    FUN_00405b38(&local_60,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                    uVar8 = local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e7a7b;
                    FUN_005edd7c(uVar8,local_60,&local_5c);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7a89;
                    FUN_00407318(iVar14,local_5c);
                  }
                  goto switchD_005e6fdc_default;
                }
                if (local_e == 0x2e) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e795d) is written */
                  *local_30._4_4_ = '\x19';
                  if (0 < *(int *)(*(int *)(local_8 + 8) + 8)) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e79b8;
                    local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                    local_30._0_4_ = 0x5e79c9;
                    FUN_00405b38(&local_50,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                    uVar8 = local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e79d5;
                    FUN_005edd7c(uVar8,local_50,&local_4c);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e79e3;
                    FUN_00407318(iVar14,local_4c);
                  }
                  goto switchD_005e6fdc_default;
                }
                if (local_e == 0x5b) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e795d) is written */
                  *local_30._4_4_ = '\x1a';
                  if (0 < *(int *)(*(int *)(local_8 + 8) + 8)) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e7a0b;
                    local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                    local_30._0_4_ = 0x5e7a1c;
                    FUN_00405b38(&local_58,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                    uVar8 = local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e7a28;
                    FUN_005edd7c(uVar8,local_58,&local_54);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7a36;
                    FUN_00407318(iVar14,local_54);
                  }
                  goto switchD_005e6fdc_default;
                }
                if (0 < *(int *)(*(int *)(local_8 + 8) + 8)) {
                  pcVar9 = local_30._4_4_ + 0x10;
                  local_30._4_4_ = (char *)0x5e7aa7;
                  local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                  local_30._0_4_ = 0x5e7ab8;
                  FUN_00405b38(&local_68,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                  uVar8 = local_30._4_4_;
                  local_30._4_4_ = (char *)0x5e7ac4;
                  FUN_005edd7c(uVar8,local_68,&local_64);
                  iVar14 = (int)local_30._4_4_ + 8;
                  local_30._4_4_ = (char *)0x5e7ad2;
                  FUN_00407318(iVar14,local_64);
                }
                if (((param_7 & 2) == 0) || ((int)local_30 != 0)) {
                  if (((param_7 & 4) == 0) || ((int)local_30 != 0)) {
                    if ((*(int *)(local_30._4_4_ + 8) == 0) && ((param_7 & 1) != 0)) {
                      local_30._4_4_ = (char *)0x5e7b81;
                      iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,param_5);
                      if (iVar14 != 0) {
                        iVar14 = iVar14 + 0x1c;
                      }
                      iVar7 = (int)local_30._4_4_ + 8;
                      local_30._4_4_ = (char *)0x5e7b95;
                      FUN_00407318(iVar7,iVar14);
                      puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                      local_30._4_4_ = (char *)0x5e7ba3;
                      local_30._4_4_ = (char *)(**(code **)(*(int *)*puVar3 + 0x94))();
                      local_30._0_4_ = 0x5e7bb4;
                      FUN_00405b38(&local_78,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                      iVar14 = (int)local_30._4_4_;
                      puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
                      local_30._4_4_ = (char *)0x5e7bc3;
                      FUN_005eddb4(iVar14,local_78,*puVar3);
                    }
                  }
                  else {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e7b36;
                    local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                    local_30._0_4_ = 0x5e7b47;
                    FUN_00405b38(&local_74,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                    uVar8 = local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e7b53;
                    FUN_005ed5e8(uVar8,local_74,&local_70);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7b61;
                    FUN_00407318(iVar14,local_70);
                  }
                }
                else {
                  pcVar9 = local_30._4_4_ + 0x10;
                  local_30._4_4_ = (char *)0x5e7aec;
                  local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                  local_30._0_4_ = 0x5e7afd;
                  FUN_00405b38(&local_6c,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                  uVar8 = local_30._4_4_;
                  local_30._4_4_ = (char *)0x5e7b09;
                  FUN_005eddb4(uVar8,local_6c,param_6);
                  iVar14 = (int)local_30._4_4_ + 8;
                  local_30._4_4_ = (char *)0x5e7b17;
                  FUN_00407318(iVar14,param_6);
                }
                pcVar9 = local_30._4_4_ + 0x10;
                local_30._4_4_ = (char *)0x5e7bd1;
                local_30._4_4_ = (char *)(**(code **)(**(int **)pcVar9 + 0x94))();
                local_30._0_4_ = 0x5e7be2;
                FUN_00405b38(&local_80,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                uVar8 = local_30._4_4_;
                local_30._4_4_ = (char *)0x5e7bee;
                FUN_005edd7c(uVar8,local_80,&local_7c);
                iVar14 = (int)local_30._4_4_ + 8;
                local_30._4_4_ = (char *)0x5e7bfc;
                FUN_00407318(iVar14,local_7c);
                    /* WARNING (jumptable): Read-only address (ram,0x005e7bfc) is written */
                *local_30._4_4_ = '\x02';
              }
              else {
                if (cVar4 != '\x06') {
                  if (cVar4 != '\b') goto switchD_005e6fdc_default;
                  if (local_e == 0x28) {
                    pcVar9 = local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e810a;
                    FUN_00407300(pcVar9);
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                    local_30._4_4_ = (char *)0x5e8118;
                    pcVar13 = (code *)(**(code **)(*(int *)*puVar3 + 0x98))();
                    iVar14 = (int)local_30._4_4_ + 8;
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
                    puVar1 = (undefined4 *)((int)local_30._4_4_ + 0x14);
                    local_30._4_4_ = (undefined1 *)0x5e812d;
                    (*pcVar13)(*puVar1,*puVar3,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e812d) is written */
                    *local_30._4_4_ = 0x1b;
                    puVar12 = local_30._4_4_ + 4;
                    local_30._4_4_ = (char *)0x5e813e;
                    FUN_00407300(puVar12);
                    goto switchD_005e6fdc_default;
                  }
                  if (local_e == 0x2e) {
                    pcVar9 = local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e8088;
                    FUN_00407300(pcVar9);
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                    local_30._4_4_ = (char *)0x5e8096;
                    pcVar13 = (code *)(**(code **)(*(int *)*puVar3 + 0x98))();
                    iVar14 = (int)local_30._4_4_ + 8;
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
                    puVar1 = (undefined4 *)((int)local_30._4_4_ + 0x14);
                    local_30._4_4_ = (char *)0x5e80ab;
                    (*pcVar13)(*puVar1,*puVar3,iVar14);
                    iVar14 = (int)local_30._4_4_ + 4;
                    local_30._4_4_ = (char *)0x5e80b6;
                    FUN_00407300(iVar14);
                    goto switchD_005e6fdc_default;
                  }
                  if (local_e == 0x5b) {
                    pcVar9 = local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e80c6;
                    FUN_00407300(pcVar9);
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                    local_30._4_4_ = (char *)0x5e80d4;
                    pcVar13 = (code *)(**(code **)(*(int *)*puVar3 + 0x98))();
                    iVar14 = (int)local_30._4_4_ + 8;
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
                    puVar1 = (undefined4 *)((int)local_30._4_4_ + 0x14);
                    local_30._4_4_ = (undefined1 *)0x5e80e9;
                    (*pcVar13)(*puVar1,*puVar3,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e80e9) is written */
                    *local_30._4_4_ = 0x1a;
                    puVar12 = local_30._4_4_ + 4;
                    local_30._4_4_ = (char *)0x5e80fa;
                    FUN_00407300(puVar12);
                    goto switchD_005e6fdc_default;
                  }
                  if (((param_7 & 2) != 0) && ((int)local_30 < 1)) {
                    *(undefined1 *)(local_8 + 0x20) = 0x10;
                    pcVar9 = local_30._4_4_ + 4;
                    local_30._4_4_ = (char *)0x5e81a4;
                    FUN_00407300(pcVar9);
                    goto LAB_005e8bef;
                  }
                  pcVar9 = local_30._4_4_ + 8;
                  local_30._4_4_ = (char *)0x5e815a;
                  FUN_00407300(pcVar9);
                  puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                  local_30._4_4_ = (char *)0x5e8168;
                  pcVar13 = (code *)(**(code **)(*(int *)*puVar3 + 0x98))();
                  iVar14 = (int)local_30._4_4_ + 8;
                  puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
                  puVar1 = (undefined4 *)((int)local_30._4_4_ + 0x14);
                  local_30._4_4_ = (char *)0x5e817d;
                  (*pcVar13)(*puVar1,*puVar3,iVar14);
                  iVar14 = (int)local_30._4_4_ + 4;
                  local_30._4_4_ = (char *)0x5e8188;
                  FUN_00407300(iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e8188) is written */
                  *local_30._4_4_ = '\x02';
                  break;
                }
                if (*(int *)(local_30._4_4_ + 4) != 0) {
                  pcVar9 = local_30._4_4_ + 4;
                  local_30._4_4_ = (char *)0x5e7c21;
                  cVar4 = FUN_005e5b38(*(undefined4 *)pcVar9,4);
                  if (cVar4 != '\0') {
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
                    local_30._4_4_ = (char *)0x5e7c33;
                    (**(code **)(*(int *)*puVar3 + 0x80))();
                    if ((extraout_EDX == 0) || (-1 < extraout_EDX)) {
                      puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
                      local_30._4_4_ = (char *)0x5e7c65;
                      uVar8 = (**(code **)(*(int *)*puVar3 + 0x80))();
                      iVar14 = (int)local_30._4_4_ + 4;
                      local_30._4_4_ = (char *)0x5e7c76;
                      FUN_00407300(iVar14);
                      puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                      local_30._4_4_ = (char *)0x5e7c84;
                      uVar11 = (**(code **)(*(int *)*puVar3 + 0x90))();
                      local_30._4_4_ = (char *)0x5e7c8f;
                      FUN_005ecadc(uVar11,uVar8,&local_84);
                      iVar14 = (int)local_30._4_4_ + 8;
                      local_30._4_4_ = (char *)0x5e7c9d;
                      FUN_00407318(iVar14,local_84);
                      if (local_e == 0x28) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e7c9d) is written */
                        *local_30._4_4_ = '\x1b';
                        goto switchD_005e6fdc_default;
                      }
                      if (local_e == 0x2e) {
                        if ((*(int *)(local_30._4_4_ + 8) != 0) || ((param_7 & 1) == 0)) {
                          if (*(int *)(local_30._4_4_ + 8) != 0) goto switchD_005e6fdc_default;
                          *(undefined1 *)(local_8 + 0x20) = 0xe;
                          goto LAB_005e8bef;
                        }
                        local_30._4_4_ = (char *)0x5e7cd9;
                        iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
                        if (iVar14 != 0) {
                          iVar14 = iVar14 + 0x1c;
                        }
                        iVar7 = (int)local_30._4_4_ + 8;
                        local_30._4_4_ = (char *)0x5e7ced;
                        FUN_00407318(iVar7,iVar14);
                        puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                        local_30._4_4_ = (char *)0x5e7cfb;
                        uVar11 = (**(code **)(*(int *)*puVar3 + 0x90))();
                        puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
                        local_30._4_4_ = (char *)0x5e7d09;
                        FUN_005ecb80(uVar11,uVar8,*puVar3);
                        goto switchD_005e6fdc_default;
                      }
                      if (local_e == 0x5b) {
                        if ((*(int *)(local_30._4_4_ + 8) == 0) && ((param_7 & 1) != 0)) {
                          local_30._4_4_ = (char *)0x5e7d43;
                          iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,6);
                          if (iVar14 != 0) {
                            iVar14 = iVar14 + 0x1c;
                          }
                          iVar7 = (int)local_30._4_4_ + 8;
                          local_30._4_4_ = (char *)0x5e7d57;
                          FUN_00407318(iVar7,iVar14);
                          puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                          local_30._4_4_ = (char *)0x5e7d65;
                          uVar8 = (**(code **)(*(int *)*puVar3 + 0x90))();
                          puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
                          local_30._4_4_ = (char *)0x5e7d70;
                          FUN_005ec858(uVar8,*puVar3);
                        }
                        else if (*(int *)(local_30._4_4_ + 8) == 0) {
                          *(undefined1 *)(local_8 + 0x20) = 0xf;
                          goto LAB_005e8bef;
                        }
                        *local_30._4_4_ = '\x1a';
                        goto switchD_005e6fdc_default;
                      }
                      if (((param_7 & 2) == 0) || ((int)local_30 != 0)) {
                        if (((param_7 & 4) == 0) || ((int)local_30 != 0)) {
                          pcVar9 = local_30._4_4_ + 0x10;
                          local_30._4_4_ = (char *)0x5e7e1a;
                          uVar11 = (**(code **)(**(int **)pcVar9 + 0x90))();
                          local_30._4_4_ = (char *)0x5e7e28;
                          FUN_005ecadc(uVar11,uVar8,&local_8c);
                          iVar14 = (int)local_30._4_4_ + 8;
                          local_30._4_4_ = (char *)0x5e7e39;
                          FUN_00407318(iVar14,local_8c);
                        }
                        else {
                          pcVar9 = local_30._4_4_ + 0x10;
                          local_30._4_4_ = (char *)0x5e7deb;
                          uVar11 = (**(code **)(**(int **)pcVar9 + 0x90))();
                          local_30._4_4_ = (char *)0x5e7df9;
                          FUN_005ec89c(uVar11,uVar8,&local_88);
                          iVar14 = (int)local_30._4_4_ + 8;
                          local_30._4_4_ = (char *)0x5e7e0a;
                          FUN_00407318(iVar14,local_88);
                        }
                      }
                      else {
                        pcVar9 = local_30._4_4_ + 0x10;
                        local_30._4_4_ = (char *)0x5e7db6;
                        uVar11 = (**(code **)(**(int **)pcVar9 + 0x90))();
                        local_30._4_4_ = (char *)0x5e7dc1;
                        FUN_005ecb80(uVar11,uVar8,param_6);
                        iVar14 = (int)local_30._4_4_ + 8;
                        local_30._4_4_ = (char *)0x5e7dcf;
                        FUN_00407318(iVar14,param_6);
                      }
                      *local_30._4_4_ = '\x02';
                      break;
                    }
                  }
                  *(undefined1 *)(local_8 + 0x20) = 0x11;
                  iVar14 = (int)local_30._4_4_ + 4;
                  local_30._4_4_ = (char *)0x5e7c52;
                  FUN_00407300(iVar14);
                  goto LAB_005e8bef;
                }
                if (local_e == 0x28) {
                  if ((param_7 & 2) == 0) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e7f90;
                    iVar14 = (**(code **)(**(int **)pcVar9 + 0x90))();
                    local_30._4_4_ = (char *)(*(int *)(iVar14 + 8) + -1);
                    local_30._0_4_ = 0x5e7fa3;
                    uVar8 = (**(code **)(**(int **)(*(int *)(iVar14 + 8) + 0xf) + 0x90))();
                    iVar14 = (int)local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e7faf;
                    FUN_005ecadc(uVar8,iVar14,&local_98);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7fc0;
                    FUN_00407318(iVar14,local_98);
                  }
                  else {
                    pcVar9 = local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7fcd;
                    FUN_00407300(pcVar9);
                  }
                  *local_30._4_4_ = '\x1b';
                  goto switchD_005e6fdc_default;
                }
                if (local_e == 0x2e) {
                  if ((param_7 & 2) == 0) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e7ebb;
                    iVar14 = (**(code **)(**(int **)pcVar9 + 0x90))();
                    local_30._4_4_ = (char *)(*(int *)(iVar14 + 8) + -1);
                    local_30._0_4_ = 0x5e7ece;
                    uVar8 = (**(code **)(**(int **)(*(int *)(iVar14 + 8) + 0xf) + 0x90))();
                    iVar14 = (int)local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e7eda;
                    FUN_005ecadc(uVar8,iVar14,&local_90);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7eeb;
                    FUN_00407318(iVar14,local_90);
                  }
                  else {
                    local_30._4_4_ = (char *)0x5e7e7b;
                    iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
                    if (iVar14 != 0) {
                      iVar14 = iVar14 + 0x1c;
                    }
                    iVar7 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7e8f;
                    FUN_00407318(iVar7,iVar14);
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                    local_30._4_4_ = (char *)0x5e7e9d;
                    uVar8 = (**(code **)(*(int *)*puVar3 + 0x90))();
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
                    local_30._4_4_ = (char *)0x5e7ea8;
                    FUN_005ec858(uVar8,*puVar3);
                  }
                  goto switchD_005e6fdc_default;
                }
                if (local_e == 0x5b) {
                  if ((param_7 & 2) == 0) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e7f41;
                    iVar14 = (**(code **)(**(int **)pcVar9 + 0x90))();
                    local_30._4_4_ = (char *)(*(int *)(iVar14 + 8) + -1);
                    local_30._0_4_ = 0x5e7f54;
                    uVar8 = (**(code **)(**(int **)(*(int *)(iVar14 + 8) + 0xf) + 0x90))();
                    iVar14 = (int)local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e7f60;
                    FUN_005ecadc(uVar8,iVar14,&local_94);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7f71;
                    FUN_00407318(iVar14,local_94);
                  }
                  else {
                    local_30._4_4_ = (char *)0x5e7f04;
                    iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,6);
                    if (iVar14 != 0) {
                      iVar14 = iVar14 + 0x1c;
                    }
                    iVar7 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e7f18;
                    FUN_00407318(iVar7,iVar14);
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
                    local_30._4_4_ = (char *)0x5e7f26;
                    uVar8 = (**(code **)(*(int *)*puVar3 + 0x90))();
                    puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
                    local_30._4_4_ = (char *)0x5e7f31;
                    FUN_005ec858(uVar8,*puVar3);
                  }
                  *local_30._4_4_ = '\x1a';
                  goto switchD_005e6fdc_default;
                }
                if (((param_7 & 2) == 0) || ((int)local_30 != 0)) {
                  if (*(int *)(*(int *)(local_8 + 8) + 8) == 0) {
                    pcVar9 = local_30._4_4_ + 0x10;
                    local_30._4_4_ = (char *)0x5e8023;
                    iVar14 = (**(code **)(**(int **)pcVar9 + 0x90))();
                    local_30._4_4_ = (char *)(*(int *)(iVar14 + 8) + -1);
                    local_30._0_4_ = 0x5e8036;
                    uVar8 = (**(code **)(**(int **)(*(int *)(iVar14 + 8) + 0xf) + 0x90))();
                    iVar14 = (int)local_30._4_4_;
                    local_30._4_4_ = (char *)0x5e8042;
                    FUN_005ecadc(uVar8,iVar14,&local_9c);
                    iVar14 = (int)local_30._4_4_ + 8;
                    local_30._4_4_ = (char *)0x5e8053;
                    FUN_00407318(iVar14,local_9c);
                  }
                }
                else {
                  pcVar9 = local_30._4_4_ + 0x10;
                  local_30._4_4_ = (char *)0x5e7ff2;
                  uVar8 = (**(code **)(**(int **)pcVar9 + 0x90))();
                  local_30._4_4_ = (char *)0x5e7ffa;
                  FUN_005ec858(uVar8,param_6);
                  iVar14 = (int)local_30._4_4_ + 8;
                  local_30._4_4_ = (char *)0x5e8008;
                  FUN_00407318(iVar14,param_6);
                }
                *local_30._4_4_ = '\x02';
              }
              break;
            }
          }
          local_30._4_4_ = (char *)0x5e81ba;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
          goto switchD_005e6fdc_default;
        }
        if (local_e < 0x100) {
          local_30._0_4_ = 0x5e785e;
          local_30._4_4_ = (char *)((int)register0x00000010 + -4);
          cVar4 = FUN_005e6e94((byte)local_e);
          if (cVar4 != '\0') {
            if (param_9 != '\0') {
              *(undefined1 *)(local_8 + 0x20) = 0xc;
              goto LAB_005e8bef;
            }
            local_30._4_4_ = (char *)0x5e7873;
            thunk_FUN_005ecd35(*(undefined4 *)(local_8 + 8));
            local_30._4_4_ = (char *)0x5e7883;
            FUN_00405b38(&local_48,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
            local_30._4_4_ = (char *)0x5e7892;
            iVar14 = FUN_005e91d4(PTR_PTR_005e5740,1,local_48);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e78a6;
            FUN_00407318(iVar7,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e78a7) is written */
            local_30._4_4_[1] = '\x02';
                    /* WARNING (jumptable): Read-only address (ram,0x005e78a6) is written */
            *local_30._4_4_ = '\0';
            break;
          }
        }
        if (local_e == 0x5c) {
          local_30._4_4_[1] = '\n';
          *local_30._4_4_ = '\t';
        }
        else {
          local_30._4_4_ = (char *)0x5e78ed;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        }
        goto switchD_005e6fdc_default;
      case '\v':
        if ((0xff < local_e) ||
           (((9 < (byte)((byte)local_e - 0x30) && (5 < (byte)((byte)local_e + 0xbf))) &&
            (5 < (byte)((byte)local_e + 0x9f))))) {
          *(undefined1 *)(local_8 + 0x20) = 0xc;
          goto LAB_005e8bef;
        }
        local_30._4_4_ = (char *)0x5e831d;
        uVar5 = FUN_005e6e7c(local_e);
        *(short *)(local_8 + 0x22) =
             *(short *)(local_8 + 0x22) +
             ((uVar5 & 0xff) << (('\x03' - (char)*(undefined4 *)(local_8 + 0x18)) * '\x04' & 0x1fU))
        ;
        *(int *)(local_8 + 0x18) = *(int *)(local_8 + 0x18) + 1;
        if (*(int *)(local_8 + 0x18) == 4) {
          local_30._4_4_ = (char *)0x5e835c;
          (**(code **)**(undefined4 **)(local_8 + 8))
                    (*(undefined4 **)(local_8 + 8),local_8 + 0x22,1);
                    /* WARNING (jumptable): Read-only address (ram,0x005e835c) is written */
          *local_30._4_4_ = local_30._4_4_[1];
        }
        goto switchD_005e6fdc_default;
      case '\f':
        if ((0xff < local_e) ||
           (((9 < (byte)((byte)local_e - 0x30) && (5 < (byte)((byte)local_e + 0xbf))) &&
            (5 < (byte)((byte)local_e + 0x9f))))) {
          *(undefined1 *)(local_8 + 0x20) = 0xc;
          goto LAB_005e8bef;
        }
        local_30._4_4_ = (char *)0x5e839d;
        uVar5 = FUN_005e6e7c(local_e);
        *(short *)(local_8 + 0x22) =
             *(short *)(local_8 + 0x22) +
             ((uVar5 & 0xff) << (('\x01' - (char)*(undefined4 *)(local_8 + 0x18)) * '\x04' & 0x1fU))
        ;
        *(int *)(local_8 + 0x18) = *(int *)(local_8 + 0x18) + 1;
        if (*(int *)(local_8 + 0x18) == 2) {
          local_30._4_4_ = (char *)0x5e83dc;
          (**(code **)**(undefined4 **)(local_8 + 8))
                    (*(undefined4 **)(local_8 + 8),local_8 + 0x22,1);
                    /* WARNING (jumptable): Read-only address (ram,0x005e83dc) is written */
          *local_30._4_4_ = local_30._4_4_[1];
        }
        goto switchD_005e6fdc_default;
      case '\r':
        local_30._4_4_ = (char *)0x5e8408;
        (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        local_30._4_4_ = (char *)0x5e8418;
        uVar8 = FUN_005e6e8c(*(int *)(local_8 + 0x18) + 1,4);
        local_30._4_4_ = (char *)0x5e842c;
        iVar14 = FUN_005e591c(u_true_005e8d64,*(undefined4 *)(*(int *)(local_8 + 8) + 4),uVar8);
        if (iVar14 == 0) {
          if (*(int *)(local_8 + 0x18) == 4) {
            if (((0xff < local_e) ||
                ((((byte)local_e != '.' && (0x19 < (byte)((byte)local_e + 0xbf))) &&
                 (((byte)local_e != '_' && (0x19 < (byte)((byte)local_e + 0x9f))))))) &&
               (local_e < 0x100)) {
              local_30._4_4_ = (char *)0x5e8482;
              iVar14 = FUN_005e5dc8(PTR_PTR_005e5740,1,1);
              if (iVar14 != 0) {
                iVar14 = iVar14 + 0x1c;
              }
              iVar7 = (int)local_30._4_4_ + 8;
              local_30._4_4_ = (char *)0x5e8496;
              FUN_00407318(iVar7,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e8497) is written */
              local_30._4_4_[1] = '\x02';
                    /* WARNING (jumptable): Read-only address (ram,0x005e8496) is written */
              *local_30._4_4_ = '\0';
              break;
            }
                    /* WARNING (jumptable): Read-only address (ram,0x005e842c) is written */
            *local_30._4_4_ = '\n';
          }
        }
        else {
          local_30._4_4_ = (char *)0x5e84b8;
          uVar8 = FUN_005e6e8c(*(int *)(local_8 + 0x18) + 1,5);
          local_30._4_4_ = (char *)0x5e84cc;
          iVar14 = FUN_005e591c(u_false_005e8d70,*(undefined4 *)(*(int *)(local_8 + 8) + 4),uVar8);
          if (iVar14 != 0) {
                    /* WARNING (jumptable): Read-only address (ram,0x005e84cc) is written */
            *local_30._4_4_ = '\n';
            *(undefined2 *)(*(int *)(*(int *)(local_8 + 8) + 4) + *(int *)(local_8 + 0x18) * 2) = 0;
            piVar2 = (int *)(*(int *)(local_8 + 8) + 8);
            *piVar2 = *piVar2 + -1;
            break;
          }
          if (*(int *)(local_8 + 0x18) == 5) {
            if (((0xff < local_e) ||
                (((((byte)local_e != '.' && (0x19 < (byte)((byte)local_e + 0xbf))) &&
                  ((byte)local_e != '_')) && (0x19 < (byte)((byte)local_e + 0x9f))))) &&
               (local_e < 0x100)) {
              local_30._4_4_ = (char *)0x5e851f;
              iVar14 = FUN_005e5dc8(PTR_PTR_005e5740,1,0);
              if (iVar14 != 0) {
                iVar14 = iVar14 + 0x1c;
              }
              iVar7 = (int)local_30._4_4_ + 8;
              local_30._4_4_ = (char *)0x5e8533;
              FUN_00407318(iVar7,iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e8534) is written */
              local_30._4_4_[1] = '\x02';
                    /* WARNING (jumptable): Read-only address (ram,0x005e8533) is written */
              *local_30._4_4_ = '\0';
              break;
            }
                    /* WARNING (jumptable): Read-only address (ram,0x005e84cc) is written */
            *local_30._4_4_ = '\n';
          }
        }
        *(int *)(local_8 + 0x18) = *(int *)(local_8 + 0x18) + 1;
        goto switchD_005e6fdc_default;
      case '\x0e':
        if ((local_e < 0x100) &&
           (((((byte)local_e == 0x2b || ((byte)((byte)local_e - 0x2d) < 2)) ||
             ((byte)((byte)local_e - 0x30) < 10)) ||
            (((byte)local_e == 0x45 || ((byte)local_e == 0x65)))))) {
          local_30._4_4_ = (char *)0x5e85b0;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
          if (local_e < 0x100) {
            if (local_e == 0x2e) {
              *(undefined4 *)(local_8 + 0x10) = 1;
              *(undefined4 *)(local_8 + 0x14) = 0;
            }
            else if ((ushort)(local_e - 0x30) < 10) {
              if (((*(int *)(local_8 + 0x10) == 1) && (-1 < *(int *)(local_8 + 0x14))) &&
                 (*(int *)(local_8 + 0x14) = *(int *)(local_8 + 0x14) + 1,
                 4 < *(int *)(local_8 + 0x14))) {
                *(undefined4 *)(local_8 + 0x14) = 0xffffffff;
              }
            }
            else if ((local_e == 0x45) || (local_e == 0x65)) {
              *(undefined4 *)(local_8 + 0x10) = 1;
              *(undefined4 *)(local_8 + 0x14) = 0xffffffff;
            }
          }
          goto switchD_005e6fdc_default;
        }
        if (*(int *)(local_8 + 0x10) == 0) {
          local_30._4_4_ = (char *)0x5e8663;
          FUN_00405504(&local_a0,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
          local_30._4_4_ = (char *)0x5e8671;
          iVar14 = FUN_00406634(local_a0,&local_28);
          local_30._4_4_ = (char *)0x5e8681;
          cVar4 = FUN_005e5b38(param_8,6);
          if (cVar4 == '\0') {
            local_34 = (short *)0x5e873a;
            local_30._0_4_ = iVar14;
            local_30._4_4_ = (char *)extraout_EDX_00;
            iVar14 = FUN_005e5e10(PTR_PTR_005e5740,1);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e874e;
            FUN_00407318(iVar7,iVar14);
          }
          else if (((param_7 & 2) == 0) || ((int)local_30 != 0)) {
            if (((param_7 & 4) == 0) || ((int)local_30 != 0)) {
              local_30._4_4_ = (char *)0x5e8704;
              uVar8 = (**(code **)(*param_8 + 0x90))();
              local_30._4_4_ = (char *)0x5e8712;
              FUN_005ecadc(uVar8,iVar14,&local_a8);
              iVar14 = (int)local_30._4_4_ + 8;
              local_30._4_4_ = (char *)0x5e8723;
              FUN_00407318(iVar14,local_a8);
            }
            else {
              local_30._4_4_ = (char *)0x5e86d5;
              uVar8 = (**(code **)(*param_8 + 0x90))();
              local_30._4_4_ = (char *)0x5e86e3;
              FUN_005ec89c(uVar8,iVar14,&local_a4);
              iVar14 = (int)local_30._4_4_ + 8;
              local_30._4_4_ = (char *)0x5e86f4;
              FUN_00407318(iVar14,local_a4);
            }
          }
          else {
            local_30._4_4_ = (char *)0x5e86a0;
            uVar8 = (**(code **)(*param_8 + 0x90))();
            local_30._4_4_ = (char *)0x5e86ab;
            FUN_005ecb80(uVar8,iVar14,param_6);
            iVar14 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e86b9;
            FUN_00407318(iVar14,param_6);
          }
        }
        else {
          if (*(int *)(local_8 + 0x10) == 0) {
            *(undefined1 *)(local_8 + 0x20) = 7;
            goto LAB_005e8bef;
          }
          if (*(int *)(local_8 + 0x14) < 0) {
            local_30._4_4_ = (char *)0x5e888a;
            FUN_00405504(&local_b0,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
            local_30._4_4_ = (char *)0x5e8898;
            FUN_00403de8(local_b0,&local_28);
            local_24 = (double)in_ST0;
            local_34 = (short *)0x5e88ae;
            fVar17 = in_ST7;
            local_30 = local_24;
            iVar14 = FUN_005e5e5c(PTR_PTR_005e5740,1);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e88c2;
            FUN_00407318(iVar7,iVar14);
            in_ST0 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = in_ST7;
            in_ST7 = fVar17;
          }
          else {
            for (local_34 = *(short **)(*(int *)(local_8 + 8) + 4); *local_34 != 0x2e;
                local_34 = local_34 + 1) {
            }
            iVar14 = *(int *)(local_8 + 0x14);
            if (-1 < iVar14 + -1) {
              local_28 = 0;
              do {
                *local_34 = local_34[1];
                local_34 = local_34 + 1;
                local_28 = local_28 + 1;
                iVar14 = iVar14 + -1;
              } while (iVar14 != 0);
            }
            *local_34 = 0;
            local_30._4_4_ = (char *)0x5e87c5;
            FUN_00405504(&local_ac,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
            local_30._4_4_ = (char *)0x5e87d3;
            iVar7 = FUN_00406634(local_ac,&local_28);
            iVar14 = *(int *)(local_8 + 0x14);
            if (iVar14 == 0) {
              local_30._4_4_ = (char *)0x0;
              local_30._0_4_ = 10000;
              local_34 = (short *)0x5e87ff;
              local_30._0_4_ = FUN_004063fc(iVar7,extraout_EDX_01);
              local_30._4_4_ = (char *)extraout_EDX_02;
            }
            else if (iVar14 == 1) {
              local_30._4_4_ = (char *)0x0;
              local_30._0_4_ = 1000;
              local_34 = (short *)0x5e8819;
              local_30._0_4_ = FUN_004063fc(iVar7,extraout_EDX_01);
              local_30._4_4_ = (char *)extraout_EDX_03;
            }
            else if (iVar14 == 2) {
              local_30._4_4_ = (char *)0x0;
              local_30._0_4_ = 100;
              local_34 = (short *)0x5e8830;
              local_30._0_4_ = FUN_004063fc(iVar7,extraout_EDX_01);
              local_30._4_4_ = (char *)extraout_EDX_04;
            }
            else {
              local_30._0_4_ = iVar7;
              local_30._4_4_ = (char *)extraout_EDX_01;
              if (iVar14 == 3) {
                local_30._4_4_ = (char *)0x0;
                local_30._0_4_ = 10;
                local_34 = (short *)0x5e8847;
                local_30._0_4_ = FUN_004063fc(iVar7,extraout_EDX_01);
                local_30._4_4_ = (char *)extraout_EDX_05;
              }
            }
            local_34 = (short *)0x5e8861;
            iVar14 = FUN_005e5ea8(PTR_PTR_005e5740,1);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 8;
            local_30._4_4_ = (char *)0x5e8875;
            FUN_00407318(iVar7,iVar14);
          }
        }
        local_30._4_4_[1] = '\x02';
        *local_30._4_4_ = '\0';
        break;
      case '\x0f':
        if (local_e == 0x5d) {
          local_30._4_4_[1] = '\x02';
          *local_30._4_4_ = '\0';
          goto switchD_005e6fdc_default;
        }
        if (0x1e < *(int *)(local_8 + 0xc)) {
          *(undefined1 *)(local_8 + 0x20) = 2;
          goto LAB_005e8bef;
        }
        *local_30._4_4_ = '\x10';
        *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + 1;
        local_30._4_4_ = (char *)0x5e8924;
        FUN_005ed0d8(local_8,*(undefined4 *)(local_8 + 0xc));
        local_30._4_4_ = (char *)(local_8 + *(int *)(local_8 + 0xc) * 0x18 + 0x28);
        break;
      case '\x10':
        pcVar9 = local_30._4_4_ + 8;
        local_30._4_4_ = (char *)0x5e8948;
        uVar8 = (**(code **)(**(int **)pcVar9 + 0x90))();
        local_30._4_4_ = (char *)0x5e8950;
        FUN_005ec858(uVar8,local_c);
                    /* WARNING (jumptable): Read-only address (ram,0x005e8951) is written */
        local_30._4_4_[1] = '\x11';
                    /* WARNING (jumptable): Read-only address (ram,0x005e8950) is written */
        *local_30._4_4_ = '\0';
        break;
      case '\x11':
        if (local_e == 0x5d) {
          local_30._4_4_[1] = '\x02';
          *local_30._4_4_ = '\0';
          goto switchD_005e6fdc_default;
        }
        if (local_e != 0x2c) {
          *(undefined1 *)(local_8 + 0x20) = 8;
          goto LAB_005e8bef;
        }
        local_30._4_4_[1] = '\x0f';
        *local_30._4_4_ = '\0';
        goto switchD_005e6fdc_default;
      case '\x12':
        if (local_e == 0x7d) {
          local_30._4_4_[1] = '\x02';
          *local_30._4_4_ = '\0';
          goto switchD_005e6fdc_default;
        }
        if ((local_e < 0x100) && (((byte)local_e == 0x22 || ((byte)local_e == 0x27)))) {
          *(ushort *)(local_8 + 0x24) = local_e;
          local_30._4_4_ = (char *)0x5e89df;
          (**(code **)(**(int **)(local_8 + 8) + 8))();
                    /* WARNING (jumptable): Read-only address (ram,0x005e89df) is written */
          *local_30._4_4_ = '\x13';
          goto switchD_005e6fdc_default;
        }
        if (local_e < 0x100) {
          bVar16 = (byte)local_e < 0x7f;
          if ((byte)local_e < 0x80) {
            bVar16 = ((byte)(&DAT_005e8d54)[(int)(uint)(byte)local_e >> 3] >> ((byte)local_e & 7) &
                     1) != 0;
          }
          if (bVar16 || param_9 != '\0') {
            *(undefined1 *)(local_8 + 0x20) = 9;
            goto LAB_005e8bef;
          }
        }
        *local_30._4_4_ = '\x14';
        local_30._4_4_ = (char *)0x5e8a1d;
        (**(code **)(**(int **)(local_8 + 8) + 8))();
        break;
      case '\x13':
        if (*(ushort *)(local_8 + 0x24) == local_e) {
          pcVar9 = local_30._4_4_ + 0xc;
          local_30._4_4_ = (char *)0x5e8a4c;
          FUN_00405b38(pcVar9,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                    /* WARNING (jumptable): Read-only address (ram,0x005e8a4d) is written */
          local_30._4_4_[1] = '\x15';
                    /* WARNING (jumptable): Read-only address (ram,0x005e8a4c) is written */
          *local_30._4_4_ = '\0';
        }
        else if (local_e == 0x5c) {
          local_30._4_4_[1] = '\x13';
          *local_30._4_4_ = '\t';
        }
        else {
          local_30._4_4_ = (char *)0x5e8a88;
          (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
        }
        goto switchD_005e6fdc_default;
      case '\x14':
        if ((0xff < local_e) || (((byte)local_e != 0 && ((byte)local_e != 0x3a)))) {
          if (local_e == 0x5c) {
            local_30._4_4_[1] = '\x14';
            *local_30._4_4_ = '\t';
          }
          else {
            local_30._4_4_ = (char *)0x5e8aef;
            (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
          }
          goto switchD_005e6fdc_default;
        }
        pcVar9 = local_30._4_4_ + 0xc;
        local_30._4_4_ = (char *)0x5e8ab3;
        FUN_00405b38(pcVar9,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
                    /* WARNING (jumptable): Read-only address (ram,0x005e8ab4) is written */
        local_30._4_4_[1] = '\x15';
                    /* WARNING (jumptable): Read-only address (ram,0x005e8ab3) is written */
        *local_30._4_4_ = '\0';
        break;
      case '\x15':
        if (local_e != 0x3a) {
          *(undefined1 *)(local_8 + 0x20) = 10;
          goto LAB_005e8bef;
        }
        local_30._4_4_[1] = '\x16';
        *local_30._4_4_ = '\0';
        goto switchD_005e6fdc_default;
      case '\x16':
        if (0x1e < *(int *)(local_8 + 0xc)) {
          *(undefined1 *)(local_8 + 0x20) = 2;
          goto LAB_005e8bef;
        }
        *local_30._4_4_ = '\x17';
        *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + 1;
        local_30._4_4_ = (char *)0x5e8b42;
        FUN_005ed0d8(local_8,*(undefined4 *)(local_8 + 0xc));
        local_30._4_4_ = (char *)(local_8 + *(int *)(local_8 + 0xc) * 0x18 + 0x28);
        break;
      case '\x17':
        pcVar9 = local_30._4_4_ + 8;
        local_30._4_4_ = (char *)0x5e8b66;
        uVar8 = (**(code **)(**(int **)pcVar9 + 0x94))();
        puVar3 = (undefined4 *)((int)local_30._4_4_ + 0xc);
        local_30._4_4_ = (char *)0x5e8b74;
        FUN_005eddb4(uVar8,*puVar3,local_c);
        iVar14 = (int)local_30._4_4_ + 0xc;
        local_30._4_4_ = (char *)0x5e8b7f;
        FUN_004059e8(iVar14);
                    /* WARNING (jumptable): Read-only address (ram,0x005e8b80) is written */
        local_30._4_4_[1] = '\x18';
                    /* WARNING (jumptable): Read-only address (ram,0x005e8b7f) is written */
        *local_30._4_4_ = '\0';
        break;
      case '\x18':
        if (local_e == 0x7d) {
          local_30._4_4_[1] = '\x02';
          *local_30._4_4_ = '\0';
          goto switchD_005e6fdc_default;
        }
        if (local_e != 0x2c) {
          *(undefined1 *)(local_8 + 0x20) = 0xb;
          goto LAB_005e8bef;
        }
        local_30._4_4_[1] = '\x12';
        *local_30._4_4_ = '\0';
        goto switchD_005e6fdc_default;
      case '\x19':
        if ((*(int *)(local_30._4_4_ + 8) == 0) && ((param_7 & 1) != 0)) {
          local_30._4_4_ = (char *)0x5e7543;
          iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,5);
          if (iVar14 != 0) {
            iVar14 = iVar14 + 0x1c;
          }
          iVar7 = (int)local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e7557;
          FUN_00407318(iVar7,iVar14);
          puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
          local_30._4_4_ = (char *)0x5e7565;
          local_30._4_4_ = (char *)(**(code **)(*(int *)*puVar3 + 0x94))();
          local_30._0_4_ = 0x5e7576;
          FUN_00405b38(&local_3c,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
          iVar14 = (int)local_30._4_4_;
          puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
          local_30._4_4_ = (char *)0x5e7585;
          FUN_005eddb4(iVar14,local_3c,*puVar3);
        }
        else {
          pcVar9 = local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e7594;
          cVar4 = FUN_005e5b38(*(undefined4 *)pcVar9,5);
          if (cVar4 == '\0') {
            *(undefined1 *)(local_8 + 0x20) = 0xe;
            goto LAB_005e8bef;
          }
        }
        local_30._4_4_ = (char *)0x5e75ad;
        (**(code **)(**(int **)(local_8 + 8) + 8))();
                    /* WARNING (jumptable): Read-only address (ram,0x005e75ad) is written */
        *local_30._4_4_ = '\n';
        break;
      case '\x1a':
        if ((*(int *)(local_30._4_4_ + 8) == 0) && ((param_7 & 1) != 0)) {
          local_30._4_4_ = (char *)0x5e75d5;
          iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,6);
          if (iVar14 != 0) {
            iVar14 = iVar14 + 0x1c;
          }
          iVar7 = (int)local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e75e9;
          FUN_00407318(iVar7,iVar14);
          puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
          local_30._4_4_ = (char *)0x5e75f7;
          local_30._4_4_ = (char *)(**(code **)(*(int *)*puVar3 + 0x94))();
          local_30._0_4_ = 0x5e7608;
          FUN_00405b38(&local_40,*(undefined4 *)(*(int *)(local_8 + 8) + 4));
          iVar14 = (int)local_30._4_4_;
          puVar3 = (undefined4 *)((int)local_30._4_4_ + 8);
          local_30._4_4_ = (char *)0x5e7617;
          FUN_005eddb4(iVar14,local_40,*puVar3);
        }
        else {
          pcVar9 = local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e7626;
          cVar4 = FUN_005e5b38(*(undefined4 *)pcVar9,6);
          if (cVar4 == '\0') {
            *(undefined1 *)(local_8 + 0x20) = 0xf;
            goto LAB_005e8bef;
          }
        }
        local_30._4_4_ = (char *)0x5e763f;
        (**(code **)(**(int **)(local_8 + 8) + 8))();
                    /* WARNING (jumptable): Read-only address (ram,0x005e763f) is written */
        *local_30._4_4_ = '\x1c';
        break;
      case '\x1b':
        pcVar9 = local_30._4_4_ + 8;
        local_30._4_4_ = (char *)0x5e7657;
        cVar4 = FUN_005e5b38(*(undefined4 *)pcVar9,8);
        if (cVar4 != '\0') {
          pcVar9 = local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e7669;
          iVar14 = (**(code **)(**(int **)pcVar9 + 0x98))();
          if (iVar14 != 0) {
            local_30._4_4_ = (char *)0x5e7677;
            (**(code **)(**(int **)(local_8 + 8) + 8))();
            local_30._4_4_ = (char *)0x5e7685;
            iVar14 = FUN_005e5d38(PTR_PTR_005e5740,1,6);
            if (iVar14 != 0) {
              iVar14 = iVar14 + 0x1c;
            }
            iVar7 = (int)local_30._4_4_ + 4;
            local_30._4_4_ = (char *)0x5e7699;
            FUN_00407318(iVar7,iVar14);
            *local_30._4_4_ = '\x1e';
            break;
          }
        }
        *(undefined1 *)(local_8 + 0x20) = 0x10;
        goto LAB_005e8bef;
      case '\x1c':
        if (local_e == 0x5d) {
          *local_30._4_4_ = '\n';
          goto switchD_005e6fdc_default;
        }
        if (0x1e < *(int *)(local_8 + 0xc)) {
          *(undefined1 *)(local_8 + 0x20) = 2;
          goto LAB_005e8bef;
        }
        local_30._0_4_ = (int)local_30 + 1;
        *local_30._4_4_ = '\x1d';
        *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + 1;
        local_30._4_4_ = (char *)0x5e77ef;
        FUN_005ed0d8(local_8,*(undefined4 *)(local_8 + 0xc));
        local_30._4_4_ = (char *)(local_8 + *(int *)(local_8 + 0xc) * 0x18 + 0x28);
        break;
      case '\x1d':
        local_30._0_4_ = (int)local_30 + -1;
        pcVar9 = local_30._4_4_ + 4;
        local_30._4_4_ = (char *)0x5e7816;
        FUN_00407318(pcVar9,local_c);
        local_30._4_4_ = (char *)0x5e7820;
        (**(code **)(**(int **)(local_8 + 8) + 8))();
                    /* WARNING (jumptable): Read-only address (ram,0x005e7821) is written */
        local_30._4_4_[1] = '\n';
                    /* WARNING (jumptable): Read-only address (ram,0x005e7820) is written */
        *local_30._4_4_ = '\0';
        if (local_e == 0x5d) goto switchD_005e6fdc_default;
        *(undefined1 *)(local_8 + 0x20) = 0xf;
        goto LAB_005e8bef;
      case '\x1e':
        if (local_e == 0x29) {
          *local_30._4_4_ = '\n';
          goto switchD_005e6fdc_default;
        }
        if (0x1e < *(int *)(local_8 + 0xc)) {
          *(undefined1 *)(local_8 + 0x20) = 2;
          goto LAB_005e8bef;
        }
        local_30._0_4_ = (int)local_30 + 1;
        *local_30._4_4_ = '\x1f';
        *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + 1;
        local_30._4_4_ = (char *)0x5e76f1;
        FUN_005ed0d8(local_8,*(undefined4 *)(local_8 + 0xc));
        local_30._4_4_ = (char *)(local_8 + *(int *)(local_8 + 0xc) * 0x18 + 0x28);
        break;
      case '\x1f':
        pcVar9 = local_30._4_4_ + 4;
        local_30._4_4_ = (char *)0x5e7715;
        uVar8 = (**(code **)(**(int **)pcVar9 + 0x90))();
        local_30._4_4_ = (char *)0x5e771d;
        FUN_005ec858(uVar8,local_c);
        if (local_e == 0x29) {
          pcVar9 = local_30._4_4_ + 4;
          local_30._4_4_ = (char *)0x5e7757;
          iVar14 = (**(code **)(**(int **)pcVar9 + 0x90))();
          if (*(int *)(iVar14 + 8) == 1) {
            puVar3 = (undefined4 *)((int)local_30._4_4_ + 4);
            local_30._4_4_ = (char *)0x5e776b;
            uVar8 = (**(code **)(*(int *)*puVar3 + 0x90))();
            local_30._4_4_ = (char *)0x5e7775;
            FUN_005ecadc(uVar8,0,&local_44);
            iVar14 = (int)local_30._4_4_ + 4;
            local_30._4_4_ = (char *)0x5e7783;
            FUN_00407318(iVar14,local_44);
          }
          local_30._0_4_ = (int)local_30 + -1;
          local_30._4_4_ = (char *)0x5e7790;
          (**(code **)(**(int **)(local_8 + 8) + 8))();
                    /* WARNING (jumptable): Read-only address (ram,0x005e7791) is written */
          local_30._4_4_[1] = '\n';
                    /* WARNING (jumptable): Read-only address (ram,0x005e7790) is written */
          *local_30._4_4_ = '\0';
        }
        else {
          if (local_e != 0x2c) {
            *(undefined1 *)(local_8 + 0x20) = 0x10;
            goto LAB_005e8bef;
          }
          local_30._4_4_ = (char *)0x5e7737;
          (**(code **)(**(int **)(local_8 + 8) + 8))();
                    /* WARNING (jumptable): Read-only address (ram,0x005e7738) is written */
          local_30._4_4_[1] = '\x1e';
                    /* WARNING (jumptable): Read-only address (ram,0x005e7737) is written */
          *local_30._4_4_ = '\0';
        }
      default:
        goto switchD_005e6fdc_default;
      }
    } while( true );
  }
  if (((*(int *)(local_8 + 0xc) == 0) && (*local_30._4_4_ == '\0')) && (local_30._4_4_[1] == '\x02')
     ) {
    *(undefined1 *)(local_8 + 0x20) = 0;
  }
  else {
    *(undefined1 *)(local_8 + 0x20) = 1;
  }
  goto LAB_005e8bef;
switchD_005e6fdc_caseD_4:
  if (local_e == 0x2a) {
    *local_30._4_4_ = '\x05';
  }
  else {
    if (local_e != 0x2f) {
      *(undefined1 *)(local_8 + 0x20) = 0xd;
      goto LAB_005e8bef;
    }
    *local_30._4_4_ = '\x06';
  }
  local_30._4_4_ = (char *)0x5e742b;
  (**(code **)**(undefined4 **)(local_8 + 8))(*(undefined4 **)(local_8 + 8),&local_e,1);
switchD_005e6fdc_default:
  puVar15 = puVar15 + 1;
  *(int *)(local_8 + 0x1c) = *(int *)(local_8 + 0x1c) + 1;
  if (local_e == 0) goto code_r0x005e8bd8;
  goto LAB_005e6f57;
code_r0x005e8bd8:
  if ((*local_30._4_4_ != '\x02') && (local_30._4_4_[1] != '\x02')) {
    *(undefined1 *)(local_8 + 0x20) = 3;
  }
LAB_005e8bef:
  if (*(char *)(local_8 + 0x20) == '\0') {
    if ((param_7 & 8) != 0) {
      pcVar9 = local_30._4_4_ + 8;
      local_30._4_4_ = (char *)0x5e8c0b;
      cVar4 = FUN_005e5b38(*(undefined4 *)pcVar9,8);
      if (cVar4 != '\0') {
        pcVar9 = local_30._4_4_ + 8;
        local_30._4_4_ = (char *)0x5e8c1d;
        iVar14 = (**(code **)(**(int **)pcVar9 + 0x98))();
        if (iVar14 != 0) {
          pcVar9 = local_30._4_4_ + 8;
          local_30._4_4_ = (char *)0x5e8c2f;
          pcVar13 = (code *)(**(code **)(**(int **)pcVar9 + 0x98))();
          puVar3 = (undefined4 *)((int)local_30._4_4_ + 0x10);
          local_30._4_4_ = (char *)0x5e8c40;
          (*pcVar13)(*puVar3,param_6,param_4);
          goto LAB_005e8c5a;
        }
      }
    }
    pcVar9 = local_30._4_4_ + 8;
    local_30._4_4_ = (char *)0x5e8c50;
    FUN_00407318(param_4,*(undefined4 *)pcVar9);
  }
  else {
    local_30._4_4_ = (char *)0x5e8c5a;
    FUN_00407300(param_4);
  }
LAB_005e8c5a:
  uVar8 = local_24._4_4_;
  *in_FS_OFFSET = local_28;
  local_24 = 6.798018930448056e-307;
  FUN_00405300(&local_b0,2,uVar8);
  local_24._0_4_ = 0x5e8c8d;
  FUN_00405f54(&local_a8,PTR_DAT_005e53f8,2);
  local_24._0_4_ = 0x5e8c98;
  FUN_004052dc(&local_a0);
  local_24._0_4_ = 0x5e8cae;
  FUN_00405f54(&local_9c,PTR_DAT_005e53f8,7);
  local_24._0_4_ = 0x5e8cb6;
  FUN_004059e8(&local_80);
  local_24._0_4_ = 0x5e8cbe;
  FUN_00407300(&local_7c);
  local_24._0_4_ = 0x5e8ccb;
  FUN_00405a00(&local_78,2);
  local_24._0_4_ = 0x5e8cd3;
  FUN_00407300(&local_70);
  local_24._0_4_ = 0x5e8ce0;
  FUN_00405a00(&local_6c,2);
  local_24._0_4_ = 0x5e8ce8;
  FUN_00407300(&local_64);
  local_24._0_4_ = 0x5e8cf0;
  FUN_004059e8(&local_60);
  local_24._0_4_ = 0x5e8cf8;
  FUN_00407300(&local_5c);
  local_24._0_4_ = 0x5e8d00;
  FUN_004059e8(&local_58);
  local_24._0_4_ = 0x5e8d08;
  FUN_00407300(&local_54);
  local_24._0_4_ = 0x5e8d10;
  FUN_004059e8(&local_50);
  local_24._0_4_ = 0x5e8d18;
  FUN_00407300(&local_4c);
  local_24._0_4_ = 0x5e8d20;
  FUN_004059e8(&local_48);
  local_24._0_4_ = 0x5e8d28;
  FUN_00407300(&local_44);
  local_24._0_4_ = 0x5e8d35;
  FUN_00405a00(&local_40,3);
  local_24 = (double)CONCAT44(local_24._4_4_,0x5e8d3d);
  FUN_00407300(&local_c);
  return;
}

