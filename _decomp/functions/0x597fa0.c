// rea decompile_all
// name: FUN_00597fa0
// address: 0x597fa0
// body: available
// range: 0x597fa0-0x598468 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x597fc2 (push 0x598469 followed by fs-segment stack chaining); handler 0x598469 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00597fa0(undefined4 param_1,undefined4 *param_2)

{
  bool bVar1;
  undefined1 *puVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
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
  int local_48 [4];
  int local_38;
  undefined1 *local_34 [6];
  int local_10;
  int local_c;
  int local_8;
  
  local_34[5] = (undefined1 *)(local_48 + 0x11);
  local_10 = 0x10;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_34[4] = &LAB_00598469;
  local_34[3] = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = local_34 + 3;
  local_34[2] = (undefined1 *)0x597fcc;
  FUN_004052dc(param_2);
  local_34[2] = (undefined1 *)0x597fd6;
  FUN_00405374(&local_10,param_1);
  local_34[2] = (undefined1 *)0x597fde;
  iVar5 = FUN_0040559c(local_10);
  if (iVar5 != 0) {
    local_34[2] = (undefined1 *)0x597ff3;
    cVar4 = FUN_0059a360(local_10,&DAT_00598480);
    if (cVar4 != '\0') {
      local_34[2] = (undefined1 *)0x598007;
      FUN_004055e8(&local_10,&DAT_0059848c,local_10);
    }
    local_34[2] = (undefined1 *)0x598014;
    cVar4 = FUN_0059a3a8(local_10,&DAT_00598480);
    if (cVar4 != '\0') {
      local_34[2] = (undefined1 *)0x598025;
      FUN_004055a4(&local_10,&DAT_0059848c);
    }
    local_8 = 0;
    local_c = 0;
    local_34[2] = (undefined1 *)0x598037;
    iVar5 = FUN_0040559c(local_10);
    if (0 < iVar5) {
      iVar6 = 1;
      do {
        iVar3 = local_c;
        uVar7 = (uint)*(byte *)(local_10 + -1 + iVar6);
        if (uVar7 < 0x3b) {
          if (uVar7 == 0x3a) {
            local_c = local_c + 1;
            if (7 < local_c) goto LAB_00598443;
            local_48[iVar3 + 4] = iVar6;
          }
          else if (uVar7 == 0x2e) {
            local_8 = local_8 + 1;
            if (3 < local_8) goto LAB_00598443;
            local_48[local_8] = iVar6;
          }
          else if (9 < uVar7 - 0x30) goto LAB_00598443;
        }
        else if (((5 < uVar7 - 0x41) && (5 < uVar7 - 0x61)) || (0 < local_8)) goto LAB_00598443;
        iVar6 = iVar6 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    if ((local_8 == 0) || (local_8 == 3)) {
      if (local_8 == 3) {
        if ((4 < local_c - 2U) || (local_48[1] < local_48[local_c + 3])) goto LAB_00598443;
      }
      else if (5 < local_c - 2U) goto LAB_00598443;
      local_34[2] = (undefined1 *)&local_4c;
      local_34[1] = (undefined1 *)0x598110;
      FUN_004057fc(local_10,1,local_38 + -1);
      local_34[2] = (undefined1 *)0x598120;
      FUN_004055e8(local_48,&DAT_00598498,local_4c);
      local_34[2] = (undefined1 *)0x59812b;
      iVar5 = FUN_005995a4(local_48[0],0xffffffff);
      if ((-1 < iVar5) && (iVar5 < 0x10000)) {
        local_34[2] = (undefined1 *)0x598150;
        FUN_0040d1bc(iVar5,1,&local_50);
        local_34[2] = (undefined1 *)0x59815f;
        FUN_004055e8(param_2,local_50,&DAT_00598480);
        bVar1 = false;
        if (1 < local_c) {
          iVar5 = local_c + -1;
          piVar8 = local_48 + 4;
          do {
            iVar6 = *piVar8;
            if (piVar8[1] + -1 == iVar6) {
              if (bVar1) {
                local_34[2] = (undefined1 *)0x59818d;
                FUN_004052dc(param_2);
                goto LAB_00598443;
              }
              bVar1 = true;
              iVar6 = -local_c + 8;
              if (0 < local_8) {
                iVar6 = -local_c + 7;
              }
              if (0 < iVar6) {
                do {
                  local_34[2] = (undefined1 *)0x5981bb;
                  FUN_004055a4(param_2,&DAT_005984a4);
                  iVar6 = iVar6 + -1;
                } while (iVar6 != 0);
              }
            }
            else {
              local_34[2] = (undefined1 *)&local_58;
              local_34[1] = (undefined1 *)0x5981d5;
              FUN_004057fc(local_10,iVar6 + 1,(piVar8[1] - iVar6) + -1);
              local_34[2] = (undefined1 *)0x5981e5;
              FUN_004055e8(&local_54,&DAT_00598498,local_58);
              local_34[2] = (undefined1 *)0x5981f0;
              iVar6 = FUN_005995a4(local_54,0xffffffff);
              if ((iVar6 < 0) || (0xffff < iVar6)) {
                local_34[2] = (undefined1 *)0x598205;
                FUN_004052dc(param_2);
                goto LAB_00598443;
              }
              local_34[2] = (undefined1 *)*param_2;
              local_34[1] = (undefined1 *)0x59821b;
              FUN_0040d1bc(iVar6,1,&local_5c);
              local_34[1] = (undefined1 *)local_5c;
              local_34[0] = &DAT_00598480;
              local_38 = 0x59822f;
              FUN_0040565c(param_2,3);
            }
            piVar8 = piVar8 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        if (local_8 == 0) {
          local_34[2] = (undefined1 *)&local_64;
          local_34[1] = (undefined1 *)0x59825a;
          FUN_004057fc(local_10,local_48[local_c + 3] + 1,0x7fffffff);
          local_34[2] = (undefined1 *)0x59826a;
          FUN_004055e8(&local_60,&DAT_00598498,local_64);
          local_34[2] = (undefined1 *)0x598275;
          iVar5 = FUN_005995a4(local_60,0xffffffff);
          if ((iVar5 < 0) || (0xffff < iVar5)) {
            local_34[2] = (undefined1 *)0x59828a;
            FUN_004052dc(param_2);
            goto LAB_00598443;
          }
          local_34[2] = (undefined1 *)*param_2;
          local_34[1] = (undefined1 *)0x5982a0;
          FUN_0040d1bc(iVar5,1,&local_68);
          local_34[1] = (undefined1 *)local_68;
          local_34[0] = &DAT_00598480;
          local_38 = 0x5982b4;
          FUN_0040565c(param_2,3);
        }
        if (0 < local_8) {
          local_34[2] = (undefined1 *)&local_6c;
          local_34[1] = (undefined1 *)0x5982da;
          FUN_004057fc(local_10,local_48[local_c + 3] + 1,(local_48[1] - local_48[local_c + 3]) + -1
                      );
          local_34[2] = (undefined1 *)0x5982e5;
          iVar5 = FUN_005995a4(local_6c,0xffffffff);
          if ((iVar5 < 0) || (0xff < iVar5)) {
            local_34[2] = (undefined1 *)0x5982fa;
            FUN_004052dc(param_2);
            goto LAB_00598443;
          }
          local_34[2] = (undefined1 *)0x59830e;
          FUN_0040d1bc(iVar5,2,&local_70);
          local_34[2] = (undefined1 *)0x598318;
          FUN_004055a4(param_2,local_70);
          local_34[2] = (undefined1 *)&local_74;
          local_34[1] = (undefined1 *)0x598330;
          FUN_004057fc(local_10,local_48[1] + 1,(local_48[2] - local_48[1]) + -1);
          local_34[2] = (undefined1 *)0x59833b;
          iVar5 = FUN_005995a4(local_74,0xffffffff);
          if ((iVar5 < 0) || (0xff < iVar5)) {
            local_34[2] = (undefined1 *)0x598350;
            FUN_004052dc(param_2);
            goto LAB_00598443;
          }
          local_34[2] = (undefined1 *)*param_2;
          local_34[1] = (undefined1 *)0x598366;
          FUN_0040d1bc(iVar5,2,&local_78);
          local_34[1] = (undefined1 *)local_78;
          local_34[0] = &DAT_00598480;
          local_38 = 0x59837a;
          FUN_0040565c(param_2,3);
          local_34[2] = (undefined1 *)&local_7c;
          local_34[1] = (undefined1 *)0x598392;
          FUN_004057fc(local_10,local_48[2] + 1,(local_48[3] - local_48[2]) + -1);
          local_34[2] = (undefined1 *)0x59839d;
          iVar5 = FUN_005995a4(local_7c,0xffffffff);
          if ((iVar5 < 0) || (0xff < iVar5)) {
            local_34[2] = (undefined1 *)0x5983b2;
            FUN_004052dc(param_2);
            goto LAB_00598443;
          }
          local_34[2] = (undefined1 *)0x5983c6;
          FUN_0040d1bc(iVar5,2,&local_80);
          local_34[2] = (undefined1 *)0x5983d0;
          FUN_004055a4(param_2,local_80);
          local_34[2] = (undefined1 *)&local_84;
          local_34[1] = (undefined1 *)0x5983e5;
          FUN_004057fc(local_10,local_48[3] + 1,3);
          local_34[2] = (undefined1 *)0x5983f0;
          iVar5 = FUN_005995a4(local_84,0xffffffff);
          if ((iVar5 < 0) || (0xff < iVar5)) {
            local_34[2] = (undefined1 *)0x598405;
            FUN_004052dc(param_2);
            goto LAB_00598443;
          }
          local_34[2] = (undefined1 *)*param_2;
          local_34[1] = (undefined1 *)0x59841b;
          FUN_0040d1bc(iVar5,2,&local_88);
          local_34[1] = (undefined1 *)local_88;
          local_34[0] = &DAT_00598480;
          local_38 = 0x598432;
          FUN_0040565c(param_2,3);
        }
        local_34[2] = (undefined1 *)0x598439;
        iVar5 = FUN_0040559c(*param_2);
        local_34[2] = (undefined1 *)0x598443;
        FUN_00405928(param_2,iVar5 + -1);
      }
    }
  }
LAB_00598443:
  puVar2 = local_34[5];
  *in_FS_OFFSET = local_34[3];
  local_34[5] = &LAB_00598470;
  local_34[4] = (undefined1 *)0x598460;
  FUN_00405300(&local_88,0x11,puVar2);
  local_34[4] = (undefined1 *)0x598468;
  FUN_004052dc(&local_10);
  return;
}

