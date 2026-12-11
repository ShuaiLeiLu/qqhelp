// rea decompile_all
// name: FUN_005738bc
// address: 0x5738bc
// body: available
// range: 0x5738bc-0x573b1c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005738bc(undefined4 param_1,int *param_2,uint param_3,int *param_4,byte param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined3 uVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  char cVar4;
  int *piVar5;
  bool bVar6;
  byte bVar7;
  int aiStackY_1814 [1520];
  int local_38 [4];
  tagRECT local_28;
  int local_18;
  int local_14 [4];
  
  bVar7 = 0;
  local_28.left = *param_2;
  local_18 = local_28.left;
  local_28.top = param_2[1];
  local_14[0] = local_28.top;
  local_28.right = param_2[2];
  local_14[1] = local_28.right;
  local_28.bottom = param_2[3];
  local_14[2] = local_28.bottom;
  local_14[3] = param_1;
  cVar4 = (char)param_3;
  uVar1 = *(undefined4 *)(&DAT_0077afd4 + (param_3 & 0xff) * 4);
  uVar2 = *(undefined4 *)(&DAT_0077b000 + (param_3 & 0xff) * 4);
  if (cVar4 != '\0') {
    uVar3 = (undefined3)(param_3 >> 8);
    if ((cVar4 == '\x01') || ((byte)(cVar4 - 8U) < 2)) {
      FUN_00573508(param_1,&local_18,uVar1,local_38,CONCAT31(uVar3,param_5),uVar2);
      local_18 = local_38[0];
      local_14[(uint)bVar7 * -2] = local_14[(uint)bVar7 * -2 + -8];
      local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -7];
      (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
           (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -7)[(uint)bVar7 * -2 + 1];
    }
    else if (cVar4 == '\n') {
      FUN_005735fc(param_1,&local_18,uVar1,local_38,CONCAT31(uVar3,param_5),2,uVar2);
      local_18 = local_38[0];
      local_14[(uint)bVar7 * -2] = local_14[(uint)bVar7 * -2 + -8];
      local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -7];
      (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
           (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -7)[(uint)bVar7 * -2 + 1];
    }
    else if ((cVar4 == '\x04') || (cVar4 == '\x06')) {
      FUN_00573664(param_1,&local_18,CONCAT31(uVar3,cVar4 == '\x04'),local_38,
                   CONCAT31(uVar3,param_5));
      local_18 = local_38[0];
      local_14[(uint)bVar7 * -2] = local_14[(uint)bVar7 * -2 + -8];
      local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -7];
      (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
           (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -7)[(uint)bVar7 * -2 + 1];
    }
    else if ((cVar4 == '\x05') || (cVar4 == '\a')) {
      FUN_00573718(param_1,&local_18,CONCAT31(uVar3,cVar4 == '\x05'),local_38,
                   CONCAT31(uVar3,param_5));
      local_18 = local_38[0];
      local_14[(uint)bVar7 * -2] = local_14[(uint)bVar7 * -2 + -8];
      local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + -7];
      (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
           (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + -7)[(uint)bVar7 * -2 + 1];
    }
    else {
      if ((param_5 & 4) != 0) {
        FUN_00436e64(param_1,local_28.right + -1,local_28.top,uVar2);
        uVar3 = extraout_var;
      }
      if (((param_5 & 2) != 0) && ((param_5 & 4) == 0)) {
        FUN_00436e64(local_14[3],local_28.right + -1,local_28.top,uVar1);
        uVar3 = extraout_var_00;
      }
      if ((param_5 & 8) != 0) {
        FUN_00436e64(local_14[3],local_28.left,local_28.bottom + -1,uVar2);
        uVar3 = extraout_var_01;
      }
      if (((param_5 & 1) != 0) && ((param_5 & 8) == 0)) {
        FUN_00436e64(local_14[3],local_28.left,local_28.bottom + -1,uVar1);
        uVar3 = extraout_var_02;
      }
      if (((param_5 & 2) != 0) && ((param_5 & 1) == 0)) {
        FUN_00436e64(local_14[3],local_28.left,local_28.top + 1,uVar2);
        uVar3 = extraout_var_03;
      }
      if (((param_5 & 2) == 0) && ((param_5 & 1) != 0)) {
        FUN_00436e64(local_14[3],local_28.left + 1,local_28.top,uVar2);
        uVar3 = extraout_var_04;
      }
      if (((param_5 & 8) != 0) && ((param_5 & 4) == 0)) {
        FUN_00436e64(local_14[3],local_28.right + -1,local_28.bottom + -2,uVar1);
        uVar3 = extraout_var_05;
      }
      bVar6 = (param_5 & 8) == 0;
      if ((bVar6) && ((param_5 & 4) != 0)) {
        FUN_00436e64(local_14[3],local_28.right + -2,local_28.bottom + -1,uVar1);
        uVar3 = extraout_var_06;
      }
      local_28.left = local_28.left + 1;
      local_28.top = local_28.top + 1;
      FUN_00573508(local_14[3],&local_28,uVar2,local_38,CONCAT31(uVar3,param_5),uVar2);
      OffsetRect(&local_28,-1,-1);
      FUN_00573508(local_14[3],&local_28,uVar1,local_38,param_5,uVar1);
      if ((param_5 & 1) != 0) {
        local_18 = local_18 + 2;
      }
      if ((param_5 & 2) != 0) {
        local_14[0] = local_14[0] + 2;
      }
      if ((param_5 & 4) != 0) {
        local_14[1] = local_14[1] + -2;
      }
      if (!bVar6) {
        local_14[2] = local_14[2] + -2;
      }
    }
  }
  piVar5 = param_4 + (uint)bVar7 * -2 + 1;
  *param_4 = local_18;
  *piVar5 = local_14[(uint)bVar7 * -2];
  piVar5[(uint)bVar7 * -2 + 1] = local_14[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
  (piVar5 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
       (local_14 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
  return;
}

