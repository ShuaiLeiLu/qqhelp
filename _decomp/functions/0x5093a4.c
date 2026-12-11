// rea decompile_all
// name: FUN_005093a4
// address: 0x5093a4
// body: available
// range: 0x5093a4-0x509ea0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5093d7 (push 0x509ea1 followed by fs-segment stack chaining); handler 0x509ea1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005093a4(int param_1,undefined4 param_2,int param_3,int *param_4,byte param_5,int param_6,
                 int *param_7)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  int aiStackY_181c [1516];
  undefined4 uVar10;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  int local_48;
  int local_44;
  int local_40;
  int aiStack_3c [3];
  undefined1 local_30 [16];
  int local_20;
  int local_1c [4];
  char local_a;
  bool local_9;
  int local_8;
  
  bVar9 = 0;
  puStack_58 = (undefined1 *)(local_1c + 6);
  local_48 = 0;
  local_44 = 0;
  local_1c[3] = 0;
  local_20 = *param_7;
  local_1c[0] = param_7[1];
  local_1c[1] = param_7[2];
  local_1c[2] = param_7[3];
  puStack_5c = &LAB_00509ea1;
  uStack_60 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_60;
  local_8 = param_3;
  FUN_0045a1b0(param_3,local_1c + 3);
  FUN_00403aac(local_30,0x10,0);
  uVar10 = 0x400;
  uVar3 = FUN_00436ed0(param_2);
  FUN_00510dcc(uVar3,local_1c[3],local_30,uVar10);
  iVar4 = FUN_0055aa54(local_30,0);
  param_4[0x14] = iVar4;
  iVar4 = FUN_0055aa68(local_30,0);
  param_4[0x15] = iVar4;
  if (*(char *)(param_1 + 0x2ac) == '\0') {
    local_9 = (byte)(*(char *)(param_1 + 0x226) - 2U) < 2;
  }
  else {
    local_9 = *(byte *)(param_1 + 0x226) < 2;
  }
  if (local_9 != false) {
    if (param_5 == 0) {
      if (param_6 == 2) {
        cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
        if (cVar2 == '\0') {
LAB_00509b24:
          FUN_00407c24(&local_20,0xffffffff,0xffffffff);
        }
        else {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
          if (iVar4 != 0) {
            iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
            if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0') goto LAB_00509b24;
          }
        }
      }
    }
    else if (param_6 == 2) {
      cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
      if (cVar2 == '\0') {
LAB_00509ad3:
        FUN_00407c24(&local_20,1,1);
      }
      else {
        iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        if (iVar4 != 0) {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
          if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0') goto LAB_00509ad3;
        }
      }
    }
    piVar7 = param_4 + (uint)bVar9 * -2 + 5;
    param_4[4] = local_20;
    *piVar7 = local_1c[(uint)bVar9 * -2];
    piVar7[(uint)bVar9 * -2 + 1] = local_1c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (local_1c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    if ((param_5 == 0) || (*(char *)(local_8 + 0x230) != '\x01')) {
      FUN_00407b64(0,0,0,&local_40,0);
      piVar7 = param_4 + (uint)bVar9 * -2 + 0xd;
      param_4[0xc] = local_40;
      *piVar7 = aiStack_3c[(uint)bVar9 * -2];
      piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
      (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    }
    else {
      param_4[0xd] = param_4[5] + 8;
      iVar4 = FUN_0055aa54(param_4 + 4,0);
      iVar5 = (int)(iVar4 - 9U) >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((iVar4 - 9U & 1) != 0);
      }
      param_4[0xc] = iVar5 + param_4[4];
      param_4[0xe] = iVar5 + param_4[4] + 9;
      param_4[0xf] = param_4[0xd] + 9;
      param_4[5] = param_4[0xd] + 0xb;
      *(undefined1 *)(param_4 + 0x18) = 2;
      if (param_6 == 2) {
        if (local_9 == false) {
          FUN_00407c24(param_4 + 0xc,0,1);
        }
        else {
          FUN_00407c24(param_4 + 0xc,0,0xffffffff);
        }
      }
    }
    if (((*(char *)(param_1 + 0x28d) == '\0') || (param_5 != 0)) ||
       (*(char *)(local_8 + 0x238) == '\0')) {
      FUN_00407b64(0,0,0,&local_40,0);
      piVar7 = param_4 + (uint)bVar9 * -2 + 9;
      param_4[8] = local_40;
      *piVar7 = aiStack_3c[(uint)bVar9 * -2];
      piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
      (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    }
    else {
      param_4[9] = local_1c[0] + 4;
      iVar4 = FUN_0055aa54(&local_20,0);
      uVar6 = iVar4 - *(int *)(param_1 + 0x2f0);
      iVar4 = (int)uVar6 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
      }
      param_4[8] = iVar4 + local_20;
      param_4[10] = iVar4 + local_20 + *(int *)(param_1 + 0x2f0);
      iVar4 = param_4[9] + *(int *)(param_1 + 0x2f4);
      param_4[0xb] = iVar4;
      param_4[5] = iVar4 + 2;
      if (param_6 == 2) {
        FUN_00407c24(&local_20,0,0xfffffffe);
        FUN_00407c24(param_4 + 8,2,2);
      }
    }
    if ((*(int *)(param_1 + 0x214) == 0) || (*(int *)(local_8 + 0x208) < 0)) {
LAB_00509d68:
      FUN_00407b64(0,0,0,&local_40,0);
      piVar7 = param_4 + (uint)bVar9 * -2 + 1;
      *param_4 = local_40;
      *piVar7 = aiStack_3c[(uint)bVar9 * -2];
      piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
      (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
      cVar2 = FUN_00407c0c(param_4 + 8);
      if (cVar2 == '\0') {
        param_4[7] = local_1c[2] + -5;
      }
      else {
        iVar4 = FUN_0055aa68(&local_20,0);
        iVar5 = iVar4 - param_4[0x14] >> 1;
        if (iVar5 < 0) {
          iVar5 = iVar5 + (uint)((iVar4 - param_4[0x14] & 1U) != 0);
        }
        param_4[7] = local_1c[2] - iVar5;
      }
    }
    else {
      iVar4 = FUN_00467978(*(int *)(param_1 + 0x214));
      if (iVar4 + -1 < *(int *)(local_8 + 0x208)) goto LAB_00509d68;
      cVar2 = FUN_00407c0c(param_4 + 8);
      if (cVar2 == '\0') {
        param_4[3] = local_1c[2] + -3;
      }
      else {
        iVar4 = FUN_0055aa68(&local_20,0);
        uVar6 = iVar4 - (param_4[0x14] + *(int *)(*(int *)(param_1 + 0x214) + 0x30) +
                        *(int *)(param_1 + 0x2d4));
        iVar4 = (int)uVar6 >> 1;
        if (iVar4 < 0) {
          iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
        }
        iVar4 = FUN_0043da8c(local_1c[2] - iVar4,local_1c[2] + -3);
        param_4[3] = iVar4;
      }
      param_4[1] = param_4[3] - *(int *)(*(int *)(param_1 + 0x214) + 0x30);
      iVar4 = FUN_0055aa54(&local_20,0);
      uVar6 = iVar4 - *(int *)(*(int *)(param_1 + 0x214) + 0x34);
      iVar4 = (int)uVar6 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
      }
      iVar4 = iVar4 + local_20 + 1;
      *param_4 = iVar4;
      param_4[2] = iVar4 + *(int *)(*(int *)(param_1 + 0x214) + 0x34);
      if ((param_6 == 2) && ((local_9 & param_5) != 0)) {
        FUN_00407c24(param_4,3,0);
      }
      param_4[7] = param_4[1] - *(int *)(param_1 + 0x2d4);
    }
    iVar4 = FUN_0043db50((param_4[7] - param_4[0x14]) + -2,param_4[5] + 3);
    param_4[5] = iVar4;
    iVar4 = FUN_0055aa54(param_4 + 4,0);
    iVar5 = iVar4 - param_4[0x15] >> 1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + (uint)((iVar4 - param_4[0x15] & 1U) != 0);
    }
    param_4[4] = param_4[4] + iVar5;
    param_4[6] = param_4[4] + param_4[0x15] + 2;
    if (*(char *)(param_1 + 0x2a1) == '\0') {
LAB_00509e43:
      FUN_00407b64(0,0,0,&local_40,0);
      piVar7 = param_4 + (uint)bVar9 * -2 + 0x11;
      param_4[0x10] = local_40;
      *piVar7 = aiStack_3c[(uint)bVar9 * -2];
      piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
      (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    }
    else {
      cVar2 = FUN_004045b4(param_1);
      if ((cVar2 == '\0') || (param_6 != 2)) goto LAB_00509e43;
      FUN_0045a1b0(local_8,&local_48);
      if ((local_48 == 0) || (param_5 != 0)) goto LAB_00509e43;
      piVar8 = param_4 + (uint)bVar9 * -2 + 0x11;
      piVar7 = param_4 + (uint)bVar9 * -2 + 5;
      param_4[0x10] = param_4[4];
      *piVar8 = *piVar7;
      piVar8[(uint)bVar9 * -2 + 1] = piVar7[(uint)bVar9 * -2 + 1];
      (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
      InflateRect((LPRECT)(param_4 + 0x10),1,3);
      param_4[0x12] = param_4[0x12] + 2;
    }
    iVar4 = FUN_0055aa54(param_4 + 4,0);
    iVar5 = iVar4 - param_4[0x15] >> 1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + (uint)((iVar4 - param_4[0x15] & 1U) != 0);
    }
    param_4[0x16] = iVar5 + param_4[4];
    param_4[0x17] = param_4[7];
    goto LAB_00509e7e;
  }
  if (*(char *)(param_1 + 0x226) == '\0') {
    local_1c[2] = local_1c[2] + -2;
  }
  else {
    local_1c[0] = local_1c[0] + 2;
  }
  if (param_5 == 0) {
    if (*(char *)(param_1 + 0x225) == '\0') {
      if (*(char *)(param_1 + 0x226) == '\0') {
        local_1c[0] = local_1c[0] + 2;
        if (param_6 == 2) {
          FUN_00407c24(&local_20,0xffffffff,0xfffffffe);
        }
        else {
          FUN_00407c24(&local_20,0,1);
        }
      }
      else if (param_6 == 2) {
        FUN_00407c24(&local_20,0xffffffff,0xfffffffe);
      }
      else {
        FUN_00407c24(&local_20,0,0xfffffffe);
      }
    }
    else {
      FUN_00407c24(&local_20,0,1);
    }
  }
  piVar7 = param_4 + (uint)bVar9 * -2 + 5;
  param_4[4] = local_20;
  *piVar7 = local_1c[(uint)bVar9 * -2];
  piVar7[(uint)bVar9 * -2 + 1] = local_1c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
       (local_1c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  if ((param_5 == 0) || (*(char *)(local_8 + 0x230) != '\x01')) {
    FUN_00407b64(0,0,0,&local_40,0);
    piVar7 = param_4 + (uint)bVar9 * -2 + 0xd;
    param_4[0xc] = local_40;
    *piVar7 = aiStack_3c[(uint)bVar9 * -2];
    piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    local_a = '\0';
  }
  else {
    local_a = '\0';
    if (*(byte *)(param_1 + 0x226) < 2) {
      iVar4 = FUN_0055aa68(&local_20,0);
      if (9 < (iVar4 - param_4[0x15]) + -6) {
        local_a = '\x01';
      }
    }
    *(undefined1 *)(param_4 + 0x18) = 3;
    if (local_a == '\0') {
      param_4[0xc] = param_4[6] + -0xd;
      iVar4 = FUN_0055aa68(param_4 + 4,0);
      iVar5 = (int)(iVar4 - 9U) >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((iVar4 - 9U & 1) != 0);
      }
      param_4[0xd] = iVar5 + param_4[5] + 1;
      param_4[0xe] = param_4[0xc] + 9;
      param_4[0xf] = param_4[0xd] + 9;
      if (param_6 == 2) {
        cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
        if (cVar2 == '\0') {
LAB_005095b5:
          FUN_00407c24(param_4 + 0xc,1,1);
        }
        else {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
          if (iVar4 != 0) {
            iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
            if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0') goto LAB_005095b5;
          }
        }
      }
    }
  }
  if (((*(char *)(param_1 + 0x28d) == '\0') || (param_5 != 0)) ||
     (*(char *)(local_8 + 0x238) == '\0')) {
    FUN_00407b64(0,0,0,&local_40,0);
    piVar7 = param_4 + (uint)bVar9 * -2 + 9;
    param_4[8] = local_40;
    *piVar7 = aiStack_3c[(uint)bVar9 * -2];
    piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  }
  else {
    param_4[8] = (local_1c[1] - *(int *)(param_1 + 0x2f0)) + -4;
    iVar4 = FUN_0055aa68(&local_20,0);
    uVar6 = iVar4 - *(int *)(param_1 + 0x2f4);
    iVar4 = (int)uVar6 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
    }
    param_4[9] = iVar4 + local_1c[0];
    param_4[10] = local_1c[1] + -4;
    param_4[0xb] = param_4[9] + *(int *)(param_1 + 0x2f4);
    param_4[6] = param_4[8];
    param_4[4] = param_4[4] + *(int *)(param_1 + 0x2b8);
    if (param_6 == 2) {
      FUN_00407c24(&local_20,3,0);
      if (*(char *)(param_1 + 0x226) == '\0') {
        FUN_00407c24(param_4 + 8,1,1);
      }
      else {
        FUN_00407c24(param_4 + 8,0,2);
      }
    }
  }
  if ((*(int *)(param_1 + 0x214) == 0) || (*(int *)(local_8 + 0x208) < 0)) {
LAB_00509828:
    FUN_00407b64(0,0,0,&local_40,0);
    piVar7 = param_4 + (uint)bVar9 * -2 + 1;
    *param_4 = local_40;
    *piVar7 = aiStack_3c[(uint)bVar9 * -2];
    piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    if (((*(char *)(param_1 + 0x2d1) == '\0') || (param_4[8] != param_4[10])) ||
       ((param_4[0xc] != param_4[0xe] ||
        ((*(char *)(param_1 + 0x28d) != '\0' && (*(char *)(local_8 + 0x230) == '\x02')))))) {
      param_4[4] = local_20 + *(int *)(param_1 + 0x2dc) + *(int *)(param_1 + 0x2b8);
    }
    else if (*(char *)(param_1 + 0x2d1) == '\x01') {
      param_4[4] = (local_1c[1] - param_4[0x14]) - *(int *)(param_1 + 0x2dc);
    }
    else {
      iVar4 = FUN_0055aa54(&local_20,0);
      iVar5 = iVar4 - param_4[0x14] >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((iVar4 - param_4[0x14] & 1U) != 0);
      }
      param_4[4] = iVar5 + local_20;
    }
  }
  else {
    iVar4 = FUN_00467978(*(int *)(param_1 + 0x214));
    if (iVar4 + -1 < *(int *)(local_8 + 0x208)) goto LAB_00509828;
    cVar2 = FUN_00407c0c(param_4 + 8);
    if ((cVar2 == '\0') || (*(char *)(param_1 + 0x2d1) == '\0')) {
      *param_4 = local_20 + *(int *)(param_1 + 0x2dc);
    }
    else if (*(char *)(param_1 + 0x2d1) == '\x01') {
      *param_4 = (((local_1c[1] - param_4[0x14]) - *(int *)(*(int *)(param_1 + 0x214) + 0x34)) -
                 *(int *)(param_1 + 0x2d4)) - *(int *)(param_1 + 0x2dc);
    }
    else {
      iVar4 = FUN_0055aa54(param_4 + 4,0);
      uVar6 = iVar4 - (param_4[0x14] + *(int *)(*(int *)(param_1 + 0x214) + 0x34) +
                      *(int *)(param_1 + 0x2d4));
      iVar4 = (int)uVar6 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
      }
      iVar4 = FUN_0043db50(iVar4 + param_4[4],local_20 + *(int *)(param_1 + 0x2dc));
      *param_4 = iVar4;
    }
    iVar4 = FUN_0055aa68(&local_20,0);
    uVar6 = iVar4 - *(int *)(*(int *)(param_1 + 0x214) + 0x30);
    iVar4 = (int)uVar6 >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((uVar6 & 1) != 0);
    }
    param_4[1] = iVar4 + local_1c[0];
    param_4[2] = *param_4 + *(int *)(*(int *)(param_1 + 0x214) + 0x34);
    param_4[3] = param_4[1] + *(int *)(*(int *)(param_1 + 0x214) + 0x30);
    param_4[4] = param_4[2] + *(int *)(param_1 + 0x2d4);
    if (param_6 == 2) {
      cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
      if (cVar2 == '\0') {
LAB_0050980a:
        FUN_00407c24(param_4,1,*(char *)(param_1 + 0x225) == '\0');
      }
      else {
        iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        if (iVar4 != 0) {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
          if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0') goto LAB_0050980a;
        }
      }
    }
  }
  iVar4 = FUN_0043da8c(param_4[4] + param_4[0x14] + 2,
                       param_4[6] + (uint)(param_4[0xc] == param_4[10]) * -3);
  param_4[6] = iVar4;
  iVar4 = FUN_0055aa68(param_4 + 4,0);
  iVar5 = iVar4 - param_4[0x15] >> 1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + (uint)((iVar4 - param_4[0x15] & 1U) != 0);
  }
  param_4[5] = param_4[5] + iVar5;
  param_4[7] = param_4[5] + param_4[0x15];
  if (local_a != '\0') {
    if (*(byte *)(param_1 + 0x226) < 2) {
      FUN_00407c24(param_4 + 4,0,0xfffffffc);
      iVar4 = FUN_0055aa54(param_4 + 4,0);
      iVar5 = (int)(iVar4 - 9U) >> 1;
      if (iVar5 < 0) {
        iVar5 = iVar5 + (uint)((iVar4 - 9U & 1) != 0);
      }
      param_4[0xc] = iVar5 + param_4[4];
      param_4[0xd] = param_4[7];
      param_4[0xe] = param_4[0xc] + 9;
      param_4[0xf] = param_4[0xd] + 9;
    }
    if (param_6 == 2) {
      cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
      if (cVar2 == '\0') {
LAB_00509991:
        FUN_00407c24(param_4 + 0xc,1,1);
      }
      else {
        iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
        if (iVar4 != 0) {
          iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
          if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) != '\0') goto LAB_00509991;
        }
      }
    }
  }
  if (*(char *)(param_1 + 0x2a1) == '\0') {
LAB_00509a03:
    FUN_00407b64(0,0,0,&local_40,0);
    piVar7 = param_4 + (uint)bVar9 * -2 + 0x11;
    param_4[0x10] = local_40;
    *piVar7 = aiStack_3c[(uint)bVar9 * -2];
    piVar7[(uint)bVar9 * -2 + 1] = aiStack_3c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (aiStack_3c + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  }
  else {
    cVar2 = FUN_004045b4(param_1);
    if (((cVar2 == '\0') && (*(char *)(*(int *)(param_1 + 0x288) + 0x54) == '\0')) || (param_6 != 2)
       ) goto LAB_00509a03;
    FUN_0045a1b0(local_8,&local_44);
    if ((local_44 == 0) || (param_5 != 0)) goto LAB_00509a03;
    piVar8 = param_4 + (uint)bVar9 * -2 + 0x11;
    piVar7 = param_4 + (uint)bVar9 * -2 + 5;
    param_4[0x10] = param_4[4];
    *piVar8 = *piVar7;
    piVar8[(uint)bVar9 * -2 + 1] = piVar7[(uint)bVar9 * -2 + 1];
    (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (piVar7 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    InflateRect((LPRECT)(param_4 + 0x10),3,0);
    param_4[0x13] = param_4[0x13] + 3;
  }
  param_4[0x16] = param_4[4];
  param_4[0x17] = param_4[5];
  if (param_6 != 2) goto LAB_00509e7e;
  cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0x288),0);
  if (cVar2 != '\0') {
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
    if (iVar4 == 0) goto LAB_00509e7e;
    iVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288));
    if (*(char *)(*(int *)(iVar4 + 0xbc) + 5) == '\0') goto LAB_00509e7e;
  }
  FUN_00407c24(param_4 + 4,1,1);
LAB_00509e7e:
  puVar1 = puStack_58;
  *in_FS_OFFSET = uStack_60;
  puStack_58 = &LAB_00509ea8;
  puStack_5c = (undefined1 *)0x509e98;
  FUN_00405300(&local_48,2,puVar1);
  puStack_5c = (undefined1 *)0x509ea0;
  FUN_004052dc(local_1c + 3);
  return;
}

