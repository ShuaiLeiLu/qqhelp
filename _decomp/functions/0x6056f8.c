// rea decompile_all
// name: FUN_006056f8
// address: 0x6056f8
// body: available
// range: 0x6056f8-0x60574f inclusive
// range: 0x606386-0x6063c7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006056f8(undefined4 *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 local_4c;
  uint uStack_48;
  uint local_44;
  byte *local_40;
  uint local_3c;
  uint local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int iStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  local_40 = (byte *)*param_2;
  local_3c = param_2[1];
  local_44 = param_1[8];
  uVar7 = param_1[7];
  local_38 = param_1[0xd];
  local_4c = param_3;
  if (local_38 < (uint)param_1[0xc]) {
    uVar6 = (param_1[0xc] - local_38) - 1;
  }
  else {
    uVar6 = param_1[0xb] - local_38;
  }
  do {
    switch(*param_1) {
    case 0:
      for (; uVar7 < 3; uVar7 = uVar7 + 8) {
        if (local_3c == 0) {
          param_1[8] = local_44;
          param_1[7] = uVar7;
          param_2[1] = 0;
          param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
          *param_2 = (int)local_40;
          param_1[0xd] = local_38;
          FUN_00606d1c(param_1,param_2,local_4c);
          return;
        }
        local_4c = 0;
        local_3c = local_3c - 1;
        local_44 = local_44 | (uint)*local_40 << ((byte)uVar7 & 0x1f);
        local_40 = local_40 + 1;
      }
      param_1[6] = local_44 & 1;
      uVar3 = (local_44 & 7) >> 1;
      if (uVar3 == 0) {
        uVar3 = uVar7 - 3 & 7;
        local_44 = (local_44 >> 3) >> (sbyte)uVar3;
        uVar7 = (uVar7 - 3) - uVar3;
        *param_1 = 1;
      }
      else if (uVar3 == 1) {
        FUN_006054a4(&uStack_34,&uStack_30,&uStack_2c,param_2,&uStack_28);
        uVar5 = FUN_00606428(uStack_34,uStack_30,uStack_2c,param_2,uStack_28);
        param_1[1] = uVar5;
        if (param_1[1] == 0) {
          param_1[8] = local_44;
          param_1[7] = uVar7;
          param_2[1] = local_3c;
          param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
          *param_2 = (int)local_40;
          param_1[0xd] = local_38;
          FUN_00606d1c(param_1,param_2,0xfffffffc);
          return;
        }
        local_44 = local_44 >> 3;
        uVar7 = uVar7 - 3;
        *param_1 = 6;
      }
      else if (uVar3 == 2) {
        local_44 = local_44 >> 3;
        uVar7 = uVar7 - 3;
        *param_1 = 3;
      }
      else if (uVar3 == 3) {
        *param_1 = 9;
        param_2[6] = (int)s_invalid_block_type_007852ac;
        param_1[8] = local_44 >> 3;
        param_1[7] = uVar7 - 3;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,0xfffffffd);
        return;
      }
      break;
    case 1:
      for (; uVar7 < 0x20; uVar7 = uVar7 + 8) {
        if (local_3c == 0) {
          param_1[8] = local_44;
          param_1[7] = uVar7;
          param_2[1] = 0;
          param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
          *param_2 = (int)local_40;
          param_1[0xd] = local_38;
          FUN_00606d1c(param_1,param_2,local_4c);
          return;
        }
        local_4c = 0;
        local_3c = local_3c - 1;
        local_44 = local_44 | (uint)*local_40 << ((byte)uVar7 & 0x1f);
        local_40 = local_40 + 1;
      }
      uVar3 = local_44 & 0xffff;
      if (uVar3 != ~local_44 >> 0x10) {
        *param_1 = 9;
        param_2[6] = (int)s_invalid_stored_block_lengths_007852bf;
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,0xfffffffd);
        return;
      }
      param_1[1] = uVar3;
      uVar7 = 0;
      local_44 = 0;
      if (uVar3 == 0) {
        uVar5 = 7;
        if (param_1[6] == 0) {
          uVar5 = 0;
        }
      }
      else {
        uVar5 = 2;
      }
      *param_1 = uVar5;
      break;
    case 2:
      if (local_3c == 0) {
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = 0;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,local_4c);
        return;
      }
      if (uVar6 == 0) {
        if ((local_38 == param_1[0xb]) && (param_1[0xc] != param_1[10])) {
          local_38 = param_1[10];
          if (local_38 < (uint)param_1[0xc]) {
            uVar6 = (param_1[0xc] - local_38) - 1;
          }
          else {
            uVar6 = param_1[0xb] - local_38;
          }
        }
        if (uVar6 == 0) {
          param_1[0xd] = local_38;
          uVar5 = FUN_00606d1c(param_1,param_2,local_4c);
          local_38 = param_1[0xd];
          if (local_38 < (uint)param_1[0xc]) {
            uVar6 = (param_1[0xc] - local_38) - 1;
          }
          else {
            uVar6 = param_1[0xb] - local_38;
          }
          if ((local_38 == param_1[0xb]) && (param_1[0xc] != param_1[10])) {
            local_38 = param_1[10];
            if (local_38 < (uint)param_1[0xc]) {
              uVar6 = (param_1[0xc] - local_38) - 1;
            }
            else {
              uVar6 = param_1[0xb] - local_38;
            }
          }
          if (uVar6 == 0) {
            param_1[8] = local_44;
            param_1[7] = uVar7;
            param_2[1] = local_3c;
            param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
            *param_2 = (int)local_40;
            param_1[0xd] = local_38;
            FUN_00606d1c(param_1,param_2,uVar5);
            return;
          }
        }
      }
      local_4c = 0;
      uStack_48 = param_1[1];
      if (local_3c < uStack_48) {
        uStack_48 = local_3c;
      }
      if (uVar6 < uStack_48) {
        uStack_48 = uVar6;
      }
      FUN_006013c4();
      local_40 = local_40 + uStack_48;
      local_3c = local_3c - uStack_48;
      local_38 = local_38 + uStack_48;
      uVar6 = uVar6 - uStack_48;
      piVar1 = param_1 + 1;
      *piVar1 = *piVar1 - uStack_48;
      if (*piVar1 == 0) {
        uVar5 = 7;
        if (param_1[6] == 0) {
          uVar5 = 0;
        }
        *param_1 = uVar5;
      }
      break;
    case 3:
      for (; uVar7 < 0xe; uVar7 = uVar7 + 8) {
        if (local_3c == 0) {
          param_1[8] = local_44;
          param_1[7] = uVar7;
          param_2[1] = 0;
          param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
          *param_2 = (int)local_40;
          param_1[0xd] = local_38;
          FUN_00606d1c(param_1,param_2,local_4c);
          return;
        }
        local_4c = 0;
        local_3c = local_3c - 1;
        local_44 = local_44 | (uint)*local_40 << ((byte)uVar7 & 0x1f);
        local_40 = local_40 + 1;
      }
      uVar6 = local_44 & 0x3fff;
      param_1[1] = uVar6;
      if ((0x1d < (local_44 & 0x1f)) || (0x1d < (uVar6 >> 5 & 0x1f))) {
        *param_1 = 9;
        param_2[6] = (int)s_too_many_length_or_distance_symb_007852dc;
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,0xfffffffd);
        return;
      }
      iVar4 = (*(code *)param_2[8])(param_2[10],(local_44 & 0x1f) + (uVar6 >> 5 & 0x1f) + 0x102,4);
      param_1[3] = iVar4;
      if (iVar4 == 0) {
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,0xfffffffc);
        return;
      }
      local_44 = local_44 >> 0xe;
      uVar7 = uVar7 - 0xe;
      param_1[2] = 0;
      *param_1 = 4;
    case 4:
      while ((uint)param_1[2] < ((uint)param_1[1] >> 10) + 4) {
        for (; uVar7 < 3; uVar7 = uVar7 + 8) {
          if (local_3c == 0) {
            param_1[8] = local_44;
            param_1[7] = uVar7;
            param_2[1] = 0;
            param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
            *param_2 = (int)local_40;
            param_1[0xd] = local_38;
            FUN_00606d1c(param_1,param_2,local_4c);
            return;
          }
          local_4c = 0;
          local_3c = local_3c - 1;
          local_44 = local_44 | (uint)*local_40 << ((byte)uVar7 & 0x1f);
          local_40 = local_40 + 1;
        }
        iVar4 = param_1[2];
        param_1[2] = param_1[2] + 1;
        *(uint *)(param_1[3] + *(int *)(&DAT_00785260 + iVar4 * 4) * 4) = local_44 & 7;
        local_44 = local_44 >> 3;
        uVar7 = uVar7 - 3;
      }
      while ((uint)param_1[2] < 0x13) {
        iVar4 = param_1[2];
        param_1[2] = param_1[2] + 1;
        *(undefined4 *)(param_1[3] + *(int *)(&DAT_00785260 + iVar4 * 4) * 4) = 0;
      }
      param_1[4] = 7;
      iVar4 = FUN_006052c8(param_1[3],param_1 + 4,param_1 + 5,param_2,param_1[9]);
      if (iVar4 != 0) {
        if (iVar4 == -3) {
          (*(code *)param_2[9])(param_2[10],param_1[3]);
          *param_1 = 9;
        }
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,iVar4);
        return;
      }
      param_1[2] = 0;
      *param_1 = 5;
    case 5:
      while ((uint)param_1[2] < (param_1[1] & 0x1f) + ((uint)param_1[1] >> 5 & 0x1f) + 0x102) {
        for (; uVar7 < (uint)param_1[4]; uVar7 = uVar7 + 8) {
          if (local_3c == 0) {
            param_1[8] = local_44;
            param_1[7] = uVar7;
            param_2[1] = 0;
            param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
            *param_2 = (int)local_40;
            param_1[0xd] = local_38;
            FUN_00606d1c(param_1,param_2,local_4c);
            return;
          }
          local_4c = 0;
          local_3c = local_3c - 1;
          local_44 = local_44 | (uint)*local_40 << ((byte)uVar7 & 0x1f);
          local_40 = local_40 + 1;
        }
        iVar4 = (*(uint *)(param_1[4] * 4 + 0x785350) & local_44) * 8 + param_1[5];
        bVar2 = *(byte *)(iVar4 + 1);
        uVar3 = (uint)bVar2;
        uVar6 = *(uint *)(iVar4 + 4);
        if (uVar6 < 0x10) {
          local_44 = local_44 >> (bVar2 & 0x1f);
          uVar7 = uVar7 - uVar3;
          iVar4 = param_1[2];
          param_1[2] = param_1[2] + 1;
          *(uint *)(param_1[3] + iVar4 * 4) = uVar6;
        }
        else {
          if (uVar6 == 0x12) {
            iVar4 = 7;
          }
          else {
            iVar4 = uVar6 - 0xe;
          }
          iStack_24 = 0xb;
          if (uVar6 != 0x12) {
            iStack_24 = 3;
          }
          for (; uVar7 < uVar3 + iVar4; uVar7 = uVar7 + 8) {
            if (local_3c == 0) {
              param_1[8] = local_44;
              param_1[7] = uVar7;
              param_2[1] = 0;
              param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
              *param_2 = (int)local_40;
              param_1[0xd] = local_38;
              FUN_00606d1c(param_1,param_2,local_4c);
              return;
            }
            local_4c = 0;
            local_3c = local_3c - 1;
            local_44 = local_44 | (uint)*local_40 << ((byte)uVar7 & 0x1f);
            local_40 = local_40 + 1;
          }
          local_44 = local_44 >> (bVar2 & 0x1f);
          uVar7 = (uVar7 - uVar3) - iVar4;
          iStack_24 = iStack_24 + (*(uint *)(iVar4 * 4 + 0x785350) & local_44);
          local_44 = local_44 >> ((byte)iVar4 & 0x1f);
          iVar4 = param_1[2];
          if (((param_1[1] & 0x1f) + ((uint)param_1[1] >> 5 & 0x1f) + 0x102 <
               (uint)(iStack_24 + iVar4)) || ((uVar6 == 0x10 && (iVar4 == 0)))) {
            (*(code *)param_2[9])(param_2[10],param_1[3]);
            *param_1 = 9;
            param_2[6] = (int)s_invalid_bit_length_repeat_00785300;
            param_1[8] = local_44;
            param_1[7] = uVar7;
            param_2[1] = local_3c;
            param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
            *param_2 = (int)local_40;
            param_1[0xd] = local_38;
            FUN_00606d1c(param_1,param_2,0xfffffffd);
            return;
          }
          if (uVar6 == 0x10) {
            uVar5 = *(undefined4 *)(param_1[3] + -4 + iVar4 * 4);
          }
          else {
            uVar5 = 0;
          }
          do {
            *(undefined4 *)(param_1[3] + iVar4 * 4) = uVar5;
            iVar4 = iVar4 + 1;
            iStack_24 = iStack_24 + -1;
          } while (iStack_24 != 0);
          param_1[2] = iVar4;
          iStack_24 = 0;
        }
      }
      param_1[5] = 0;
      uStack_20 = 9;
      uStack_1c = 6;
      iVar4 = FUN_00605364((param_1[1] & 0x1f) + 0x101,((uint)param_1[1] >> 5 & 0x1f) + 1,param_1[3]
                           ,param_2,param_1[9],&uStack_14,&uStack_18,&uStack_1c,&uStack_20);
      if (iVar4 != 0) {
        if (iVar4 == -3) {
          (*(code *)param_2[9])(param_2[10],param_1[3]);
          *param_1 = 9;
        }
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,iVar4);
        return;
      }
      iVar4 = FUN_00606428(uStack_20,uStack_1c,uStack_18,param_2,uStack_14);
      if (iVar4 == 0) {
        param_1[8] = local_44;
        param_1[7] = uVar7;
        param_2[1] = local_3c;
        param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
        *param_2 = (int)local_40;
        param_1[0xd] = local_38;
        FUN_00606d1c(param_1,param_2,0xfffffffc);
        return;
      }
      param_1[1] = iVar4;
      (*(code *)param_2[9])(param_2[10],param_1[3]);
      *param_1 = 6;
    case 6:
      param_1[8] = local_44;
      param_1[7] = uVar7;
      param_2[1] = local_3c;
      param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
      *param_2 = (int)local_40;
      param_1[0xd] = local_38;
      iVar4 = FUN_00606478(param_1,param_2,local_4c);
      if (iVar4 != 1) {
        FUN_00606d1c(param_1,param_2,iVar4);
        return;
      }
      local_4c = 0;
      FUN_00606d10(param_1[1],param_2);
      local_40 = (byte *)*param_2;
      local_3c = param_2[1];
      local_44 = param_1[8];
      uVar7 = param_1[7];
      local_38 = param_1[0xd];
      if (local_38 < (uint)param_1[0xc]) {
        uVar6 = (param_1[0xc] - local_38) - 1;
      }
      else {
        uVar6 = param_1[0xb] - local_38;
      }
      if (param_1[6] != 0) {
        *param_1 = 7;
LAB_00606291:
        param_1[0xd] = local_38;
        uVar5 = FUN_00606d1c(param_1,param_2,local_4c);
        local_38 = param_1[0xd];
        if (param_1[0xc] != param_1[0xd]) {
          param_1[8] = local_44;
          param_1[7] = uVar7;
          param_2[1] = local_3c;
          param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
          *param_2 = (int)local_40;
          param_1[0xd] = local_38;
          FUN_00606d1c(param_1,param_2,uVar5);
          return;
        }
        *param_1 = 8;
        goto LAB_0060630e;
      }
      *param_1 = 0;
      break;
    case 7:
      goto LAB_00606291;
    case 8:
LAB_0060630e:
      param_1[8] = local_44;
      param_1[7] = uVar7;
      param_2[1] = local_3c;
      param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
      *param_2 = (int)local_40;
      param_1[0xd] = local_38;
      FUN_00606d1c(param_1,param_2,1);
      return;
    case 9:
      param_1[8] = local_44;
      param_1[7] = uVar7;
      param_2[1] = local_3c;
      param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
      *param_2 = (int)local_40;
      param_1[0xd] = local_38;
      FUN_00606d1c(param_1,param_2,0xfffffffd);
      return;
    default:
      param_1[8] = local_44;
      param_1[7] = uVar7;
      param_2[1] = local_3c;
      param_2[2] = (int)(local_40 + (param_2[2] - *param_2));
      *param_2 = (int)local_40;
      param_1[0xd] = local_38;
      FUN_00606d1c(param_1,param_2,0xfffffffe);
      return;
    }
  } while( true );
}

