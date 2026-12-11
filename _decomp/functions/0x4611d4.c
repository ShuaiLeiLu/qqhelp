// rea decompile_all
// name: FUN_004611d4
// address: 0x4611d4
// body: available
// range: 0x4611d4-0x461595 inclusive
// range: 0x46159d-0x4615a5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x461298 (push 0x461596 followed by fs-segment stack chaining); handler 0x461596 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004611d4(int *param_1,int *param_2,int *param_3,int *param_4,int *param_5)

{
  char cVar1;
  int iVar2;
  BOOL BVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_7c;
  undefined1 *puStack_78;
  RECT local_61;
  char local_51;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  int *local_8;
  
  local_c = param_3;
  local_8 = param_2;
  cVar1 = FUN_00460e20(param_1);
  if ((cVar1 != '\0') && (iVar2 = FUN_0045d814(param_1), iVar2 != 0)) {
    (**(code **)(*param_1 + 0x44))(param_1,&local_61);
    (**(code **)(*param_1 + 0x8c))(param_1,&local_61);
    puStack_78 = (undefined1 *)0x461223;
    BVar3 = IsRectEmpty(&local_61);
    if (BVar3 == 0) {
      local_18 = param_1[0x12] - (local_61.right - local_61.left);
      local_1c = param_1[0x13] - (local_61.bottom - local_61.top);
      if (0 < *local_8) {
        *local_8 = *local_8 - local_18;
      }
      if (0 < *local_c) {
        *local_c = *local_c - local_1c;
      }
      if (0 < *param_5) {
        *param_5 = *param_5 - local_18;
      }
      if (0 < *param_4) {
        *param_4 = *param_4 - local_1c;
      }
      puStack_78 = &LAB_00461596;
      uStack_7c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_7c;
      local_24 = 0;
      local_34 = 0;
      local_28 = 0;
      local_38 = 0;
      local_2c = 0;
      local_3c = 0;
      local_30 = 0;
      local_40 = 0;
      local_14 = local_1c;
      local_10 = local_18;
      iVar2 = FUN_0045d814(param_1);
      if (-1 < iVar2 + -1) {
        local_20 = 0;
        do {
          iVar4 = FUN_0045d7d8(param_1,local_20);
          if ((*(char *)(iVar4 + 0x57) != '\0') ||
             (((*(byte *)(iVar4 + 0x1c) & 0x10) != 0 && ((*(byte *)(iVar4 + 0x51) & 4) == 0)))) {
            FUN_00461150(iVar4,&local_44,&local_4c,&local_50,&local_48);
            cVar1 = *(char *)(iVar4 + 0x5b);
            if (cVar1 == '\0') {
              if (DAT_004615a8 == (*(byte *)(iVar4 + 0x61) & DAT_004615a8)) {
                local_51 = '\x01';
                if (0 < local_44) {
                  local_44 = ((local_61.right - local_61.left) - *(int *)(iVar4 + 0x48)) - local_44;
                }
                if (0 < local_48) {
                  local_48 = ((local_61.right - local_61.left) + local_48) - *(int *)(iVar4 + 0x48);
                }
              }
              else {
                local_51 = '\0';
              }
            }
            else if ((byte)(cVar1 - 1U) < 2) {
              local_51 = '\x01';
            }
            else if (cVar1 == '\x05') {
              local_51 = '\x02';
            }
            else {
              local_51 = '\x03';
            }
            cVar1 = *(char *)(iVar4 + 0x5b);
            if (cVar1 == '\0') {
              if (DAT_004615ac == (*(byte *)(iVar4 + 0x61) & DAT_004615ac)) {
                cVar1 = '\x01';
                if (0 < local_4c) {
                  local_4c = ((local_61.bottom - local_61.top) - *(int *)(iVar4 + 0x4c)) - local_4c;
                }
                if (0 < local_50) {
                  local_50 = ((local_61.bottom - local_61.top) + local_50) - *(int *)(iVar4 + 0x4c);
                }
              }
              else {
                cVar1 = '\0';
              }
            }
            else if ((byte)(cVar1 - 3U) < 2) {
              cVar1 = '\x01';
            }
            else if (cVar1 == '\x05') {
              cVar1 = '\x02';
            }
            else {
              cVar1 = '\x03';
            }
            if ((byte)(local_51 - 1U) < 2) {
              if (((0 < local_44) && (*local_8 < local_44)) &&
                 (*local_8 = local_44, local_24 < *local_8)) {
                local_24 = *local_8;
              }
              if (((0 < local_48) && (local_48 < *param_5)) &&
                 (*param_5 = local_48, local_28 < *param_5)) {
                local_28 = *param_5;
              }
            }
            else if (local_51 == '\x03') {
              local_34 = local_34 + *(int *)(iVar4 + 0x48);
              local_38 = local_38 + *(int *)(iVar4 + 0x48);
            }
            if ((byte)(cVar1 - 1U) < 2) {
              if (((0 < local_4c) && (*local_c < local_4c)) &&
                 (*local_c = local_4c, local_2c < *local_c)) {
                local_2c = *local_c;
              }
              if (((0 < local_50) && (local_50 < *param_4)) &&
                 (*param_4 = local_50, local_30 < *param_4)) {
                local_30 = *param_4;
              }
            }
            else if ((byte)(cVar1 - 1U) == 2) {
              local_3c = local_3c + *(int *)(iVar4 + 0x4c);
              local_40 = local_40 + *(int *)(iVar4 + 0x4c);
            }
          }
          local_20 = local_20 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      if ((0 < local_24) && (*local_8 < local_24 + local_34)) {
        *local_8 = local_24 + local_34;
      }
      if ((0 < local_28) && ((*param_5 == 0 || (*param_5 < local_28 + local_38)))) {
        *param_5 = local_28 + local_38;
      }
      if ((0 < local_2c) && (*local_c < local_2c + local_3c)) {
        *local_c = local_2c + local_3c;
      }
      if ((0 < local_30) && ((*param_4 == 0 || (*param_4 < local_30 + local_40)))) {
        *param_4 = local_30 + local_40;
      }
      *in_FS_OFFSET = uStack_7c;
      if (0 < *local_8) {
        *local_8 = *local_8 + local_10;
      }
      if (0 < *local_c) {
        *local_c = *local_c + local_14;
      }
      if (0 < *param_5) {
        *param_5 = *param_5 + local_18;
      }
      if (0 < *param_4) {
        *param_4 = *param_4 + local_1c;
      }
      return;
    }
  }
  return;
}

