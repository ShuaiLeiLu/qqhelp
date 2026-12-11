// rea decompile_all
// name: FUN_004d1db0
// address: 0x4d1db0
// body: available
// range: 0x4d1db0-0x4d20bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_004d1db0(int *param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  int aiStackY_1824 [1519];
  int *piVar5;
  undefined4 uVar6;
  undefined4 local_64;
  undefined4 local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 uStack_48;
  uint local_38;
  undefined1 local_34;
  int local_30;
  undefined1 local_2c;
  undefined1 local_2b;
  int local_28;
  undefined1 local_24;
  undefined1 local_23;
  undefined4 local_20;
  int aiStack_1c [3];
  
  bVar4 = 0;
  local_60 = param_2;
  cVar1 = FUN_00404544(param_1,PTR_LAB_004cafa4);
  if (cVar1 == '\0') {
    cVar1 = FUN_00404544(param_1,PTR_LAB_004ce554);
    if (cVar1 == '\0') {
      cVar1 = FUN_00404544(param_1,PTR_PTR_004ff9ec);
      if (cVar1 == '\0') {
        return;
      }
      local_5c = param_1[0x71];
      local_54 = FUN_004859d4(param_1);
      local_58 = param_1[0x70];
      local_4c = FUN_0056d940(param_1[0x66]);
      local_28 = (**(code **)(*param_1 + 0xa4))();
      if ((((local_28 == 0) && (*(int *)(*(int *)(param_1[0x66] + 0x44) + 0x30) != 0)) &&
          (-1 < *(int *)(param_1[0x66] + 0x34))) &&
         (iVar2 = FUN_0056d940(param_1[0x66]),
         *(int *)(*(int *)(iVar2 + 0x7894) + 0x40 + *(int *)(param_1[0x66] + 0x34) * 300) == 100)) {
        uVar6 = 0;
        iVar2 = param_1[0x66];
        uVar3 = FUN_0056d940(iVar2);
        local_50 = FUN_0056c598(param_1,*(undefined4 *)(iVar2 + 0x34),uVar3,uVar6);
      }
      else {
        local_50 = *(undefined4 *)(param_1[0x66] + 0x34);
      }
      local_64 = *(undefined4 *)(param_1[0x66] + 0x4c);
      FUN_005011f4(param_1,1,&local_20);
      uStack_48 = local_20;
      aiStackY_1824[(uint)bVar4 * -2 + 0x5f8] = aiStack_1c[(uint)bVar4 * -2];
      aiStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + -9] =
           aiStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
      (aiStack_1c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + -9)[(uint)bVar4 * -2 + 1] =
           (aiStack_1c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
      local_38 = FUN_004859f8(param_1);
      local_38 = local_38 & 0x7f;
      local_34 = (**(code **)(*param_1 + 0x50))();
      local_30 = param_1[0x6e];
      local_2c = (undefined1)param_1[0x5c];
      local_2b = (**(code **)(*param_1 + 0x90))();
      local_24 = (undefined1)param_1[0x6d];
      local_23 = *(undefined1 *)((int)param_1 + 0x1e2);
    }
    else {
      local_5c = param_1[0x9b];
      local_54 = FUN_004865b0(param_1);
      local_58 = param_1[0x9a];
      local_50 = *(undefined4 *)(param_1[0x8d] + 0x34);
      local_4c = FUN_0056d940(param_1[0x8d]);
      local_64 = *(undefined4 *)(param_1[0x8d] + 0x4c);
      FUN_004cf1b4(param_1,&local_20);
      uStack_48 = local_20;
      aiStackY_1824[(uint)bVar4 * -2 + 0x5f8] = aiStack_1c[(uint)bVar4 * -2];
      aiStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + -9] =
           aiStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
      (aiStack_1c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + -9)[(uint)bVar4 * -2 + 1] =
           (aiStack_1c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
      local_38 = FUN_004867f4(param_1);
      local_38 = local_38 & 0x7f;
      local_34 = (**(code **)(*param_1 + 0x50))();
      local_30 = param_1[0x98];
      local_2c = FUN_004cf0f8(param_1);
      local_2b = FUN_004d1414(param_1);
      local_28 = FUN_004cec2c(param_1);
      local_24 = (undefined1)param_1[0x97];
      local_23 = *(undefined1 *)((int)param_1 + 0x292);
    }
  }
  else {
    local_5c = param_1[0x98];
    local_54 = 0;
    local_58 = FUN_004cc038(param_1);
    local_50 = *(undefined4 *)(param_1[0x86] + 0x34);
    local_4c = FUN_0056d940(param_1[0x86]);
    local_64 = *(undefined4 *)(param_1[0x86] + 0x4c);
    FUN_004cc160(param_1,&local_20);
    uStack_48 = local_20;
    aiStackY_1824[(uint)bVar4 * -2 + 0x5f8] = aiStack_1c[(uint)bVar4 * -2];
    piVar5 = param_1;
    aiStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + -9] =
         aiStack_1c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    (aiStack_1c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + -9)[(uint)bVar4 * -2 + 1] =
         (aiStack_1c + (uint)bVar4 * -2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
    local_38 = 1;
    local_34 = (**(code **)(*piVar5 + 0x50))();
    local_30 = 0;
    iVar2 = FUN_004cbb90(piVar5);
    local_2c = iVar2 == 2;
    cVar1 = FUN_0056e41c(param_1[0x86],0);
    if (((cVar1 == '\0') || (iVar2 = FUN_0056d940(param_1[0x86]), iVar2 == 0)) ||
       (iVar2 = FUN_0056d940(param_1[0x86]), *(char *)(*(int *)(iVar2 + 0x80) + 6) == '\0')) {
      local_2b = 0;
    }
    else {
      local_2b = 1;
    }
    local_28 = FUN_004cbb90(param_1);
    local_24 = DAT_004d20bc;
    local_23 = *(undefined1 *)((int)param_1 + 0x24e);
  }
  FUN_004d1598(&local_64);
  return;
}

