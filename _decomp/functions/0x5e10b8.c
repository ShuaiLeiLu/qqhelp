// rea decompile_all
// name: FUN_005e10b8
// address: 0x5e10b8
// body: available
// range: 0x5e10b8-0x5e1258 inclusive
// range: 0x5e1395-0x5e1544 inclusive
// range: 0x5e154c-0x5e1594 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e10dc (push 0x5e1595 followed by fs-segment stack chaining); handler 0x5e1595 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e110f (push 0x5e1545 followed by fs-segment stack chaining); handler 0x5e1545 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e10b8(undefined4 *param_1,undefined4 param_2)

{
  char *pcVar1;
  undefined1 *puVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  char **ppcVar6;
  undefined4 uVar7;
  int iVar8;
  char *extraout_EDX;
  int extraout_EDX_00;
  uint extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  uint *puVar9;
  uint *in_FS_OFFSET;
  bool bVar10;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  int *local_44;
  int iStack_40;
  undefined4 uStack_3c;
  char **ppcStack_38;
  char *local_34;
  char *local_30;
  undefined1 *local_2c;
  uint local_28;
  char *local_24;
  char *local_20;
  undefined4 local_8;
  
  local_20 = (char *)((int)register0x00000010 + -4);
  iVar8 = 0xc;
  do {
    local_8 = 0;
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  local_24 = &LAB_005e1595;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_28;
  local_2c = (undefined1 *)0x5e10ec;
  FUN_00405330(param_2,s_UTF_8_005e15ac);
  if (param_1 == (undefined4 *)0x0) goto LAB_005e154c;
  local_2c = (undefined1 *)0x5e10fe;
  local_24 = (char *)FUN_0042bac8(param_1);
  local_30 = &LAB_005e1545;
  local_34 = (char *)*in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_34;
  ppcStack_38 = (char **)0x0;
  uStack_3c = (char **)0x0;
  iStack_40 = 0x5e111e;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = extraout_EDX;
  FUN_0042bae8(param_1);
  ppcStack_38 = (char **)0x4;
  uStack_3c = (char **)0x5e1133;
  FUN_00406a34(&local_8,PTR_DAT_005952f4,1);
  ppcStack_38 = (char **)0x5e1145;
  FUN_00597608(&local_8,4,0);
  ppcStack_38 = (char **)0x0;
  uStack_3c = (char **)&DAT_00000004;
  iStack_40 = 0x5e1156;
  uVar4 = FUN_00599d70(param_1,&local_8,0);
  if (extraout_EDX_00 == 0) {
    if (2 < uVar4) {
LAB_005e1176:
      uStack_3c = (char **)0x5e117c;
      ppcStack_38 = (char **)((int)register0x00000010 + -4);
      uVar5 = FUN_005e107c();
      uStack_3c = (char **)CONCAT13(7,(undefined3)uStack_3c);
      puVar9 = &DAT_00782708;
      do {
        if ((*puVar9 & uVar5) == puVar9[-1]) {
          uVar4 = puVar9[-2];
          bVar10 = CARRY4((uint)local_24,uVar4);
          local_24 = local_24 + uVar4;
          local_20 = local_20 + (uint)bVar10 + ((int)uVar4 >> 0x1f);
          ppcStack_38 = (char **)0x5e11a6;
          FUN_00405330(param_2,puVar9[-3]);
          ppcStack_38 = (char **)0x5e11ab;
          FUN_00404cfc();
          goto LAB_005e154c;
        }
        puVar9 = puVar9 + 4;
        cVar3 = uStack_3c._3_1_ + -1;
        uStack_3c = (char **)CONCAT13(cVar3,(undefined3)uStack_3c);
      } while (cVar3 != '\0');
      if (extraout_EDX_00 != 0 || uVar4 != 4) {
        ppcStack_38 = (char **)0x5e11c9;
        FUN_00404cfc();
        goto LAB_005e154c;
      }
      ppcStack_38 = (char **)0x5e11d6;
      ppcVar6 = (char **)FUN_004052dc(&local_30);
      uStack_3c = (char **)((uint)uStack_3c & 0xffffff);
      puVar9 = &DAT_00782770;
      local_44 = (int *)&DAT_007827ec;
      do {
        if (uVar5 == *puVar9) {
          ppcStack_38 = (char **)0x5e11fd;
          FUN_00597608(&local_8,4,0);
          goto LAB_005e1395;
        }
        cVar3 = uStack_3c._3_1_ + '\x01';
        uStack_3c = (char **)CONCAT13(cVar3,(undefined3)uStack_3c);
        local_44 = local_44 + 1;
        puVar9 = puVar9 + 4;
      } while (cVar3 != '\b');
      goto LAB_005e13e6;
    }
  }
  else if (-1 < extraout_EDX_00) goto LAB_005e1176;
  ppcStack_38 = (char **)0x5e1171;
  FUN_00404cfc();
  goto LAB_005e154c;
LAB_005e1395:
  do {
    ppcStack_38 = (char **)0x5e139c;
    uStack_3c = (char **)(**(code **)*param_1)();
    iStack_40 = 0x5e13a6;
    ppcStack_38 = (char **)extraout_EDX_02;
    uVar4 = FUN_0042bac8(param_1);
    bVar10 = uStack_3c < uVar4;
    uStack_3c = (char **)((int)uStack_3c - uVar4);
    ppcVar6 = (char **)(((int)ppcStack_38 - extraout_EDX_03) - (uint)bVar10);
    uVar4 = (int)puVar9[-1] >> 0x1f;
    if ((char **)uVar4 == ppcVar6) {
      if (uStack_3c < (char **)puVar9[-1]) goto LAB_005e13e6;
    }
    else if ((int)ppcVar6 < (int)uVar4) goto LAB_005e13e6;
    uStack_3c = (char **)puVar9[-1];
    ppcStack_38 = (char **)((int)uStack_3c >> 0x1f);
    iStack_40 = 0x5e1215;
    FUN_00599d70(param_1,&local_8,0);
    uStack_3c = (char **)0x5e121b;
    ppcStack_38 = (char **)((int)register0x00000010 + -4);
    uVar4 = FUN_005e107c();
  } while ((uVar4 & puVar9[2]) != puVar9[1]);
  ppcStack_38 = (char **)0x5e1232;
  local_2c = (undefined1 *)FUN_0042bac8(param_1);
  ppcStack_38 = (char **)0x0;
  uStack_3c = (char **)0x0;
  iStack_40 = 0x5e1244;
  local_28 = extraout_EDX_01;
  FUN_0042bae8(param_1);
  ppcVar6 = (char **)((uint)uStack_3c >> 0x18);
  switch((uint)uStack_3c >> 0x18) {
  case 0:
  case 1:
  case 2:
  case 3:
    uStack_3c = (char **)puVar9[-1];
    ppcStack_38 = (char **)((int)uStack_3c >> 0x1f);
    iStack_40 = 0x5e128a;
    uVar7 = FUN_00406420(local_2c,local_28);
    ppcStack_38 = (char **)0x5e1298;
    FUN_00405928(&local_30,uVar7);
    ppcVar6 = ppcStack_38;
    if (0 < (int)ppcStack_38) {
      iVar8 = 1;
      do {
        uStack_3c = (char **)puVar9[-1];
        ppcStack_38 = (char **)((int)uStack_3c >> 0x1f);
        iStack_40 = 0x5e12be;
        FUN_00599d70(param_1,&local_8,0);
        ppcStack_38 = (char **)0x5e12c6;
        ppcVar6 = (char **)thunk_FUN_004057a8(&local_30);
        *(undefined1 *)(((int)ppcVar6 - 1U) + iVar8) = *(undefined1 *)(local_8 + *local_44);
        iVar8 = iVar8 + 1;
      } while (iStack_40 != 1);
      iStack_40 = 0;
    }
    break;
  case 4:
    ppcStack_38 = (char **)0x0;
    uStack_3c = &local_30;
    iStack_40 = 0x5e12ee;
    FUN_005972e8(&uStack_48);
    iStack_40 = 0x5e12fc;
    ppcVar6 = (char **)FUN_00599cd4(param_1,local_2c,uStack_48);
    break;
  case 5:
    ppcStack_38 = (char **)0x0;
    uStack_3c = &local_30;
    iStack_40 = 0x5e130f;
    FUN_00597380(&uStack_4c);
    iStack_40 = 0x5e131d;
    ppcVar6 = (char **)FUN_00599cd4(param_1,local_2c,uStack_4c);
    break;
  case 6:
    ppcStack_38 = (char **)0x0;
    uStack_3c = &local_30;
    iStack_40 = 0x5e1330;
    FUN_005974b0(&uStack_50);
    iStack_40 = 0x5e133e;
    ppcVar6 = (char **)FUN_00599cd4(param_1,local_2c,uStack_50);
    break;
  case 7:
    ppcStack_38 = (char **)0x0;
    uStack_3c = &local_30;
    iStack_40 = 0x5e1351;
    FUN_005971b8(&local_54);
    iStack_40 = 0x5e135f;
    FUN_00599cd4(param_1,local_2c,local_54);
    iStack_40 = 0x5e1367;
    ppcVar6 = (char **)FUN_0040559c(local_30);
    if (0 < (int)ppcVar6) {
      iVar8 = 1;
      do {
        iStack_40 = 0x5e137b;
        ppcVar6 = (char **)thunk_FUN_004057a8(&local_30);
        *(undefined1 *)(((int)ppcVar6 - 1U) + iVar8) =
             *(undefined1 *)((byte)local_30[iVar8 + -1] + 0x7827fc);
        iVar8 = iVar8 + 1;
      } while (iStack_40 != 1);
      iStack_40 = 0;
    }
  }
LAB_005e13e6:
  if (local_30 == (char *)0x0) {
    ppcStack_38 = (char **)0x5e13f1;
    FUN_00404cfc(ppcVar6);
  }
  else {
    ppcStack_38 = (char **)0x5e1403;
    iVar8 = FUN_004058e0(s_encoding_005e15bc,local_30);
    if (iVar8 == 0) {
      ppcStack_38 = (char **)0x5e140e;
      FUN_00404cfc();
    }
    else {
      ppcStack_38 = (char **)&local_5c;
      uStack_3c = (char **)0x5e1427;
      FUN_004057fc(local_30,iVar8 + 8,0x7fffffff);
      ppcStack_38 = (char **)0x5e1432;
      FUN_0040cb28(local_5c,&local_58);
      ppcStack_38 = (char **)0x5e143d;
      FUN_00405374(&local_30,local_58);
      ppcStack_38 = (char **)0x5e144c;
      cVar3 = FUN_0059a4b8(local_30,1,0x3d);
      if (cVar3 == '\0') {
        ppcStack_38 = (char **)0x5e1455;
        FUN_00404cfc();
      }
      else {
        ppcStack_38 = (char **)&local_64;
        uStack_3c = (char **)0x5e1470;
        FUN_004057fc(local_30,2,0x7fffffff);
        ppcStack_38 = (char **)0x5e147b;
        FUN_0040cb28(local_64,&local_60);
        ppcStack_38 = (char **)0x5e1486;
        FUN_00405374(&local_30,local_60);
        if (local_30 == (char *)0x0) {
          ppcStack_38 = (char **)0x5e1491;
          FUN_00404cfc();
        }
        else {
          if (*local_30 == '\'') {
            ppcStack_38 = &local_30;
            uStack_3c = (char **)0x5e14b5;
            FUN_004057fc(local_30,2,0x7fffffff);
            ppcStack_38 = (char **)0x1;
            uStack_3c = &local_34;
            iStack_40 = 0x5e14ca;
            FUN_00597884(&local_30,&DAT_005e15d0,1);
          }
          else if (*local_30 == '\"') {
            ppcStack_38 = &local_30;
            uStack_3c = (char **)0x5e14e6;
            FUN_004057fc(local_30,2,0x7fffffff);
            ppcStack_38 = (char **)0x1;
            uStack_3c = &local_34;
            iStack_40 = 0x5e14fb;
            FUN_00597884(&local_30,&DAT_005e15dc,1);
          }
          ppcStack_38 = (char **)0x5e1506;
          FUN_0040ca88(local_34,&local_68);
          ppcStack_38 = (char **)0x5e1511;
          FUN_00405374(&local_34,local_68);
          if (local_34 != (char *)0x0) {
            ppcStack_38 = (char **)0x5e1529;
            FUN_00405330(param_2,local_34);
            puVar2 = local_2c;
            pcVar1 = local_34;
            *in_FS_OFFSET = (uint)local_34;
            local_2c = (undefined1 *)0x5e154c;
            local_30 = local_20;
            local_34 = local_24;
            ppcStack_38 = (char **)0x5e1544;
            FUN_0042bae8(param_1,pcVar1,puVar2);
            return;
          }
          ppcStack_38 = (char **)0x5e151c;
          FUN_00404cfc();
        }
      }
    }
  }
LAB_005e154c:
  pcVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_005e159c;
  local_24 = (char *)0x5e1566;
  FUN_00405300(&local_68,5,pcVar1);
  local_24 = (char *)0x5e1579;
  FUN_00405f54(&local_54,PTR_DAT_00595348,4);
  local_24 = (char *)0x5e1586;
  FUN_00405300(&local_34,2);
  local_24 = (char *)0x5e1594;
  FUN_00406b60(&local_8,PTR_DAT_005952f4);
  return;
}

