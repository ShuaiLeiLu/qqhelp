// rea decompile_all
// name: FUN_005105d0
// address: 0x5105d0
// body: available
// range: 0x5105d0-0x51085a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005105d0(undefined4 param_1,undefined4 param_2,undefined4 *param_3,char param_4,
                 byte param_5,int param_6,int param_7,undefined4 param_8,char param_9,int param_10)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  undefined1 local_5c [16];
  int local_4c;
  undefined1 local_48 [36];
  undefined4 local_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  int *local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_24 = *param_3;
  local_20 = param_3[1];
  uStack_1c = param_3[2];
  uStack_18 = param_3[3];
  iVar5 = -1;
  local_10 = param_2;
  local_c = param_1;
  local_14 = (int *)FUN_0043b30c(PTR_LAB_00434d90,1);
  (**(code **)(*local_14 + 8))(local_14,local_c);
  FUN_0043c8ec(local_14,7);
  if (param_4 != '\0') {
    iVar2 = FUN_0055aa68(&local_24,0);
    iVar2 = -iVar2;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 7;
    }
    FUN_00407c24(&local_24,0,iVar2 >> 3);
  }
  if (param_10 == 1) {
    param_7 = 0;
  }
  if (0 < param_7) {
    param_6 = 0;
  }
  if (param_9 == '\0') {
    iVar5 = 0;
  }
  else if (param_7 == 0) {
    iVar5 = 0;
  }
  else if (param_7 == 1) {
    cVar1 = FUN_0043b9c8(local_c);
    if (((cVar1 == '\x02') || (*(int *)PTR_DAT_00786e3c == 0)) ||
       (cVar1 = FUN_00569920(*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0xc4),3), cVar1 != '\0')) {
      iVar5 = 0;
    }
    else {
      iVar5 = 1;
    }
  }
  else if (param_7 == 2) {
    iVar5 = param_5 + 2;
    if (param_10 <= iVar5) {
      cVar1 = FUN_0043b9c8(local_c);
      if (((cVar1 == '\x02') || (*(int *)PTR_DAT_00786e3c == 0)) ||
         (cVar1 = FUN_00569920(*(undefined4 *)(*(int *)PTR_DAT_00786e3c + 0xc4),3), cVar1 != '\0'))
      {
        iVar5 = 0;
      }
      else {
        iVar5 = FUN_0043da8c(1,param_10 + -1);
      }
    }
  }
  else if (param_7 == 3) {
    if (param_10 < 3) {
      iVar5 = 0;
    }
    else {
      iVar5 = 2;
    }
  }
  iVar2 = (**(code **)(*local_14 + 0x2c))();
  iVar2 = iVar2 / param_10;
  iVar3 = (**(code **)(*local_14 + 0x20))();
  iVar3 = iVar3 + -1;
  uVar4 = FUN_0043b8dc(local_14);
  local_4c = FUN_00436e38(uVar4,iVar5 * iVar2,iVar3);
  local_8 = local_4c;
  if ((param_9 == '\0') && (param_6 != 0)) {
    piVar6 = local_14;
    (**(code **)(*local_14 + 0x20))();
    FUN_00407b64(iVar2 * iVar5,0,(iVar5 + 1) * iVar2 + -1);
    local_4c = param_6;
    FUN_005128fc(local_10,local_24,local_20,0xff00ff,(double)((float)param_6 / _DAT_0051085c),
                 local_5c,piVar6);
  }
  else {
    FUN_0055af0c(local_10,0,0,local_48);
    uVar4 = local_20;
    (**(code **)(*local_14 + 0x20))();
    FUN_00407b64(iVar2 * iVar5,0,(iVar5 + 1) * iVar2 + -1);
    FUN_0051584c(local_10,local_14,local_24,local_48,local_8,local_5c,uVar4);
  }
  if (param_4 != '\0') {
    uVar4 = FUN_0055aa68(&local_24,0);
    FUN_00407c24(&local_24,0,uVar4);
    iVar3 = (**(code **)(*local_14 + 0x20))();
    FUN_00407b64(iVar2 * iVar5,0,(iVar5 + 1) * iVar2 + -1,local_5c,iVar3 + -1);
    FUN_00510314(local_10,local_14,&local_24);
  }
  FUN_00414340(&local_14);
  return;
}

