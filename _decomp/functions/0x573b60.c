// rea decompile_all
// name: FUN_00573b60
// address: 0x573b60
// body: available
// range: 0x573b60-0x573ef7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00573b60(undefined4 param_1,int *param_2,undefined4 param_3,int *param_4,byte param_5,
                 char param_6)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined3 uVar3;
  undefined3 extraout_var;
  int *piVar4;
  byte bVar5;
  int aiStackY_181c [1521];
  undefined4 uVar6;
  int local_40 [4];
  tagRECT local_30;
  int local_20;
  int local_1c [4];
  undefined4 local_c;
  undefined4 local_8;
  
  bVar5 = 0;
  local_20 = *param_2;
  local_1c[0] = param_2[1];
  local_1c[1] = param_2[2];
  local_1c[2] = param_2[3];
  if (param_6 != '\0') {
    if ((param_6 == '\x01') || ((byte)(param_6 - 8U) < 2)) {
      if (param_6 == '\b') {
        uVar2 = FUN_00573124(param_3,0x32);
        uVar1 = FUN_00573160(param_3,100);
      }
      else if (param_6 == '\t') {
        uVar2 = FUN_00573160(param_3,100);
        uVar1 = FUN_00573124(param_3,0x32);
      }
      else {
        uVar2 = FUN_00573124(param_3,0x32);
        uVar1 = uVar2;
      }
      FUN_00573508(param_1,&local_20,uVar2,local_40,param_5,uVar1);
      local_20 = local_40[0];
      local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
      local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
      (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
           (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
    }
    else if (param_6 == '\n') {
      uVar2 = FUN_00573124(param_3,0x32);
      FUN_00573508(param_1,&local_20,uVar2,local_40,param_5,uVar2);
      local_20 = local_40[0];
      local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
      uVar1 = uVar2;
      local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
      (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
           (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
      FUN_00573508(param_1,&local_20,uVar2,local_40,param_5,uVar1);
      local_20 = local_40[0];
      local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
      local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
      (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
           (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
    }
    else if ((param_6 == '\x04') || (param_6 == '\x06')) {
      local_8 = FUN_00573124(param_3,0x32);
      local_c = FUN_00573124(param_3,100);
      local_1c[3] = FUN_00573160(param_3,0x32);
      uVar1 = FUN_00573160(param_3,100);
      if (param_6 == '\x04') {
        FUN_00573508(param_1,&local_20,local_8,local_40,param_5,uVar1);
        local_20 = local_40[0];
        local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
        local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
             local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
        (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
             (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
        FUN_00573508(param_1,&local_20,local_c,local_40,
                     CONCAT31((int3)((uint)local_1c[3] >> 8),param_5),local_1c[3]);
        local_20 = local_40[0];
        local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
        local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
             local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
        (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
             (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
      }
      else {
        FUN_00573508(param_1,&local_20,local_1c[3],local_40,param_5,local_c);
        local_20 = local_40[0];
        local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
        local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
             local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
        (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
             (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
        FUN_00573508(param_1,&local_20,uVar1,local_40,CONCAT31((int3)((uint)local_8 >> 8),param_5),
                     local_8);
        local_20 = local_40[0];
        local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
        local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
             local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
        (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
             (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
      }
    }
    else if ((param_6 == '\x05') || (param_6 == '\a')) {
      FUN_005737d0(param_1,&local_20,param_3,local_40,param_5,param_6 == '\x05');
      local_20 = local_40[0];
      local_1c[(uint)bVar5 * -2] = aiStackY_181c[(uint)bVar5 * -2 + 0x5f8];
      local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -7];
      (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
           (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -7)[(uint)bVar5 * -2 + 1];
    }
    else {
      if (param_6 == '\x02') {
        uVar1 = FUN_00573124(param_3,0x32);
        uVar2 = FUN_00573160(param_3,100);
      }
      else {
        uVar1 = FUN_00573160(param_3,100);
        uVar2 = FUN_00573124(param_3,0x32);
      }
      local_30.left = local_20;
      local_1c[(uint)bVar5 * -2 + -4] = local_1c[(uint)bVar5 * -2];
      uVar6 = uVar2;
      local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + -3] =
           local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
      (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + -3)[(uint)bVar5 * -2 + 1] =
           (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
      if ((param_5 & 4) != 0) {
        uVar2 = FUN_00436e64(param_1,local_30.right + -1,local_30.top,uVar6);
      }
      if (((param_5 & 2) != 0) && ((param_5 & 4) == 0)) {
        uVar2 = FUN_00436e64(param_1,local_30.right + -1,local_30.top,uVar1);
      }
      if ((param_5 & 8) != 0) {
        uVar2 = FUN_00436e64(param_1,local_30.left,local_30.bottom + -1,uVar6);
      }
      if (((param_5 & 1) != 0) && ((param_5 & 8) == 0)) {
        uVar2 = FUN_00436e64(param_1,local_30.left,local_30.bottom + -1,uVar1);
      }
      if (((param_5 & 2) != 0) && ((param_5 & 1) == 0)) {
        uVar2 = FUN_00436e64(param_1,local_30.left,local_30.top + 1,uVar6);
      }
      if (((param_5 & 2) == 0) && ((param_5 & 1) != 0)) {
        uVar2 = FUN_00436e64(param_1,local_30.left + 1,local_30.top,uVar6);
      }
      if (((param_5 & 8) != 0) && ((param_5 & 4) == 0)) {
        uVar2 = FUN_00436e64(param_1,local_30.right + -1,local_30.bottom + -2,uVar1);
      }
      uVar3 = (undefined3)((uint)uVar2 >> 8);
      if (((param_5 & 8) == 0) && ((param_5 & 4) != 0)) {
        FUN_00436e64(param_1,local_30.right + -2,local_30.bottom + -1,uVar1);
        uVar3 = extraout_var;
      }
      local_30.left = local_30.left + 1;
      local_30.top = local_30.top + 1;
      FUN_00573508(param_1,&local_30,uVar6,local_40,CONCAT31(uVar3,param_5),uVar6);
      OffsetRect(&local_30,-1,-1);
      FUN_00573508(param_1,&local_30,uVar1,local_40,param_5,uVar1);
      if ((param_5 & 1) != 0) {
        local_20 = local_20 + 2;
      }
      if ((param_5 & 2) != 0) {
        local_1c[0] = local_1c[0] + 2;
      }
      if ((param_5 & 4) != 0) {
        local_1c[1] = local_1c[1] + -2;
      }
      if ((param_5 & 8) != 0) {
        local_1c[2] = local_1c[2] + -2;
      }
    }
  }
  piVar4 = param_4 + (uint)bVar5 * -2 + 1;
  *param_4 = local_20;
  *piVar4 = local_1c[(uint)bVar5 * -2];
  piVar4[(uint)bVar5 * -2 + 1] = local_1c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  (piVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
       (local_1c + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
  return;
}

