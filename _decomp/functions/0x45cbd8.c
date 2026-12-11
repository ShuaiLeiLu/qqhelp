// rea decompile_all
// name: FUN_0045cbd8
// address: 0x45cbd8
// body: available
// range: 0x45cbd8-0x45cdd0 inclusive
// range: 0x45cdd8-0x45ce6d inclusive
// range: 0x45cf16-0x45cf58 inclusive
// range: 0x45d00e-0x45d014 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45cda0 (push 0x45cdd1 followed by fs-segment stack chaining); handler 0x45cdd1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x45cf28 (push 0x45cf59 followed by fs-segment stack chaining); handler 0x45cf59 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045cbd8(int *param_1,byte param_2,undefined4 *param_3,int param_4)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  uint *in_FS_OFFSET;
  undefined1 auStackY_e4 [128];
  undefined1 local_44 [8];
  int local_3c;
  int local_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int local_24;
  int local_20;
  uint local_1c;
  uint local_18;
  int local_14;
  int local_10;
  byte local_9;
  int *local_8;
  
  local_34 = *param_3;
  uStack_30 = param_3[1];
  uStack_2c = param_3[2];
  uStack_28 = param_3[3];
  local_9 = param_2;
  local_8 = param_1;
  if ((param_2 == 0) || ((&DAT_00776d48)[param_2] != *(char *)((int)param_1 + 0x61))) {
    if ((param_1[0x24] != 0) && (param_1[0x25] != 0)) {
      local_10 = param_1[0x10];
      local_14 = param_1[0x11];
      local_18 = param_1[0x12];
      local_1c = param_1[0x13];
      cVar2 = FUN_00460e20(param_1[0xc]);
      if (cVar2 == '\0') {
        FUN_00427404(*(undefined4 *)(local_8[0xc] + 0x48),*(undefined4 *)(local_8[0xc] + 0x4c),
                     &local_24);
      }
      else {
        (**(code **)(*(int *)local_8[0xc] + 0x44))((int *)local_8[0xc],local_44);
        local_24 = local_3c;
        local_20 = local_38;
      }
      if ((*(byte *)((int)local_8 + 0x61) & 4) == 0) {
        if ((*(byte *)((int)local_8 + 0x61) & 1) == 0) {
          local_10 = MulDiv(local_8[0x22],local_24,local_8[0x24]);
          iVar3 = (int)local_18 >> 1;
          if (iVar3 < 0) {
            iVar3 = iVar3 + (uint)((local_18 & 1) != 0);
          }
          local_10 = local_10 - iVar3;
        }
      }
      else if ((*(byte *)((int)local_8 + 0x61) & 1) == 0) {
        local_10 = local_24 - (local_8[0x24] - local_8[0x22]);
      }
      else {
        local_18 = local_24 - (local_8[0x24] - local_8[0x22]);
      }
      if ((*(byte *)((int)local_8 + 0x61) & 8) == 0) {
        if ((*(byte *)((int)local_8 + 0x61) & 2) == 0) {
          local_14 = MulDiv(local_8[0x23],local_20,local_8[0x25]);
          iVar3 = (int)local_1c >> 1;
          if (iVar3 < 0) {
            iVar3 = iVar3 + (uint)((local_1c & 1) != 0);
          }
          local_14 = local_14 - iVar3;
        }
      }
      else if ((*(byte *)((int)local_8 + 0x61) & 2) == 0) {
        local_14 = local_20 - (local_8[0x25] - local_8[0x23]);
      }
      else {
        local_1c = local_20 - (local_8[0x25] - local_8[0x23]);
      }
      *(undefined1 *)((int)local_8 + 0x62) = 1;
      *in_FS_OFFSET = (uint)(auStackY_e4 + 0x88);
      (**(code **)(*local_8 + 0x84))(local_8,local_10,local_14,local_1c,local_18);
      *in_FS_OFFSET = local_1c;
      *(undefined1 *)((int)local_8 + 0x62) = 0;
      return;
    }
    if (param_2 == 0) {
      return;
    }
  }
  local_18 = *(int *)(*(int *)(param_4 + -8) + 8) - **(int **)(param_4 + -8);
  if ((((int)local_18 < 0) || ((byte)(param_2 - 3) < 2)) || (param_2 == 6)) {
    local_18 = param_1[0x12];
  }
  local_1c = *(int *)(*(int *)(param_4 + -8) + 0xc) - *(int *)(*(int *)(param_4 + -8) + 4);
  if ((((int)local_1c < 0) || ((byte)(param_2 - 1) < 2)) || (param_2 == 6)) {
    local_1c = param_1[0x13];
  }
  local_10 = **(int **)(param_4 + -8);
  local_14 = *(int *)(*(int *)(param_4 + -8) + 4);
  switch(param_2) {
  case 1:
    piVar1 = (int *)(*(int *)(param_4 + -8) + 4);
    *piVar1 = *piVar1 + local_1c;
    break;
  case 2:
    piVar1 = (int *)(*(int *)(param_4 + -8) + 0xc);
    *piVar1 = *piVar1 - local_1c;
    local_14 = *(int *)(*(int *)(param_4 + -8) + 0xc);
    break;
  case 3:
    **(int **)(param_4 + -8) = **(int **)(param_4 + -8) + local_18;
    break;
  case 4:
    piVar1 = (int *)(*(int *)(param_4 + -8) + 8);
    *piVar1 = *piVar1 - local_18;
    local_10 = *(int *)(*(int *)(param_4 + -8) + 8);
    break;
  case 6:
    local_10 = param_1[0x10];
    local_14 = param_1[0x11];
    (**(code **)(**(int **)(param_4 + -4) + 0xa8))
              (*(int **)(param_4 + -4),param_1,&local_10,&local_34,*(undefined4 *)(param_4 + -8));
  }
  *(undefined1 *)((int)local_8 + 0x62) = 1;
  *in_FS_OFFSET = (uint)(auStackY_e4 + 0x88);
  (**(code **)(*local_8 + 0x84))(local_8,local_10,local_14,local_1c,local_18);
  *in_FS_OFFSET = local_1c;
  *(undefined1 *)((int)local_8 + 0x62) = 0;
  return;
}

