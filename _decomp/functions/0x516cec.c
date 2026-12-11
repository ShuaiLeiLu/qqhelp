// rea decompile_all
// name: FUN_00516cec
// address: 0x516cec
// body: available
// range: 0x516cec-0x51706b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00516cec(int *param_1,int *param_2,int *param_3,uint param_4,undefined4 *param_5,
                 int *param_6,int param_7,int param_8,char param_9,byte param_10)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  byte bVar5;
  int aiStackY_1810 [1522];
  undefined4 local_34 [4];
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  bVar5 = 0;
  if ((param_4 & 2) == 2) {
    if (param_10 == 0) {
      param_10 = 1;
    }
    else if (param_10 == 1) {
      param_10 = 0;
    }
  }
  FUN_00407b80(param_1[2] - *param_1,param_1[3] - param_1[1],&local_14);
  FUN_00407b64(0,0,*param_3,local_34,param_3[1]);
  piVar4 = param_5 + (uint)bVar5 * -2 + 1;
  *param_5 = local_34[0];
  *piVar4 = aiStackY_1810[(uint)bVar5 * -2 + 0x5f8];
  piVar4[(uint)bVar5 * -2 + 1] = aiStackY_1810[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
  (piVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
       (aiStackY_1810 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
  FUN_00407b80(*param_3,param_3[1],&local_1c);
  if (param_10 < 2) {
    uVar2 = (local_10 - param_2[1]) + 1;
    iVar3 = (int)uVar2 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
    }
    param_6[1] = iVar3;
    uVar2 = (local_10 - local_18) + 1;
    local_8 = (int)uVar2 >> 1;
    if (local_8 < 0) {
      local_8 = local_8 + (uint)((uVar2 & 1) != 0);
    }
  }
  else {
    uVar2 = (local_14 - *param_2) + 1;
    iVar3 = (int)uVar2 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
    }
    *param_6 = iVar3;
    uVar2 = (local_14 - local_1c) + 1;
    local_c = (int)uVar2 >> 1;
    if (local_c < 0) {
      local_c = local_c + (uint)((uVar2 & 1) != 0);
    }
  }
  if ((local_1c == 0) || (*param_2 == 0)) {
    param_7 = 0;
  }
  if (param_8 == -1) {
    if (param_7 < 0) {
      FUN_00407b80(*param_2 + local_1c,param_2[1] + local_18,&local_24);
      if (param_10 < 2) {
        local_24 = local_14 - local_24;
      }
      else {
        local_24 = local_10 - local_20;
      }
      param_8 = local_24 / 3;
      param_7 = param_8;
    }
    else {
      FUN_00407b80(*param_2 + param_7 + local_1c,param_2[1] + param_7 + local_18,&local_24);
      if (param_9 == '\x02') {
        if (param_10 < 2) {
          uVar2 = (local_14 - local_24) + 1;
          param_8 = (int)uVar2 >> 1;
          if (param_8 < 0) {
            param_8 = param_8 + (uint)((uVar2 & 1) != 0);
          }
        }
        else {
          uVar2 = (local_10 - local_20) + 1;
          param_8 = (int)uVar2 >> 1;
          if (param_8 < 0) {
            param_8 = param_8 + (uint)((uVar2 & 1) != 0);
          }
        }
      }
      else {
        param_8 = 2;
      }
    }
  }
  else if (param_7 < 0) {
    FUN_00407b80(local_14 - (*param_2 + param_8),local_10 - (param_2[1] + param_8),&local_24);
    if (param_10 < 2) {
      param_7 = local_24 - local_1c >> 1;
      if (param_7 < 0) {
        param_7 = param_7 + (uint)((local_24 - local_1c & 1U) != 0);
      }
    }
    else {
      param_7 = local_20 - local_18 >> 1;
      if (param_7 < 0) {
        param_7 = param_7 + (uint)((local_20 - local_18 & 1U) != 0);
      }
    }
  }
  if (param_10 == 0) {
    if (param_9 == '\0') {
      *param_6 = param_8;
      local_c = param_8 + *param_2 + param_7;
      uVar1 = FUN_0043da8c(*param_3,(param_1[2] - param_8) - local_c);
      param_5[2] = uVar1;
    }
    else if (param_9 == '\x01') {
      local_c = (local_14 - param_8) - local_1c;
      *param_6 = (local_c - param_7) - *param_2;
    }
    else if (param_9 == '\x02') {
      uVar2 = ((local_14 - local_1c) - param_7) - *param_2;
      iVar3 = (int)uVar2 >> 1;
      if (iVar3 < 0) {
        iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
      }
      iVar3 = FUN_0043db50(iVar3,param_8);
      *param_6 = iVar3;
      local_c = iVar3 + param_7 + *param_2;
    }
  }
  else if (param_10 == 1) {
    if (param_9 == '\0') {
      iVar3 = param_8 + local_1c + param_7;
      *param_6 = iVar3;
      local_c = (iVar3 - param_7) - *param_3;
    }
    else if (param_9 == '\x01') {
      iVar3 = (local_14 - param_8) - *param_2;
      *param_6 = iVar3;
      local_c = (iVar3 - param_7) - *param_3;
    }
    else if (param_9 == '\x02') {
      uVar2 = ((local_14 - local_1c) - param_7) - *param_2;
      local_c = (int)uVar2 >> 1;
      if (local_c < 0) {
        local_c = local_c + (uint)((uVar2 & 1) != 0);
      }
      *param_6 = local_c + param_7 + local_1c;
    }
  }
  else if (param_10 == 2) {
    uVar2 = ((local_10 - param_2[1]) - param_7) - param_3[1];
    iVar3 = (int)uVar2 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
    }
    param_6[1] = iVar3;
    local_8 = iVar3 + param_2[1] + param_7;
  }
  else if (param_10 == 3) {
    uVar2 = ((local_10 - param_2[1]) - param_7) - param_3[1];
    iVar3 = (int)uVar2 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((uVar2 & 1) != 0);
    }
    iVar3 = (local_10 - param_2[1]) - iVar3;
    param_6[1] = iVar3;
    local_8 = (iVar3 - param_7) - local_18;
  }
  *param_6 = *param_6 + *param_1;
  param_6[1] = param_6[1] + param_1[1];
  FUN_00407c24(param_5,*param_1 + local_c,param_1[1] + local_8);
  return;
}

